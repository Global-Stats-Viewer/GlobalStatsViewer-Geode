#include "Glaze.hpp"

#include <fmt/format.h>

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {
    struct Frame {
        bool array = false;
        size_t index = 0;
        std::string key;
    };

    // JSON path of the value at `offset`, e.g. `levels[3].rating`
    std::vector<Frame> framesAt(std::string_view body, size_t offset) {
        std::vector<Frame> stack;
        std::string str;
        bool inString = false;
        bool escaped = false;

        for (size_t i = 0; i < std::min(offset, body.size()); i++) {
            char c = body[i];
            if (inString) {
                if (escaped) {
                    escaped = false;
                    str += c;
                } else if (c == '\\') {
                    escaped = true;
                } else if (c == '"') {
                    inString = false;
                } else {
                    str += c;
                }
                continue;
            }

            switch (c) {
                case '"':
                    inString = true;
                    str.clear();
                    break;
                case '{': stack.push_back({}); break;
                case '[': stack.push_back({.array = true}); break;
                case '}':
                case ']':
                    if (!stack.empty()) stack.pop_back();
                    break;
                case ':':
                    if (!stack.empty() && !stack.back().array) stack.back().key = str;
                    break;
                case ',':
                    if (!stack.empty()) {
                        if (stack.back().array) stack.back().index++;
                        else stack.back().key.clear();
                    }
                    break;
                default: break;
            }
        }
        return stack;
    }

    std::string formatPath(std::vector<Frame> const& frames) {
        std::string out;
        for (auto const& frame : frames) {
            if (frame.array) {
                out += fmt::format("[{}]", frame.index);
            } else if (!frame.key.empty()) {
                if (!out.empty()) out += '.';
                out += frame.key;
            }
        }
        return out;
    }
}

std::string gsv::model::json::describeError(
    std::string_view body, size_t offset, std::string_view code, std::string_view detail, bool missingKey
) {
    auto frames = framesAt(body, offset);
    std::string message;
    if (missingKey) {
        if (!frames.empty()) frames.back().key.clear();
        message = fmt::format("missing field `{}`", detail);
    } else {
        message = std::string(code);
        std::replace(message.begin(), message.end(), '_', ' ');
        if (!detail.empty()) message += fmt::format(" ({})", detail);
    }

    auto path = formatPath(frames);
    if (path.empty()) return fmt::format("{} at offset {}", message, offset);
    return fmt::format("`{}`: {} at offset {}", path, message, offset);
}
