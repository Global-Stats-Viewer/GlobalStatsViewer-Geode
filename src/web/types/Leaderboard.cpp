#include "CommonMeta.hpp"
#include "Leaderboard.hpp"

template <>
struct glz::meta<gsv::model::LeaderboardEntry> {
    using T = gsv::model::LeaderboardEntry;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "rank", &T::rank,
        "metric", &T::metric,
        "username", &T::username,
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccountID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateID>(),
        "aredl_uuid", &T::aredlUUID,
        "pemonlist_uuid", &T::pemonlistUUID,
        "badges", &T::badges,
        "level_thumbnail", &T::levelThumbnail,
        "hardest_level_name", &T::hardestLevelName,
        "hardest_difficulty", &T::hardestDifficulty,
        "total_completions", &T::totalCompletions,
        "location_code", &T::countryCode,
        "location_code_2", &T::countryCode2,
        "subdivision_code", &T::subdivisionCode,
        "registered", &T::registered,
        "filter_rank", &T::filterRank,
        "profile_picture", &T::profilePicture,
        "avatar_deco_id", &T::avatarDecoID,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "icon_set", &T::iconSet
    );
};

template <>
struct glz::meta<gsv::model::LeaderboardPage> {
    using T = gsv::model::LeaderboardPage;
    static constexpr auto value = glz::object(
        "leaderboard", &T::entries,
        "total_rows", &T::totalRows,
        "total_pages", &T::totalPages,
        "is_filtered", &T::isFiltered,
        "last_refreshed", gsv::model::json::numStr<&T::lastRefreshed>()
    );
};

GSV_JSON_IMPL(gsv::model::LeaderboardPage);
