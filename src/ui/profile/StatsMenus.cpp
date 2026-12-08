#include "StatsMenus.hpp"

#include <gsv.hpp>

#include <web/Leaderboard.hpp>

#include <rhatt/ui/nodes/WebSprite.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsMenuBase::init(LeaderboardSection mode, CCSize const& size) {
    m_sectionType = mode;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.5f });
    ignoreAnchorPointForPosition(false);

    return true;
}

void StatsMenuBase::loadMode(LeaderboardSection mode) {
    m_sectionType = mode;
    removeAllChildren();

    switch (mode) {
        default: return;

        case LeaderboardSection::Overall: return setupOverall();
        case LeaderboardSection::Classic: return setupClassic();
        case LeaderboardSection::Platformer: return setupPlat();
    }
}

void StatsMenuBase::setMode(LeaderboardSection mode) {
    loadMode(mode);
}

LeaderboardSection StatsMenuBase::getMode() const noexcept {
    return m_sectionType;
}

bool StatsMenuOverall::init(srv::ProfileHeader const* profile, LeaderboardSection mode, cocos2d::CCSize const& size) {
    if (!StatsMenuBase::init(mode, size)) return false;

    setID("overall-stats-menu");

    return true;
}

void StatsMenuOverall::setupOverall() {}

void StatsMenuOverall::setupClassic() {}

void StatsMenuOverall::setupPlat() {}

StatsMenuOverall* StatsMenuOverall::create(srv::ProfileHeader const* profile, LeaderboardSection mode, cocos2d::CCSize const& size) {
    auto ret = new StatsMenuOverall();
    if (ret->init(profile, mode, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}