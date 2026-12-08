#pragma once

#include "Json.hpp"

#include <map>

namespace gsv::model {
    enum class RankStat : uint8_t {
        TotalDemons,
        TotalExtremeDemons,
        Stars,
        Moons,
        Unknown,
    };

    template <>
    struct StrEnum<RankStat> {
        static constexpr std::array<std::pair<std::string_view, RankStat>, 4> values{{
            {"total_demons", RankStat::TotalDemons},
            {"total_extreme_demons", RankStat::TotalExtremeDemons},
            {"stars", RankStat::Stars},
            {"moons", RankStat::Moons},
        }};
        static constexpr auto fallback = RankStat::Unknown;
    };

    struct Rank {
        int32_t id = 0;
        int32_t group = 0;
        int32_t index = 0;
        std::string name;
        int64_t requirement = 0;
        RankStat statName = RankStat::Unknown;
    };

    struct PlayerRankGroup {
        std::optional<Rank> rank;
        std::optional<Rank> nextRank;
    };

    struct RankPlayerStats {
        uint64_t totalDemons = 0;
        uint64_t totalExtremeDemons = 0;
        uint64_t stars = 0;
        uint64_t moons = 0;
    };

    struct RankGroup {
        int32_t groupID = 0;
        RankStat statName = RankStat::Unknown;
        std::map<int32_t, Rank> ranks;
    };

    struct PlayerRanks {
        std::map<int32_t, PlayerRankGroup> ranks;
        RankPlayerStats playerStats;
        int32_t rankLevel = 0;
        std::vector<int32_t> groups;
        std::map<int32_t, RankGroup> allRanks;
        int32_t rankThreshold = 0;
    };

    struct Achievement {
        int32_t id = 0;
        std::string name;
        std::optional<std::string> description;
        int32_t difficulty = 0;
    };

    struct AchievementProgress {
        int64_t current = 0;
        int64_t total = 0;
        int32_t percent = 0;
    };

    struct AchievementDifficulty {
        int32_t id = 0;
        std::string name;
        std::string description;
    };

    struct PlayerAchievements {
        std::vector<Achievement> allAchievements;
        std::vector<int32_t> playerAchievements;
        std::map<int32_t, AchievementProgress> progress;
        std::vector<AchievementDifficulty> difficulties;
    };
}

GSV_JSON_TYPE(gsv::model::PlayerRanks);
GSV_JSON_TYPE(gsv::model::PlayerAchievements);
