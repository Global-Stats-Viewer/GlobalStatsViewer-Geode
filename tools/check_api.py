#!/usr/bin/env python3
"""Check live GSV API responses against the C++ type layout in api_manifest.json.

Sends only GET requests, one at a time. Endpoints marked "auth" need a logged-in user and are
skipped unless --token is given. Usage:
    python3 tools/check_api.py [--base URL] [--only METHOD ...] [--strict] [--delay SECONDS] [--token JWT]
"""

import argparse
import json
import re
import subprocess
import sys
import time
import urllib.parse
from pathlib import Path

DEFAULT_BASE = "https://api.globalstatsviewer.com/v3"
MANIFEST = Path(__file__).with_name("api_manifest.json")
NUMSTR = re.compile(r"^-?\d+(\.\d+)?$")


class Checker:
    def __init__(self, manifest):
        self.enums = manifest["enums"]
        self.types = {name: self.expand(name, manifest["types"]) for name in manifest["types"]}
        self.errors = []
        self.warnings = []

    @staticmethod
    def expand(name, types):
        fields = {}
        for inc in types[name].get("$include", []):
            suffix = inc.get("suffix", "")
            for key, value in Checker.expand(inc["type"], types).items():
                if not key.startswith("$"):
                    fields[key + suffix] = value
        for key, value in types[name].items():
            if key != "$include":
                fields[key] = value
        return fields

    def check(self, value, spec, path):
        if spec.endswith("?"):
            if value is None:
                return
            spec = spec[:-1]
        if value is None:
            self.errors.append(f"{path}: null, expected {spec}")
            return

        if spec.endswith("[]"):
            if not isinstance(value, list):
                self.errors.append(f"{path}: expected array, got {type(value).__name__}")
                return
            for i, item in enumerate(value):
                self.check(item, spec[:-2], f"{path}[{i}]")
            return

        m = re.fullmatch(r"(int)?map<(.+)>", spec)
        if m:
            if not isinstance(value, dict):
                self.errors.append(f"{path}: expected object, got {type(value).__name__}")
                return
            for key, item in value.items():
                if m.group(1) and not re.fullmatch(r"-?\d+", key):
                    self.errors.append(f"{path}: key {key!r} is not an integer")
                self.check(item, m.group(2), f"{path}[{key!r}]")
            return

        if spec in self.enums:
            self.check_enum(value, spec, path)
        elif spec in self.types:
            self.check_object(value, spec, path)
        else:
            self.check_primitive(value, spec, path)

    def check_primitive(self, value, spec, path):
        is_int = isinstance(value, int) and not isinstance(value, bool)
        ok = {
            "int": is_int,
            "uint": is_int and value >= 0,
            "double": (is_int or isinstance(value, float)),
            "bool": isinstance(value, bool),
            "string": isinstance(value, str),
            "numstr": is_int or isinstance(value, float) or (isinstance(value, str) and bool(NUMSTR.match(value))),
            "any": True,
        }.get(spec)
        if ok is None:
            self.errors.append(f"{path}: unknown manifest type {spec!r}")
        elif not ok:
            self.errors.append(f"{path}: expected {spec}, got {json.dumps(value)[:60]}")

    def check_enum(self, value, spec, path):
        enum = self.enums[spec]
        if enum["kind"] == "int":
            if not isinstance(value, int) or isinstance(value, bool):
                self.errors.append(f"{path}: expected {spec} (int), got {json.dumps(value)[:60]}")
                return
        elif not isinstance(value, str):
            self.errors.append(f"{path}: expected {spec} (string), got {json.dumps(value)[:60]}")
            return
        if value not in enum["values"]:
            msg = f"{path}: {spec} has unknown value {value!r}"
            (self.warnings if enum.get("open") else self.errors).append(msg)

    def check_object(self, value, spec, path):
        if not isinstance(value, dict):
            self.errors.append(f"{path}: expected {spec} object, got {type(value).__name__}")
            return
        fields = self.types[spec]
        if fields.get("$allow_empty") and not value:
            return
        for key, field_spec in fields.items():
            if key.startswith("$"):
                continue
            if key not in value:
                if not field_spec.endswith("?"):
                    self.errors.append(f"{path}.{key}: missing ({spec})")
                continue
            self.check(value[key], field_spec, f"{path}.{key}")
        for key in value:
            if key not in fields:
                self.warnings.append(f"{path}.{key}: not in manifest type {spec}")


def fetch(base, path_template, sample, token=None):
    path = path_template
    for key, val in sample.get("path", {}).items():
        path = path.replace("{" + key + "}", urllib.parse.quote(str(val), safe=""))
    url = base + path
    if sample.get("query"):
        url += "?" + urllib.parse.urlencode(sample["query"])
    auth = ["-H", f"Authorization: Bearer {token}"] if token else []
    proc = subprocess.run(
        ["curl", "-sS", "--max-time", "30", "-w", "\n%{http_code}", *auth, url],
        capture_output=True, text=True,
    )
    if proc.returncode != 0:
        return url, 0, proc.stderr.strip()
    body, _, status = proc.stdout.rpartition("\n")
    return url, int(status or 0), body


def dedupe(items):
    seen = {}
    for item in items:
        generic = re.sub(r"\[\d+\]|\['-?\d+'\]", "[]", item)
        seen.setdefault(generic, item)
    return list(seen.values())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", default=DEFAULT_BASE)
    parser.add_argument("--only", nargs="*", help="only check these C++ method names")
    parser.add_argument("--strict", action="store_true", help="treat unmapped fields and unknown enum values as failures")
    parser.add_argument("--delay", type=float, default=0.5, help="seconds between requests")
    parser.add_argument("--token", help="JWT for endpoints that need a logged-in user (skipped without it)")
    args = parser.parse_args()

    manifest = json.loads(MANIFEST.read_text())
    failed = 0
    total = 0
    first = True

    for endpoint in manifest["endpoints"]:
        if args.only and endpoint["method"] not in args.only:
            continue
        if endpoint.get("auth") and not args.token:
            continue
        for sample in endpoint["samples"]:
            if not first:
                time.sleep(args.delay)
            first = False
            total += 1

            checker = Checker(manifest)
            token = args.token if endpoint.get("auth") else None
            url, status, body = fetch(args.base.rstrip("/"), endpoint["path"], sample, token)
            if status != 200:
                checker.errors.append(f"HTTP {status}: {body[:200]}")
            else:
                try:
                    data = json.loads(body)
                except json.JSONDecodeError as e:
                    checker.errors.append(f"invalid JSON: {e}")
                else:
                    checker.check(data, endpoint["response"], "$")

            errors = dedupe(checker.errors)
            warnings = dedupe(checker.warnings)
            if args.strict:
                errors += warnings
                warnings = []

            ok = not errors
            failed += not ok
            print(f"{'PASS' if ok else 'FAIL'} {endpoint['method']:<30} {url[len(args.base):]}")
            for e in errors[:20]:
                print(f"    error: {e}")
            if len(errors) > 20:
                print(f"    ... {len(errors) - 20} more errors")
            for w in warnings[:10]:
                print(f"    warning: {w}")
            if len(warnings) > 10:
                print(f"    ... {len(warnings) - 10} more warnings")

    print(f"\n{total - failed}/{total} samples passed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
