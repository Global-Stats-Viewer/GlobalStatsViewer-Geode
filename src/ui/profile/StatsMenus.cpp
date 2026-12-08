#include "StatsMenus.hpp"

#include <gsv.hpp>

#include <rhatt/ui/nodes/WebSprite.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsMenuBase::init(CCSize const& size) {
    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.5f });
    ignoreAnchorPointForPosition(false);

    return true;
}

bool StatsMenuOverall::init(model::ProfileHeader const* profile, cocos2d::CCSize const& size) {
    if (!StatsMenuBase::init(size)) return false;

    return true;
}

StatsMenuOverall* StatsMenuOverall::create(model::ProfileHeader const* profile, cocos2d::CCSize const& size) {
    auto ret = new StatsMenuOverall();
    if (ret->init(profile, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}