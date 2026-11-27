/*

Change this later, this is just for testing stuff and is not at all polished lol
~ Mocha

*/

//geode header
#include <Geode/Geode.hpp>

//other headers
#include "../classes/GSVLayer.hpp"
#include <Geode/modify/LeaderboardsLayer.hpp>
#include "../classes/GSVUtils.hpp"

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

        return;
    }

    bool init(LeaderboardType p0, LeaderboardStat p1) {
        if (!LeaderboardsLayer::init(p0, p1)) return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        //add a button that opens the GSV menu
        auto menu = CCMenu::create();
        menu->setPosition({ 0, 0 });

        auto spr = CircleButtonSprite::create(CCLabelBMFont::create("GSV", "bigFont.fnt"));
        auto gsvBtn = CCMenuItemExt::createSpriteExtra(spr, [](auto) { GSVLayer::callback(nullptr); });
        gsvBtn->setID("gsv-button"_spr);
        gsvBtn->setPosition({ size.width - 50, size.height - 50 });
        gsvBtn->setZOrder(10);

        menu->addChild(gsvBtn);
        this->addChild(menu);

        return true;
    }

    void loadCustomLeaderboards() {
        auto glm = GameLevelManager::sharedState();
        glm->m_leaderboardManagerDelegate = this;

        auto searchObj = GJSearchObject::create(SearchType::Users, "MochaTheOtter,Patrick61804");
        glm->getUsers(searchObj);
    }
};