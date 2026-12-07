#pragma once

#include "Common.hpp"
#include "Glaze.hpp"

#define GSV_DIFFICULTY_FIELDS(PATH, SUFFIX)                                       \
    "auto" SUFFIX, [](auto&& s) -> auto& { return s PATH.autos; },                \
    "easy" SUFFIX, [](auto&& s) -> auto& { return s PATH.easy; },                 \
    "normal" SUFFIX, [](auto&& s) -> auto& { return s PATH.normal; },             \
    "hard" SUFFIX, [](auto&& s) -> auto& { return s PATH.hard; },                 \
    "harder" SUFFIX, [](auto&& s) -> auto& { return s PATH.harder; },             \
    "insane" SUFFIX, [](auto&& s) -> auto& { return s PATH.insane; },             \
    "easy_demon" SUFFIX, [](auto&& s) -> auto& { return s PATH.easyDemon; },      \
    "medium_demon" SUFFIX, [](auto&& s) -> auto& { return s PATH.mediumDemon; },  \
    "hard_demon" SUFFIX, [](auto&& s) -> auto& { return s PATH.hardDemon; },      \
    "insane_demon" SUFFIX, [](auto&& s) -> auto& { return s PATH.insaneDemon; },  \
    "extreme_demon" SUFFIX, [](auto&& s) -> auto& { return s PATH.extremeDemon; }

#define GSV_GD_STAT_COUNT_FIELDS(PATH)                                              \
    "stars", [](auto&& s) -> auto& { return s PATH.stars; },                        \
    "moons", [](auto&& s) -> auto& { return s PATH.moons; },                        \
    "diamonds", [](auto&& s) -> auto& { return s PATH.diamonds; },                  \
    "creator_points", [](auto&& s) -> auto& { return s PATH.creatorPoints; },       \
    "scoins", [](auto&& s) -> auto& { return s PATH.secretCoins; },                 \
    "ucoins", [](auto&& s) -> auto& { return s PATH.userCoins; },                   \
    "daily_classic", [](auto&& s) -> auto& { return s PATH.dailies; },              \
    "demons_weekly", [](auto&& s) -> auto& { return s PATH.weeklyDemons; },         \
    "demons_gauntlet", [](auto&& s) -> auto& { return s PATH.gauntletDemons; },     \
    "gauntlet_classic", [](auto&& s) -> auto& { return s PATH.gauntlets; }

template <>
struct glz::meta<gsv::model::DifficultyCounts> {
    using T = gsv::model::DifficultyCounts;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(, ""),
        "na", &T::unrated
    );
};

template <>
struct glz::meta<gsv::model::IconSet> {
    using T = gsv::model::IconSet;
    static constexpr auto value = glz::object(
        "flags", &T::flags,
        "gamemodeID", &T::gamemode,
        "color1", &T::color1,
        "color2", &T::color2,
        "color3", &T::color3,
        "cubeID", &T::cube,
        "shipID", &T::ship,
        "ballID", &T::ball,
        "ufoID", &T::ufo,
        "dartID", &T::dart,
        "robotID", &T::robot,
        "spiderID", &T::spider,
        "swingID", &T::swing,
        "jetpackID", &T::jetpack
    );
};


