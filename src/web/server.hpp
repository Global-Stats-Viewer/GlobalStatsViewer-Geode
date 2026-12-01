#pragma once

#include "util.hpp"

#include "Countries.hpp"
#include "Leaderboard.hpp"
#include "Profile.hpp"

#include <Geode/utils/web.hpp>

namespace gsv::srv {
    ValidationError makeError(std::string message, std::string type, std::string input);

    APIResult<matjson::Value> getRes(geode::utils::web::WebResponse const& response);

    template <class T>
    APIResult<T> parse(geode::utils::web::WebResponse const& response) {
        auto jsonRes = getRes(response);
        if (jsonRes.isErr()) return geode::Err(std::move(jsonRes).unwrapErr());
        auto const json = std::move(jsonRes).unwrap();

        auto out = json.template as<T>();
        if (out.isOk()) return geode::Ok(std::move(out).unwrap());

        return geode::Err(makeError(std::move(out).unwrapErr(), "idk", "idk either"));
    }

    template <class U>
    APIResult<std::vector<U>> parseArray(geode::utils::web::WebResponse const& response) {
        auto jsonRes = getRes(response);
        if (jsonRes.isErr()) return geode::Err(std::move(jsonRes).unwrapErr());
        auto const json = std::move(jsonRes).unwrap();

        std::vector<U> out;
        out.reserve(json.size());

        auto arrRes = json.asArray();
        if (arrRes.isErr()) return geode::Err(makeError(std::move(arrRes).unwrapErr(), "idk", "idk either"));
        auto const arr = std::move(arrRes).unwrap();

        for (auto const& i : arr) {
            auto itemRes = i.template as<U>();
            if (itemRes.isErr()) return geode::Err(makeError(std::move(itemRes).unwrapErr(), "idk", "idk either"));
            auto item = std::move(itemRes).unwrap();

            out.push_back(std::move(item));
        };

        return geode::Ok(std::move(out));
    }

    namespace req {
        arc::Future<APIResult<Leaderboard>> getLeaderboards(
            std::optional<std::string> search = std::nullopt,
            size_t page = 1,
            bool includeSecCountry = false,
            LeaderboardSection section = LeaderboardSection::Classic,
            std::optional<std::string> leaderboardIDs = std::nullopt,
            std::optional<std::string> countries = std::nullopt,
            std::optional<std::string> subdivisions = std::nullopt
        );

        arc::Future<APIResult<std::vector<Country>>> getCountries();
        arc::Future<APIResult<std::vector<Subdivision>>> getSubdivisions();

        arc::Future<APIResult<ProfileHeader>> getProfileHeader(uint64_t id);
    };
};