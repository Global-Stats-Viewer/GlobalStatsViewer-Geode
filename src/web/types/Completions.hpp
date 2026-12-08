#pragma once

#include "Common.hpp"
#include "Levels.hpp"

#include <map>

namespace gsv::model {
    struct StatCounts {
        DifficultyCounts classic;
        DifficultyCounts platformer;
        GDStatCounts gd;
    };

    struct GamemodeDifficultyCounts {
        DifficultyCounts classic;
        DifficultyCounts platformer;
    };

    struct AccountOverview {
        StatCounts stats;
        double points = 0;
        double pointsPlatformer = 0;
        std::optional<int64_t> gdAccID;
        std::optional<int64_t> hardestClassic;
        std::optional<int64_t> hardestPlatformer;
        std::optional<uint64_t> globalRankClassic;
        std::optional<uint64_t> globalRankPlatformer;
        std::optional<uint64_t> globalRankCreator;
    };

    struct OverviewCompletion {
        int64_t id = 0;
        int64_t levelID = 0;
        int64_t gsvAddedDate = 0;
        std::optional<std::string> levelName;
        std::optional<Gamemode> gamemode;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<int32_t> aredlPlacement;
        std::optional<double> gddlTier;
        std::optional<int32_t> pemonlistPlacement;
        double points = 0;
    };

    struct OverviewLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<Gamemode> gamemode;
        double points = 0;
        std::optional<double> gddlTier;
        std::optional<int32_t> pemonlistPlacement;
        std::optional<int32_t> aredlPlacement;
    };

    struct RatedLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        std::optional<Gamemode> gamemode;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<int32_t> aredlPlacement;
        std::optional<int32_t> sheetTier;
        std::optional<double> gddlTier;
        std::optional<int32_t> pemonlistPlacement;
    };

    struct OverviewAdditionalData {
        uint64_t totalUsers = 0;
        std::optional<OverviewLevel> hardestClassic;
        std::optional<OverviewLevel> hardestPlatformer;
    };

    struct RatedSpread {
        uint64_t rate = 0;
        uint64_t feature = 0;
        uint64_t epic = 0;
        uint64_t legendary = 0;
        uint64_t mythic = 0;
    };

    struct CompletionsOverview {
        AccountOverview accountOverview;
        std::vector<OverviewCompletion> completions;
        OverviewAdditionalData additionalData;
        std::vector<RatedLevel> ratedLevels;
        std::optional<RatedLevel> mostRecentRate;
        RatedSpread ratedSpread;
    };

    struct ManagedCompletion {
        bool valid = true;
        int64_t id = 0;
        int64_t levelID = 0;
        bool mobile = false;
        bool verification = false;
        std::optional<std::string> video;
        int64_t gsvAddedDate = 0;
        std::optional<std::string> notes;
        std::optional<int32_t> enjoymentRating;
        std::optional<int32_t> worstFail;
        std::optional<int64_t> attempts;
        std::optional<int32_t> gdOpinion;
        std::optional<int64_t> placementOpinion;
        std::optional<int32_t> sheetOpinion;
        std::optional<int32_t> platDiffchartOpinion;
        std::optional<int32_t> gddlOpinion;
        std::optional<double> bestTime;
        std::optional<std::string> source;
        std::optional<int64_t> customPosition;
        std::optional<std::string> levelName;
        std::optional<Difficulty> difficulty;
        std::optional<Rating> rating;
        std::optional<Gamemode> gamemode;
        std::optional<int32_t> aredlPlacement;
        std::optional<int32_t> sheetTier;
        std::optional<double> gddlTier;
        std::optional<int32_t> pemonlistPlacement;
        double points = 0;
    };

    struct ManagePlayerData {
        std::optional<std::string> refreshedOn;
        std::optional<int64_t> gdAccID;
        std::optional<int64_t> pointercrateAccID;
        std::optional<std::string> aredlUUID;
        std::optional<std::string> pemonlistUUID;
    };

    struct ManageData {
        std::vector<ManagedCompletion> completions;
        ManagePlayerData playerData;
        std::optional<ManagedCompletion> favoriteLevel;
        std::optional<ManagedCompletion> personalHardest;
        uint64_t classicLevels = 0;
        uint64_t platformerLevels = 0;
        GamemodeDifficultyCounts difficultySpread;
        GamemodeDifficultyCounts completionsDifficultySpread;
    };

    enum class PlacementList : uint8_t {
        AREDL,
        Pemonlist,
        Sheet,
        GDDL,
        Unknown,
    };

    template <>
    struct StrEnum<PlacementList> {
        static constexpr std::array<std::pair<std::string_view, PlacementList>, 4> values{{
            {"aredl", PlacementList::AREDL},
            {"pemonlist", PlacementList::Pemonlist},
            {"sheet", PlacementList::Sheet},
            {"gddl", PlacementList::GDDL},
        }};
        static constexpr auto fallback = PlacementList::Unknown;
    };

    struct PrivateCompletion {
        int64_t id = 0;
        int64_t levelID = 0;
        std::optional<Difficulty> difficulty;
        std::optional<std::string> name;
        std::optional<double> position;
        std::optional<PlacementList> listID;
        int64_t completionID = 0;
        GamemodeFilter levelType = GamemodeFilter::Classic;
        std::string thumbnailCard;
    };

    struct PrivateCompletions {
        std::vector<PrivateCompletion> content;
    };

    // every field is written; std::nullopt clears it
    struct CompletionUpdate {
        int64_t id = 0;
        std::optional<int64_t> attempts;
        std::optional<int32_t> worstFail;
        std::optional<double> enjoymentRating;
        std::optional<std::string> notes;
    };

    struct UpdateCompletionsRequest {
        std::vector<CompletionUpdate> completions;
    };

    struct UpdateCompletionsContent {
        std::string message;
        std::vector<CompletionUpdate> data;
    };

    struct UpdateCompletionsResult {
        bool success = false;
        UpdateCompletionsContent content;
    };

    struct CompletionRef {
        int64_t id = 0;
    };

    struct PlacedCompletion {
        int64_t id = 0;
        std::optional<int32_t> gddlOpinion;
        std::optional<int32_t> sheetOpinion;
    };

    // placed is in order: index 0 gets custom position 1; notPlaced completions lose their position and opinions
    struct CustomPositions {
        std::vector<CompletionRef> notPlaced;
        std::vector<PlacedCompletion> placed;
    };

    struct UpdateCustomPositionsRequest {
        CustomPositions classic;
        CustomPositions platformer;
    };

    struct DiffOpinion {
        int64_t levelID = 0;
        std::optional<int32_t> gddl;
        std::optional<int32_t> sheet;
    };

    // each list hardest first; opinions must not get harder further down the list
    struct UpdateDiffOpinionsRequest {
        std::vector<DiffOpinion> classic;
        std::vector<DiffOpinion> platformer;
    };

    // save file level entry; unset fields are left out
    struct SaveFileLevel {
        int64_t id = 0;
        std::optional<int32_t> percentage;
        std::optional<bool> leaderboardValid;
        std::optional<bool> completed;
        std::optional<int64_t> attempts;
        std::optional<int32_t> worstFail;
    };

    struct ImportCompletionsRequest {
        int64_t accountID = 0;
        std::vector<SaveFileLevel> onlineLevels;
        std::vector<SaveFileLevel> officialLevels;
        std::map<int64_t, int32_t> officialLevelProgress;
        std::map<int64_t, int64_t> dailyStars;
        std::map<int64_t, int32_t> dailyProgress;
        std::map<int64_t, int32_t> gauntletProgress2;
    };

    struct ImportCompletionsResult {
        std::string message;
        bool success = false;
    };

    enum class SpreadsheetSort : uint8_t {
        Name,
        Difficulty,
        Attempts,
        Date,
        Position,
        Enjoyment,
        Rating,
    };

    template <>
    struct StrEnum<SpreadsheetSort> {
        static constexpr std::array<std::pair<std::string_view, SpreadsheetSort>, 7> values{{
            {"name", SpreadsheetSort::Name},
            {"difficulty", SpreadsheetSort::Difficulty},
            {"attempts", SpreadsheetSort::Attempts},
            {"date", SpreadsheetSort::Date},
            {"position", SpreadsheetSort::Position},
            {"enjoyment", SpreadsheetSort::Enjoyment},
            {"rating", SpreadsheetSort::Rating},
        }};
    };

    // empty filters include everything
    struct SpreadsheetRequest {
        SpreadsheetSort sortBy = SpreadsheetSort::Name;
        SortOrder sortOrder = SortOrder::Ascending;
        std::vector<Difficulty> difficulties;
        std::vector<Gamemode> gamemodes;
    };

    struct UpdateCompletionValidRequest {
        int64_t completionID = 0;
        bool valid = true;
    };

    enum class RefreshState : int8_t {
        Skipped = -1,
        Failed = 0,
        Succeeded = 1,
    };

    struct RefreshIssue {
        RefreshState success = RefreshState::Skipped;
        std::optional<std::string> reason;
    };

    struct RefreshIssues {
        RefreshIssue aredl;
        RefreshIssue arepl;
        RefreshIssue pointercrate;
        RefreshIssue pemonlist;
        std::optional<RefreshIssue> gd;
    };

    struct RefreshPoints {
        double classic = 0;
        double platformer = 0;
    };

    // empty when the account could not be refreshed (e.g. banned)
    struct RefreshData {
        std::optional<StatCounts> gdStats;
        std::optional<RefreshIssues> issues;
        std::optional<RefreshPoints> points;
    };

    struct RefreshResult {
        bool success = false;
        RefreshData data;
    };
}

GSV_JSON_TYPE(gsv::model::CompletionsOverview);
GSV_JSON_TYPE(gsv::model::ManageData);
GSV_JSON_TYPE(gsv::model::PrivateCompletions);
GSV_JSON_TYPE(gsv::model::UpdateCompletionsResult);
GSV_JSON_TYPE(gsv::model::ImportCompletionsResult);
GSV_JSON_TYPE(gsv::model::RefreshResult);

GSV_JSON_BODY(gsv::model::UpdateCompletionsRequest);
GSV_JSON_BODY(gsv::model::UpdateCustomPositionsRequest);
GSV_JSON_BODY(gsv::model::UpdateDiffOpinionsRequest);
GSV_JSON_BODY(gsv::model::ImportCompletionsRequest);
GSV_JSON_BODY(gsv::model::SpreadsheetRequest);
GSV_JSON_BODY(gsv::model::UpdateCompletionValidRequest);
