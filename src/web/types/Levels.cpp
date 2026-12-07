#include "CommonMeta.hpp"
#include "Levels.hpp"

template <>
struct glz::meta<gsv::model::LevelCreator> {
    using T = gsv::model::LevelCreator;
    static constexpr auto value = glz::object(
        "user_id", &T::userID,
        "name", &T::name,
        "account_id", &T::accountID
    );
};

template <>
struct glz::meta<gsv::model::LevelGamemode> {
    using T = gsv::model::LevelGamemode;
    static constexpr auto value = glz::object(
        "value", &T::value,
        "label", &T::label
    );
};

template <>
struct glz::meta<gsv::model::LevelRating> {
    using T = gsv::model::LevelRating;
    static constexpr auto value = glz::object(
        "value", &T::value,
        "label", &T::label
    );
};

template <>
struct glz::meta<gsv::model::LevelLength> {
    using T = gsv::model::LevelLength;
    static constexpr auto value = glz::object(
        "seconds", &T::seconds,
        "display", &T::display
    );
};

template <>
struct glz::meta<gsv::model::LevelGameVersion> {
    using T = gsv::model::LevelGameVersion;
    static constexpr auto value = glz::object(
        "raw", &T::raw,
        "display", &T::display
    );
};

template <>
struct glz::meta<gsv::model::LevelStats> {
    using T = gsv::model::LevelStats;
    static constexpr auto value = glz::object(
        "object_count", &T::objectCount,
        "downloads", &T::downloads,
        "likes", &T::likes,
        "dislikes", &T::dislikes
    );
};

template <>
struct glz::meta<gsv::model::LevelListPlacement> {
    using T = gsv::model::LevelListPlacement;
    static constexpr auto value = glz::object(
        "name", &T::name,
        "value", &T::value,
        "label", &T::label,
        "url", &T::url
    );
};

template <>
struct glz::meta<gsv::model::LevelFeatureFlag> {
    using T = gsv::model::LevelFeatureFlag;
    static constexpr auto value = glz::object(
        "active", &T::active,
        "label", &T::label
    );
};

template <>
struct glz::meta<gsv::model::LevelAdditionalInfo> {
    using T = gsv::model::LevelAdditionalInfo;
    static constexpr auto value = glz::object(
        "daily_level", &T::dailyLevel,
        "weekly_demon", &T::weeklyDemon,
        "event_level", &T::eventLevel,
        "map_pack", gsv::model::json::raw<&T::mapPack>(),
        "gauntlet", gsv::model::json::raw<&T::gauntlet>(),
        "lists", &T::lists,
        "coins_verified", &T::coinsVerified,
        "coins", &T::coins,
        "exists", &T::exists
    );
};

template <>
struct glz::meta<gsv::model::LevelSummary> {
    using T = gsv::model::LevelSummary;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "creator", &T::creator,
        "gamemode", &T::gamemode,
        "rating", &T::rating,
        "difficulty", &T::difficulty,
        "reward", &T::reward,
        "points", &T::points,
        "description", &T::description,
        "length", &T::length,
        "game_version", &T::gameVersion,
        "rating_date", &T::ratingDate,
        "stats", &T::stats,
        "has_showcase", &T::hasShowcase,
        "on_list", &T::onList,
        "completed", &T::completed,
        "exists", &T::exists,
        "tags", &T::tags,
        "additional_info", &T::additionalInfo
    );
};

template <>
struct glz::meta<gsv::model::LevelsPage> {
    using T = gsv::model::LevelsPage;
    static constexpr auto value = glz::object(
        "total", &T::total,
        "levels", &T::levels
    );
};

template <>
struct glz::meta<gsv::model::LevelSong> {
    using T = gsv::model::LevelSong;
    static constexpr auto value = glz::object(
        "song_id", &T::songID,
        "song_name", &T::songName,
        "song_creator", &T::songCreator,
        "official", &T::official,
        "ng_song_id", &T::ngSongID,
        "video", &T::video
    );
};

template <>
struct glz::meta<gsv::model::LevelDetail> {
    using T = gsv::model::LevelDetail;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "creator", &T::creator,
        "description", &T::description,
        "length", &T::length,
        "gamemode", &T::gamemode,
        "rating", &T::rating,
        "difficulty", &T::difficulty,
        "reward", &T::reward,
        "rating_date", &T::ratingDate,
        "rated_on", &T::ratedOn,
        "game_version", &T::gameVersion,
        "showcase_url", &T::showcaseURL,
        "stats", &T::stats,
        "daily_id", &T::dailyID,
        "song_info", &T::songs,
        "additional_info", &T::additionalInfo,
        "has_showcase", &T::hasShowcase
    );
};

template <>
struct glz::meta<gsv::model::LevelCompletionUser> {
    using T = gsv::model::LevelCompletionUser;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "profile_picture", &T::profilePicture,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID
    );
};

template <>
struct glz::meta<gsv::model::LevelCompletion> {
    using T = gsv::model::LevelCompletion;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "attempts", &T::attempts,
        "date", &T::date,
        "source", &T::source,
        "video", &T::video,
        "user", &T::user
    );
};

template <>
struct glz::meta<gsv::model::LevelCompletionsPage> {
    using T = gsv::model::LevelCompletionsPage;
    static constexpr auto value = glz::object(
        "total", &T::total,
        "completions", &T::completions
    );
};

template <>
struct glz::meta<gsv::model::LevelEnjoyment> {
    using T = gsv::model::LevelEnjoyment;
    static constexpr auto value = glz::object(
        "average", &T::average,
        "total", &T::total
    );
};

template <>
struct glz::meta<gsv::model::LevelsEnjoyment> {
    using T = gsv::model::LevelsEnjoyment;
    static constexpr auto value = glz::object(
        "enjoyment", &T::levels
    );
};

template <>
struct glz::meta<gsv::model::RandomLevel> {
    using T = gsv::model::RandomLevel;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "creator", &T::creator,
        "song_ids", &T::songIDs,
        "coins", &T::coins,
        "coins_verified", &T::coinsVerified,
        "video", &T::video,
        "rating_date", &T::ratingDate,
        "gamemode", &T::gamemode,
        "rating", &T::rating,
        "difficulty", &T::difficulty,
        "difficulty_face", &T::difficultyFace,
        "length", &T::length,
        "game_version", &T::gameVersion,
        "has_showcase", &T::hasShowcase,
        "on_list", &T::onList,
        "lists", &T::lists,
        "two_player", &T::twoPlayer,
        "exists", &T::exists,
        "tags", &T::tags
    );
};

template <>
struct glz::meta<gsv::model::RandomLevels> {
    using T = gsv::model::RandomLevels;
    static constexpr auto value = glz::object("levels", gsv::model::json::skipEmpty<&T::levels>());
};

template <>
struct glz::meta<gsv::model::SheetTier> {
    using T = gsv::model::SheetTier;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "name", &T::name,
        "color", &T::color,
        "game_difficulty", &T::gameDifficulty,
        "projected_difficulty", &T::projectedDifficulty,
        "relative_gddl_tier", &T::relativeGDDLTier
    );
};

template <>
struct glz::meta<gsv::model::PlatDiffchartTier> {
    using T = gsv::model::PlatDiffchartTier;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "name", &T::name,
        "color", &T::color,
        "gd_difficulty", &T::gdDifficulty,
        "relative_sheet_tier", &T::relativeSheetTier
    );
};

template <>
struct glz::meta<gsv::model::SheetTiers> {
    using T = gsv::model::SheetTiers;
    static constexpr auto value = glz::object(
        "sheet_tiers", &T::sheetTiers,
        "plat_diffchart_tiers", &T::platDiffchartTiers
    );
};

GSV_JSON_IMPL(gsv::model::LevelsPage);
GSV_JSON_IMPL(gsv::model::LevelsEnjoyment);
GSV_JSON_IMPL(gsv::model::LevelDetail);
GSV_JSON_IMPL(gsv::model::LevelCompletionsPage);
GSV_JSON_IMPL(gsv::model::RandomLevels);
GSV_JSON_IMPL(gsv::model::SheetTiers);
