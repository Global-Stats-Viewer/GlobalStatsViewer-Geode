#pragma once

#include "Common.hpp"
#include "GD.hpp"
#include "Geolocation.hpp"

namespace gsv::model {
    enum class IdType : uint8_t {
        GSV,
        GD,
        Discord,
        AREDL,
        Pemonlist,
        Pointercrate,
    };

    template <>
    struct StrEnum<IdType> {
        static constexpr std::array<std::pair<std::string_view, IdType>, 6> values{{
            {"gsv", IdType::GSV},
            {"gd", IdType::GD},
            {"discord", IdType::Discord},
            {"aredl", IdType::AREDL},
            {"pemonlist", IdType::Pemonlist},
            {"pointercrate", IdType::Pointercrate},
        }};
    };

    struct ProfileID {
        std::string id;
        IdType type = IdType::GSV;

        static ProfileID gsv(int64_t id);
        static ProfileID gd(int64_t accountID);
    };

    struct ProfileInfo {
        int64_t id = 0;
        std::optional<std::string> discordID;
        std::string username;
        bool registered = false;
        std::optional<std::string> registeredOn;
        int32_t banLevel = 0;
        std::optional<int64_t> gdAccountID;
        std::optional<int64_t> pointercrateID;
        std::optional<std::string> aredlUUID;
        std::optional<std::string> pemonlistUUID;
        uint32_t permissionLevel = 0;
        std::optional<std::string> profilePicture;
        std::optional<std::string> youtube;
        std::optional<std::string> twitch;
        std::optional<std::string> instagram;
        std::optional<std::string> x;
        std::optional<std::string> tiktok;
        std::optional<std::string> discordServer;
        std::optional<std::string> accentColor;
        std::optional<int64_t> countryID;
        std::optional<int64_t> countryID2;
        std::optional<int64_t> subdivisionID;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        std::optional<int64_t> favoriteClassic;
        std::optional<int64_t> favoritePlatformer;
        std::vector<int32_t> badges;
        std::optional<int64_t> hardestClassic;
        std::optional<int64_t> hardestPlatformer;
        int32_t rankLevel = 0;
        std::optional<std::string> bio;
        std::vector<int32_t> achievements;
        int32_t supporterLevel = 0;
        bool watchdogWhitelisted = false;
        std::optional<std::string> device;
        std::optional<std::vector<int32_t>> iconSetRaw;
    };

    struct ProfileLocation {
        std::optional<Country> country;
        std::optional<Country> country2;
        std::optional<Subdivision> subdivision;
    };

    struct ProfileHeader {
        ProfileInfo info;
        std::optional<IconSet> icons;
        ProfileLocation location;
    };

    struct ProfileStats {
        DifficultyCounts classic;
        DifficultyCounts platformer;
        GDStatCounts gd;
        double points = 0;
        double pointsPlatformer = 0;
        std::optional<int64_t> hardestClassic;
        std::optional<int64_t> hardestPlatformer;
        std::optional<Difficulty> hardestClassicDifficulty;
        std::optional<Difficulty> hardestPlatformerDifficulty;
        std::optional<uint64_t> totalDemons;
    };

    struct ProfileLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<Difficulty> difficulty;
        double points = 0;
        std::optional<Rating> rating;
    };

    struct ProfileRanks {
        std::optional<uint64_t> classic;
        std::optional<uint64_t> platformer;
        std::optional<uint64_t> creator;
        std::optional<uint64_t> classicRegistered;
        std::optional<uint64_t> platformerRegistered;
        std::optional<uint64_t> creatorRegistered;
    };

    struct ProfileOverview {
        ProfileStats stats;
        std::map<int64_t, ProfileLevel> levels;
        ProfileRanks ranks;
    };

    struct ProfileCompletionsSummary {
        DifficultyCounts player;
        DifficultyCounts total;
        GamemodeFilter gamemode = GamemodeFilter::Overall;
    };

    struct ProfileCompletionsQuery {
        GamemodeFilter gamemode = GamemodeFilter::Overall;
        uint32_t page = 1;
        std::optional<Difficulty> difficulty;
        std::optional<std::string> search;
    };

    struct ProfileCompletion {
        int64_t id = 0;
        int64_t levelID = 0;
        std::optional<Gamemode> gamemode;
        std::optional<Difficulty> difficulty;
        double points = 0;
        std::optional<std::string> levelName;
        std::optional<int32_t> aredlPlacement;
        std::optional<int32_t> pemonlistPlacement;
        std::optional<double> gddlTier;
        std::optional<Rating> rating;
        std::optional<int64_t> attempts;
        std::optional<int32_t> worstFail;
        std::optional<int32_t> enjoymentRating;
        std::optional<std::string> video;
        std::optional<std::string> notes;
    };

    struct ProfileCompletionsPage {
        std::vector<ProfileCompletion> completions;
        uint64_t total = 0;
        uint32_t perPage = 0;
        GamemodeFilter gamemode = GamemodeFilter::Overall;
        std::optional<Difficulty> difficulty;
        uint32_t page = 1;
    };

    struct CreatedCounts {
        DifficultyCounts rate;
        DifficultyCounts feature;
        DifficultyCounts epic;
        DifficultyCounts legendary;
        DifficultyCounts mythic;
        DifficultyCounts allRatings;
    };

    struct ProfileCreatedSummary {
        CreatedCounts player;
        CreatedCounts total;
        uint64_t playerTotal = 0;
        GamemodeFilter gamemode = GamemodeFilter::Overall;
    };

    struct ProfileCreatedQuery {
        GamemodeFilter gamemode = GamemodeFilter::Overall;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<std::string> search;
    };

    struct CreatedLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<Rating> rating;
        std::optional<Difficulty> difficulty;
    };

    struct ProfileCreatedLevels {
        std::vector<CreatedLevel> levels;
    };

    struct CompareInfo {
        int64_t id = 0;
        std::string username;
        std::optional<int64_t> levelThumbnail;
        std::optional<std::string> profilePicture;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        std::optional<int64_t> favoriteClassic;
        std::optional<int64_t> favoritePlatformer;
        std::optional<IconSet> iconSet;
    };

    struct CompareStats {
        DifficultyCounts counts;
        GDStatCounts gd;
        double points = 0;
        double pointsPlatformer = 0;
        std::optional<int64_t> hardestClassic;
        std::optional<int64_t> hardestPlatformer;
        std::optional<Difficulty> hardestClassicDifficulty;
        std::optional<Difficulty> hardestPlatformerDifficulty;
    };

    struct CompareLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<Gamemode> gamemode;
        double points = 0;
    };

    struct CompareHardest {
        double points = 0;
        std::optional<Difficulty> difficulty;
        std::optional<CompareLevel> level;
    };

    struct ComparePlayer {
        CompareInfo info;
        CompareStats stats;
        CompareHardest hardestClassic;
        CompareHardest hardestPlatformer;
    };

    struct ProfileComparison {
        ComparePlayer player1;
        ComparePlayer player2;
    };

    struct ProfileOpinionsQuery {
        Gamemode gamemode = Gamemode::Classic;
        uint32_t page = 1;
        std::optional<Difficulty> difficulty;
        std::optional<std::string> search;
    };

    struct CustomDemonlistEntry {
        int64_t id = 0;
        int64_t levelID = 0;
        std::optional<Gamemode> gamemode;
        std::optional<Difficulty> difficulty;
        double points = 0;
        std::optional<std::string> levelName;
        std::optional<int32_t> aredlPlacement;
        std::optional<int32_t> pemonlistPlacement;
        std::optional<double> gddlTier;
        std::optional<Rating> rating;
        int64_t customPosition = 0;
        std::optional<int32_t> sheetOpinion;
        std::optional<int32_t> gddlOpinion;
    };

    struct ProfileOpinionsPage {
        std::vector<CustomDemonlistEntry> entries;
        uint64_t total = 0;
        uint32_t perPage = 0;
        bool inBetweenTiers = false;
        GamemodeFilter gamemode = GamemodeFilter::Classic;
        std::optional<Difficulty> difficulty;
        uint32_t page = 1;
    };

    enum class HistorySource : uint8_t {
        GD,
        UL,
        Unknown,
    };

    template <>
    struct StrEnum<HistorySource> {
        static constexpr std::array<std::pair<std::string_view, HistorySource>, 2> values{{
            {"gd", HistorySource::GD},
            {"ul", HistorySource::UL},
        }};
        static constexpr auto fallback = HistorySource::Unknown;
    };

    enum class HistoryReason : uint8_t {
        Banned,
        NoGDAccount,
        NoGSVAccount,
        LeaderboardBanned,
        Unknown,
    };

    template <>
    struct StrEnum<HistoryReason> {
        static constexpr std::array<std::pair<std::string_view, HistoryReason>, 4> values{{
            {"banned", HistoryReason::Banned},
            {"no_gd_account", HistoryReason::NoGDAccount},
            {"no_gsv_account", HistoryReason::NoGSVAccount},
            {"leaderboard_banned", HistoryReason::LeaderboardBanned},
        }};
        static constexpr auto fallback = HistoryReason::Unknown;
    };

    struct ProfileHistoryQuery {
        std::vector<std::string> stats;
        std::optional<int64_t> from;
        std::optional<int64_t> to;
    };

    struct GDHistoryPoint {
        int64_t recordedAt = 0;
        int64_t lastSeenAt = 0;
        HistorySource source = HistorySource::GD;
#define GSV_X(field, key) std::optional<int64_t> field;
        GSV_GD_STATS(GSV_X)
#undef GSV_X
        std::optional<int64_t> globalRank;
    };

    struct GSVHistoryPoint {
        int64_t recordedAt = 0;
        int64_t lastSeenAt = 0;
        std::optional<double> points;
        std::optional<double> pointsPlatformer;
        std::optional<uint64_t> rankClassic;
        std::optional<uint64_t> rankPlatformer;
        std::optional<uint64_t> rankCreator;
        std::optional<uint64_t> rankClassicRegistered;
        std::optional<uint64_t> rankPlatformerRegistered;
        std::optional<uint64_t> rankCreatorRegistered;
    };

    struct ProfileHistory {
        std::vector<GDHistoryPoint> gd;
        std::vector<GSVHistoryPoint> gsv;
        std::optional<HistoryReason> gdReason;
        std::optional<HistoryReason> gsvReason;
    };

    struct QuickSearchPlayer {
        int64_t id = 0;
        std::string username;
        bool registered = false;
        std::optional<std::string> profilePicture;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
        std::optional<IconSet> iconSet;
    };
}

GSV_JSON_TYPE(gsv::model::ProfileInfo);
GSV_JSON_TYPE(gsv::model::ProfileLocation);
GSV_JSON_TYPE(gsv::model::ProfileHeader);
GSV_JSON_TYPE(gsv::model::ProfileStats);
GSV_JSON_TYPE(gsv::model::ProfileLevel);
GSV_JSON_TYPE(gsv::model::ProfileRanks);
GSV_JSON_TYPE(gsv::model::ProfileOverview);
GSV_JSON_TYPE(gsv::model::ProfileCompletionsSummary);
GSV_JSON_TYPE(gsv::model::ProfileCompletion);
GSV_JSON_TYPE(gsv::model::ProfileCompletionsPage);
GSV_JSON_TYPE(gsv::model::CreatedCounts);
GSV_JSON_TYPE(gsv::model::ProfileCreatedSummary);
GSV_JSON_TYPE(gsv::model::CreatedLevel);
GSV_JSON_TYPE(gsv::model::ProfileCreatedLevels);
GSV_JSON_TYPE(gsv::model::CompareInfo);
GSV_JSON_TYPE(gsv::model::CompareStats);
GSV_JSON_TYPE(gsv::model::CompareLevel);
GSV_JSON_TYPE(gsv::model::CompareHardest);
GSV_JSON_TYPE(gsv::model::ComparePlayer);
GSV_JSON_TYPE(gsv::model::ProfileComparison);
GSV_JSON_TYPE(gsv::model::CustomDemonlistEntry);
GSV_JSON_TYPE(gsv::model::ProfileOpinionsPage);
GSV_JSON_TYPE(gsv::model::GDHistoryPoint);
GSV_JSON_TYPE(gsv::model::GSVHistoryPoint);
GSV_JSON_TYPE(gsv::model::ProfileHistory);
GSV_JSON_TYPE(gsv::model::QuickSearchPlayer);
