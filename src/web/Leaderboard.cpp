#include "Leaderboard.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;

static std::unordered_map<gsv::Badge, ZStringView> const BADGE_TO_SPRITE{
    { gsv::Badge::Owner, "owner.png"_spr },
    { gsv::Badge::Admin, "admin.png"_spr },
    { gsv::Badge::Moderator, "mod.png"_spr },
    { gsv::Badge::Helper, "helper.png"_spr },
    { gsv::Badge::Supporter, "supporter.png"_spr },
    { gsv::Badge::Verified, "verified.png"_spr },
    { gsv::Badge::Partner, "partner.png"_spr },
    { gsv::Badge::Developer, "dev.png"_spr },
};

std::optional<ZStringView> gsv::getBadgeSprite(gsv::Badge badge) noexcept {
    if (auto const it = BADGE_TO_SPRITE.find(badge); it != BADGE_TO_SPRITE.end()) return it->second;
    return std::nullopt;
}

Result<gsv::PlayerIconSet> matjson::Serialize<gsv::PlayerIconSet>::fromJson(Value const& value) {
    gsv::PlayerIconSet out;

    GEODE_UNWRAP_INTO(out.flags, value["flags"].asInt());
    GEODE_UNWRAP_INTO(out.gamemode, value["gamemodeID"].asInt());
    GEODE_UNWRAP_INTO(out.color1, value["color1"].asInt());
    GEODE_UNWRAP_INTO(out.color2, value["color2"].asInt());
    GEODE_UNWRAP_INTO(out.color3, value["color3"].asInt());
    GEODE_UNWRAP_INTO(out.cube, value["cubeID"].asInt());
    GEODE_UNWRAP_INTO(out.ship, value["shipID"].asInt());
    GEODE_UNWRAP_INTO(out.ball, value["ballID"].asInt());
    GEODE_UNWRAP_INTO(out.ufo, value["ufoID"].asInt());
    GEODE_UNWRAP_INTO(out.dart, value["dartID"].asInt());
    GEODE_UNWRAP_INTO(out.robot, value["robotID"].asInt());
    GEODE_UNWRAP_INTO(out.spider, value["spiderID"].asInt());
    GEODE_UNWRAP_INTO(out.swing, value["swingID"].asInt());
    GEODE_UNWRAP_INTO(out.jetpack, value["jetpackID"].asInt());

    return Ok(std::move(out));
}

Result<gsv::Player> matjson::Serialize<gsv::Player>::fromJson(Value const& value) {
    gsv::Player out;

    GEODE_UNWRAP_INTO(out.id, value["id"].asUInt());
    GEODE_UNWRAP_INTO(out.rank, value["rank"].asUInt());
    GEODE_UNWRAP_INTO(out.metric, value["metric"].asDouble());
    GEODE_UNWRAP_INTO(out.username, value["username"].asString());

    GEODE_UNWRAP_INTO(auto _badges, value["badges"].asArray());
    out.badges.reserve(_badges.size());

    for (auto const& val : _badges) {
        GEODE_UNWRAP_INTO(auto _badge, val.asUInt());
        out.badges.push_back((gsv::Badge)_badge);
    };

    GEODE_UNWRAP_INTO(out.levelThumbnail, value["level_thumbnail"].asInt());

    GEODE_UNWRAP_INTO_IF_OK(out.hardestName, value["hardest_level_name"].asString());
    GEODE_UNWRAP_INTO_IF_OK(out.hardestDiff, value["hardest_difficulty"].asUInt());

    GEODE_UNWRAP_INTO(out.totalCompletions, value["total_completions"].asUInt());

    GEODE_UNWRAP_INTO_IF_OK(out.locationCode, value["location_code"].asString());
    GEODE_UNWRAP_INTO_IF_OK(out.locationCode2, value["location_code_2"].asString());
    GEODE_UNWRAP_INTO_IF_OK(out.subdivisionCode, value["subdivision_code"].asString());

    GEODE_UNWRAP_INTO(out.registered, value["registered"].asBool());
    GEODE_UNWRAP_INTO(out.filterRank, value["filter_rank"].asUInt());

    return Ok(std::move(out));
}

Result<gsv::srv::Leaderboard> matjson::Serialize<gsv::srv::Leaderboard>::fromJson(Value const& value) {
    gsv::srv::Leaderboard out;

    GEODE_UNWRAP_INTO(auto _lb, value["leaderboard"].asArray());
    out.leaderboard.reserve(_lb.size());

    for (auto const& val : _lb) {
        GEODE_UNWRAP_INTO(auto _player, val.as<gsv::Player>());
        out.leaderboard.push_back(std::move(_player));
    };

    GEODE_UNWRAP_INTO(out.totalRows, value["total_rows"].asUInt());
    GEODE_UNWRAP_INTO(out.totalPages, value["total_pages"].asUInt());
    GEODE_UNWRAP_INTO(out.isFiltered, value["is_filtered"].asBool());

    GEODE_UNWRAP_INTO(auto const _lastRefStr, value["last_refreshed"].asString());
    GEODE_UNWRAP_INTO(auto _lastRef, numFromString<double>(_lastRefStr));

    out.lastRefreshed = asp::SystemTime::fromUnix(_lastRef);

    return Ok(std::move(out));
}