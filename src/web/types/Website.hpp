#pragma once

#include "Json.hpp"

namespace gsv::model {
    struct WebsiteStats {
        uint64_t registeredAccounts = 0;
        uint64_t trackedPlayers = 0;
        uint64_t completions = 0;
    };

    struct Supporter {
        int64_t id = 0;
        std::string username;
        std::optional<std::string> profilePicture;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        bool registered = false;
        int32_t supporterLevel = 0;
    };

    struct Supporters {
        std::vector<Supporter> supporters;
        std::vector<Supporter> boosters;
    };

    struct StaffMember {
        int64_t id = 0;
        std::string username;
        std::optional<std::string> profilePicture;
        std::optional<std::string> discordAvatarDeco;
        bool registered = false;
        uint32_t permissionLevel = 0;
    };

    struct DailyLevel {
        std::optional<int64_t> dailyID;
    };

    struct BadgeInfo {
        int32_t id = 0;
        std::string name;
        std::optional<std::string> description;
    };

    struct Thresholds {
        int64_t classic = 0;
        int64_t platformer = 0;
    };

    struct DiscordRole {
        std::string key;
        std::string name;
        std::string discordRoleID;
        std::string color;
        std::string color2;
        int32_t priority = 0;
        std::map<std::string, int64_t> requirements;
        std::optional<int32_t> group;
    };

    struct DiscordRoles {
        std::vector<DiscordRole> roles;
    };

    struct FeaturedAchievement {
        int32_t id = 0;
        std::string description;
        std::optional<std::string> link;
        std::optional<std::vector<std::string>> images;
        std::string time;
    };

    struct FeaturedAchievements {
        std::vector<FeaturedAchievement> achievements;
    };
}

GSV_JSON_TYPE(gsv::model::WebsiteStats);
GSV_JSON_TYPE(gsv::model::Supporter);
GSV_JSON_TYPE(gsv::model::Supporters);
GSV_JSON_TYPE(gsv::model::StaffMember);
GSV_JSON_TYPE(gsv::model::DailyLevel);
GSV_JSON_TYPE(gsv::model::BadgeInfo);
GSV_JSON_TYPE(gsv::model::Thresholds);
GSV_JSON_TYPE(gsv::model::DiscordRole);
GSV_JSON_TYPE(gsv::model::DiscordRoles);
GSV_JSON_TYPE(gsv::model::FeaturedAchievement);
GSV_JSON_TYPE(gsv::model::FeaturedAchievements);
