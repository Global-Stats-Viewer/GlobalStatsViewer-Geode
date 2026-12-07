#include "Common.hpp"

using namespace gsv::model;

void DifficultyCounts::read(json::Reader& r, DifficultyCounts& out, std::string_view suffix) {
    auto key = [&](std::string_view name) { return fmt::format("{}{}", name, suffix); };

    r(key("auto"), out.autos)
        (key("easy"), out.easy)
        (key("normal"), out.normal)
        (key("hard"), out.hard)
        (key("harder"), out.harder)
        (key("insane"), out.insane)
        (key("easy_demon"), out.easyDemon)
        (key("medium_demon"), out.mediumDemon)
        (key("hard_demon"), out.hardDemon)
        (key("insane_demon"), out.insaneDemon)
        (key("extreme_demon"), out.extremeDemon);
}

void GDStatCounts::read(json::Reader& r, GDStatCounts& out) {
    r("stars", out.stars)
        ("moons", out.moons)
        ("diamonds", out.diamonds)
        ("creator_points", out.creatorPoints)
        ("scoins", out.secretCoins)
        ("ucoins", out.userCoins)
        ("daily_classic", out.dailies)
        ("demons_weekly", out.weeklyDemons)
        ("demons_gauntlet", out.gauntletDemons)
        ("gauntlet_classic", out.gauntlets);
}

geode::Result<IconSet> matjson::Serialize<IconSet>::fromJson(Value const& value) {
    IconSet out;
    json::Reader r(value);
    r("flags", out.flags)
        ("gamemodeID", out.gamemode)
        ("color1", out.color1)
        ("color2", out.color2)
        ("color3", out.color3)
        ("cubeID", out.cube)
        ("shipID", out.ship)
        ("ballID", out.ball)
        ("ufoID", out.ufo)
        ("dartID", out.dart)
        ("robotID", out.robot)
        ("spiderID", out.spider)
        ("swingID", out.swing)
        ("jetpackID", out.jetpack);
    return r.finish(std::move(out));
}

geode::Result<DifficultyCounts> matjson::Serialize<DifficultyCounts>::fromJson(Value const& value) {
    DifficultyCounts out;
    json::Reader r(value);
    DifficultyCounts::read(r, out);
    r("na", out.unrated);
    return r.finish(std::move(out));
}
