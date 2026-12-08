#pragma once

#include "Common.hpp"
#include "Levels.hpp"

namespace gsv::model {
    struct UserSettings {
        std::optional<bool> toggleInBetweenTiers;
        std::optional<bool> disableAvatarDecoration;
        std::optional<bool> disableLevelThumbnails;
        std::optional<bool> disableAnimatedFires;
    };

    struct AccountInfo {
        int64_t id = 0;
        std::optional<std::string> discordID;
        std::string username;
        bool registered = false;
        uint32_t permissionLevel = 0;
        int32_t supporterLevel = 0;
        int32_t banLevel = 0;
        std::optional<std::string> profilePicture;
        UserSettings userSettings;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        std::optional<IconSet> iconSet;
    };

    enum class LinkSource : uint8_t {
        GD,
        AREDL,
        Pointercrate,
        Pemonlist,
    };

    template <>
    struct StrEnum<LinkSource> {
        static constexpr std::array<std::pair<std::string_view, LinkSource>, 4> values{{
            {"gd", LinkSource::GD},
            {"aredl", LinkSource::AREDL},
            {"pointercrate", LinkSource::Pointercrate},
            {"pemonlist", LinkSource::Pemonlist},
        }};
    };

    struct LinkedAccount {
        std::string name;
        bool status = false;
        std::optional<std::string> content;
    };

    struct LinkedAccounts {
        LinkedAccount gd;
        LinkedAccount pointercrate;
        LinkedAccount aredl;
        LinkedAccount pemonlist;
    };

    struct LinkContent {
        std::optional<std::string> aredlUUID;
        std::optional<std::string> pemonlistUUID;
        std::optional<std::string> pointercrateID;
        std::optional<std::string> gdID;
    };

    // status false with HTTP 200 means the account was already linked; conflicts (409) and lookup failures are errors
    struct LinkResult {
        bool status = false;
        std::string message;
        LinkContent content;
    };

    struct UnlinkRequest {
        LinkSource link = LinkSource::GD;
    };

    struct MessageResponse {
        std::string message;
    };

    struct ActionResult {
        bool success = false;
        MessageResponse content;
    };

    struct StatusMessage {
        bool success = false;
        std::string message;
    };

    enum class Device : uint8_t {
        Mobile,
        PC,
        Unknown,
    };

    template <>
    struct StrEnum<Device> {
        static constexpr std::array<std::pair<std::string_view, Device>, 2> values{{
            {"mobile", Device::Mobile},
            {"pc", Device::PC},
        }};
        static constexpr auto fallback = Device::Unknown;
    };

    struct Socials {
        std::optional<std::string> youtube;
        std::optional<std::string> twitch;
        std::optional<std::string> tiktok;
        std::optional<std::string> instagram;
        std::optional<std::string> x;
        std::optional<std::string> discordServer;
    };

    struct PrivateProfile {
        std::string username;
        std::optional<std::string> bio;
        std::optional<Device> device;
        std::optional<std::string> accentColor;
        std::optional<std::string> countryM49Code;
        std::optional<std::string> secondaryCountryM49Code;
        std::optional<int64_t> subdivisionId;
        std::optional<int64_t> favoriteLevel;
        std::optional<int64_t> favoriteLevelPlatformer;
        bool watchdogWhitelisted = false;
        Socials socials;
    };

    // replaces the whole profile: std::nullopt clears a field (username resets to "User<id>"),
    // except the Patch location fields, which are left unchanged when std::nullopt
    struct UpdateProfileRequest {
        std::optional<std::string> username;
        std::optional<std::string> bio;
        std::optional<std::string> accentColor;
        Patch<std::string> countryM49Code;
        Patch<std::string> secondaryCountryM49Code;
        Patch<int64_t> subdivisionId;
        std::optional<Device> device;
        Socials socials;
        std::optional<int64_t> favoriteClassic;
        std::optional<int64_t> favoritePlatformer;

        static UpdateProfileRequest from(PrivateProfile const& profile);
    };

    struct ProfileUpdateContent {
        std::string message;
        std::vector<std::string> invalids;
    };

    struct ProfileUpdateResult {
        bool success = false;
        ProfileUpdateContent content;
    };

    // only the settings that are set are changed
    struct UpdateSettingsRequest {
        UserSettings newSettings;
    };

    struct PermissionLevelContent {
        std::string message;
        uint32_t permissionLevel = 0;
    };

    struct PermissionLevelResult {
        bool success = false;
        PermissionLevelContent content;
    };

    enum class UserSearchSource : uint8_t {
        ID,
        Username,
        DiscordID,
        GDAccountID,
        YouTube,
        Twitch,
        TikTok,
        Instagram,
        X,
        DiscordServer,
        AREDL,
        Pemonlist,
        Pointercrate,
    };

    template <>
    struct StrEnum<UserSearchSource> {
        static constexpr std::array<std::pair<std::string_view, UserSearchSource>, 13> values{{
            {"id", UserSearchSource::ID},
            {"username", UserSearchSource::Username},
            {"discord_id", UserSearchSource::DiscordID},
            {"gd_acc_id", UserSearchSource::GDAccountID},
            {"youtube", UserSearchSource::YouTube},
            {"twitch", UserSearchSource::Twitch},
            {"tiktok", UserSearchSource::TikTok},
            {"instagram", UserSearchSource::Instagram},
            {"x", UserSearchSource::X},
            {"discord_server", UserSearchSource::DiscordServer},
            {"aredl", UserSearchSource::AREDL},
            {"pemonlist", UserSearchSource::Pemonlist},
            {"pointercrate", UserSearchSource::Pointercrate},
        }};
    };

    enum class UserSearchRegistered : uint8_t {
        Registered,
        Unregistered,
        All,
    };

    template <>
    struct StrEnum<UserSearchRegistered> {
        static constexpr std::array<std::pair<std::string_view, UserSearchRegistered>, 3> values{{
            {"registered", UserSearchRegistered::Registered},
            {"unregistered", UserSearchRegistered::Unregistered},
            {"all", UserSearchRegistered::All},
        }};
    };

    enum class UserSearchStat : uint8_t {
        Stars,
        Moons,
        Diamonds,
        CreatorPoints,
        UserCoins,
        SecretCoins,
        Points,
        PointsPlatformer,
        AutoClassic,
        EasyClassic,
        NormalClassic,
        HardClassic,
        HarderClassic,
        InsaneClassic,
        EasyDemonClassic,
        MediumDemonClassic,
        HardDemonClassic,
        InsaneDemonClassic,
        ExtremeDemonClassic,
        AutoPlatformer,
        EasyPlatformer,
        NormalPlatformer,
        HardPlatformer,
        HarderPlatformer,
        InsanePlatformer,
        EasyDemonPlatformer,
        MediumDemonPlatformer,
        HardDemonPlatformer,
        InsaneDemonPlatformer,
        ExtremeDemonPlatformer,
        Dailies,
        WeeklyDemons,
        Gauntlets,
        GauntletDemons,
    };

    template <>
    struct StrEnum<UserSearchStat> {
        static constexpr std::array<std::pair<std::string_view, UserSearchStat>, 34> values{{
            {"stars", UserSearchStat::Stars},
            {"moons", UserSearchStat::Moons},
            {"diamonds", UserSearchStat::Diamonds},
            {"creator_points", UserSearchStat::CreatorPoints},
            {"user_coins", UserSearchStat::UserCoins},
            {"secret_coins", UserSearchStat::SecretCoins},
            {"points", UserSearchStat::Points},
            {"points_platformer", UserSearchStat::PointsPlatformer},
            {"auto_classic", UserSearchStat::AutoClassic},
            {"easy_classic", UserSearchStat::EasyClassic},
            {"normal_classic", UserSearchStat::NormalClassic},
            {"hard_classic", UserSearchStat::HardClassic},
            {"harder_classic", UserSearchStat::HarderClassic},
            {"insane_classic", UserSearchStat::InsaneClassic},
            {"easy_demon_classic", UserSearchStat::EasyDemonClassic},
            {"medium_demon_classic", UserSearchStat::MediumDemonClassic},
            {"hard_demon_classic", UserSearchStat::HardDemonClassic},
            {"insane_demon_classic", UserSearchStat::InsaneDemonClassic},
            {"extreme_demon_classic", UserSearchStat::ExtremeDemonClassic},
            {"auto_platformer", UserSearchStat::AutoPlatformer},
            {"easy_platformer", UserSearchStat::EasyPlatformer},
            {"normal_platformer", UserSearchStat::NormalPlatformer},
            {"hard_platformer", UserSearchStat::HardPlatformer},
            {"harder_platformer", UserSearchStat::HarderPlatformer},
            {"insane_platformer", UserSearchStat::InsanePlatformer},
            {"easy_demon_platformer", UserSearchStat::EasyDemonPlatformer},
            {"medium_demon_platformer", UserSearchStat::MediumDemonPlatformer},
            {"hard_demon_platformer", UserSearchStat::HardDemonPlatformer},
            {"insane_demon_platformer", UserSearchStat::InsaneDemonPlatformer},
            {"extreme_demon_platformer", UserSearchStat::ExtremeDemonPlatformer},
            {"daily_classic", UserSearchStat::Dailies},
            {"demons_weekly", UserSearchStat::WeeklyDemons},
            {"gauntlet_classic", UserSearchStat::Gauntlets},
            {"demons_gauntlet", UserSearchStat::GauntletDemons},
        }};
    };

    enum class CompareOp : uint8_t {
        Greater,
        Less,
        GreaterEqual,
        LessEqual,
        Equal,
        NotEqual,
    };

    template <>
    struct StrEnum<CompareOp> {
        static constexpr std::array<std::pair<std::string_view, CompareOp>, 6> values{{
            {"gt", CompareOp::Greater},
            {"lt", CompareOp::Less},
            {"gte", CompareOp::GreaterEqual},
            {"lte", CompareOp::LessEqual},
            {"eq", CompareOp::Equal},
            {"neq", CompareOp::NotEqual},
        }};
    };

    enum class MatchMode : uint8_t {
        All,
        Any,
    };

    template <>
    struct StrEnum<MatchMode> {
        static constexpr std::array<std::pair<std::string_view, MatchMode>, 2> values{{
            {"all", MatchMode::All},
            {"any", MatchMode::Any},
        }};
    };

    enum class UserSearchSort : uint8_t {
        AccountCreation,
        Username,
        Stars,
        Moons,
        Points,
        ID,
    };

    template <>
    struct StrEnum<UserSearchSort> {
        static constexpr std::array<std::pair<std::string_view, UserSearchSort>, 6> values{{
            {"account_creation", UserSearchSort::AccountCreation},
            {"username", UserSearchSort::Username},
            {"stars", UserSearchSort::Stars},
            {"moons", UserSearchSort::Moons},
            {"points", UserSearchSort::Points},
            {"id", UserSearchSort::ID},
        }};
    };

    struct UserSearchCondition {
        UserSearchStat field = UserSearchStat::Stars;
        CompareOp op = CompareOp::GreaterEqual;
        double value = 0;
    };

    struct UserSearchStatistics {
        std::vector<UserSearchCondition> conditions;
        MatchMode match = MatchMode::All;
    };

    struct UserSearchCompletions {
        std::vector<int64_t> levels;
        MatchMode match = MatchMode::All;
    };

    struct UserSearchOrdering {
        UserSearchSort sortBy = UserSearchSort::AccountCreation;
        SortOrder direction = SortOrder::Descending;
    };

    struct UserSearchRequest {
        UserSearchSource source = UserSearchSource::Username;
        std::string query;
        std::optional<UserSearchRegistered> registered;
        std::optional<uint32_t> page;
        std::optional<uint32_t> limit;
        bool minimal = false;
        std::optional<UserSearchStatistics> statistics;
        std::optional<UserSearchCompletions> completions;
        std::optional<UserSearchOrdering> ordering;
    };

    struct UserSearchCompletion {
        int64_t id = 0;
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<int64_t> attempts;
        std::optional<std::string> playtime;
        std::optional<std::string> video;
        int64_t gsvAddedDate = 0;
        std::optional<int32_t> enjoymentRating;
        std::optional<int32_t> worstFail;
        int32_t completionType = 0;
        std::optional<double> bestTime;
        std::optional<std::string> source;
        bool valid = true;
    };

    // fields marked full are only present when the request was not minimal
    struct UserSearchResult {
        int64_t id = 0;
        std::string username;
        std::optional<std::string> profilePicture;
        std::optional<IconSet> iconSet;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        std::optional<std::string> registeredOn;
        double points = 0;
        double pointsPlatformer = 0;
        DifficultyCounts classic;
        DifficultyCounts platformer;
        uint64_t stars = 0;
        uint64_t moons = 0;
        uint64_t diamonds = 0;
        uint64_t creatorPoints = 0;
        std::optional<uint64_t> secretCoins;
        std::optional<uint64_t> userCoins;
        uint64_t dailies = 0;
        uint64_t weeklyDemons = 0;
        uint64_t gauntlets = 0;
        uint64_t gauntletDemons = 0;
        std::vector<UserSearchCompletion> completions;

        // full
        std::optional<std::string> discordID;
        std::optional<bool> registered;
        std::optional<std::string> refreshedOn;
        std::optional<int64_t> gdAccID;
        std::optional<int64_t> pointercrateAccID;
        std::optional<std::string> aredlUUID;
        std::optional<std::string> pemonlistUUID;
        std::optional<std::string> bio;
        std::optional<std::string> youtube;
        std::optional<std::string> twitch;
        std::optional<std::string> tiktok;
        std::optional<std::string> instagram;
        std::optional<std::string> x;
        std::optional<std::string> discordServer;
        std::optional<std::string> accentColor;
        std::optional<Device> device;
        std::optional<int64_t> locationID;
        std::optional<int64_t> locationID_2;
        std::optional<int64_t> subdivisionID;
        std::optional<int64_t> playerID;
        std::optional<std::vector<int32_t>> ranks;
        std::optional<int32_t> rankLevel;
    };

    struct UserSearchPagination {
        uint32_t page = 1;
        uint32_t limit = 50;
        uint64_t total = 0;
        uint64_t totalPages = 0;
    };

    struct UserSearchPage {
        std::vector<UserSearchResult> data;
        UserSearchPagination pagination;
    };
}

GSV_JSON_TYPE(gsv::model::AccountInfo);
GSV_JSON_TYPE(gsv::model::LinkedAccounts);
GSV_JSON_TYPE(gsv::model::LinkResult);
GSV_JSON_TYPE(gsv::model::MessageResponse);
GSV_JSON_TYPE(gsv::model::ActionResult);
GSV_JSON_TYPE(gsv::model::StatusMessage);
GSV_JSON_TYPE(gsv::model::PrivateProfile);
GSV_JSON_TYPE(gsv::model::ProfileUpdateResult);
GSV_JSON_TYPE(gsv::model::PermissionLevelResult);
GSV_JSON_TYPE(gsv::model::UserSearchPage);

GSV_JSON_BODY(gsv::model::UnlinkRequest);
GSV_JSON_BODY(gsv::model::UpdateProfileRequest);
GSV_JSON_BODY(gsv::model::UpdateSettingsRequest);
GSV_JSON_BODY(gsv::model::UserSearchRequest);
