#pragma once

#include <web/server.hpp>

#include <Geode/Geode.hpp>

namespace gsv::ui {
    class StatsMenuBase : public cocos2d::CCNode {
    protected:
        bool init(cocos2d::CCSize const& size);
    };

    class StatsMenuOverall : public StatsMenuBase {
    protected:
        bool init(srv::ProfileHeader const* profile, cocos2d::CCSize const& size);

    public:
        static StatsMenuOverall* create(srv::ProfileHeader const* profile, cocos2d::CCSize const& size);
    };
};