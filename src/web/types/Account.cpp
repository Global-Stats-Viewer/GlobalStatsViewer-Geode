#include "Account.hpp"
#include "CommonMeta.hpp"

template <> struct glz::meta<gsv::model::UserSettings> : gsv::model::json::OmitNull {};
template <> struct glz::meta<gsv::model::AccountInfo> : glz::snake_case {};
template <> struct glz::meta<gsv::model::LinkContent> : glz::snake_case {};
template <> struct glz::meta<gsv::model::UpdateSettingsRequest> : glz::snake_case {};
template <> struct glz::meta<gsv::model::Socials> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PermissionLevelContent> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::PrivateProfile> {
    using T = gsv::model::PrivateProfile;
    static constexpr auto modify = glz::object(
        "accent_color", &T::accentColor,
        "watchdog_whitelisted", &T::watchdogWhitelisted
    );
};

template <>
struct glz::meta<gsv::model::UpdateProfileRequest> : gsv::model::json::OmitNull {
    using T = gsv::model::UpdateProfileRequest;
    static constexpr auto modify = glz::object(
        "favorite_classic", &T::favoriteClassic,
        "favorite_platformer", &T::favoritePlatformer
    );
};

template <>
struct glz::meta<gsv::model::UserSearchCondition> {
    using T = gsv::model::UserSearchCondition;
    static constexpr auto value = glz::object("field", &T::field, "operator", &T::op, "value", &T::value);
};

template <> struct glz::meta<gsv::model::UserSearchOrdering> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::UserSearchCompletion> : glz::snake_case {
    using T = gsv::model::UserSearchCompletion;
    static constexpr auto modify = glz::object("gsv_added_date", gsv::model::json::numStr<&T::gsvAddedDate>());
};

template <>
struct glz::meta<gsv::model::UserSearchResult> {
    using T = gsv::model::UserSearchResult;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "profile_picture", &T::profilePicture,
        "icon_set", &T::iconSet,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID,
        "registered_on", &T::registeredOn,
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        GSV_DIFFICULTY_FIELDS(.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.platformer, "_platformer"),
        "stars", &T::stars,
        "moons", &T::moons,
        "diamonds", &T::diamonds,
        "creator_points", &T::creatorPoints,
        "scoins", &T::secretCoins,
        "secret_coins", [](auto&& s) -> auto& { return s.secretCoins; },
        "ucoins", &T::userCoins,
        "user_coins", [](auto&& s) -> auto& { return s.userCoins; },
        "daily_classic", &T::dailies,
        "demons_weekly", &T::weeklyDemons,
        "gauntlet_classic", &T::gauntlets,
        "demons_gauntlet", &T::gauntletDemons,
        "completions", &T::completions,
        "discord_id", &T::discordID,
        "registered", &T::registered,
        "refreshed_on", &T::refreshedOn,
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateAccID>(),
        "aredl_uuid", &T::aredlUUID,
        "pemonlist_uuid", &T::pemonlistUUID,
        "bio", &T::bio,
        "youtube", &T::youtube,
        "twitch", &T::twitch,
        "tiktok", &T::tiktok,
        "instagram", &T::instagram,
        "x", &T::x,
        "discord_server", &T::discordServer,
        "accent_color", &T::accentColor,
        "device", &T::device,
        "location_id", &T::locationID,
        "location_id_2", &T::locationID_2,
        "subdivision_id", &T::subdivisionID,
        "player_id", &T::playerID,
        "ranks", &T::ranks,
        "rank_level", &T::rankLevel
    );
};

template <> struct glz::meta<gsv::model::UserSearchPagination> : glz::snake_case {};

template <> struct glz::meta<gsv::model::UserSearchRequest> : glz::snake_case {};

gsv::model::UpdateProfileRequest gsv::model::UpdateProfileRequest::from(PrivateProfile const& profile) {
    return {
        .username = profile.username,
        .bio = profile.bio,
        .accentColor = profile.accentColor,
        .device = profile.device,
        .socials = profile.socials,
        .favoriteClassic = profile.favoriteLevel,
        .favoritePlatformer = profile.favoriteLevelPlatformer,
    };
}

GSV_JSON_IMPL(gsv::model::AccountInfo);
GSV_JSON_IMPL(gsv::model::LinkedAccounts);
GSV_JSON_IMPL(gsv::model::LinkResult);
GSV_JSON_IMPL(gsv::model::MessageResponse);
GSV_JSON_IMPL(gsv::model::ActionResult);
GSV_JSON_IMPL(gsv::model::StatusMessage);
GSV_JSON_IMPL(gsv::model::PrivateProfile);
GSV_JSON_IMPL(gsv::model::ProfileUpdateResult);
GSV_JSON_IMPL(gsv::model::PermissionLevelResult);
GSV_JSON_IMPL(gsv::model::UserSearchPage);

GSV_JSON_BODY_IMPL(gsv::model::UnlinkRequest);
GSV_JSON_BODY_IMPL(gsv::model::UpdateProfileRequest);
GSV_JSON_BODY_IMPL(gsv::model::UpdateSettingsRequest);
GSV_JSON_BODY_IMPL(gsv::model::UserSearchRequest);
