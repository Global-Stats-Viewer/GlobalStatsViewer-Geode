#pragma once

#include "Leaderboard.hpp"

#include <Geode/utils/web.hpp>

namespace gsv::srv {
    arc::Future<geode::Result<Leaderboard>> getLeaderboards(
        std::optional<std::string> search,
        size_t page = 1,
        LeaderboardSection section = LeaderboardSection::Classic,
        std::optional<std::string> leaderboardIDs = std::nullopt,
        std::optional<std::string> countries = std::nullopt,
        std::optional<std::string> subdivisions = std::nullopt
    );
};