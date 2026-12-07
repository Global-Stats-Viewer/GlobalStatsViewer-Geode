#include "Website.hpp"

using namespace gsv::model;

geode::Result<WebsiteStats> matjson::Serialize<WebsiteStats>::fromJson(Value const& value) {
    WebsiteStats out;
    json::Reader r(value);
    r("registered_accounts", out.registeredAccounts)
        ("tracked_players", out.trackedPlayers)
        ("completions", out.completions);
    return r.finish(std::move(out));
}

geode::Result<Supporter> matjson::Serialize<Supporter>::fromJson(Value const& value) {
    Supporter out;
    json::Reader r(value);
    r("id", out.id)
        ("username", out.username)
        ("profile_picture", out.profilePicture)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("avatar_deco_id", out.avatarDecoID)
        ("registered", out.registered)
        ("supporter_level", out.supporterLevel);
    return r.finish(std::move(out));
}

geode::Result<Supporters> matjson::Serialize<Supporters>::fromJson(Value const& value) {
    Supporters out;
    json::Reader r(value);
    r("supporters", out.supporters)
        ("boosters", out.boosters);
    return r.finish(std::move(out));
}

geode::Result<StaffMember> matjson::Serialize<StaffMember>::fromJson(Value const& value) {
    StaffMember out;
    json::Reader r(value);
    r("id", out.id)
        ("username", out.username)
        ("profile_picture", out.profilePicture)
        ("discord_avatar_deco", out.discordAvatarDeco)
        ("registered", out.registered)
        ("permission_level", out.permissionLevel);
    return r.finish(std::move(out));
}

geode::Result<DailyLevel> matjson::Serialize<DailyLevel>::fromJson(Value const& value) {
    DailyLevel out;
    json::Reader r(value);
    r("daily_id", out.dailyID);
    return r.finish(std::move(out));
}

geode::Result<BadgeInfo> matjson::Serialize<BadgeInfo>::fromJson(Value const& value) {
    BadgeInfo out;
    json::Reader r(value);
    r("id", out.id)
        ("name", out.name)
        ("description", out.description);
    return r.finish(std::move(out));
}

geode::Result<Thresholds> matjson::Serialize<Thresholds>::fromJson(Value const& value) {
    Thresholds out;
    json::Reader r(value);
    r("classic", out.classic)
        ("platformer", out.platformer);
    return r.finish(std::move(out));
}

geode::Result<DiscordRole> matjson::Serialize<DiscordRole>::fromJson(Value const& value) {
    DiscordRole out;
    json::Reader r(value);
    r("key", out.key)
        ("name", out.name)
        ("discord_role_id", out.discordRoleID)
        ("color", out.color)
        ("color2", out.color2)
        ("priority", out.priority)
        ("requirements", out.requirements)
        ("group", out.group);
    return r.finish(std::move(out));
}

geode::Result<DiscordRoles> matjson::Serialize<DiscordRoles>::fromJson(Value const& value) {
    DiscordRoles out;
    json::Reader r(value);
    r("roles", out.roles);
    return r.finish(std::move(out));
}

geode::Result<FeaturedAchievement> matjson::Serialize<FeaturedAchievement>::fromJson(Value const& value) {
    FeaturedAchievement out;
    json::Reader r(value);
    r("id", out.id)
        ("description", out.description)
        ("link", out.link)
        ("image", out.images)
        ("time", out.time);
    return r.finish(std::move(out));
}

geode::Result<FeaturedAchievements> matjson::Serialize<FeaturedAchievements>::fromJson(Value const& value) {
    FeaturedAchievements out;
    json::Reader r(value);
    r("achievements", out.achievements);
    return r.finish(std::move(out));
}
