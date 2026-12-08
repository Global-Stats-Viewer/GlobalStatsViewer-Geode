#pragma once

using namespace geode::prelude;

namespace gsv {
    enum class LeaderboardSection : uint8_t;

    namespace srv {
        struct ProfileOverview;
    };
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    private:
        LeaderboardSection m_sectionType;

    protected:
        void loadMode(LeaderboardSection mode);

        virtual void setupOverall() = 0;
        virtual void setupClassic() = 0;
        virtual void setupPlat() = 0;

        bool init(LeaderboardSection mode, CCSize const& size);

    public:
        void setMode(LeaderboardSection mode);

        LeaderboardSection getMode() const noexcept;
    };

    class StatsMenuOverall : public StatsMenuBase {
    private:
        srv::ProfileOverview const* m_profile;

        CCNode* createScoreFrame(CCSize const& size, LeaderboardSection mode);

    protected:
        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(srv::ProfileOverview const* profile, LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuOverall* create(srv::ProfileOverview const* profile, LeaderboardSection mode, CCSize const& size);
    };
};