#pragma once

#include "StatsMenus.hpp"

#include <Geode/ui/Style.hpp>

using namespace geode::prelude;

namespace gsv {
    enum class LeaderboardSection : uint8_t;

    namespace srv {
        class ProfileHeader;
    };
};

namespace gsv::ui {
    enum class ProfileTabs : uint8_t {
        Overview,
        Completions,
        Opinions,
        Created,
        Compare,
    };

    class StatsOverviewPage : public Popup {
    private:
        LeaderboardSection m_tab;

        std::unordered_map<LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;
        std::unordered_map<LeaderboardSection, Ref<StatsMenuBase>> m_tabMenus;

    protected:
        void loadTab(LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, srv::ProfileHeader const* header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, srv::ProfileHeader const* header);
    };
};