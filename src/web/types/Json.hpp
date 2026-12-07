#pragma once

#include <Geode/Result.hpp>
#include <fmt/format.h>
#include <matjson.hpp>

#include <array>
#include <charconv>
#include <concepts>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#define GSV_JSON_TYPE(...)                                                         \
    template <>                                                                    \
    struct matjson::Serialize<__VA_ARGS__> final {                                 \
        static geode::Result<__VA_ARGS__> fromJson(matjson::Value const& value);   \
    }

namespace gsv::model {
    template <class E>
    struct StrEnum;

    template <class E>
    concept StringEnum = requires {
        StrEnum<E>::values;
    };

    template <StringEnum E>
    std::string_view toString(E value) {
        for (auto const& [str, val] : StrEnum<E>::values) {
            if (val == value) return str;
        }
        return {};
    }

    template <StringEnum E>
    std::optional<E> fromString(std::string_view str) {
        for (auto const& [s, val] : StrEnum<E>::values) {
            if (s == str) return val;
        }
        if constexpr (requires { StrEnum<E>::fallback; }) return StrEnum<E>::fallback;
        return std::nullopt;
    }

    template <class T>
    struct NumStr {
        T value{};
    };
}

namespace gsv::model::json {
    using ReadResult = geode::Result<void, std::string>;

    template <class T>
    struct IsOptional : std::false_type {};
    template <class T>
    struct IsOptional<std::optional<T>> : std::true_type {};

    template <class T>
    struct IsNumStr : std::false_type {};
    template <class T>
    struct IsNumStr<NumStr<T>> : std::true_type {};

    template <class T>
    struct IsVector : std::false_type {};
    template <class T, class A>
    struct IsVector<std::vector<T, A>> : std::true_type {};

    template <class T>
    struct IsIntMap : std::false_type {};
    template <std::integral K, class V>
    struct IsIntMap<std::map<K, V>> : std::true_type {};

    template <class T>
    struct IsStrMap : std::false_type {};
    template <class V>
    struct IsStrMap<std::map<std::string, V>> : std::true_type {};

    template <class T>
    ReadResult readValue(matjson::Value const& value, T& out);

    template <class T>
    ReadResult readNumber(matjson::Value const& value, T& out) {
        if (!value.isNumber()) return geode::Err("expected number");
        if constexpr (std::is_floating_point_v<T>) {
            out = static_cast<T>(value.asDouble().unwrapOr(0));
        } else if constexpr (std::is_signed_v<T>) {
            out = static_cast<T>(value.asInt().unwrapOr(0));
        } else {
            auto num = value.asInt().unwrapOr(0);
            if (num < 0) return geode::Err(fmt::format("expected unsigned number, got {}", num));
            out = static_cast<T>(num);
        }
        return geode::Ok();
    }

    template <class T>
    ReadResult parseNumber(std::string_view str, T& out) {
        auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), out);
        if (ec != std::errc() || ptr != str.data() + str.size()) {
            return geode::Err(fmt::format("expected numeric string, got \"{}\"", str));
        }
        return geode::Ok();
    }

    template <class T>
    ReadResult readValue(matjson::Value const& value, T& out) {
        if constexpr (IsOptional<T>::value) {
            if (value.isNull()) {
                out = std::nullopt;
                return geode::Ok();
            }
            typename T::value_type inner{};
            GEODE_UNWRAP(readValue(value, inner));
            out = std::move(inner);
            return geode::Ok();
        } else if constexpr (std::is_same_v<T, matjson::Value>) {
            out = value;
            return geode::Ok();
        } else if constexpr (std::is_same_v<T, bool>) {
            if (!value.isBool()) return geode::Err("expected bool");
            out = value.asBool().unwrap();
            return geode::Ok();
        } else if constexpr (std::is_same_v<T, std::string>) {
            if (!value.isString()) return geode::Err("expected string");
            out = value.asString().unwrap();
            return geode::Ok();
        } else if constexpr (StringEnum<T>) {
            if (!value.isString()) return geode::Err("expected string");
            auto str = value.asString().unwrap();
            auto parsed = fromString<T>(str);
            if (!parsed) return geode::Err(fmt::format("unknown value \"{}\"", str));
            out = *parsed;
            return geode::Ok();
        } else if constexpr (std::is_enum_v<T>) {
            std::underlying_type_t<T> raw{};
            GEODE_UNWRAP(readNumber(value, raw));
            out = static_cast<T>(raw);
            return geode::Ok();
        } else if constexpr (std::is_arithmetic_v<T>) {
            return readNumber(value, out);
        } else if constexpr (IsNumStr<T>::value) {
            if (value.isNumber()) return readNumber(value, out.value);
            if (!value.isString()) return geode::Err("expected numeric string");
            return parseNumber(value.asString().unwrap(), out.value);
        } else if constexpr (IsVector<T>::value) {
            if (!value.isArray()) return geode::Err("expected array");
            auto const& arr = value.asArray().unwrap();
            out.clear();
            out.reserve(arr.size());
            for (size_t i = 0; i < arr.size(); i++) {
                typename T::value_type item{};
                auto res = readValue(arr[i], item);
                if (!res) return geode::Err(fmt::format("[{}]: {}", i, res.unwrapErr()));
                out.push_back(std::move(item));
            }
            return geode::Ok();
        } else if constexpr (IsStrMap<T>::value || IsIntMap<T>::value) {
            if (!value.isObject()) return geode::Err("expected object");
            out.clear();
            for (auto const& entry : value) {
                auto key = entry.getKey().value_or("");
                typename T::mapped_type item{};
                auto res = readValue(entry, item);
                if (!res) return geode::Err(fmt::format("[\"{}\"]: {}", key, res.unwrapErr()));
                if constexpr (IsIntMap<T>::value) {
                    typename T::key_type intKey{};
                    GEODE_UNWRAP(parseNumber(key, intKey));
                    out.emplace(intKey, std::move(item));
                } else {
                    out.emplace(std::move(key), std::move(item));
                }
            }
            return geode::Ok();
        } else {
            auto res = matjson::Serialize<T>::fromJson(value);
            if (!res) return geode::Err(std::move(res).unwrapErr());
            out = std::move(res).unwrap();
            return geode::Ok();
        }
    }

    class Reader final {
        matjson::Value const& m_value;
        std::optional<std::string> m_error;

    public:
        explicit Reader(matjson::Value const& value) : m_value(value) {
            if (!value.isObject()) m_error = "expected object";
        }

        template <class T>
        Reader& operator()(std::string_view key, T& out) {
            if (m_error) return *this;
            if (!m_value.contains(key)) {
                if constexpr (IsOptional<T>::value) {
                    out = std::nullopt;
                } else {
                    m_error = fmt::format("missing field `{}`", key);
                }
                return *this;
            }
            auto res = readValue(m_value[key], out);
            if (!res) m_error = fmt::format("`{}`: {}", key, res.unwrapErr());
            return *this;
        }

        template <class T>
        Reader& numStr(std::string_view key, T& out) {
            if constexpr (IsOptional<T>::value) {
                std::optional<NumStr<typename T::value_type>> tmp;
                (*this)(key, tmp);
                out = tmp ? std::optional(tmp->value) : std::nullopt;
            } else {
                NumStr<T> tmp;
                (*this)(key, tmp);
                out = tmp.value;
            }
            return *this;
        }

        matjson::Value const& value() const noexcept {
            return m_value;
        }

        template <class T>
        geode::Result<T> finish(T&& out) {
            if (m_error) return geode::Err(std::move(*m_error));
            return geode::Ok(std::forward<T>(out));
        }
    };
}
