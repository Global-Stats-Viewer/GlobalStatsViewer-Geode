#pragma once

#include "Common.hpp"

#define GSV_GD_STATS(X)         \
    X(flags)                    \
    X(stars)                    \
    X(diamonds)                 \
    X(scoins)                   \
    X(ucoins)                   \
    X(demons)                   \
    X(cp)                       \
    X(moons)                    \
    X(demonsEasyClassic)        \
    X(demonsMediumClassic)      \
    X(demonsHardClassic)        \
    X(demonsInsaneClassic)      \
    X(demonsExtremeClassic)     \
    X(demonsEasyPlatformer)     \
    X(demonsMediumPlatformer)   \
    X(demonsHardPlatformer)     \
    X(demonsInsanePlatformer)   \
    X(demonsExtremePlatformer)  \
    X(demonsWeekly)             \
    X(demonsGauntlet)           \
    X(autosClassic)             \
    X(easiesClassic)            \
    X(normalsClassic)           \
    X(hardsClassic)             \
    X(hardersClassic)           \
    X(insanesClassic)           \
    X(dailiesClassic)           \
    X(gauntletsClassic)         \
    X(autosPlatformer)          \
    X(easiesPlatformer)         \
    X(normalsPlatformer)        \
    X(hardsPlatformer)          \
    X(hardersPlatformer)        \
    X(insanesPlatformer)        \
    X(dailiesPlatformer)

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
#define GSV_X(field) int64_t field = 0;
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
        int64_t rankGlobal = 0;
        std::optional<IconSet> iconSet;
        int64_t regionID = 0;
        int64_t countryID = 0;
        int64_t subdivisionID = 0;
        std::optional<std::string> pColor;
        GDStats stats;
        double gsvRefreshedTimestamp = 0;
        GDStatsSource statsSource = GDStatsSource::UL;
        bool gdTracked = false;
        std::optional<std::string> gdFetchedAt;
    };

    struct GDWelcome {
        std::string message;
    };
}

GSV_JSON_TYPE(gsv::model::GDUser);
GSV_JSON_TYPE(gsv::model::GDWelcome);
