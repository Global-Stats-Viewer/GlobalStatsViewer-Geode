#pragma once

#include <web/server.hpp>

#include <cue/ListNode.hpp>

#include <Geode/Geode.hpp>

namespace gsv::ui {
    class LeaderboardLayer : public cocos2d::CCLayer {
    private:
        std::unordered_map<LeaderboardSection, geode::Ref<geode::TabButton>> m_tabs;

        geode::async::TaskHolder<gsv::srv::APIResult<gsv::srv::Leaderboard>> m_listener;

        cue::ListNode* m_list = nullptr;

    protected:
        void keyBackClicked() override;

        bool init() override;

    public:
        static LeaderboardLayer* create();
    };
};