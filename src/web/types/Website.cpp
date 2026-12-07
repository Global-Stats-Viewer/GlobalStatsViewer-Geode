#include "Glaze.hpp"
#include "Website.hpp"

template <>
struct glz::meta<gsv::model::WebsiteStats> {
    using T = gsv::model::WebsiteStats;
    static constexpr auto value = glz::object(
        "registered_accounts", &T::registeredAccounts,
        "tracked_players", &T::trackedPlayers,
        "completions", &T::completions
    );
};

template <>
struct glz::meta<gsv::model::Supporter> {
    using T = gsv::model::Supporter;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "profile_picture", &T::profilePicture,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "avatar_deco_id", &T::avatarDecoID,
        "registered", &T::registered,
        "supporter_level", &T::supporterLevel
    );
};

template <>
struct glz::meta<gsv::model::Supporters> {
    using T = gsv::model::Supporters;
    static constexpr auto value = glz::object(
        "supporters", &T::supporters,
        "boosters", &T::boosters
    );
};

template <>
struct glz::meta<gsv::model::StaffMember> {
    using T = gsv::model::StaffMember;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "username", &T::username,
        "profile_picture", &T::profilePicture,
        "discord_avatar_deco", &T::discordAvatarDeco,
        "registered", &T::registered,
        "permission_level", &T::permissionLevel
    );
};

template <>
struct glz::meta<gsv::model::DailyLevel> {
    using T = gsv::model::DailyLevel;
    static constexpr auto value = glz::object(
        "daily_id", &T::dailyID
    );
};

template <>
struct glz::meta<gsv::model::BadgeInfo> {
    using T = gsv::model::BadgeInfo;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "name", &T::name,
        "description", &T::description
    );
};

template <>
struct glz::meta<gsv::model::Thresholds> {
    using T = gsv::model::Thresholds;
    static constexpr auto value = glz::object(
        "classic", &T::classic,
        "platformer", &T::platformer
    );
};

template <>
struct glz::meta<gsv::model::DiscordRole> {
    using T = gsv::model::DiscordRole;
    static constexpr auto value = glz::object(
        "key", &T::key,
        "name", &T::name,
        "discord_role_id", &T::discordRoleID,
        "color", &T::color,
        "color2", &T::color2,
        "priority", &T::priority,
        "requirements", &T::requirements,
        "group", &T::group
    );
};

template <>
struct glz::meta<gsv::model::DiscordRoles> {
    using T = gsv::model::DiscordRoles;
    static constexpr auto value = glz::object(
        "roles", &T::roles
    );
};

template <>
struct glz::meta<gsv::model::FeaturedAchievement> {
    using T = gsv::model::FeaturedAchievement;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "description", &T::description,
        "link", &T::link,
        "image", &T::images,
        "time", &T::time
    );
};

template <>
struct glz::meta<gsv::model::FeaturedAchievements> {
    using T = gsv::model::FeaturedAchievements;
    static constexpr auto value = glz::object(
        "achievements", &T::achievements
    );
};

GSV_JSON_IMPL(gsv::model::WebsiteStats);
GSV_JSON_IMPL(gsv::model::Supporters);
GSV_JSON_IMPL(std::vector<gsv::model::StaffMember>);
GSV_JSON_IMPL(gsv::model::DailyLevel);
GSV_JSON_IMPL(std::vector<gsv::model::BadgeInfo>);
GSV_JSON_IMPL(gsv::model::Thresholds);
GSV_JSON_IMPL(gsv::model::DiscordRoles);
GSV_JSON_IMPL(gsv::model::FeaturedAchievements);
