#pragma once

#include "StatsMenus.hpp"

#include <web/API.hpp>

#include <Geode/ui/Style.hpp>

using namespace geode::prelude;

namespace gsv::ui {
    enum class ProfileTabs : uint8_t {
        Overview,
        Advanced,
        Completions,
        Opinions,
        Created,
        Compare,
    };

    class StatsNode : public CCNode {
    protected:
        std::optional<ZStringView> getSprite(model::LeaderboardStat type);

        bool init(uint64_t amount, model::LeaderboardStat type, CCSize const& size);

    public:
        static StatsNode* create(uint64_t amount, model::LeaderboardStat type, CCSize const& size);
    };

    class StatsOverviewPage : public Popup {
    private:
        model::LeaderboardSection m_tab;

        std::unordered_map<model::LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;
        std::unordered_map<model::LeaderboardSection, Ref<StatsMenuBase>> m_tabMenus;

        async::TaskHolder<APIResult<model::ProfileOverview>> m_overviewTask;

    protected:
        CCNode* createMenu(CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset = {});

        void loadTab(model::LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, model::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, model::ProfileHeader const* header);
    };
};