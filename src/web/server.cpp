#include "server.hpp"

#include "util.hpp"

using namespace geode::prelude;

arc::Future<geode::Result<gsv::srv::Leaderboard>> gsv::srv::getLeaderboards(
    std::optional<std::string> search,
    size_t page,
    LeaderboardSection section,
    std::optional<std::string> leaderboardIDs,
    std::optional<std::string> countries,
    std::optional<std::string> subdivisions
) {
    auto req = baseRequest();
    req.param("search", std::move(search).value_or(""));
    req.param("page", page);
    req.param("per_page", 20);
    req.param("section", (uint8_t)section);
    req.param("leaderboard_ids", std::move(leaderboardIDs).value_or("0"));

    if (countries.has_value()) req.param("countries", std::move(*countries));
    if (subdivisions.has_value()) req.param("subdivisions", std::move(*subdivisions));

    req.param("exclusive", false);

    auto response = co_await req.get("https://api.globalstatsviewer.com/v3/leaderboard");
    GEODE_CO_UNWRAP_INTO(auto json, response.json());

    co_return json.as<Leaderboard>();
}