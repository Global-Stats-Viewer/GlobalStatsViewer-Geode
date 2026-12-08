#pragma once

#include <web/API.hpp>

#include <Geode/ui/Style.hpp>

using namespace geode::prelude;

namespace cue {
    class ListNode;
};

namespace gsv::ui {
    class LeaderboardLayer : public cocos2d::CCLayer {
    private:
        model::LeaderboardSection m_tab;
        std::unordered_map<model::LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;

        async::TaskHolder<APIResult<model::LeaderboardPage>> m_listener;

        cue::ListNode* m_list = nullptr;

    protected:
        void loadTab(model::LeaderboardSection type);

        void keyBackClicked() override;

        bool init() override;

    public:
        static LeaderboardLayer* create();
    };
};