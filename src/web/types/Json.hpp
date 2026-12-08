#pragma once

#include <Geode/Result.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#define GSV_JSON_TYPE(...) \
    extern template geode::Result<__VA_ARGS__, std::string> gsv::model::json::parse<__VA_ARGS__>(std::string const&)

#define GSV_JSON_BODY(...) \
    extern template std::string gsv::model::json::dump<__VA_ARGS__>(__VA_ARGS__ const&)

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
}

namespace gsv::model {
    // request body field: std::nullopt = leave unchanged, std::optional<T>{} = clear
    template <class T>
    using Patch = std::optional<std::optional<T>>;
}

namespace gsv::model::json {
    template <class T>
    geode::Result<T, std::string> parse(std::string const& body);

    template <class T>
    std::string dump(T const& value);
}
