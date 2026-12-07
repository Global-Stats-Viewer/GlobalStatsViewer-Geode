#pragma once

using namespace geode::prelude;

namespace gsv {
    enum class LeaderboardSection : uint8_t;

    namespace srv {
        struct ProfileHeader;
    };
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    protected:
        virtual void loadMode(LeaderboardSection section) = 0;

        bool init(CCSize const& size);
    };

    class StatsMenuOverall : public StatsMenuBase {
    protected:
        void loadMode(LeaderboardSection section) override;

        bool init(srv::ProfileHeader const* profile, CCSize const& size);

    public:
        static StatsMenuOverall* create(srv::ProfileHeader const* profile, CCSize const& size);
    };
};