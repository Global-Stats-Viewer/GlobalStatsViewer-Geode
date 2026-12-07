#pragma once

#include "CommonMeta.hpp"
#include "GD.hpp"

template <>
struct glz::meta<gsv::model::GDStats> {
    using T = gsv::model::GDStats;
#define GSV_X(field, key) , key, &T::field
    static constexpr auto value = glz::object(
        "timestampRefreshed", &T::timestampRefreshed
        GSV_GD_STATS(GSV_X)
    );
#undef GSV_X
};


template <>
struct glz::meta<gsv::model::GDUser> {
    using T = gsv::model::GDUser;
    static constexpr auto value = glz::object(
        "ul_id", gsv::model::json::numStr<&T::ulID>(),
        "account_id", gsv::model::json::numStr<&T::accountID>(),
        "player_id", gsv::model::json::numStr<&T::playerID>(),
        "username", &T::username,
        "flags", &T::flags,
        "discords", &T::discords,
        "pointercrate_id", gsv::model::json::numStr<&T::pointercrateID>(),
        "pointercrate_name", &T::pointercrateName,
        "rank_global", &T::globalRank,
        "icon_set", &T::iconSet,
        "region_id", gsv::model::json::numStr<&T::regionID>(),
        "country_id", gsv::model::json::numStr<&T::countryID>(),
        "subdivision_id", gsv::model::json::numStr<&T::subdivisionID>(),
        "p_color", &T::playerColor,
        "stats", &T::stats,
        "gsv_refreshed_timestamp", gsv::model::json::numStr<&T::refreshedAt>(),
        "stats_source", &T::statsSource,
        "gd_tracked", &T::gdTracked,
        "gd_fetched_at", &T::gdFetchedAt
    );
};

template <>
struct glz::meta<gsv::model::GDWelcome> {
    using T = gsv::model::GDWelcome;
    static constexpr auto value = glz::object(
        "message", &T::message
    );
};

