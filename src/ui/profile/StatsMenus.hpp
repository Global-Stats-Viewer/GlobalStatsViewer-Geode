#pragma once

using namespace geode::prelude;

namespace gsv::srv {
    struct ProfileHeader;
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    protected:
        bool init(CCSize const& size);
    };

    class StatsMenuOverall : public StatsMenuBase {
    protected:
        bool init(srv::ProfileHeader const* profile, CCSize const& size);

    public:
        static StatsMenuOverall* create(srv::ProfileHeader const* profile, CCSize const& size);
    };
};