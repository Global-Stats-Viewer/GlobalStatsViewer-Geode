#include "Levels.hpp"

using namespace gsv::model;

geode::Result<LevelCreator> matjson::Serialize<LevelCreator>::fromJson(Value const& value) {
    LevelCreator out;
    json::Reader r(value);
    r("user_id", out.userID)
        ("name", out.name)
        ("account_id", out.accountID);
    return r.finish(std::move(out));
}

geode::Result<LevelGamemode> matjson::Serialize<LevelGamemode>::fromJson(Value const& value) {
    LevelGamemode out;
    json::Reader r(value);
    r("value", out.value)
        ("label", out.label);
    return r.finish(std::move(out));
}

geode::Result<LevelRating> matjson::Serialize<LevelRating>::fromJson(Value const& value) {
    LevelRating out;
    json::Reader r(value);
    r("value", out.value)
        ("label", out.label);
    return r.finish(std::move(out));
}

geode::Result<LevelLength> matjson::Serialize<LevelLength>::fromJson(Value const& value) {
    LevelLength out;
    json::Reader r(value);
    r("seconds", out.seconds)
        ("display", out.display);
    return r.finish(std::move(out));
}

geode::Result<LevelGameVersion> matjson::Serialize<LevelGameVersion>::fromJson(Value const& value) {
    LevelGameVersion out;
    json::Reader r(value);
    r("raw", out.raw)
        ("display", out.display);
    return r.finish(std::move(out));
}

geode::Result<LevelStats> matjson::Serialize<LevelStats>::fromJson(Value const& value) {
    LevelStats out;
    json::Reader r(value);
    r("object_count", out.objectCount)
        ("downloads", out.downloads)
        ("likes", out.likes)
        ("dislikes", out.dislikes);
    return r.finish(std::move(out));
}

geode::Result<LevelListPlacement> matjson::Serialize<LevelListPlacement>::fromJson(Value const& value) {
    LevelListPlacement out;
    json::Reader r(value);
    r("name", out.name)
        ("value", out.value)
        ("label", out.label)
        ("url", out.url);
    return r.finish(std::move(out));
}

geode::Result<LevelFeatureFlag> matjson::Serialize<LevelFeatureFlag>::fromJson(Value const& value) {
    LevelFeatureFlag out;
    json::Reader r(value);
    r("active", out.active)
        ("label", out.label);
    return r.finish(std::move(out));
}

geode::Result<LevelAdditionalInfo> matjson::Serialize<LevelAdditionalInfo>::fromJson(Value const& value) {
    LevelAdditionalInfo out;
    json::Reader r(value);
    r("daily_level", out.dailyLevel)
        ("weekly_demon", out.weeklyDemon)
        ("event_level", out.eventLevel)
        ("map_pack", out.mapPack)
        ("gauntlet", out.gauntlet)
        ("lists", out.lists)
        ("coins_verified", out.coinsVerified)
        ("coins", out.coins)
        ("exists", out.exists);
    return r.finish(std::move(out));
}

geode::Result<LevelSummary> matjson::Serialize<LevelSummary>::fromJson(Value const& value) {
    LevelSummary out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("creator", out.creator)
        ("gamemode", out.gamemode)
        ("rating", out.rating)
        ("difficulty", out.difficulty)
        ("reward", out.reward)
        ("points", out.points)
        ("description", out.description)
        ("length", out.length)
        ("game_version", out.gameVersion)
        ("rating_date", out.ratingDate)
        ("stats", out.stats)
        ("has_showcase", out.hasShowcase)
        ("on_list", out.onList)
        ("completed", out.completed)
        ("exists", out.exists)
        ("tags", out.tags)
        ("additional_info", out.additionalInfo);
    return r.finish(std::move(out));
}

geode::Result<LevelsPage> matjson::Serialize<LevelsPage>::fromJson(Value const& value) {
    LevelsPage out;
    json::Reader r(value);
    r("total", out.total)
        ("levels", out.levels);
    return r.finish(std::move(out));
}

geode::Result<LevelSong> matjson::Serialize<LevelSong>::fromJson(Value const& value) {
    LevelSong out;
    json::Reader r(value);
    r("song_id", out.songID)
        ("song_name", out.songName)
        ("song_creator", out.songCreator)
        ("official", out.official)
        ("ng_song_id", out.ngSongID)
        ("video", out.video);
    return r.finish(std::move(out));
}

geode::Result<LevelDetail> matjson::Serialize<LevelDetail>::fromJson(Value const& value) {
    LevelDetail out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("creator", out.creator)
        ("description", out.description)
        ("length", out.length)
        ("gamemode", out.gamemode)
        ("rating", out.rating)
        ("difficulty", out.difficulty)
        ("reward", out.reward)
        ("rating_date", out.ratingDate)
        ("rated_on", out.ratedOn)
        ("game_version", out.gameVersion)
        ("showcase_url", out.showcaseURL)
        ("stats", out.stats)
        ("daily_id", out.dailyID)
        ("song_info", out.songs)
        ("additional_info", out.additionalInfo)
        ("has_showcase", out.hasShowcase);
    return r.finish(std::move(out));
}

geode::Result<LevelCompletionUser> matjson::Serialize<LevelCompletionUser>::fromJson(Value const& value) {
    LevelCompletionUser out;
    json::Reader r(value);
    r("id", out.id)
        ("username", out.username)
        ("profile_picture", out.profilePicture)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("avatar_deco_id", out.avatarDecoID);
    return r.finish(std::move(out));
}

geode::Result<LevelCompletion> matjson::Serialize<LevelCompletion>::fromJson(Value const& value) {
    LevelCompletion out;
    json::Reader r(value);
    r("id", out.id)
        ("attempts", out.attempts)
        ("date", out.date)
        ("source", out.source)
        ("video", out.video)
        ("user", out.user);
    return r.finish(std::move(out));
}

geode::Result<LevelCompletionsPage> matjson::Serialize<LevelCompletionsPage>::fromJson(Value const& value) {
    LevelCompletionsPage out;
    json::Reader r(value);
    r("total", out.total)
        ("completions", out.completions);
    return r.finish(std::move(out));
}

geode::Result<LevelEnjoyment> matjson::Serialize<LevelEnjoyment>::fromJson(Value const& value) {
    LevelEnjoyment out;
    json::Reader r(value);
    r("average", out.average)
        ("total", out.total);
    return r.finish(std::move(out));
}

geode::Result<LevelsEnjoyment> matjson::Serialize<LevelsEnjoyment>::fromJson(Value const& value) {
    LevelsEnjoyment out;
    json::Reader r(value);
    r("enjoyment", out.levels);
    return r.finish(std::move(out));
}

geode::Result<RandomLevel> matjson::Serialize<RandomLevel>::fromJson(Value const& value) {
    RandomLevel out;
    json::Reader r(value);
    r("level_id", out.levelID)
        ("level_name", out.levelName)
        ("creator", out.creator)
        ("song_ids", out.songIDs)
        ("coins", out.coins)
        ("coins_verified", out.coinsVerified)
        ("video", out.video)
        ("rating_date", out.ratingDate)
        ("gamemode", out.gamemode)
        ("rating", out.rating)
        ("difficulty", out.difficulty)
        ("difficulty_face", out.difficultyFace)
        ("length", out.length)
        ("game_version", out.gameVersion)
        ("has_showcase", out.hasShowcase)
        ("on_list", out.onList)
        ("lists", out.lists)
        ("two_player", out.twoPlayer)
        ("exists", out.exists)
        ("tags", out.tags);
    return r.finish(std::move(out));
}

geode::Result<RandomLevels> matjson::Serialize<RandomLevels>::fromJson(Value const& value) {
    RandomLevels out;
    std::vector<matjson::Value> raw;
    json::Reader r(value);
    r("levels", raw);
    GEODE_UNWRAP(r.finish(0));

    for (size_t i = 0; i < raw.size(); i++) {
        if (raw[i].isObject() && raw[i].size() == 0) continue;
        RandomLevel level;
        auto res = json::readValue(raw[i], level);
        if (!res) return geode::Err(fmt::format("`levels`: [{}]: {}", i, res.unwrapErr()));
        out.levels.push_back(std::move(level));
    }
    return geode::Ok(std::move(out));
}

geode::Result<SheetTier> matjson::Serialize<SheetTier>::fromJson(Value const& value) {
    SheetTier out;
    json::Reader r(value);
    r("id", out.id)
        ("name", out.name)
        ("color", out.color)
        ("game_difficulty", out.gameDifficulty)
        ("projected_difficulty", out.projectedDifficulty)
        ("relative_gddl_tier", out.relativeGDDLTier);
    return r.finish(std::move(out));
}

geode::Result<PlatDiffchartTier> matjson::Serialize<PlatDiffchartTier>::fromJson(Value const& value) {
    PlatDiffchartTier out;
    json::Reader r(value);
    r("id", out.id)
        ("name", out.name)
        ("color", out.color)
        ("gd_difficulty", out.gdDifficulty)
        ("relative_sheet_tier", out.relativeSheetTier);
    return r.finish(std::move(out));
}

geode::Result<SheetTiers> matjson::Serialize<SheetTiers>::fromJson(Value const& value) {
    SheetTiers out;
    json::Reader r(value);
    r("sheet_tiers", out.sheetTiers)
        ("plat_diffchart_tiers", out.platDiffchartTiers);
    return r.finish(std::move(out));
}
