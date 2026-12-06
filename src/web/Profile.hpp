#pragma once

#include "Countries.hpp"

using namespace geode::prelude;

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

    std::optional<ZStringView> getBadgeSprite(Badge badge) noexcept;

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
        uint8_t rankLevel;
    };

    struct OverviewData {
        uint64_t stars;
        uint64_t moons;
        uint64_t diamonds;
        uint64_t secretCoins;
        uint64_t userCoins;
        uint64_t dailies;
        uint64_t weeklyDemons;
        uint64_t gauntletDemons;
        uint64_t gauntletClassics;
        uint64_t pointsClassic;
        uint64_t pointsPlat;
        uint64_t creatorPoints;
        std::optional<int> hardestClassic = std::nullopt;
        std::optional<int> hardestPlat = std::nullopt;
        uint8_t hardestClassicDiff;
        uint8_t hardestPlatDiff;
        uint64_t totalDemons;
    };

    struct LevelData {
        int levelID;
        std::string levelName;
        uint8_t diff;
        uint64_t points;
        uint8_t rating;
    };

    struct RankData {
        uint64_t classic;
        uint64_t plat;
        uint64_t creator;
    };

    struct LeaderboardPlayer {
        uint64_t id;
        uint64_t rank;
        double metric;
        std::string username;
        int gdAccountID;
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

        struct ProfileOverview {
            OverviewData overview;
            std::map<std::string, LevelData> levelData;
            RankData ranks;
        };
    };
};

template <>
struct matjson::Serialize<gsv::PlayerIconSet> final {
    static Result<gsv::PlayerIconSet> fromJson(Value const& value);
    static Value toJson(gsv::PlayerIconSet const& value);
};

template <>
struct matjson::Serialize<gsv::ProfilePlayer> final {
    static Result<gsv::ProfilePlayer> fromJson(Value const& value);
    static Value toJson(gsv::ProfilePlayer const& value);
};

template <>
struct matjson::Serialize<gsv::LeaderboardPlayer> final {
    static Result<gsv::LeaderboardPlayer> fromJson(Value const& value);
    static Value toJson(gsv::LeaderboardPlayer const& value);
};

template <>
struct matjson::Serialize<gsv::srv::LocationData> final {
    static Result<gsv::srv::LocationData> fromJson(Value const& value);
    static Value toJson(gsv::srv::LocationData const& value);
};

template <>
struct matjson::Serialize<gsv::srv::ProfileHeader> final {
    static Result<gsv::srv::ProfileHeader> fromJson(Value const& value);
    static Value toJson(gsv::srv::ProfileHeader const& value);
};

template <>
struct matjson::Serialize<gsv::OverviewData> final {
    static Result<gsv::OverviewData> fromJson(Value const& value);
    static Value toJson(gsv::OverviewData const& value);
};

template <>
struct matjson::Serialize<gsv::LevelData> final {
    static Result<gsv::LevelData> fromJson(Value const& value);
    static Value toJson(gsv::LevelData const& value);
};

template <>
struct matjson::Serialize<gsv::RankData> final {
    static Result<gsv::RankData> fromJson(Value const& value);
    static Value toJson(gsv::RankData const& value);
};

template <>
struct matjson::Serialize<gsv::srv::ProfileOverview> final {
    static Result<gsv::srv::ProfileOverview> fromJson(Value const& value);
    static Value toJson(gsv::srv::ProfileOverview const& value);
};
