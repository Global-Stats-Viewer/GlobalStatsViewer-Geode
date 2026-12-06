#pragma once

#include "StatsMenus.hpp"

#include <web/server.hpp>

#include <Geode/ui/Style.hpp>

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
    };

    class StatsNode : public CCNode {
    protected:
        std::optional<ZStringView> getSprite(FilterType type);

        bool init(uint64_t amount, FilterType type, CCSize const& size);

    public:
        static StatsNode* create(uint64_t amount, FilterType type, CCSize const& size);
    };

    class StatsOverviewPage : public Popup {
    private:
        LeaderboardSection m_tab;

        std::unordered_map<LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;
        std::unordered_map<LeaderboardSection, Ref<StatsMenuBase>> m_tabMenus;

        async::TaskHolder<srv::APIResult<srv::ProfileOverview>> m_overviewTask;

    protected:
        CCNode* createMenu(CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset = {});

        void loadTab(LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, srv::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, srv::ProfileHeader const* header);
    };
};