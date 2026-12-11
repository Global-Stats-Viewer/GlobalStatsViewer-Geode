#pragma once

#include <web/API.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/ScrollLayer.hpp>

using namespace geode::prelude;

namespace cue {
    class ListNode;
};

namespace gsv::ui {
    class LeaderboardLayer : public CCLayer {
    private:
        model::LeaderboardSection m_tab;
        std::unordered_map<model::LeaderboardSection, Ref<GeodeTabSprite>> m_tabs;
        std::vector<model::LeaderboardStat> m_stats;

        TextInput* m_searchInput;

        async::TaskHolder<APIResult<model::LeaderboardPage>> m_listener;

        cue::ListNode* m_list;

    protected:
        void loadTab(model::LeaderboardSection type);

        void keyBackClicked() override;

        bool init() override;

    public:
        static LeaderboardLayer* create();
    };
};