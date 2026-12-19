#include "StatsMenus.hpp"

#include "DiffNodes.hpp"
#include "StatsOverviewPage.hpp"

#include <gsv.hpp>

#include <ui/ranks.hpp>

#include <web/types/Leaderboard.hpp>
#include <web/types/Profile.hpp>

#include <cue/Util.hpp>

#include <Geode/Bindings.hpp>
#include <Geode/ui/Label.hpp>

#include <Geode/cocos/misc_nodes/CCClippingNode.h>
#include <Geode/cocos/misc_nodes/CCProgressTimer.h>

#include <rhatt/util/colors.hpp>
#include <rhatt/util/strings.hpp>

#include <rhatt/ui/consts.hpp>
#include <rhatt/ui/layout.hpp>
#include <rhatt/ui/nodes/WebSprite.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsMenuBase::init(model::LeaderboardSection mode, CCSize const& size) {
    m_sectionType = mode;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.0f });
    ignoreAnchorPointForPosition(false);

    m_mainLayer = CCLayer::create();
    m_mainLayer->setID("main-layer");
    m_mainLayer->setAnchorPoint({ 0.5f, 0.5f });
    m_mainLayer->setContentSize(getContentSize());
    m_mainLayer->ignoreAnchorPointForPosition(false);

    addChildAtPosition(m_mainLayer, Anchor::Center);

    return true;
}

void StatsMenuBase::loadMode(model::LeaderboardSection mode) {
    m_mainLayer->removeAllChildren();

    switch (mode) {
        default: return;

        case model::LeaderboardSection::Overall: return setupOverall();
        case model::LeaderboardSection::Classic: return setupClassic();
        case model::LeaderboardSection::Platformer: return setupPlat();
    }
}

void StatsMenuBase::setMode(model::LeaderboardSection mode) {
    if (mode == m_sectionType) return;

    m_sectionType = mode;
    loadMode(mode);
}

model::LeaderboardSection StatsMenuBase::getMode() const noexcept {
    return m_sectionType;
}