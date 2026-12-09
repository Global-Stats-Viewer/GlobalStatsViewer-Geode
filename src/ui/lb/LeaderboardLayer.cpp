#include "LeaderboardLayer.hpp"

#include <gsv.hpp>


#include <rhatt/ui/layout.hpp>
#include <rhatt/util/strings.hpp>

#include <cue/ListNode.hpp>
#include <cue/RepeatingBackground.hpp>

using namespace geode::prelude;
using namespace gsv::ui;

bool LeaderboardLayer::init() {
    if (!CCLayer::init()) return false;

    setKeypadEnabled(true);
    setKeyboardEnabled(true);

    addBackButton(this, BackButtonStyle::Green);

    auto const winSize = CCDirector::sharedDirector()->getWinSize();

    auto bg = CCSprite::create("GJ_gradientBG.png");
    bg->setID("background");
    bg->setScaleX(38.6f);
    bg->setScaleY(2.062f);
    bg->setColor({ 0, 102, 255 });
    bg->setZOrder(-9);

    addChildAtPosition(bg, Anchor::Center, { -5.0f, -5.0f }, false);

    addSideArt(this, SideArt::Bottom, SideArtStyle::Layer);

    m_list = cue::ListNode::create({ 355.0f, 190.0f }, cue::Brown, cue::ListBorderStyle::Levels);
    m_list->setID("leaderboard-list");

    addChildAtPosition(m_list, Anchor::Center, { 0.0f, -10.0f }, false);

    auto tabsBg = CCSprite::createWithSpriteFrameName("mods-list-top-gd.png"_gode);
    tabsBg->setAnchorPoint({ 0.5f, 0.0f });

    addChildAtPosition(tabsBg, Anchor::Center, { 0.0f, (m_list->getScaledContentHeight() / 2.0f) - 12.0f }, false);

    auto tabMenuLayout = cw::layout::createRow()
                             ->setMainAxisScaling(AxisScaling::Scale)
                             ->setCrossAxisScaling(AxisScaling::None)
                             ->setMaxRelativeScale(0.75f);

    auto tabMenu = CCNode::create();
    tabMenu->setID("leaderboard-tab-container");
    tabMenu->setAnchorPoint({ 0.5f, 0.0f });
    tabMenu->setContentSize({ tabsBg->getScaledContentWidth() - 45.0f, 33.0f });
    tabMenu->setLayout(tabMenuLayout);

    addChildAtPosition(tabMenu, Anchor::Center, { 0.0f, (m_list->getScaledContentHeight() / 2.0f) - 6.25f }, false);

    struct TabData {
        std::string id;
        ZStringView sprite;
        std::string text;
        model::LeaderboardSection section;
    };

    auto tabs = std::array{
        TabData{
            "classic-btn",
            "particle_214_001.png",
            "Classic",
            model::LeaderboardSection::Classic,
        },
        TabData{
            "platformer-btn",
            "particle_221_001.png",
            "Platformer",
            model::LeaderboardSection::Platformer,
        },
        TabData{
            "overall-stats-btn",
            "particle_213_001.png",
            "Overall",
            model::LeaderboardSection::Overall,
        },
        TabData{
            "creators-btn",
            "particle_196_001.png",
            "Creator",
            model::LeaderboardSection::Creators,
        },
    };

    m_tabs.reserve(tabs.size());

    for (auto& t : tabs) {
        auto spr = GeodeTabSprite::create(t.sprite, std::move(t.text), 100.0f);
        m_tabs[t.section] = spr;

        auto tab = Button::createWithNode(
            spr,
            [this, type = t.section](auto) {
                if (type != m_tab) loadTab(type);
            }
        );
        tab->setID(std::move(t.id));
        tab->setScaleMultiplier(1.125f);

        tabMenu->addChild(tab);
    };

    tabMenu->updateLayout();

    loadTab(model::LeaderboardSection::Classic);

    return true;
}

void LeaderboardLayer::loadTab(model::LeaderboardSection type) {
    m_tab = type;
    for (auto const& [section, spr] : m_tabs) spr->select(type == section);
}

void LeaderboardLayer::keyBackClicked() {
    CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);
}

LeaderboardLayer* LeaderboardLayer::create() {
    auto ret = new LeaderboardLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}