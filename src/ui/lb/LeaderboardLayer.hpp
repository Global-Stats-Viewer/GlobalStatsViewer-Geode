#pragma once

#include <web/server.hpp>

#include <cue/ListNode.hpp>

#include <Geode/Geode.hpp>

#include <Geode/ui/Style.hpp>

namespace gsv::ui {
    class LeaderboardLayer : public cocos2d::CCLayer {
    private:
        LeaderboardSection m_tab = LeaderboardSection::Classic;
        std::unordered_map<LeaderboardSection, geode::Ref<geode::GeodeTabSprite>> m_tabs;

        geode::async::TaskHolder<srv::APIResult<srv::Leaderboard>> m_listener;

        cue::ListNode* m_list = nullptr;

    protected:
        void loadTab(LeaderboardSection type);

        void keyBackClicked() override;

        bool init() override;

    public:
        static LeaderboardLayer* create();
    };
};