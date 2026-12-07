#include "Profile.hpp"

using namespace gsv::model;

ProfileID ProfileID::gsv(int64_t id) {
    return {fmt::to_string(id), IdType::GSV};
}

ProfileID ProfileID::gd(int64_t accountID) {
    return {fmt::to_string(accountID), IdType::GD};
}

geode::Result<ProfileInfo> matjson::Serialize<ProfileInfo>::fromJson(Value const& value) {
    ProfileInfo out;
    json::Reader r(value);
    r("id", out.id)
        ("discord_id", out.discordID)
        ("username", out.username)
        ("registered", out.registered)
        ("registered_on", out.registeredOn)
        ("ban_level", out.banLevel)
        .numStr("gd_acc_id", out.gdAccountID)
        .numStr("pointercrate_acc_id", out.pointercrateID)
        ("aredl_uuid", out.aredlUUID)
        ("pemonlist_uuid", out.pemonlistUUID)
        ("permission_level", out.permissionLevel)
        ("profile_picture", out.profilePicture)
        ("youtube", out.youtube)
        ("twitch", out.twitch)
        ("instagram", out.instagram)
        ("x", out.x)
        ("tiktok", out.tiktok)
        ("discord_server", out.discordServer)
        ("accent_color", out.accentColor)
        ("location_id", out.countryID)
        ("location_id_2", out.countryID2)
        ("subdivision_id", out.subdivisionID)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("avatar_deco_id", out.avatarDecoID)
        ("favorite_classic", out.favoriteClassic)
        ("favorite_platformer", out.favoritePlatformer)
        ("badges", out.badges)
        ("hardest_classic", out.hardestClassic)
        ("hardest_platformer", out.hardestPlatformer)
        ("rank_level", out.rankLevel)
        ("bio", out.bio)
        ("achievements", out.achievements)
        ("supporter_level", out.supporterLevel)
        ("watchdog_whitelisted", out.watchdogWhitelisted)
        ("device", out.device)
        ("icon_set", out.iconSetRaw);
    return r.finish(std::move(out));
}

geode::Result<ProfileLocation> matjson::Serialize<ProfileLocation>::fromJson(Value const& value) {
    ProfileLocation out;
    json::Reader r(value);
    r("country", out.country)
        ("country_2", out.country2)
        ("subdivision", out.subdivision);
    return r.finish(std::move(out));
}

geode::Result<ProfileHeader> matjson::Serialize<ProfileHeader>::fromJson(Value const& value) {
    ProfileHeader out;
    json::Reader r(value);
    r("player_info", out.info)
        ("gd_icons", out.icons)
        ("location_data", out.location);
    return r.finish(std::move(out));
}

geode::Result<ProfileStats> matjson::Serialize<ProfileStats>::fromJson(Value const& value) {
    ProfileStats out;
    json::Reader r(value);
    DifficultyCounts::read(r, out.classic, "_classic");
    DifficultyCounts::read(r, out.platformer, "_platformer");
    GDStatCounts::read(r, out.gd);
    r("points", out.points)
        ("points_platformer", out.pointsPlatformer)
        ("hardest_classic", out.hardestClassic)
        ("hardest_platformer", out.hardestPlatformer)
        ("hardest_classic_difficulty", out.hardestClassicDifficulty)
        ("hardest_platformer_difficulty", out.hardestPlatformerDifficulty)
        ("demons_total", out.totalDemons);
    return r.finish(std::move(out));
}

geode::Result<ProfileLevel> matjson::Serialize<ProfileLevel>::fromJson(Value const& value) {
    ProfileLevel out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("difficulty", out.difficulty)
        ("points", out.points)
        ("rating", out.rating);
    return r.finish(std::move(out));
}

geode::Result<ProfileRanks> matjson::Serialize<ProfileRanks>::fromJson(Value const& value) {
    ProfileRanks out;
    json::Reader r(value);
    r("rank_classic", out.classic)
        ("rank_platformer", out.platformer)
        ("rank_creator", out.creator)
        ("rank_classic_registered", out.classicRegistered)
        ("rank_platformer_registered", out.platformerRegistered)
        ("rank_creator_registered", out.creatorRegistered);
    return r.finish(std::move(out));
}

geode::Result<ProfileOverview> matjson::Serialize<ProfileOverview>::fromJson(Value const& value) {
    ProfileOverview out;
    json::Reader r(value);
    r("overview_data", out.stats)
        ("level_data", out.levels)
        ("ranks", out.ranks);
    return r.finish(std::move(out));
}

geode::Result<ProfileCompletionsSummary> matjson::Serialize<ProfileCompletionsSummary>::fromJson(Value const& value) {
    ProfileCompletionsSummary out;
    json::Reader r(value);
    r("gamemode", out.gamemode);

    auto const& completions = value["completions"];
    json::Reader c(completions);
    c("player", out.player)
        ("total", out.total);

    auto res = c.finish(0);
    if (!res) return geode::Err(fmt::format("`completions`: {}", res.unwrapErr()));
    return r.finish(std::move(out));
}

geode::Result<ProfileCompletion> matjson::Serialize<ProfileCompletion>::fromJson(Value const& value) {
    ProfileCompletion out;
    json::Reader r(value);
    r("id", out.id)
        ("level_id", out.levelID)
        ("gamemode", out.gamemode)
        ("difficulty", out.difficulty)
        ("points", out.points)
        ("level_name", out.levelName)
        ("aredl_placement", out.aredlPlacement)
        ("pemonlist_placement", out.pemonlistPlacement)
        ("gddl_tier", out.gddlTier)
        ("rating", out.rating)
        ("attempts", out.attempts)
        ("worst_fail", out.worstFail)
        ("enjoyment_rating", out.enjoymentRating)
        ("video", out.video)
        ("notes", out.notes);
    return r.finish(std::move(out));
}

geode::Result<ProfileCompletionsPage> matjson::Serialize<ProfileCompletionsPage>::fromJson(Value const& value) {
    ProfileCompletionsPage out;
    json::Reader r(value);
    r("gamemode", out.gamemode)
        ("difficulty", out.difficulty)
        ("page", out.page);

    json::Reader c(value["completions"]);
    c("completions_data", out.completions)
        ("total", out.total)
        ("per_page", out.perPage);

    auto res = c.finish(0);
    if (!res) return geode::Err(fmt::format("`completions`: {}", res.unwrapErr()));
    return r.finish(std::move(out));
}

geode::Result<CreatedCounts> matjson::Serialize<CreatedCounts>::fromJson(Value const& value) {
    CreatedCounts out;
    json::Reader r(value);
    r("rate", out.rate)
        ("feature", out.feature)
        ("epic", out.epic)
        ("legendary", out.legendary)
        ("mythic", out.mythic)
        ("all_ratings", out.allRatings);
    return r.finish(std::move(out));
}

geode::Result<ProfileCreatedSummary> matjson::Serialize<ProfileCreatedSummary>::fromJson(Value const& value) {
    ProfileCreatedSummary out;
    json::Reader r(value);
    r("gamemode", out.gamemode);

    json::Reader s(value["summary"]);
    s("player", out.player)
        ("total", out.total)
        ("player_total", out.playerTotal);

    auto res = s.finish(0);
    if (!res) return geode::Err(fmt::format("`summary`: {}", res.unwrapErr()));
    return r.finish(std::move(out));
}

geode::Result<CreatedLevel> matjson::Serialize<CreatedLevel>::fromJson(Value const& value) {
    CreatedLevel out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("rating", out.rating)
        ("difficulty", out.difficulty);
    return r.finish(std::move(out));
}

geode::Result<ProfileCreatedLevels> matjson::Serialize<ProfileCreatedLevels>::fromJson(Value const& value) {
    ProfileCreatedLevels out;
    json::Reader r(value);
    r("created", out.levels);
    return r.finish(std::move(out));
}

geode::Result<CompareInfo> matjson::Serialize<CompareInfo>::fromJson(Value const& value) {
    CompareInfo out;
    json::Reader r(value);
    r("id", out.id)
        ("username", out.username)
        ("level_thumbnail", out.levelThumbnail)
        ("profile_picture", out.profilePicture)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("avatar_deco_id", out.avatarDecoID)
        ("favorite_classic", out.favoriteClassic)
        ("favorite_platformer", out.favoritePlatformer)
        ("icon_set", out.iconSet);
    return r.finish(std::move(out));
}

geode::Result<CompareStats> matjson::Serialize<CompareStats>::fromJson(Value const& value) {
    CompareStats out;
    json::Reader r(value);
    DifficultyCounts::read(r, out.counts);
    GDStatCounts::read(r, out.gd);
    r("points", out.points)
        ("points_platformer", out.pointsPlatformer)
        ("hardest_classic", out.hardestClassic)
        ("hardest_platformer", out.hardestPlatformer)
        ("hardest_classic_difficulty", out.hardestClassicDifficulty)
        ("hardest_platformer_difficulty", out.hardestPlatformerDifficulty);
    return r.finish(std::move(out));
}

geode::Result<CompareLevel> matjson::Serialize<CompareLevel>::fromJson(Value const& value) {
    CompareLevel out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("difficulty", out.difficulty)
        ("rating", out.rating)
        ("gamemode", out.gamemode)
        ("points", out.points);
    return r.finish(std::move(out));
}

geode::Result<CompareHardest> matjson::Serialize<CompareHardest>::fromJson(Value const& value) {
    CompareHardest out;
    json::Reader r(value);
    r("points", out.points)
        ("difficulty", out.difficulty)
        ("level", out.level);
    return r.finish(std::move(out));
}

geode::Result<ComparePlayer> matjson::Serialize<ComparePlayer>::fromJson(Value const& value) {
    ComparePlayer out;
    json::Reader r(value);
    r("info", out.info)
        ("stats", out.stats);

    json::Reader h(value["hardest_data"]);
    h("classic", out.hardestClassic)
        ("platformer", out.hardestPlatformer);

    auto res = h.finish(0);
    if (!res) return geode::Err(fmt::format("`hardest_data`: {}", res.unwrapErr()));
    return r.finish(std::move(out));
}

geode::Result<ProfileComparison> matjson::Serialize<ProfileComparison>::fromJson(Value const& value) {
    ProfileComparison out;
    json::Reader r(value);
    r("player1", out.player1)
        ("player2", out.player2);
    return r.finish(std::move(out));
}

geode::Result<CustomDemonlistEntry> matjson::Serialize<CustomDemonlistEntry>::fromJson(Value const& value) {
    CustomDemonlistEntry out;
    json::Reader r(value);
    r("id", out.id)
        ("level_id", out.levelID)
        ("gamemode", out.gamemode)
        ("difficulty", out.difficulty)
        ("points", out.points)
        ("level_name", out.levelName)
        ("aredl_placement", out.aredlPlacement)
        ("pemonlist_placement", out.pemonlistPlacement)
        ("gddl_tier", out.gddlTier)
        ("rating", out.rating)
        ("custom_position", out.customPosition)
        ("sheet_opinion", out.sheetOpinion)
        ("gddl_opinion", out.gddlOpinion);
    return r.finish(std::move(out));
}

geode::Result<ProfileOpinionsPage> matjson::Serialize<ProfileOpinionsPage>::fromJson(Value const& value) {
    ProfileOpinionsPage out;
    json::Reader r(value);
    r("gamemode", out.gamemode)
        ("difficulty", out.difficulty)
        ("page", out.page);

    json::Reader c(value["custom_demonlist"]);
    c("custom_demonlist", out.entries)
        ("total", out.total)
        ("per_page", out.perPage)
        ("inbetweenTiers", out.inBetweenTiers);

    auto res = c.finish(0);
    if (!res) return geode::Err(fmt::format("`custom_demonlist`: {}", res.unwrapErr()));
    return r.finish(std::move(out));
}

geode::Result<GDHistoryPoint> matjson::Serialize<GDHistoryPoint>::fromJson(Value const& value) {
    GDHistoryPoint out;
    json::Reader r(value);
    r("recordedAt", out.recordedAt)
        ("lastSeenAt", out.lastSeenAt)
        ("source", out.source)
        ("globalRank", out.globalRank);
#define GSV_X(field, key) r(key, out.field);
    GSV_GD_STATS(GSV_X)
#undef GSV_X
    return r.finish(std::move(out));
}

geode::Result<GSVHistoryPoint> matjson::Serialize<GSVHistoryPoint>::fromJson(Value const& value) {
    GSVHistoryPoint out;
    json::Reader r(value);
    r("recordedAt", out.recordedAt)
        ("lastSeenAt", out.lastSeenAt)
        ("points", out.points)
        ("pointsPlatformer", out.pointsPlatformer)
        ("rankClassic", out.rankClassic)
        ("rankPlatformer", out.rankPlatformer)
        ("rankCreator", out.rankCreator)
        ("rankClassicRegistered", out.rankClassicRegistered)
        ("rankPlatformerRegistered", out.rankPlatformerRegistered)
        ("rankCreatorRegistered", out.rankCreatorRegistered);
    return r.finish(std::move(out));
}

geode::Result<ProfileHistory> matjson::Serialize<ProfileHistory>::fromJson(Value const& value) {
    ProfileHistory out;
    json::Reader r(value);
    r("gd", out.gd)
        ("gsv", out.gsv)
        ("gdReason", out.gdReason)
        ("gsvReason", out.gsvReason);
    return r.finish(std::move(out));
}

geode::Result<QuickSearchPlayer> matjson::Serialize<QuickSearchPlayer>::fromJson(Value const& value) {
    QuickSearchPlayer out;
    json::Reader r(value);
    r("id", out.id)
        ("username", out.username)
        ("registered", out.registered)
        ("profile_picture", out.profilePicture)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("avatar_deco_id", out.avatarDecoID)
        ("icon_set", out.iconSet);
    return r.finish(std::move(out));
}
