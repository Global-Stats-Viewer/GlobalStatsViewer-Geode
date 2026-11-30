#include "server.hpp"

#include "util.hpp"

using namespace geode::prelude;

gsv::srv::ValidationError gsv::srv::makeError(std::string message, std::string type, std::string input) {
    return ValidationError{
        {
            ErrorDetail{
                std::move(message),
                std::move(type),
                std::move(input),
            },
        },
    };
}

arc::Future<gsv::srv::APIResult<gsv::srv::Leaderboard>> gsv::srv::getLeaderboards(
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
    co_return parse<Leaderboard>(response);
}