#pragma once

#include "Profile.hpp"

#include <matjson.hpp>

namespace gsv {

    namespace srv {
        enum class LeaderboardSection : uint8_t {
            Classic,
            Platformer,
            Overall,
            Creators,
        };

        struct Leaderboard {
            std::vector<LeaderboardPlayer> leaderboard;
            uint64_t totalRows;
            uint64_t totalPages;
            bool isFiltered;
            asp::SystemTime lastRefreshed;
        };
    };
};

template <>
struct matjson::Serialize<gsv::srv::Leaderboard> final {
    static geode::Result<gsv::srv::Leaderboard> fromJson(Value const& value);
    static Value toJson(gsv::srv::Leaderboard const& value);
};