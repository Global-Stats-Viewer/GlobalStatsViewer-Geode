#pragma once

#include <matjson.hpp>

#include <Geode/Geode.hpp>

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
        int flags = 1;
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

    struct Player {
        uint64_t id;
        uint64_t rank;
        uint64_t metric;
        std::string username;
        std::vector<Badge> badges;
        int levelThumbnail;
        std::string hardestName;
        uint8_t hardestDiff;
        uint64_t totalCompletions;
        std::string locationCode;
        std::string locationCode2;
        std::string subdivisionCode;
        bool registered;
        uint64_t filterRank;
        PlayerIconSet iconSet;
    };

    namespace srv {
        enum class LeaderboardSection : uint8_t {
            Classic,
            Platformer,
            Overall,
            Creators,
        };

        struct Leaderboard {
            std::vector<Player> leaderboard;
            uint64_t totalRows;
            uint64_t totalPages;
            bool isFiltered;
            asp::SystemTime lastRefreshed;
        };
    };
};

template <>
struct matjson::Serialize<gsv::PlayerIconSet> final {
    static geode::Result<gsv::PlayerIconSet> fromJson(matjson::Value const& value);
    static matjson::Value toJson(gsv::PlayerIconSet const& value);
};

template <>
struct matjson::Serialize<gsv::Player> final {
    static geode::Result<gsv::Player> fromJson(matjson::Value const& value);
    static matjson::Value toJson(gsv::Player const& value);
};

template <>
struct matjson::Serialize<gsv::srv::Leaderboard> final {
    static geode::Result<gsv::srv::Leaderboard> fromJson(matjson::Value const& value);
    static matjson::Value toJson(gsv::srv::Leaderboard const& value);
};