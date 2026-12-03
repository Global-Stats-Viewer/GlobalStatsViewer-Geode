/*

Change this later, this is just for testing stuff and is not at all polished lol
~ Mocha

*/

//geode header
#include <Geode/Geode.hpp>

//other headers
#include <ui/leaderboard/LeaderboardLayer.hpp>
#include <Geode/modify/LeaderboardsLayer.hpp>
#include "../GSVUtils.hpp"

//geode namespace
using namespace geode::prelude;
using namespace cocos2d;

//add button to creator layer
class $modify(GSVLeaderboardsLayer, LeaderboardsLayer) {
    static void onModify(auto& self) {
        static_cast<void>(self.setHookPriority("LeaderboardsLayer::init", -42));
    }

    void testCallback(CCObject*) {
        GSVUtils::getCompletionData();
    }

    bool init(LeaderboardType p0, LeaderboardStat p1) {
        if (!LeaderboardsLayer::init(p0, p1)) return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        //add a button that opens the GSV menu

        auto btn = Button::createWithNode(
            CircleButtonSprite::create(Label::create("GSV", "bigFont.fnt")),
            [](auto) {
                pushSceneWithLayer(gsv::ui::LeaderboardLayer::create());
            }
        );

        addChildAtPosition(btn, Anchor::TopRight, { -50.0f, -50.0f }, false);

        return true;
    }

    void loadCustomLeaderboards() {
        auto glm = GameLevelManager::sharedState();
        glm->m_leaderboardManagerDelegate = this;

        auto searchObj = GJSearchObject::create(SearchType::Users, "MochaTheOtter,Patrick61804");
        glm->getUsers(searchObj);
    }
};