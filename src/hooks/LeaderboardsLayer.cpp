/*

Change this later, this is just for testing stuff and is not at all polished lol
~ Mocha

*/

#include <gsv.hpp>

//other headers
#include <ui/lb/LeaderboardLayer.hpp>

#include <Geode/modify/LeaderboardsLayer.hpp>

//geode namespace
using namespace geode::prelude;
using namespace gsv::prelude;

//add button to creator layer
class $modify(LeaderboardsLayer) {
    bool init(LeaderboardType p0, LeaderboardStat p1) {
        if (!LeaderboardsLayer::init(p0, p1)) return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        //add a button that opens the GSV menu

        auto btn = Button::createWithNode(
            CircleButtonSprite::create(Label::create("GSV", "bigFont.fnt")),
            [](auto) {
                pushSceneWithLayer(LeaderboardLayer::create());
            }
        );

        addChildAtPosition(btn, Anchor::TopRight, { -50.0f, -50.0f }, false);

        return true;
    }
};