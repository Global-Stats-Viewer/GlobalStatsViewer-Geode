#pragma once

#include <web/server.hpp>

#include <Geode/Geode.hpp>

#include <Geode/ui/Style.hpp>

namespace gsv::ui {
    class StatsOverviewPage : public geode::Popup {
    private:
        LeaderboardSection m_tab = LeaderboardSection::Classic;
        std::unordered_map<LeaderboardSection, geode::Ref<geode::GeodeTabSprite>> m_tabs;

    protected:
        void loadTab(LeaderboardSection type);

        void onEnter() override;

        bool init(GJUserScore* score, srv::ProfileHeader const& header);

    public:
        static StatsOverviewPage* create(GJUserScore* score, srv::ProfileHeader const& header);
    };
};