#pragma once

#include "Common.hpp"

namespace gsv::model {
    enum class LevelDifficultyFilter : uint8_t {
        Auto,
        Easy,
        Normal,
        Hard,
        Harder,
        Insane,
        EasyDemon,
        MediumDemon,
        HardDemon,
        InsaneDemon,
        ExtremeDemon,
        AnyDemon,
    };

    template <>
    struct StrEnum<LevelDifficultyFilter> {
        static constexpr std::array<std::pair<std::string_view, LevelDifficultyFilter>, 12> values{{
            {"auto", LevelDifficultyFilter::Auto},
            {"easy", LevelDifficultyFilter::Easy},
            {"normal", LevelDifficultyFilter::Normal},
            {"hard", LevelDifficultyFilter::Hard},
            {"harder", LevelDifficultyFilter::Harder},
            {"insane", LevelDifficultyFilter::Insane},
            {"easy_demon", LevelDifficultyFilter::EasyDemon},
            {"medium_demon", LevelDifficultyFilter::MediumDemon},
            {"hard_demon", LevelDifficultyFilter::HardDemon},
            {"insane_demon", LevelDifficultyFilter::InsaneDemon},
            {"extreme_demon", LevelDifficultyFilter::ExtremeDemon},
            {"demon", LevelDifficultyFilter::AnyDemon},
        }};
    };

    enum class LevelSpecial : uint8_t {
        Daily,
        Weekly,
        Event,
        Gauntlet,
        MapPack,
    };

    template <>
    struct StrEnum<LevelSpecial> {
        static constexpr std::array<std::pair<std::string_view, LevelSpecial>, 5> values{{
            {"daily", LevelSpecial::Daily},
            {"weekly", LevelSpecial::Weekly},
            {"event", LevelSpecial::Event},
            {"gauntlet", LevelSpecial::Gauntlet},
            {"map_pack", LevelSpecial::MapPack},
        }};
    };

    enum class LevelLengthCategory : uint8_t {
        Tiny = 0,
        Short = 1,
        Medium = 2,
        Long = 3,
        XL = 4,
        Platformer = 5,
    };

    enum class LevelSort : uint8_t {
        LevelID,
        LevelName,
        Reward,
        Difficulty,
        Downloads,
        Likes,
        Dislikes,
        Rating,
        Gamemode,
        Duration,
        ObjectCount,
        GameVersion,
        Coins,
        DailyID,
        RatingDate,
        AREDLPlacement,
        SheetTier,
        GDDLTier,
        PemonlistPlacement,
        Points,
    };

    template <>
    struct StrEnum<LevelSort> {
        static constexpr std::array<std::pair<std::string_view, LevelSort>, 20> values{{
            {"level_id", LevelSort::LevelID},
            {"level_name", LevelSort::LevelName},
            {"reward", LevelSort::Reward},
            {"difficulty", LevelSort::Difficulty},
            {"downloads", LevelSort::Downloads},
            {"likes", LevelSort::Likes},
            {"dislikes", LevelSort::Dislikes},
            {"rating", LevelSort::Rating},
            {"gamemode", LevelSort::Gamemode},
            {"duration", LevelSort::Duration},
            {"object_count", LevelSort::ObjectCount},
            {"game_version", LevelSort::GameVersion},
            {"coins", LevelSort::Coins},
            {"daily_id", LevelSort::DailyID},
            {"rating_date", LevelSort::RatingDate},
            {"aredl_placement", LevelSort::AREDLPlacement},
            {"sheet_tier", LevelSort::SheetTier},
            {"gddl_tier", LevelSort::GDDLTier},
            {"pemonlist_placement", LevelSort::PemonlistPlacement},
            {"points", LevelSort::Points},
        }};
    };

    enum class SortOrder : uint8_t {
        Ascending,
        Descending,
    };

    template <>
    struct StrEnum<SortOrder> {
        static constexpr std::array<std::pair<std::string_view, SortOrder>, 2> values{{
            {"asc", SortOrder::Ascending},
            {"desc", SortOrder::Descending},
        }};
    };

    struct IntRange {
        std::optional<int64_t> min;
        std::optional<int64_t> max;
    };

    struct LevelsQuery {
        std::optional<std::string> search;
        std::optional<Gamemode> gamemode;
        std::optional<Rating> rating;
        std::optional<LevelDifficultyFilter> difficulty;
        std::optional<LevelSpecial> special;
        std::optional<bool> hasShowcase;
        std::optional<bool> onList;
        std::vector<LevelLengthCategory> length;
        IntRange reward;
        IntRange gameVersion;
        IntRange objectCount;
        IntRange downloads;
        IntRange likes;
        IntRange dislikes;
        std::optional<bool> coinsVerified;
        std::vector<int64_t> coins;
        std::optional<std::string> ratingDateFrom;
        std::optional<std::string> ratingDateTo;
        std::vector<int64_t> sheetTiers;
        std::vector<int64_t> gddlTiers;
        std::vector<int64_t> rewardNeq;
        std::vector<int64_t> gameVersionNeq;
        std::vector<int64_t> objectCountNeq;
        std::vector<int64_t> downloadsNeq;
        std::vector<int64_t> likesNeq;
        std::vector<int64_t> dislikesNeq;
        std::vector<LevelLengthCategory> lengthEq;
        std::vector<LevelLengthCategory> lengthNeq;
        std::vector<int64_t> sheetTiersNeq;
        std::vector<int64_t> gddlTiersNeq;
        std::vector<int64_t> coinsNeq;
        std::optional<bool> completed;
        std::optional<bool> showDeleted;
        std::optional<LevelSort> sortBy;
        std::optional<SortOrder> sortOrder;
        std::optional<uint32_t> limit;
        std::optional<uint32_t> offset;
    };

    struct RandomLevelQuery {
        std::optional<int32_t> gddlTier;
        std::optional<Gamemode> gamemode;
        std::optional<Difficulty> difficulty;
        std::optional<bool> twoPlayer;
        std::optional<bool> rated;
        std::optional<uint32_t> count;
        std::optional<int32_t> reward;
        std::optional<Difficulty> difficultyMin;
        std::optional<Difficulty> difficultyMax;
        std::optional<int32_t> gddlMin;
        std::optional<int32_t> gddlMax;
    };

    struct LevelCreator {
        std::optional<int64_t> userID;
        std::string name;
        std::optional<int64_t> accountID;
    };

    struct LevelGamemode {
        std::optional<Gamemode> value;
        std::string label;
    };

    struct LevelRating {
        std::optional<Rating> value;
        std::string label;
    };

    struct LevelLength {
        int64_t seconds = 0;
        std::string display;
    };

    struct LevelGameVersion {
        std::optional<double> raw;
        std::optional<std::string> display;
    };

    struct LevelStats {
        std::optional<int64_t> objectCount;
        std::optional<int64_t> downloads;
        std::optional<int64_t> likes;
        std::optional<int64_t> dislikes;
    };

    struct LevelListPlacement {
        std::string name;
        double value = 0;
        std::string label;
        std::optional<std::string> url;
    };

    struct LevelFeatureFlag {
        bool active = false;
        std::optional<std::string> label;
    };

    struct LevelAdditionalInfo {
        LevelFeatureFlag dailyLevel;
        LevelFeatureFlag weeklyDemon;
        LevelFeatureFlag eventLevel;
        std::optional<matjson::Value> mapPack;
        std::optional<matjson::Value> gauntlet;
        std::vector<LevelListPlacement> lists;
        std::optional<bool> coinsVerified;
        std::optional<int32_t> coins;
        bool exists = true;
    };

    struct LevelSummary {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        LevelCreator creator;
        LevelGamemode gamemode;
        LevelRating rating;
        std::optional<Difficulty> difficulty;
        std::optional<int32_t> reward;
        double points = 0;
        std::optional<std::string> description;
        std::optional<LevelLength> length;
        LevelGameVersion gameVersion;
        std::optional<std::string> ratingDate;
        LevelStats stats;
        bool hasShowcase = false;
        bool onList = false;
        bool completed = false;
        bool exists = true;
        std::vector<std::string> tags;
        LevelAdditionalInfo additionalInfo;
    };

    struct LevelsPage {
        uint64_t total = 0;
        std::vector<LevelSummary> levels;
    };

    struct LevelSong {
        std::optional<int64_t> songID;
        std::optional<std::string> songName;
        std::optional<std::string> songCreator;
        bool official = false;
        std::optional<int64_t> ngSongID;
        std::optional<std::string> video;
    };

    struct LevelDetail {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        LevelCreator creator;
        std::optional<std::string> description;
        std::optional<LevelLength> length;
        LevelGamemode gamemode;
        LevelRating rating;
        std::optional<Difficulty> difficulty;
        std::optional<int32_t> reward;
        std::optional<std::string> ratingDate;
        std::optional<std::string> ratedOn;
        LevelGameVersion gameVersion;
        std::optional<std::string> showcaseURL;
        LevelStats stats;
        std::optional<int64_t> dailyID;
        std::vector<LevelSong> songs;
        LevelAdditionalInfo additionalInfo;
        bool hasShowcase = false;
    };

    struct LevelCompletionUser {
        int64_t id = 0;
        std::string username;
        std::optional<std::string> profilePicture;
        std::optional<std::string> discordAvatarDeco;
        std::optional<int32_t> avatarDecoID;
    };

    struct LevelCompletion {
        int64_t id = 0;
        std::optional<int64_t> attempts;
        std::optional<std::string> date;
        std::optional<std::string> source;
        std::optional<std::string> video;
        LevelCompletionUser user;
    };

    struct LevelCompletionsPage {
        uint64_t total = 0;
        std::vector<LevelCompletion> completions;
    };

    struct LevelEnjoyment {
        std::optional<double> average;
        uint64_t total = 0;
    };

    struct LevelsEnjoyment {
        std::map<int64_t, LevelEnjoyment> levels;
    };

    struct RandomLevel {
        int64_t levelID = 0;
        std::optional<std::string> levelName;
        LevelCreator creator;
        std::vector<int64_t> songIDs;
        std::optional<int32_t> coins;
        std::optional<bool> coinsVerified;
        std::optional<std::string> video;
        std::optional<int64_t> ratingDate;
        LevelGamemode gamemode;
        LevelRating rating;
        Difficulty difficulty = Difficulty::NA;
        int32_t difficultyFace = 0;
        std::optional<LevelLength> length;
        LevelGameVersion gameVersion;
        bool hasShowcase = false;
        bool onList = false;
        std::vector<LevelListPlacement> lists;
        std::optional<bool> twoPlayer;
        bool exists = true;
        std::vector<std::string> tags;
    };

    struct RandomLevels {
        std::vector<RandomLevel> levels;
    };

    struct SheetTier {
        int32_t id = 0;
        std::string name;
        std::string color;
        std::optional<std::vector<int32_t>> gameDifficulty;
        std::optional<int32_t> projectedDifficulty;
        std::optional<std::vector<int32_t>> relativeGDDLTier;
    };

    struct PlatDiffchartTier {
        int32_t id = 0;
        std::string name;
        std::string color;
        std::optional<std::vector<int32_t>> gdDifficulty;
        std::optional<std::vector<int32_t>> relativeSheetTier;
    };

    struct SheetTiers {
        std::vector<SheetTier> sheetTiers;
        std::vector<PlatDiffchartTier> platDiffchartTiers;
    };
}

GSV_JSON_TYPE(gsv::model::LevelCreator);
GSV_JSON_TYPE(gsv::model::LevelGamemode);
GSV_JSON_TYPE(gsv::model::LevelRating);
GSV_JSON_TYPE(gsv::model::LevelLength);
GSV_JSON_TYPE(gsv::model::LevelGameVersion);
GSV_JSON_TYPE(gsv::model::LevelStats);
GSV_JSON_TYPE(gsv::model::LevelListPlacement);
GSV_JSON_TYPE(gsv::model::LevelFeatureFlag);
GSV_JSON_TYPE(gsv::model::LevelAdditionalInfo);
GSV_JSON_TYPE(gsv::model::LevelSummary);
GSV_JSON_TYPE(gsv::model::LevelsPage);
GSV_JSON_TYPE(gsv::model::LevelSong);
GSV_JSON_TYPE(gsv::model::LevelDetail);
GSV_JSON_TYPE(gsv::model::LevelCompletionUser);
GSV_JSON_TYPE(gsv::model::LevelCompletion);
GSV_JSON_TYPE(gsv::model::LevelCompletionsPage);
GSV_JSON_TYPE(gsv::model::LevelEnjoyment);
GSV_JSON_TYPE(gsv::model::LevelsEnjoyment);
GSV_JSON_TYPE(gsv::model::RandomLevel);
GSV_JSON_TYPE(gsv::model::RandomLevels);
GSV_JSON_TYPE(gsv::model::SheetTier);
GSV_JSON_TYPE(gsv::model::PlatDiffchartTier);
GSV_JSON_TYPE(gsv::model::SheetTiers);
