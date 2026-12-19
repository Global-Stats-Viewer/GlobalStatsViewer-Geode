#pragma once

#include "../StatsMenus.hpp"

namespace gsv::ui {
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
};