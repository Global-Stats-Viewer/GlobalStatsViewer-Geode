#pragma once

#include "../StatsMenus.hpp"

namespace gsv::ui {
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