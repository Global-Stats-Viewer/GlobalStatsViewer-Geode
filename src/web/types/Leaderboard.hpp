#pragma once

#include "Common.hpp"

namespace gsv::model {
    enum class LeaderboardSection : uint8_t {
        Classic = 0,
        Platformer = 1,
        Overall = 2,
        Creators = 3,
    };

    enum class LeaderboardStat : uint8_t {
        ClassicPoints = 0,
        PlatformerPoints = 1,
        Auto = 2,
        Easy = 3,
        Normal = 4,
        Hard = 5,
        Harder = 6,
        Insane = 7,
        EasyDemon = 8,
        MediumDemon = 9,
        HardDemon = 10,
        InsaneDemon = 11,
        ExtremeDemon = 12,
        TotalDemons = 13,
        Stars = 14,
        Moons = 15,
        SecretCoins = 16,
        UserCoins = 17,
        Dailies = 18,
        Weeklies = 19,
        Gauntlets = 20,
        TrueStars = 21,
        TrueDemons = 23,
        HardestPoints = 24,
        CreatorPoints = 25,
        RatedLevels = 26,
        FeaturedLevels = 27,
        EpicLevels = 28,
        LegendaryLevels = 29,
        MythicLevels = 30,
        CreatedDailies = 31,
        CreatedWeeklies = 32,
        CreatedEvents = 33,
        TotalCompletions = 34,
        Diamonds = 35,
    };

    struct LeaderboardQuery {
        LeaderboardSection section = LeaderboardSection::Classic;
        std::vector<LeaderboardStat> stats = {LeaderboardStat::ClassicPoints};
        std::vector<std::string> countries;
        std::vector<std::string> subdivisions;
        bool includeSecondary = false;
        bool exclusive = false;
        uint32_t perPage = 20;
        uint32_t page = 1;
        std::string search;
    };

    struct LeaderboardEntry {
        int64_t id = 0;
        uint64_t rank = 0;
        std::optional<double> metric;
        std::string username;
        std::optional<int64_t> gdAccountID;
        std::optional<int64_t> pointercrateID;
        std::optional<std::string> aredlUUID;
        std::optional<std::string> pemonlistUUID;
        std::vector<int32_t> badges;
        std::optional<int64_t> levelThumbnail;
        std::optional<std::string> hardestLevelName;
        std::optional<Difficulty> hardestDifficulty;
        uint64_t totalCompletions = 0;
        std::optional<std::string> countryCode;
        std::optional<std::string> countryCode2;
        std::optional<std::string> subdivisionCode;
        bool registered = false;
        uint64_t filterRank = 0;
        std::optional<std::string> profilePicture;
        std::optional<int32_t> avatarDecoID;
        std::optional<std::string> discordAvatarDeco;
        std::optional<IconSet> iconSet;
    };

    struct LeaderboardPage {
        std::vector<LeaderboardEntry> entries;
        uint64_t totalRows = 0;
        uint64_t totalPages = 0;
        bool isFiltered = false;
        std::optional<double> lastRefreshed;
    };
}

GSV_JSON_TYPE(gsv::model::LeaderboardEntry);
GSV_JSON_TYPE(gsv::model::LeaderboardPage);
