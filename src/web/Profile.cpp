#include "Profile.hpp"

#include <gsv.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

static std::unordered_map<Badge, ZStringView> const BADGE_TO_SPRITE{
    { Badge::Owner, "owner.png"_spr },
    { Badge::Admin, "admin.png"_spr },
    { Badge::Moderator, "mod.png"_spr },
    { Badge::Helper, "helper.png"_spr },
    { Badge::Supporter, "supporter.png"_spr },
    { Badge::Verified, "verified.png"_spr },
    { Badge::Partner, "partner.png"_spr },
    { Badge::Developer, "dev.png"_spr },
};

std::optional<ZStringView> getBadgeSprite(Badge badge) noexcept {
    if (auto const it = BADGE_TO_SPRITE.find(badge); it != BADGE_TO_SPRITE.end()) return it->second;
    return std::nullopt;
}

Result<PlayerIconSet> matjson::Serialize<PlayerIconSet>::fromJson(Value const& value) {
    PlayerIconSet out;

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

Result<ProfilePlayer> matjson::Serialize<ProfilePlayer>::fromJson(Value const& value) {
    ProfilePlayer out;

    GEODE_UNWRAP_INTO(out.id, value["id"].asUInt());
    GEODE_UNWRAP_INTO(out.username, value["username"].asString());
    GEODE_UNWRAP_INTO(out.banLevel, value["ban_level"].asUInt());

    GEODE_UNWRAP_INTO_IF_OK(out.gdAccountID, value["gd_account_id"].asInt());
    GEODE_UNWRAP_INTO_IF_OK(out.pointercrateID, value["pointercrate_acc_id"].asUInt());
    GEODE_UNWRAP_INTO_IF_OK(out.aredlUUID, value["aredl_uuid"].asString());
    GEODE_UNWRAP_INTO_IF_OK(out.pemonlistUUID, value["pemonlist_uuid"].asString());

    GEODE_UNWRAP_INTO_IF_OK(out.locationID, value["location_id"].asUInt());
    GEODE_UNWRAP_INTO_IF_OK(out.locationID2, value["location_id_2"].asUInt());
    GEODE_UNWRAP_INTO_IF_OK(out.subdivisionID, value["subdivision_id"].asUInt());

    GEODE_UNWRAP_INTO(auto _badges, value["badges"].asArray());
    out.badges.reserve(_badges.size());

    for (auto const& val : _badges) {
        GEODE_UNWRAP_INTO(auto _badge, val.asUInt());
        out.badges.push_back((Badge)_badge);
    };

    return Ok(std::move(out));
}

Result<LeaderboardPlayer> matjson::Serialize<LeaderboardPlayer>::fromJson(Value const& value) {
    LeaderboardPlayer out;

    GEODE_UNWRAP_INTO(out.id, value["id"].asUInt());
    GEODE_UNWRAP_INTO(out.rank, value["rank"].asUInt());
    GEODE_UNWRAP_INTO(out.metric, value["metric"].asDouble());
    GEODE_UNWRAP_INTO(out.username, value["username"].asString());

    std::optional<std::string_view> _gdAcc;
    GEODE_UNWRAP_INTO_IF_OK(_gdAcc, value["gd_acc_id"].asString());
    if (_gdAcc.has_value()) {
        GEODE_UNWRAP_INTO(out.gdAccountID, numFromString<int>(*_gdAcc));
    };

    GEODE_UNWRAP_INTO(auto _badges, value["badges"].asArray());
    out.badges.reserve(_badges.size());

    for (auto const& val : _badges) {
        GEODE_UNWRAP_INTO(auto _badge, val.asUInt());
        out.badges.push_back((Badge)_badge);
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

// matjson::Value matjson::Serialize<LeaderboardPlayer>::toJson(LeaderboardPlayer const& value) {
//     return Value();
// }

Result<srv::LocationData> matjson::Serialize<srv::LocationData>::fromJson(Value const& value) {
    srv::LocationData out;

    GEODE_UNWRAP_INTO_IF_OK(out.country1, value["country"].as<Country>());
    GEODE_UNWRAP_INTO_IF_OK(out.country2, value["country_2"].as<Country>());
    GEODE_UNWRAP_INTO_IF_OK(out.subdivision, value["subdivision"].as<Subdivision>());

    return Ok(std::move(out));
}

Result<srv::ProfileHeader> matjson::Serialize<srv::ProfileHeader>::fromJson(Value const& value) {
    srv::ProfileHeader out;

    GEODE_UNWRAP_INTO(out.info, value["player_info"].as<ProfilePlayer>());
    GEODE_UNWRAP_INTO(out.icons, value["gd_icons"].as<PlayerIconSet>());
    GEODE_UNWRAP_INTO(out.locationData, value["location_data"].as<srv::LocationData>());

    return Ok(std::move(out));
}

Result<OverviewData> matjson::Serialize<OverviewData>::fromJson(Value const& value) {
    OverviewData out;

    GEODE_UNWRAP_INTO(out.stars, value["stars"].asUInt());
    GEODE_UNWRAP_INTO(out.moons, value["moons"].asUInt());
    GEODE_UNWRAP_INTO(out.diamonds, value["diamonds"].asUInt());
    GEODE_UNWRAP_INTO(out.creatorPoints, value["creator_points"].asUInt());
    GEODE_UNWRAP_INTO(out.secretCoins, value["scoins"].asUInt());
    GEODE_UNWRAP_INTO(out.userCoins, value["ucoins"].asUInt());
    GEODE_UNWRAP_INTO(out.dailies, value["daily_classic"].asUInt());
    GEODE_UNWRAP_INTO(out.weeklyDemons, value["demons_weekly"].asUInt());
    GEODE_UNWRAP_INTO(out.gauntletDemons, value["demons_gauntlet"].asUInt());
    GEODE_UNWRAP_INTO(out.gauntletClassics, value["gauntlet_classic"].asUInt());
    GEODE_UNWRAP_INTO(out.pointsClassic, value["points"].asUInt());
    GEODE_UNWRAP_INTO(out.pointsPlat, value["points_platformer"].asUInt());

    GEODE_UNWRAP_INTO_IF_OK(out.hardestClassic, value["hardest_classic"].asInt());
    GEODE_UNWRAP_INTO_IF_OK(out.hardestPlat, value["hardest_platformer"].asInt());

    GEODE_UNWRAP_INTO(out.hardestClassicDiff, value["hardest_classic_difficulty"].asUInt());
    GEODE_UNWRAP_INTO(out.hardestPlatDiff, value["hardest_platformer_difficulty"].asUInt());
    GEODE_UNWRAP_INTO(out.totalDemons, value["demons_total"].asUInt());

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<OverviewData>::toJson(OverviewData const& value) {
    Value out;
    out["stars"] = value.stars;
    out["moons"] = value.moons;
    out["diamonds"] = value.diamonds;
    out["creator_points"] = value.creatorPoints;
    out["scoins"] = value.secretCoins;
    out["ucoins"] = value.userCoins;
    out["daily_classic"] = value.dailies;
    out["demons_weekly"] = value.weeklyDemons;
    out["demons_gauntlet"] = value.gauntletDemons;
    out["gauntlet_classic"] = value.gauntletClassics;
    out["points"] = value.pointsClassic;
    out["points_platformer"] = value.pointsPlat;
    out["hardest_classic"] = value.hardestClassic;
    out["hardest_platformer"] = value.hardestPlat;
    out["hardest_classic_difficulty"] = value.hardestClassicDiff;
    out["hardest_platformer_difficulty"] = value.hardestPlatDiff;
    out["demons_total"] = value.totalDemons;

    return out;
}

Result<LevelData> matjson::Serialize<LevelData>::fromJson(Value const& value) {
    LevelData out;

    GEODE_UNWRAP_INTO(out.levelID, value["level_id"].asInt());
    GEODE_UNWRAP_INTO(out.levelName, value["level_name"].asString());
    GEODE_UNWRAP_INTO(out.diff, value["difficulty"].asUInt());
    GEODE_UNWRAP_INTO(out.points, value["points"].asUInt());
    GEODE_UNWRAP_INTO(out.rating, value["rating"].asUInt());

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<LevelData>::toJson(LevelData const& value) {
    Value out;
    out["level_id"] = value.levelID;
    out["level_name"] = value.levelName;
    out["difficulty"] = value.diff;
    out["points"] = value.points;
    out["rating"] = value.rating;

    return out;
}

Result<RankData> matjson::Serialize<RankData>::fromJson(Value const& value) {
    RankData out;

    GEODE_UNWRAP_INTO(out.classic, value["rank_classic"].asUInt());
    GEODE_UNWRAP_INTO(out.plat, value["rank_platformer"].asUInt());
    GEODE_UNWRAP_INTO(out.creator, value["rank_creator"].asUInt());

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<RankData>::toJson(RankData const& value) {
    Value out;
    out["rank_classic"] = value.classic;
    out["rank_platformer"] = value.plat;
    out["rank_creator"] = value.creator;

    return out;
}

Result<srv::ProfileOverview> matjson::Serialize<srv::ProfileOverview>::fromJson(Value const& value) {
    srv::ProfileOverview out;

    GEODE_UNWRAP_INTO(out.overview, value["overview_data"].as<OverviewData>());

    auto levelData = value["level_data"];
    if (!levelData.isObject()) return Err("level_data is not an object");

    for (auto& [key, value] : levelData) {
        GEODE_UNWRAP_INTO(auto level, value.as<LevelData>());
        out.levelData.emplace(std::move(key), std::move(level));
    };

    GEODE_UNWRAP_INTO(out.ranks, value["ranks"].as<RankData>());

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<srv::ProfileOverview>::toJson(srv::ProfileOverview const& value) {
    Value out;
    out["overview_data"] = value.overview;
    out["ranks"] = value.ranks;

    Value levels;
    for (auto const& [id, level] : value.levelData) levels[id] = level;

    out["level_data"] = std::move(levels);

    return out;
}