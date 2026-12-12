#pragma once

#include <web/API.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/cocos/cocoa/CCGeometry.h>

#include <cstdint>

using namespace geode::prelude;

namespace gsv::model {
    enum class LeaderboardSection : uint8_t;
    struct ProfileOverview;
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    private:
        model::LeaderboardSection m_sectionType;

    protected:
        void loadMode(model::LeaderboardSection mode);

        virtual void setupOverall() = 0;
        virtual void setupClassic() = 0;
        virtual void setupPlat() = 0;

        bool init(model::LeaderboardSection mode, CCSize const& size);

    public:
        void setMode(model::LeaderboardSection mode);

        model::LeaderboardSection getMode() const noexcept;
    };

    class StatsMenuOverall final : public StatsMenuBase {
    private:
        model::ProfileOverview const* m_profile;

        CCNode* createScoreFrame(CCSize const& size, model::LeaderboardSection mode);

    protected:
        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(model::ProfileOverview const* profile, model::LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuOverall* create(model::ProfileOverview const* profile, model::LeaderboardSection mode, CCSize const& size);
    };

    class StatsMenuCompletions final : public StatsMenuBase {
    private:
        model::ProfileCompletionsSummary m_profile;

        async::TaskHolder<APIResult<model::ProfileCompletionsSummary>> m_task;

    protected:
        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(int64_t id, model::LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuCompletions* create(int64_t id, model::LeaderboardSection mode, CCSize const& size);
    };
};