#include "server.hpp"

#include <gsv.hpp>

#include "Countries.hpp"
#include "Profile.hpp"

#include <rhatt/util/WebRes.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

srv::ValidationError srv::makeError(std::string message, std::string type, std::string input) {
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

srv::APIResult<matjson::Value> srv::getRes(web::WebResponse const& response) {
    auto jsonRes = response.json();
    if (jsonRes.isErr()) return geode::Err(makeError(std::move(jsonRes).unwrapErr(), "idk", "idk either"));
    auto const json = std::move(jsonRes).unwrap();

    if (response.error()) {
        if (json.isString()) return geode::Err(makeError(json.asString().unwrap(), "idk", "idk either"));
        if (auto err = json.as<ValidationError>(); err.isOk()) return geode::Err(std::move(err).unwrap());

        return geode::Err(makeError("Response parse error", "idk", "idk either"));
    };

    return geode::Ok(json);
}

arc::Future<srv::APIResult<srv::Leaderboard>> srv::req::getLeaderboards(
    std::optional<std::string> search,
    size_t page,
    bool includeSecCountry,
    LeaderboardSection section,
    std::optional<std::string> leaderboardIDs,
    std::optional<std::string> countries,
    std::optional<std::string> subdivisions
) {
    auto req = baseRequest();
    if (search.has_value()) req.param("search", std::move(*search));

    req.param("page", std::max(page, (uint64_t)1));
    req.param("per_page", 20);
    req.param("section", (uint8_t)section);
    req.param("leaderboard_ids", std::move(leaderboardIDs).value_or("0"));

    if (countries.has_value()) req.param("countries", std::move(*countries));
    if (subdivisions.has_value()) req.param("subdivisions", std::move(*subdivisions));

    req.param("exclusive", false);
    req.param("include_secondary", includeSecCountry);

    co_return parse<Leaderboard>(co_await req.get("/leaderboard"_url));
}

arc::Future<srv::APIResult<std::vector<Country>>> srv::req::getCountries() {
    auto req = baseRequest();
    co_return parseArray<Country>(co_await req.get("/countries"_url));
}

arc::Future<srv::APIResult<std::vector<Subdivision>>> srv::req::getSubdivisions() {
    auto req = baseRequest();
    co_return parseArray<Subdivision>(co_await req.get("/subdivisions"_url));
}

arc::Future<srv::APIResult<srv::ProfileHeader>> srv::req::getProfileHeader(int accountId) {
    auto req = baseRequest();
    req.param("id_type", "gd");

    co_return parse<ProfileHeader>(co_await req.get(fmt::format("/profile/{}/header"_url, accountId)));
}

arc::Future<srv::APIResult<srv::ProfileOverview>> srv::req::getProfileOverview(int accountId) {
    auto req = baseRequest();
    req.param("id_type", "gd");

    co_return parse<ProfileOverview>(co_await req.get(fmt::format("/profile/{}/overview"_url, accountId)));
}