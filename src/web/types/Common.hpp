#pragma once

#include "Json.hpp"

namespace gsv::model {
    enum class Difficulty : uint8_t {
        NA = 0,
        Auto = 1,
        Easy = 2,
        Normal = 3,
        Hard = 4,
        Harder = 5,
        Insane = 6,
        Demon = 7,
        EasyDemon = 8,
        MediumDemon = 9,
        HardDemon = 10,
        InsaneDemon = 11,
        ExtremeDemon = 12,
    };

    enum class Rating : uint8_t {
        None = 0,
        Rate = 1,
        Feature = 2,
        Epic = 3,
        Legendary = 4,
        Mythic = 5,
        Special = 10,
    };

    enum class Gamemode : uint8_t {
        Classic = 0,
        Platformer = 1,
    };

    enum class GamemodeFilter : uint8_t {
        Overall,
        Classic,
        Platformer,
        Unknown,
    };

    template <>
    struct StrEnum<GamemodeFilter> {
        static constexpr std::array<std::pair<std::string_view, GamemodeFilter>, 3> values{{
            {"overall", GamemodeFilter::Overall},
            {"classic", GamemodeFilter::Classic},
            {"platformer", GamemodeFilter::Platformer},
        }};
        static constexpr auto fallback = GamemodeFilter::Unknown;
    };

    struct IconSet {
        int32_t flags = 0;
        int32_t gamemode = 0;
        int32_t color1 = 0;
        int32_t color2 = 0;
        int32_t color3 = 0;
        int32_t cube = 1;
        int32_t ship = 1;
        int32_t ball = 1;
        int32_t ufo = 1;
        int32_t dart = 1;
        int32_t robot = 1;
        int32_t spider = 1;
        int32_t swing = 1;
        int32_t jetpack = 1;
    };

    struct DifficultyCounts {
        uint64_t autos = 0;
        uint64_t easy = 0;
        uint64_t normal = 0;
        uint64_t hard = 0;
        uint64_t harder = 0;
        uint64_t insane = 0;
        uint64_t easyDemon = 0;
        uint64_t mediumDemon = 0;
        uint64_t hardDemon = 0;
        uint64_t insaneDemon = 0;
        uint64_t extremeDemon = 0;
        std::optional<uint64_t> unrated;

        static void read(json::Reader& r, DifficultyCounts& out, std::string_view suffix = "");
    };

    struct GDStatCounts {
        uint64_t stars = 0;
        uint64_t moons = 0;
        uint64_t diamonds = 0;
        uint64_t creatorPoints = 0;
        uint64_t secretCoins = 0;
        uint64_t userCoins = 0;
        uint64_t dailies = 0;
        uint64_t weeklyDemons = 0;
        uint64_t gauntletDemons = 0;
        uint64_t gauntlets = 0;

        static void read(json::Reader& r, GDStatCounts& out);
    };
}

GSV_JSON_TYPE(gsv::model::IconSet);
GSV_JSON_TYPE(gsv::model::DifficultyCounts);
