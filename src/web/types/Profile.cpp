#include "CommonMeta.hpp"
#include "GDMeta.hpp"
#include "GeolocationMeta.hpp"
#include "Profile.hpp"

#include <fmt/format.h>

template <>
struct glz::meta<gsv::model::ProfileInfo> {
    using T = gsv::model::ProfileInfo;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "discord_id", &T::discordID,
        "username", &T::username,
        "registered", &T::registered,
        "registered_on", &T::registeredOn,
        "ban_level", &T::banLevel,
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccountID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateID>(),
        "aredl_uuid", &T::aredlUUID,
        "pemonlist_uuid", &T::pemonlistUUID,
        "permission_level", &T::permissionLevel,
        "profile_picture", &T::profilePicture,
        "youtube", &T::youtube,
        "twitch", &T::twitch,
        "instagram", &T::instagram,
        "x", &T::x,
        "tiktok", &T::tiktok,
        "discord_server", &T::discordServer,
        "accent_color", &T::accentColor,
        "location_id", &T::countryID,
        "location_id_2", &T::countryID2,
        "subdivision_id", &T::subdivisionID,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID,
        "favorite_classic", &T::favoriteClassic,
        "favorite_platformer", &T::favoritePlatformer,
        "badges", &T::badges,
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "rank_level", &T::rankLevel,
        "bio", &T::bio,
        "achievements", &T::achievements,
        "supporter_level", &T::supporterLevel,
        "watchdog_whitelisted", &T::watchdogWhitelisted,
        "device", &T::device,
        "icon_set", &T::iconSetRaw
    );
};

template <>
struct glz::meta<gsv::model::ProfileLocation> {
    using T = gsv::model::ProfileLocation;
    static constexpr auto value = glz::object(
        "country", &T::country,
        "country_2", &T::country2,
        "subdivision", &T::subdivision
    );
};

template <>
struct glz::meta<gsv::model::ProfileHeader> {
    using T = gsv::model::ProfileHeader;
    static constexpr auto value = glz::object(
        "player_info", &T::info,
        "gd_icons", &T::icons,
        "location_data", &T::location
    );
};

template <>
struct glz::meta<gsv::model::ProfileStats> {
    using T = gsv::model::ProfileStats;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.platformer, "_platformer"),
        GSV_GD_STAT_COUNT_FIELDS(.gd),
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "hardest_classic_difficulty", &T::hardestClassicDifficulty,
        "hardest_platformer_difficulty", &T::hardestPlatformerDifficulty,
        "demons_total", &T::totalDemons
    );
};

template <>
struct glz::meta<gsv::model::ProfileLevel> {
    using T = gsv::model::ProfileLevel;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "difficulty", &T::difficulty,
        "points", &T::points,
        "rating", &T::rating
    );
};

template <>
struct glz::meta<gsv::model::ProfileRanks> {
    using T = gsv::model::ProfileRanks;
    static constexpr auto value = glz::object(
        "rank_classic", &T::classic,
        "rank_platformer", &T::platformer,
        "rank_creator", &T::creator,
        "rank_classic_registered", &T::classicRegistered,
        "rank_platformer_registered", &T::platformerRegistered,
        "rank_creator_registered", &T::creatorRegistered
    );
};

template <>
struct glz::meta<gsv::model::ProfileOverview> {
    using T = gsv::model::ProfileOverview;
    static constexpr auto value = glz::object(
        "overview_data", &T::stats,
        "level_data", &T::levels,
        "ranks", &T::ranks
    );
};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCompletionsSummary>> {
    static constexpr auto value = glz::object(
        "player", [](auto&& n) -> auto& { return n.self.player; },
        "total", [](auto&& n) -> auto& { return n.self.total; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCompletionsSummary> {
    using T = gsv::model::ProfileCompletionsSummary;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "completions", gsv::model::json::nested()
    );
};

template <>
struct glz::meta<gsv::model::ProfileCompletion> {
    using T = gsv::model::ProfileCompletion;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "level_id", &T::levelID,
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "points", &T::points,
        "level_name", &T::levelName,
        "aredl_placement", &T::aredlPlacement,
        "pemonlist_placement", &T::pemonlistPlacement,
        "gddl_tier", &T::gddlTier,
        "rating", &T::rating,
        "attempts", &T::attempts,
        "worst_fail", &T::worstFail,
        "enjoyment_rating", &T::enjoymentRating,
        "video", &T::video,
        "notes", &T::notes
    );
};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCompletionsPage>> {
    static constexpr auto value = glz::object(
        "completions_data", [](auto&& n) -> auto& { return n.self.completions; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "per_page", [](auto&& n) -> auto& { return n.self.perPage; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCompletionsPage> {
    using T = gsv::model::ProfileCompletionsPage;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "page", &T::page,
        "completions", gsv::model::json::nested()
    );
};

template <>
struct glz::meta<gsv::model::CreatedCounts> {
    using T = gsv::model::CreatedCounts;
    static constexpr auto value = glz::object(
        "rate", &T::rate,
        "feature", &T::feature,
        "epic", &T::epic,
        "legendary", &T::legendary,
        "mythic", &T::mythic,
        "all_ratings", &T::allRatings
    );
};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCreatedSummary>> {
    static constexpr auto value = glz::object(
        "player", [](auto&& n) -> auto& { return n.self.player; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "player_total", [](auto&& n) -> auto& { return n.self.playerTotal; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCreatedSummary> {
    using T = gsv::model::ProfileCreatedSummary;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "summary", gsv::model::json::nested()
    );
};

template <>
struct glz::meta<gsv::model::CreatedLevel> {
    using T = gsv::model::CreatedLevel;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "rating", &T::rating,
        "difficulty", &T::difficulty
    );
};

template <>
struct glz::meta<gsv::model::ProfileCreatedLevels> {
    using T = gsv::model::ProfileCreatedLevels;
    static constexpr auto value = glz::object(
        "created", &T::levels
    );
};

template <>
struct glz::meta<gsv::model::CompareInfo> {
    using T = gsv::model::CompareInfo;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "level_thumbnail", &T::levelThumbnail,
        "profile_picture", &T::profilePicture,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID,
        "favorite_classic", &T::favoriteClassic,
        "favorite_platformer", &T::favoritePlatformer,
        "icon_set", &T::iconSet
    );
};

template <>
struct glz::meta<gsv::model::CompareStats> {
    using T = gsv::model::CompareStats;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.counts, ""),
        GSV_GD_STAT_COUNT_FIELDS(.gd),
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "hardest_classic_difficulty", &T::hardestClassicDifficulty,
        "hardest_platformer_difficulty", &T::hardestPlatformerDifficulty
    );
};

template <>
struct glz::meta<gsv::model::CompareLevel> {
    using T = gsv::model::CompareLevel;
    static constexpr auto value = glz::object(
        "level_id", &T::levelID,
        "level_name", &T::levelName,
        "difficulty", &T::difficulty,
        "rating", &T::rating,
        "gamemode", &T::gamemode,
        "points", &T::points
    );
};

template <>
struct glz::meta<gsv::model::CompareHardest> {
    using T = gsv::model::CompareHardest;
    static constexpr auto value = glz::object(
        "points", &T::points,
        "difficulty", &T::difficulty,
        "level", &T::level
    );
};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ComparePlayer>> {
    static constexpr auto value = glz::object(
        "classic", [](auto&& n) -> auto& { return n.self.hardestClassic; },
        "platformer", [](auto&& n) -> auto& { return n.self.hardestPlatformer; }
    );
};

template <>
struct glz::meta<gsv::model::ComparePlayer> {
    using T = gsv::model::ComparePlayer;
    static constexpr auto value = glz::object(
        "info", &T::info,
        "stats", &T::stats,
        "hardest_data", gsv::model::json::nested()
    );
};

template <>
struct glz::meta<gsv::model::ProfileComparison> {
    using T = gsv::model::ProfileComparison;
    static constexpr auto value = glz::object(
        "player1", &T::player1,
        "player2", &T::player2
    );
};

template <>
struct glz::meta<gsv::model::CustomDemonlistEntry> {
    using T = gsv::model::CustomDemonlistEntry;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "level_id", &T::levelID,
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "points", &T::points,
        "level_name", &T::levelName,
        "aredl_placement", &T::aredlPlacement,
        "pemonlist_placement", &T::pemonlistPlacement,
        "gddl_tier", &T::gddlTier,
        "rating", &T::rating,
        "custom_position", &T::customPosition,
        "sheet_opinion", &T::sheetOpinion,
        "gddl_opinion", &T::gddlOpinion
    );
};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileOpinionsPage>> {
    static constexpr auto value = glz::object(
        "custom_demonlist", [](auto&& n) -> auto& { return n.self.entries; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "per_page", [](auto&& n) -> auto& { return n.self.perPage; },
        "inbetweenTiers", [](auto&& n) -> auto& { return n.self.inBetweenTiers; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileOpinionsPage> {
    using T = gsv::model::ProfileOpinionsPage;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "page", &T::page,
        "custom_demonlist", gsv::model::json::nested()
    );
};

template <>
struct glz::meta<gsv::model::GDHistoryPoint> {
    using T = gsv::model::GDHistoryPoint;
#define GSV_X(field, key) , key, &T::field
    static constexpr auto value = glz::object(
        "recordedAt", &T::recordedAt,
        "lastSeenAt", &T::lastSeenAt,
        "source", &T::source,
        "globalRank", &T::globalRank
        GSV_GD_STATS(GSV_X)
    );
#undef GSV_X
};

template <>
struct glz::meta<gsv::model::GSVHistoryPoint> {
    using T = gsv::model::GSVHistoryPoint;
    static constexpr auto value = glz::object(
        "recordedAt", &T::recordedAt,
        "lastSeenAt", &T::lastSeenAt,
        "points", &T::points,
        "pointsPlatformer", &T::pointsPlatformer,
        "rankClassic", &T::rankClassic,
        "rankPlatformer", &T::rankPlatformer,
        "rankCreator", &T::rankCreator,
        "rankClassicRegistered", &T::rankClassicRegistered,
        "rankPlatformerRegistered", &T::rankPlatformerRegistered,
        "rankCreatorRegistered", &T::rankCreatorRegistered
    );
};

template <>
struct glz::meta<gsv::model::ProfileHistory> {
    using T = gsv::model::ProfileHistory;
    static constexpr auto value = glz::object(
        "gd", &T::gd,
        "gsv", &T::gsv,
        "gdReason", &T::gdReason,
        "gsvReason", &T::gsvReason
    );
};

template <>
struct glz::meta<gsv::model::QuickSearchPlayer> {
    using T = gsv::model::QuickSearchPlayer;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "registered", &T::registered,
        "profile_picture", &T::profilePicture,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID,
        "icon_set", &T::iconSet
    );
};

GSV_JSON_IMPL(gsv::model::ProfileHeader);
GSV_JSON_IMPL(gsv::model::ProfileOverview);
GSV_JSON_IMPL(gsv::model::ProfileCompletionsSummary);
GSV_JSON_IMPL(gsv::model::ProfileCompletionsPage);
GSV_JSON_IMPL(gsv::model::ProfileCreatedSummary);
GSV_JSON_IMPL(gsv::model::ProfileCreatedLevels);
GSV_JSON_IMPL(gsv::model::ProfileComparison);
GSV_JSON_IMPL(gsv::model::ProfileOpinionsPage);
GSV_JSON_IMPL(gsv::model::ProfileHistory);
GSV_JSON_IMPL(std::vector<gsv::model::QuickSearchPlayer>);

using namespace gsv::model;

ProfileID ProfileID::gsv(int64_t id) {
    return {fmt::to_string(id), IdType::GSV};
}

ProfileID ProfileID::gd(int64_t accountID) {
    return {fmt::to_string(accountID), IdType::GD};
}
