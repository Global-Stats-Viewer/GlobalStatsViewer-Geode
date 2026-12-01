#pragma once

#include <matjson.hpp>

namespace gsv {
    struct Country {
        uint64_t id;
        std::string displayName;
        std::string name;
        std::string m49;
        std::string isoAlpha2;
        std::string isoAlpha3;
        std::optional<std::string> parent = std::nullopt;
        bool island;
        bool restricted;
    };

    struct Subdivision {
        uint64_t id;
        std::string displayName;
        std::string name;
        std::string isoCode;
        std::optional<uint64_t> parentId = std::nullopt;
        std::optional<std::string> parentm49 = std::nullopt;
        bool island;
        bool restricted;
    };
};

template <>
struct matjson::Serialize<gsv::Country> final {
    static geode::Result<gsv::Country> fromJson(Value const& value);
    static Value toJson(gsv::Country const& value);
};

template <>
struct matjson::Serialize<gsv::Subdivision> final {
    static geode::Result<gsv::Subdivision> fromJson(Value const& value);
    static Value toJson(gsv::Subdivision const& value);
};