#pragma once

#include "Common.hpp"

#define GSV_GD_STATS(X)                                          \
    X(flags, "flags")                                            \
    X(stars, "stars")                                            \
    X(diamonds, "diamonds")                                      \
    X(secretCoins, "scoins")                                     \
    X(userCoins, "ucoins")                                       \
    X(demons, "demons")                                          \
    X(creatorPoints, "cp")                                       \
    X(moons, "moons")                                            \
    X(easyDemonsClassic, "demonsEasyClassic")                    \
    X(mediumDemonsClassic, "demonsMediumClassic")                \
    X(hardDemonsClassic, "demonsHardClassic")                    \
    X(insaneDemonsClassic, "demonsInsaneClassic")                \
    X(extremeDemonsClassic, "demonsExtremeClassic")              \
    X(easyDemonsPlatformer, "demonsEasyPlatformer")              \
    X(mediumDemonsPlatformer, "demonsMediumPlatformer")          \
    X(hardDemonsPlatformer, "demonsHardPlatformer")              \
    X(insaneDemonsPlatformer, "demonsInsanePlatformer")          \
    X(extremeDemonsPlatformer, "demonsExtremePlatformer")        \
    X(weeklyDemons, "demonsWeekly")                              \
    X(gauntletDemons, "demonsGauntlet")                          \
    X(autosClassic, "autosClassic")                              \
    X(easiesClassic, "easiesClassic")                            \
    X(normalsClassic, "normalsClassic")                          \
    X(hardsClassic, "hardsClassic")                              \
    X(hardersClassic, "hardersClassic")                          \
    X(insanesClassic, "insanesClassic")                          \
    X(dailiesClassic, "dailiesClassic")                          \
    X(gauntletsClassic, "gauntletsClassic")                      \
    X(autosPlatformer, "autosPlatformer")                        \
    X(easiesPlatformer, "easiesPlatformer")                      \
    X(normalsPlatformer, "normalsPlatformer")                    \
    X(hardsPlatformer, "hardsPlatformer")                        \
    X(hardersPlatformer, "hardersPlatformer")                    \
    X(insanesPlatformer, "insanesPlatformer")                    \
    X(dailiesPlatformer, "dailiesPlatformer")

namespace gsv::model {
    enum class GDSearchType : uint8_t {
        Username,
        Discord,
        UL,
    };

    template <>
    struct StrEnum<GDSearchType> {
        static constexpr std::array<std::pair<std::string_view, GDSearchType>, 3> values{{
            {"username", GDSearchType::Username},
            {"discord", GDSearchType::Discord},
            {"ul", GDSearchType::UL},
        }};
    };

    enum class GDStatsSource : uint8_t {
        UL,
        GD,
        Unknown,
    };

    template <>
    struct StrEnum<GDStatsSource> {
        static constexpr std::array<std::pair<std::string_view, GDStatsSource>, 2> values{{
            {"ul", GDStatsSource::UL},
            {"gd", GDStatsSource::GD},
        }};
        static constexpr auto fallback = GDStatsSource::Unknown;
    };

    struct GDStats {
        int64_t timestampRefreshed = 0;
#define GSV_X(field, key) int64_t field = 0;
        GSV_GD_STATS(GSV_X)
#undef GSV_X
    };

    struct GDUser {
        int64_t ulID = 0;
        int64_t accountID = 0;
        int64_t playerID = 0;
        std::optional<std::string> username;
        int32_t flags = 0;
        std::optional<std::vector<std::vector<std::string>>> discords;
        int64_t pointercrateID = 0;
        std::optional<std::string> pointercrateName;
        int64_t globalRank = 0;
        std::optional<IconSet> iconSet;
        int64_t regionID = 0;
        int64_t countryID = 0;
        int64_t subdivisionID = 0;
        std::optional<std::string> playerColor;
        GDStats stats;
        double refreshedAt = 0;
        GDStatsSource statsSource = GDStatsSource::UL;
        bool gdTracked = false;
        std::optional<std::string> gdFetchedAt;
    };

    struct GDWelcome {
        std::string message;
    };
}

GSV_JSON_TYPE(gsv::model::GDStats);
GSV_JSON_TYPE(gsv::model::GDUser);
GSV_JSON_TYPE(gsv::model::GDWelcome);
