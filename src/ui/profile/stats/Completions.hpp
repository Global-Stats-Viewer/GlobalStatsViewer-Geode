#pragma once

#include "../StatsMenus.hpp"

namespace gsv::ui {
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
};