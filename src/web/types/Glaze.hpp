#pragma once

#include "Json.hpp"

#include <glaze/json.hpp>
#include <glaze/util/key_transformers.hpp>
#include <matjson.hpp>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#define GSV_JSON_IMPL(...) \
    template geode::Result<__VA_ARGS__, std::string> gsv::model::json::parse<__VA_ARGS__>(std::string const&)

#define GSV_JSON_BODY_IMPL(...) \
    template std::string gsv::model::json::dump<__VA_ARGS__>(__VA_ARGS__ const&)

namespace gsv::model::json {
    inline constexpr glz::opts readOpts{.error_on_unknown_keys = false, .error_on_missing_keys = true};
    inline constexpr glz::opts writeOpts{.skip_null_members = false};

    std::string describeError(std::string_view body, size_t offset, std::string_view code, std::string_view detail, bool missingKey);

    template <class T>
    struct IsOptional : std::false_type {};
    template <class T>
    struct IsOptional<std::optional<T>> : std::true_type {};

    // number or numeric string
    template <class T>
    struct NumStrRef {
        static constexpr bool glaze_wrapper = true;
        using value_type = T;
        T& val;
    };

    template <auto Member>
    constexpr auto numStr() {
        return [](auto&& self) { return NumStrRef<std::remove_cvref_t<decltype(self.*Member)>>{self.*Member}; };
    }

    // matjson::Value or std::optional<matjson::Value>
    template <class T>
    struct RawRef {
        static constexpr bool glaze_wrapper = true;
        using value_type = T;
        T& val;
    };

    template <auto Member>
    constexpr auto raw() {
        return [](auto&& self) { return RawRef<std::remove_cvref_t<decltype(self.*Member)>>{self.*Member}; };
    }

    template <class T>
    struct EmptyOr {
        std::optional<T> value;
    };

    // array that skips empty entries
    template <class T>
    struct SkipEmptyRef {
        static constexpr bool glaze_wrapper = true;
        using value_type = std::vector<T>;
        std::vector<T>& val;
    };

    template <auto Member>
    constexpr auto skipEmpty() {
        return [](auto&& self) { return SkipEmptyRef<typename std::remove_cvref_t<decltype(self.*Member)>::value_type>{self.*Member}; };
    }

    // members of T read from a nested JSON object
    template <class T, int Tag = 0>
    struct Nested {
        T& self;
    };

    template <int Tag = 0>
    constexpr auto nested() {
        return [](auto&& self) { return Nested<std::remove_cvref_t<decltype(self)>, Tag>{self}; };
    }

    // request bodies write std::nullopt as null; types whose meta derives from OmitNull leave nullopt members out
    struct OmitNull {
        template <class V>
        static constexpr bool skip_if(V&& value, std::string_view, glz::meta_context const&) {
            if constexpr (IsOptional<std::remove_cvref_t<V>>::value) return !value.has_value();
            else return false;
        }
    };

    template <class T>
    std::string dump(T const& value) {
        std::string out;
        (void)glz::write<writeOpts>(value, out);
        return out;
    }

    template <class T>
    geode::Result<T, std::string> parse(std::string const& body) {
        T out{};
        auto ec = glz::read<readOpts>(out, body);
        if (ec) {
            return geode::Err(describeError(
                body, ec.count, glz::meta<glz::error_code>::keys[uint32_t(ec.ec)], ec.custom_error_message, ec.ec == glz::error_code::missing_key
            ));
        }
        return geode::Ok(std::move(out));
    }
}

template <gsv::model::StringEnum E>
struct glz::meta<E> {
    static constexpr bool custom_read = true;
    static constexpr bool custom_write = true;
};

template <gsv::model::StringEnum E>
struct glz::to<glz::JSON, E> {
    template <auto Opts>
    static void op(E const& value, is_context auto&& ctx, auto&&... args) {
        std::string_view str = gsv::model::toString(value);
        to<JSON, std::string_view>::template op<Opts>(str, ctx, args...);
    }
};

template <gsv::model::StringEnum E>
struct glz::from<glz::JSON, E> {
    template <auto Opts>
    static void op(E& value, is_context auto&& ctx, auto&& it, auto&& end) {
        std::string_view str;
        parse<JSON>::op<Opts>(str, ctx, it, end);
        if (bool(ctx.error)) return;
        auto parsed = gsv::model::fromString<E>(str);
        if (!parsed) {
            ctx.error = error_code::unexpected_enum;
            return;
        }
        value = *parsed;
    }
};

template <class T>
struct glz::from<glz::JSON, gsv::model::json::NumStrRef<T>> {
    template <auto Opts>
    static void op(auto&& ref, is_context auto&& ctx, auto&& it, auto&& end) {
        if (skip_ws<Opts>(ctx, it, end)) return;

        auto readInto = [&](auto& out) {
            if (*it != '"') {
                parse<JSON>::op<ws_handled<Opts>()>(out, ctx, it, end);
                return;
            }
            std::string_view str;
            parse<JSON>::op<ws_handled<Opts>()>(str, ctx, it, end);
            if (bool(ctx.error)) return;
            auto res = glz::read<glz::opts{.null_terminated = false}>(out, str);
            if (str.empty() || res || res.count != str.size()) {
                ctx.error = error_code::parse_number_failure;
            }
        };

        if constexpr (gsv::model::json::IsOptional<T>::value) {
            if (*it == 'n') {
                parse<JSON>::op<ws_handled<Opts>()>(ref.val, ctx, it, end);
                return;
            }
            typename T::value_type inner{};
            readInto(inner);
            if (!bool(ctx.error)) ref.val = inner;
        } else {
            readInto(ref.val);
        }
    }
};

template <class T>
struct glz::from<glz::JSON, gsv::model::json::RawRef<T>> {
    template <auto Opts>
    static void op(auto&& ref, is_context auto&& ctx, auto&& it, auto&& end) {
        glz::raw_json_view raw;
        parse<JSON>::op<Opts>(raw, ctx, it, end);
        if (bool(ctx.error)) return;

        if constexpr (gsv::model::json::IsOptional<T>::value) {
            if (raw.str == "null") {
                ref.val = std::nullopt;
                return;
            }
        }
        auto value = matjson::parse(raw.str);
        if (!value) {
            ctx.error = error_code::syntax_error;
            return;
        }
        ref.val = std::move(value).unwrap();
    }
};

template <class T>
struct glz::from<glz::JSON, gsv::model::json::EmptyOr<T>> {
    template <auto Opts>
    static void op(auto&& value, is_context auto&& ctx, auto&& it, auto&& end) {
        if (skip_ws<Opts>(ctx, it, end)) return;
        if (*it == '{') {
            auto next = it + 1;
            while (next != end && (*next == ' ' || *next == '\n' || *next == '\r' || *next == '\t')) ++next;
            if (next != end && *next == '}') {
                it = next + 1;
                value.value.reset();
                return;
            }
        }
        value.value.emplace();
        parse<JSON>::op<ws_handled<Opts>()>(*value.value, ctx, it, end);
    }
};

template <class T>
struct glz::from<glz::JSON, gsv::model::json::SkipEmptyRef<T>> {
    template <auto Opts>
    static void op(auto&& ref, is_context auto&& ctx, auto&& it, auto&& end) {
        std::vector<gsv::model::json::EmptyOr<T>> items;
        parse<JSON>::op<Opts>(items, ctx, it, end);
        if (bool(ctx.error)) return;

        ref.val.clear();
        for (auto& item : items) {
            if (item.value) ref.val.push_back(std::move(*item.value));
        }
    }
};
