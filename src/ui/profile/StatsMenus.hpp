#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/cocos/cocoa/CCGeometry.h>

using namespace geode::prelude;

namespace gsv::model {
    struct ProfileHeader;
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    protected:
        bool init(CCSize const& size);
    };

    class StatsMenuOverall : public StatsMenuBase {
    protected:
        bool init(model::ProfileHeader const* profile, CCSize const& size);

    public:
        static StatsMenuOverall* create(model::ProfileHeader const* profile, CCSize const& size);
    };
};