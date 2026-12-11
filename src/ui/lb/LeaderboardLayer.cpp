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
    bg->setColor({ 0, 102, 255 });
    bg->setZOrder(-9);

    cue::rescaleToMatch(bg, winSize, true);

    addChildAtPosition(bg, Anchor::Center, {}, false);

    addSideArt(this, SideArt::Bottom, SideArtStyle::Layer);

    m_list = cue::ListNode::create({ 355.0f, 190.0f }, cue::Brown, cue::ListBorderStyle::Levels);
    m_list->setID("leaderboard-list");

    addChildAtPosition(m_list, Anchor::Center, { 0.0f, -10.0f }, false);

    auto searchMenu = CCNode::create();
    searchMenu->setID("search-menu");
    searchMenu->setAnchorPoint({ 0.5f, 1.0f });
    searchMenu->setContentSize({ m_list->getContentWidth(), 30.0f });

    m_list->addChildAtPosition(searchMenu, Anchor::Top, {}, false);

    auto searchMenuColor = CCLayerColor::create();
    searchMenuColor->setContentSize(searchMenu->getContentSize());
    searchMenuColor->setAnchorPoint({ 0.5f, 0.5f });
    searchMenuColor->ignoreAnchorPointForPosition(false);
    searchMenuColor->setColor({ 0, 0, 0 });
    searchMenuColor->setOpacity(80);
    searchMenuColor->setZOrder(-9);

    searchMenu->addChildAtPosition(searchMenuColor, Anchor::Center);

    if (auto scrollLayer = m_list->getChildByType<ScrollLayer>(0)) {
        scrollLayer->setContentHeight(scrollLayer->getContentHeight() - searchMenu->getScaledContentHeight());
        scrollLayer->scrollToTop();
        scrollLayer->setVisible(true);
    }

    auto searchBtnMenuLayout = cw::layout::createRow(2.5f, true)
                                   ->setMaxRelativeScale(0.675f)
                                   ->setMainAxisScaling(AxisScaling::Scale)
                                   ->setMainAxisAlignment(MainAxisAlignment::Start);

    auto searchBtnMenu = CCNode::create();
    searchBtnMenu->setID("search-buttons-menu");
    searchBtnMenu->setContentWidth(65.0f);
    searchBtnMenu->setAnchorPoint({ 1.0f, 0.5f });
    searchBtnMenu->setLayout(searchBtnMenuLayout);

    searchMenu->addChildAtPosition(searchBtnMenu, Anchor::Right, { -5.0f, 0.0f });

    auto clearBtn = Button::createWithNode(
        EditorButtonSprite::createWithSpriteFrameName("GJ_deleteIcon_001.png", 0.75f, EditorBaseColor::Green, EditorBaseSize::Normal),
        [this](auto) {
            m_searchInput->setString("");
        }
    );

    searchBtnMenu->addChild(clearBtn);

    auto filterBtn = Button::createWithNode(
        EditorButtonSprite::createWithSpriteFrameName("GJ_filterIcon_001.png", 0.75f, EditorBaseColor::Green, EditorBaseSize::Normal),
        [this](auto) {}
    );

    searchBtnMenu->addChild(filterBtn);

    auto diffBtn = Button::createWithNode(
        EditorButtonSprite::createWithSpriteFrameName("particle_52_001.png", 0.75f, EditorBaseColor::Green, EditorBaseSize::Normal),
        [this](auto) {}
    );

    searchBtnMenu->addChild(diffBtn);

    searchBtnMenu->updateLayout();

    m_searchInput = TextInput::create(searchMenu->getContentWidth() - searchBtnMenu->getScaledContentWidth() - 15.0f, "Search...");
    m_searchInput->setContentHeight(searchMenu->getContentHeight() - 10.0f);
    m_searchInput->setAnchorPoint({ 0.0f, 0.5f });
    m_searchInput->setAlignment(Label::Alignment::Left);
    m_searchInput->setFontScale(0.375f);
    m_searchInput->setPlaceholderScale(0.375f);

    searchMenu->addChildAtPosition(m_searchInput, Anchor::Left, { 5.0f, 0.0f });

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
        model::LeaderboardSection mode;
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
        m_tabs[t.mode] = spr;

        auto tab = Button::createWithNode(
            spr,
            [this, type = t.mode](auto) {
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
    for (auto const& [mode, spr] : m_tabs) spr->select(type == mode);

    m_list->clear();

    m_listener.spawn(
        API::get().getLeaderboard(
            {
                .section = m_tab,
                .stats = m_stats,
            }
        ),
        [this](APIResult<model::LeaderboardPage> res) {}
    );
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