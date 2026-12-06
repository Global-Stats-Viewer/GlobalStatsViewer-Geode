#pragma once

#include <web/util.hpp>

#include <Geode/ui/Style.hpp>

using namespace geode::prelude;

namespace gsv {
    enum class LeaderboardSection : uint8_t;

    namespace srv {
        struct Leaderboard;
    }
}

namespace cue {
    class ListNode;
};

namespace gsv::ui {
    class LeaderboardLayer : public cocos2d::CCLayer {
    private:
        LeaderboardSection m_tab;
        std::unordered_map<LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;

        async::TaskHolder<srv::APIResult<srv::Leaderboard>> m_listener;

        cue::ListNode* m_list = nullptr;

    protected:
        void loadTab(LeaderboardSection type);

        void keyBackClicked() override;

        bool init() override;

    public:
        static LeaderboardLayer* create();
    };
};