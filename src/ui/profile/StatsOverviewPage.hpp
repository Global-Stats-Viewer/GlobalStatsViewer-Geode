#pragma once

#include "StatsMenus.hpp"

#include <web/types/Leaderboard.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;

namespace gsv::ui {
    enum class ProfileStatsTabs : uint8_t {
        Overview,
        Completions,
        Opinions,
        Created,
        Compare,
        History,
    };

    class StatsOverviewPage final : public Popup {
    private:
        int64_t m_gdID = -1;

        model::LeaderboardSection m_tab;
        ProfileStatsTabs m_statTab;

        std::unordered_map<model::LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;

        std::unordered_map<ProfileStatsTabs, Ref<Toggler>> m_statTabs;
        std::unordered_map<ProfileStatsTabs, Ref<StatsMenuBase>> m_statMenus;

        void addStatMenu(ProfileStatsTabs tab, StatsMenuBase* menu);

    protected:
        Ref<StatsMenuBase> lazyLoadStatMenu(ProfileStatsTabs tab);

        void loadTab(model::LeaderboardSection type);
        void loadStatTab(ProfileStatsTabs type);

        void onEnter() override;

        bool init(GJUserScore* score, model::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, model::ProfileHeader const* header);
    };

    CCNode* addGenericMenu(CCNode* to, CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset = {});
};