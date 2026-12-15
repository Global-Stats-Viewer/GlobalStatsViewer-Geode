#pragma once

#include "StatsNode.hpp"
#include "DiffNodes.hpp"

#include <web/API.hpp>

#include <Geode/utils/cocos.hpp>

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
        CCLayer* m_mainLayer;

        virtual void loadMode(model::LeaderboardSection mode);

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
        std::optional<model::ProfileOverview> m_profile = std::nullopt;

        async::TaskHolder<APIResult<model::ProfileOverview>> m_task;
        asp::SmallVec<Ref<StatsNode>, 9> m_overviewCells;
        CCNode* m_overviewRow;

        CCNode* createScoreFrame(CCSize const& size, model::LeaderboardSection mode);
        void toggleOverviewCells(model::LeaderboardSection type);

    protected:
        void loadMode(model::LeaderboardSection mode) override;

        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(int64_t id, model::LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuOverall* create(int64_t id, model::LeaderboardSection mode, CCSize const& size);
    };

    class StatsMenuCompletions final : public StatsMenuBase {
    private:
        std::optional<model::ProfileCompletionsSummary> m_profile = std::nullopt;

        async::TaskHolder<APIResult<model::ProfileCompletionsSummary>> m_task;

        Label* m_completionsLabel;

        DiffPortionNode* m_diffPercent;
        DiffMenu* m_diffMenu;

        void createInterface();

    protected:
        void loadMode(model::LeaderboardSection mode) override;

        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(int64_t id, model::LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuCompletions* create(int64_t id, model::LeaderboardSection mode, CCSize const& size);
    };

    class StatsMenuCreated final : public StatsMenuBase {
    private:
        std::optional<model::ProfileCreatedSummary> m_profile = std::nullopt;

        async::TaskHolder<APIResult<model::ProfileCreatedSummary>> m_task;

        Label* m_createdsLabel;

        DiffPortionNode* m_diffPercent;
        DiffMenu* m_diffMenu;

        void createInterface();

    protected:
        void loadMode(model::LeaderboardSection mode) override;

        void setupOverall() override;
        void setupClassic() override;
        void setupPlat() override;

        bool init(int64_t id, model::LeaderboardSection mode, CCSize const& size);

    public:
        static StatsMenuCreated* create(int64_t id, model::LeaderboardSection mode, CCSize const& size);
    };
};