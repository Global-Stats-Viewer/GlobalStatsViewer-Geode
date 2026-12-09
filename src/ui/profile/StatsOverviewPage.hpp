#pragma once

#include "StatsMenus.hpp"

#include <web/server.hpp>
#include <web/Profile.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;

namespace gsv {
    enum class LeaderboardSection : uint8_t;
    enum class FilterType : uint8_t;
};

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
        FilterType m_type;

    protected:
        std::optional<ZStringView> getSprite(FilterType type) noexcept;

        bool init(uint64_t amount, FilterType type, CCSize const& size);

    public:
        static StatsNode* create(uint64_t amount, FilterType type, CCSize const& size);

        void toggleForMode(LeaderboardSection type);
    };

    class StatsOverviewPage : public Popup {
    private:
        srv::ProfileOverview m_profile;

        LeaderboardSection m_tab;
        ProfileTabs m_statTab;

        std::unordered_map<LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;

        std::unordered_map<ProfileTabs, Ref<Toggler>> m_statTabs;
        std::unordered_map<ProfileTabs, Ref<StatsMenuBase>> m_statMenus;

        // for the top bar with all the stats
        async::TaskHolder<srv::APIResult<srv::ProfileOverview>> m_overviewTask;
        asp::SmallVec<Ref<StatsNode>, 9> m_overviewCells;
        CCNode* m_overviewRow;

    protected:
        CCNode* createMenu(CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset = {});

        void addStatsMenu(ProfileTabs type, StatsMenuBase* menu);

        void loadTab(LeaderboardSection type);
        void loadStatTab(ProfileTabs type);

        void toggleOverviewCells(LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, srv::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, srv::ProfileHeader const* header);
    };
};