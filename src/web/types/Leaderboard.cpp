#include "Leaderboard.hpp"

using namespace gsv::model;

geode::Result<LeaderboardEntry> matjson::Serialize<LeaderboardEntry>::fromJson(Value const& value) {
    LeaderboardEntry out;
    json::Reader r(value);
    r("id", out.id)
        ("rank", out.rank)
        ("metric", out.metric)
        ("username", out.username)
        .numStr("gd_acc_id", out.gdAccountID)
        .numStr("pointercrate_acc_id", out.pointercrateID)
        ("aredl_uuid", out.aredlUUID)
        ("pemonlist_uuid", out.pemonlistUUID)
        ("badges", out.badges)
        ("level_thumbnail", out.levelThumbnail)
        ("hardest_level_name", out.hardestLevelName)
        ("hardest_difficulty", out.hardestDifficulty)
        ("total_completions", out.totalCompletions)
        ("location_code", out.countryCode)
        ("location_code_2", out.countryCode2)
        ("subdivision_code", out.subdivisionCode)
        ("registered", out.registered)
        ("filter_rank", out.filterRank)
        ("profile_picture", out.profilePicture)
        ("avatar_deco_id", out.avatarDecoID)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("icon_set", out.iconSet);
    return r.finish(std::move(out));
}

geode::Result<LeaderboardPage> matjson::Serialize<LeaderboardPage>::fromJson(Value const& value) {
    LeaderboardPage out;
    json::Reader r(value);
    r("leaderboard", out.entries)
        ("total_rows", out.totalRows)
        ("total_pages", out.totalPages)
        ("is_filtered", out.isFiltered)
        .numStr("last_refreshed", out.lastRefreshed);
    return r.finish(std::move(out));
}
