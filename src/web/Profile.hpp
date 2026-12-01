#pragma once

#include "Countries.hpp"

#include <matjson.hpp>

#include <Geode/utils/ZStringView.hpp>

namespace gsv {
    enum class Badge : uint8_t {
        Owner = 1,
        Admin,
        Moderator,
        Helper,
        LeaderboardMod,
        GDMod,
        GDElderMod,
        ULStaff,
        GSVPlus,
        Supporter,
        Verified,
        Partner,
        Developer,
    };

    std::optional<geode::ZStringView> getBadgeSprite(Badge badge) noexcept;

    struct PlayerIconSet {
        int8_t flags = 1;
        int gamemode = 1;
        int color1 = 1;
        int color2 = 1;
        int color3 = 1;
        int cube = 1;
        int ship = 1;
        int ball = 1;
        int ufo = 1;
        int dart = 1;
        int robot = 1;
        int spider = 1;
        int swing = 1;
        int jetpack = 1;
    };

    struct ProfilePlayer {
        uint64_t id;
        std::string username;
        uint8_t banLevel;
        std::optional<int> gdAccountID = std::nullopt;
        std::optional<uint64_t> pointercrateID = std::nullopt;
        std::optional<std::string> aredlUUID = std::nullopt;
        std::optional<std::string> pemonlistUUID = std::nullopt;
        std::optional<uint16_t> locationID = std::nullopt;
        std::optional<uint16_t> locationID2 = std::nullopt;
        std::optional<uint16_t> subdivisionID = std::nullopt;
        std::vector<Badge> badges;
        std::optional<int> favoriteClassic = std::nullopt;
        std::optional<int> favoritePlatformer = std::nullopt;
        std::optional<int> hardestClassic = std::nullopt;
        std::optional<int> hardestPlatformer = std::nullopt;
        uint8_t rankLevel = 0;
    };

    struct LeaderboardPlayer {
        uint64_t id;
        uint64_t rank;
        double metric;
        std::string username;
        std::vector<Badge> badges;
        int levelThumbnail;
        std::optional<std::string> hardestName = std::nullopt;
        std::optional<uint8_t> hardestDiff = std::nullopt;
        size_t totalCompletions;
        std::optional<std::string> locationCode = std::nullopt;
        std::optional<std::string> locationCode2 = std::nullopt;
        std::optional<std::string> subdivisionCode = std::nullopt;
        bool registered;
        uint64_t filterRank;
        PlayerIconSet iconSet;
    };

    namespace srv {
        struct LocationData {
            std::optional<Country> country1 = std::nullopt;
            std::optional<Country> country2 = std::nullopt;
            std::optional<Subdivision> subdivision = std::nullopt;
        };

        struct ProfileHeader {
            ProfilePlayer info;
            PlayerIconSet icons;
            LocationData locationData;
        };
    };
};

template <>
struct matjson::Serialize<gsv::PlayerIconSet> final {
    static geode::Result<gsv::PlayerIconSet> fromJson(Value const& value);
    static Value toJson(gsv::PlayerIconSet const& value);
};

template <>
struct matjson::Serialize<gsv::ProfilePlayer> final {
    static geode::Result<gsv::ProfilePlayer> fromJson(Value const& value);
    static Value toJson(gsv::ProfilePlayer const& value);
};

template <>
struct matjson::Serialize<gsv::LeaderboardPlayer> final {
    static geode::Result<gsv::LeaderboardPlayer> fromJson(Value const& value);
    static Value toJson(gsv::LeaderboardPlayer const& value);
};

template <>
struct matjson::Serialize<gsv::srv::LocationData> final {
    static geode::Result<gsv::srv::LocationData> fromJson(Value const& value);
    static Value toJson(gsv::srv::LocationData const& value);
};

template <>
struct matjson::Serialize<gsv::srv::ProfileHeader> final {
    static geode::Result<gsv::srv::ProfileHeader> fromJson(Value const& value);
    static Value toJson(gsv::srv::ProfileHeader const& value);
};