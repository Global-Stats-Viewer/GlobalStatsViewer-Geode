#include "GD.hpp"

using namespace gsv::model;

geode::Result<GDStats> matjson::Serialize<GDStats>::fromJson(Value const& value) {
    GDStats out;
    json::Reader r(value);
    r("timestampRefreshed", out.timestampRefreshed);
#define GSV_X(field, key) r(key, out.field);
    GSV_GD_STATS(GSV_X)
#undef GSV_X
    return r.finish(std::move(out));
}

geode::Result<GDUser> matjson::Serialize<GDUser>::fromJson(Value const& value) {
    GDUser out;
    json::Reader r(value);
    r.numStr("ul_id", out.ulID)
        .numStr("account_id", out.accountID)
        .numStr("player_id", out.playerID)
        ("username", out.username)
        ("flags", out.flags)
        ("discords", out.discordIDs)
        .numStr("pointercrate_id", out.pointercrateID)
        ("pointercrate_name", out.pointercrateName)
        ("rank_global", out.globalRank)
        ("icon_set", out.iconSet)
        .numStr("region_id", out.regionID)
        .numStr("country_id", out.countryID)
        .numStr("subdivision_id", out.subdivisionID)
        ("p_color", out.playerColor)
        ("stats", out.stats)
        .numStr("gsv_refreshed_timestamp", out.refreshedAt)
        ("stats_source", out.statsSource)
        ("gd_tracked", out.gdTracked)
        ("gd_fetched_at", out.gdFetchedAt);
    return r.finish(std::move(out));
}

geode::Result<GDWelcome> matjson::Serialize<GDWelcome>::fromJson(Value const& value) {
    GDWelcome out;
    json::Reader r(value);
    r("message", out.message);
    return r.finish(std::move(out));
}
