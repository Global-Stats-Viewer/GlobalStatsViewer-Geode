#pragma once

#include "StatsMenus.hpp"

#include <web/API.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;

namespace gsv::ui {
    enum class ProfileTabs : uint8_t {
        Overview,
        Advanced,
        Completions,
        Opinions,
        Created,
        Compare,
        History,
    };

    class StatsNode : public CCNode {
        model::LeaderboardStat m_type;

    protected:
        std::optional<ZStringView> getSprite(model::LeaderboardStat type) noexcept;

        bool init(uint64_t amount, model::LeaderboardStat type, CCSize const& size);

    public:
        static StatsNode* create(uint64_t amount, model::LeaderboardStat type, CCSize const& size);

        void toggleForMode(model::LeaderboardSection type);
    };

    class StatsOverviewPage : public Popup {
    private:
        model::ProfileOverview m_profile;

        model::LeaderboardSection m_tab;
        ProfileTabs m_statTab;

        std::unordered_map<model::LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;

        std::unordered_map<ProfileTabs, Ref<Toggler>> m_statTabs;
        std::unordered_map<ProfileTabs, Ref<StatsMenuBase>> m_statMenus;

        // for the top bar with all the stats
        async::TaskHolder<APIResult<model::ProfileOverview>> m_overviewTask;
        asp::SmallVec<Ref<StatsNode>, 9> m_overviewCells;
        CCNode* m_overviewRow;

    protected:
        CCNode* createMenu(CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset = {});

        void addStatMenu(ProfileTabs tab, StatsMenuBase* menu);

        void loadTab(model::LeaderboardSection type);
        void loadStatTab(ProfileTabs type);

        void toggleOverviewCells(model::LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, model::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, model::ProfileHeader const* header);
    };
};