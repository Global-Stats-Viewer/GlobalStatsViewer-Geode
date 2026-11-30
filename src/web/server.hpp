#pragma once

#include "util.hpp"
#include "Leaderboard.hpp"

#include <Geode/utils/web.hpp>

namespace gsv::srv {
    ValidationError makeError(std::string message, std::string type, std::string input);

    template <class T>
    APIResult<T> parse(geode::utils::web::WebResponse const& response) {
        auto jsonRes = response.json();
        if (jsonRes.isErr()) return geode::Err(makeError(std::move(jsonRes).unwrapErr(), "idk", "idk either"));
        auto const json = std::move(jsonRes).unwrap();

        if (response.error()) {
            if (json.isString()) return geode::Err(makeError(json.asString().unwrap(), "idk", "idk either"));
            if (auto err = json.as<ValidationError>(); err.isOk()) return geode::Err(std::move(err).unwrap());

            return geode::Err(makeError("Response parse error", "idk", "idk either"));
        };

        auto out = json.as<T>();
        if (out.isOk()) return geode::Ok(std::move(out).unwrap());

        return geode::Err(makeError(std::move(out).unwrapErr(), "idk", "idk either"));
    }

    arc::Future<APIResult<Leaderboard>> getLeaderboards(
        std::optional<std::string> search,
        size_t page = 1,
        LeaderboardSection section = LeaderboardSection::Classic,
        std::optional<std::string> leaderboardIDs = std::nullopt,
        std::optional<std::string> countries = std::nullopt,
        std::optional<std::string> subdivisions = std::nullopt
    );
};