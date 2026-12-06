#include "StatsOverviewPage.hpp"

#include "../util.hpp"

#include <gsv.hpp>

#include <web/Countries.hpp>
#include <web/Leaderboard.hpp>
#include <web/Profile.hpp>

#include <rhatt/ui/utils.hpp>
#include <rhatt/ui/layout.hpp>
#include <rhatt/ui/LinkButton.hpp>

#include <cue/Util.hpp>
#include <cue/RepeatingBackground.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsOverviewPage::init(GJUserScore* score, srv::ProfileHeader const* header) {
    if (!Popup::init({ 455.0f, 270.0f })) return false;

    setID("stats-overview"_spr);

    m_closeBtn->setVisible(false);

    addBackButton(this, [this](auto) { onClose(m_closeBtn); }, BackButtonStyle::Green);

    auto tabMenuLayout = cw::layout::createRow()
                             ->setMainAxisScaling(AxisScaling::Scale)
                             ->setCrossAxisScaling(AxisScaling::None)
                             ->setMaxRelativeScale(0.25f);

    static constexpr auto PADDING_X = 17.5f;
    auto paddedWidth = m_mainLayer->getContentWidth() - PADDING_X;

    auto tabMenu = CCNode::create();
    tabMenu->setID("overview-tab-container");
    tabMenu->setAnchorPoint({ 0.5f, 1.0f });
    tabMenu->setContentWidth(paddedWidth);
    tabMenu->setLayout(tabMenuLayout);

    m_mainLayer->addChildAtPosition(tabMenu, Anchor::Top, { 0.0f, -20.0f });

    struct TabData {
        std::string id;
        ZStringView sprite;
        std::string text;
        LeaderboardSection section;
    };

    auto tabs = std::array{
        TabData{
            "overall-stats-btn",
            "particle_213_001.png",
            "Overall",
            LeaderboardSection::Overall,
        },
        TabData{
            "classic-btn",
            "particle_214_001.png",
            "Classic",
            LeaderboardSection::Classic,
        },
        TabData{
            "platformer-btn",
            "particle_221_001.png",
            "Platformer",
            LeaderboardSection::Platformer,
        },
    };

    for (auto& t : tabs) {
        auto spr = GeodeTabSprite::create(t.sprite, std::move(t.text), 225.0f);
        m_tabs[t.section] = spr;

        auto tab = Button::createWithNode(
            spr,
            [this, type = t.section](auto) {
                if (type != m_tab) loadTab(type);
            }
        );
        tab->setID(std::move(t.id));
        tab->setScaleMultiplier(1.05f);

        tabMenu->addChild(tab);
    };

    tabMenu->updateLayout();

    loadTab(LeaderboardSection::Overall);

    auto playerNode = CCNode::create();
    playerNode->setID("player-info-container");
    playerNode->setAnchorPoint({ 0.5f, 1.0f });
    playerNode->setContentSize({ paddedWidth, 30.f });

    cue::attachBackground(
        playerNode,
        {
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
        }
    );

    m_mainLayer->addChildAtPosition(playerNode, Anchor::Top, { 0.0f, -37.5f });

    auto playerIcon = createPlayerIconFromScore(score);

    cue::rescaleToMatch(playerIcon, playerNode->getContentHeight() - 7.5f);

    playerNode->addChildAtPosition(playerIcon, Anchor::Left, { (playerIcon->getScaledContentWidth() * 0.5f) + 3.75f, 0.0f });

    auto playerName = Label::create(score->m_userName, "bigFont.fnt");
    playerName->setAnchorPoint({ 0.0f, 0.5f });
    playerName->setLimitLabelWidth(playerNode->getContentWidth() - 65.0f, 0.625f);

    playerNode->addChildAtPosition(playerName, Anchor::Left, { playerIcon->getScaledContentWidth() + 8.75f, 0.0f });

    auto countryMenuLayout = cw::layout::createRow(2.5f);

    auto countryMenu = CCNode::create();
    countryMenu->setAnchorPoint({ 1.0f, 0.5f });
    countryMenu->setLayout(countryMenuLayout);

    playerNode->addChildAtPosition(countryMenu, Anchor::Right, { -5.0f, 0.0f });

    auto size = playerNode->getContentHeight() - 10.0f;

    static constexpr auto COUNTRY_FALLBACK = "https://raw.githubusercontent.com/Patrick61804/circle-flags/refs/heads/gh-pages/flags_badge/xx.png";

    auto const createCountryBadge = [countryMenu, size](std::optional<Country> const& country) -> LazySprite* {
        if (country.has_value()) {
            auto badge = LazySprite::create({ size, size });

            badge->setLoadCallback([badge, size](Result<> res) {
                if (res.isErr()) badge->loadFromUrl(COUNTRY_FALLBACK);
                if (res.isOk()) cue::rescaleToMatch(badge, size);
            });

            badge->loadFromUrl(fmt::format("https://raw.githubusercontent.com/Patrick61804/circle-flags/refs/heads/gh-pages/flags_badge/{}.png", string::toLower(country->isoAlpha2)));

            countryMenu->addChild(badge);
            return badge;
        };

        return nullptr;
    };

    createCountryBadge(header->locationData.country1);
    createCountryBadge(header->locationData.country2);

    if (header->locationData.subdivision.has_value()) {
        auto badge = LazySprite::create({ size, size });

        badge->setLoadCallback([badge, size](Result<> res) {
            if (res.isErr()) badge->loadFromUrl(COUNTRY_FALLBACK);
            if (res.isOk()) cue::rescaleToMatch(badge, size);
        });

        badge->loadFromUrl(fmt::format("https://raw.githubusercontent.com/Patrick61804/circle-flags/refs/heads/gh-pages/flags_badge/{}.png", string::toLower(header->locationData.subdivision->isoCode)));

        countryMenu->addChild(badge);
    };

    countryMenu->updateLayout();

    auto statsTabMenuBg = CCNode::create();
    statsTabMenuBg->setID("stats-tabs-container");
    statsTabMenuBg->setContentSize({ paddedWidth - 125.0f, 40.0f });

    cue::attachBackground(
        statsTabMenuBg,
        {
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            // .texture = "GJ_square06.png",
        }
    );

    m_mainLayer->addChildAtPosition(statsTabMenuBg, Anchor::BottomLeft, { PADDING_X / 2.0f, 10.0f });

    auto statsTabMenuLayout = cw::layout::createRow()
                                  ->setMainAxisAlignment(MainAxisAlignment::Even)
                                  ->setMainAxisScaling(AxisScaling::Scale)
                                  ->setCrossAxisScaling(AxisScaling::Scale)
                                  ->setMinRelativeScale(0.475f);

    auto statsTabMenu = CCNode::create();
    statsTabMenu->setAnchorPoint({ 0.5f, 0.5f });
    statsTabMenu->setContentSize(statsTabMenuBg->getContentSize() - 7.5f);
    statsTabMenu->setLayout(statsTabMenuLayout);

    statsTabMenuBg->addChildAtPosition(statsTabMenu, Anchor::Center);

    struct StatsMenuTabData {
        std::string id;
        ZStringView icon;
        ProfileTabs tab;
    };

    auto statsTabs = std::array{
        StatsMenuTabData{
            "overview-btn",
            "GSV_overview.png"_spr,
            ProfileTabs::Overview,
        },
        StatsMenuTabData{
            "completions-btn",
            "dtrack_full_001.png",
            ProfileTabs::Completions,
        },
        StatsMenuTabData{
            "opinions-btn",
            "GSV_opinions.png"_spr,
            ProfileTabs::Opinions,
        },
        StatsMenuTabData{
            "created-btn",
            "GSV_created.png"_spr,
            ProfileTabs::Created,
        },
    };

    auto const createSpr = [](ZStringView icon, bool on) {
        auto spr = CCSprite::createWithSpriteFrameName(icon.c_str());
        if (!on) spr->setColor({ 100, 100, 100 });

        return spr;
    };

    auto const createAdvanced = [&createSpr, &statsTabMenu]() {
        auto advanced = Toggler::create(
            createSpr("dtrack_pillar_001.png", false),
            createSpr("dtrack_pillar_001.png", true)
        );
        advanced->setID("advanced-overview-btn");
        advanced->setScaleMultiplier(1.25f);

        statsTabMenu->addChild(advanced);
    };

    for (auto& tab : statsTabs) {
        auto btn = Toggler::create(
            createSpr(tab.icon, false),
            createSpr(tab.icon, true)
        );
        btn->setID(std::move(tab.id));
        btn->setScaleMultiplier(1.25f);

        statsTabMenu->addChild(btn);

        if (tab.tab == ProfileTabs::Overview) createAdvanced();
    };

    statsTabMenu->updateLayout();

    auto linksMenuBg = CCNode::create();
    linksMenuBg->setID("links-container");
    linksMenuBg->setAnchorPoint({ 1.0f, 0.0f });
    linksMenuBg->setContentSize({ 115.0f, 40.0f });

    cue::attachBackground(
        linksMenuBg,
        {
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            // .texture = "GJ_square06.png",
        }
    );

    m_mainLayer->addChildAtPosition(linksMenuBg, Anchor::BottomRight, { -(PADDING_X / 2.0f), 10.0f });

    auto linksMenuLayout = cw::layout::createRow()
                               ->setMainAxisAlignment(MainAxisAlignment::Even)
                               ->setMainAxisScaling(AxisScaling::Scale)
                               ->setCrossAxisScaling(AxisScaling::Scale)
                               ->setMinRelativeScale(0.475f);

    auto linksMenu = CCNode::create();
    linksMenu->setAnchorPoint({ 0.5f, 0.5f });
    linksMenu->setContentSize(linksMenuBg->getContentSize() - 7.5f);
    linksMenu->setLayout(linksMenuLayout);

    linksMenuBg->addChildAtPosition(linksMenu, Anchor::Center);

    auto linkBtns = std::array{
        cw::LinkButton{
            "website-btn",
            "gsvIcon.png"_spr,
            [header](auto) {
                // TODO
                cw::showAlert(
                    "Profile",
                    "Would you like to <cc>view this profile page</c> on the GSV website?",
                    "No",
                    "Yes",
                    [header](auto, bool ok) {
                        if (ok) web::openLinkInBrowser(fmt::format("https://globalstatsviewer.com/users/{}", header->info.id));
                    }
                );
            },
        },
        cw::LinkButton{
            "supporter-btn",
            "kofiIcon.png"_spr,
            [this](auto) {
                cw::popups::showSupport();
            },
        },
    };

    for (auto& linkBtn : linkBtns) {
        auto btn = Button::createWithSpriteFrameName(
            linkBtn.sprite,
            std::move(linkBtn.callback)
        );
        btn->setID(std::move(linkBtn.id));
        btn->setScaleMultiplier(1.25f);

        linksMenu->addChild(btn);
    };

    linksMenu->updateLayout();

    // struct StatsMenuData {
    //     ProfileTabs tab;
    //     StatsMenuBase* menu;
    // };

    // auto menus = std::array{
    //     StatsMenuData{},
    // };

    return true;
}

void StatsOverviewPage::loadTab(LeaderboardSection type) {
    m_tab = type;
    for (auto const& [section, spr] : m_tabs) spr->select(type == section);
}

void StatsOverviewPage::onEnter() {
    Popup::onEnter();

    if (!GameManager::sharedState()->getGameVariable(GameVar::FastMenu)) {
        m_mainLayer->stopAllActions();
        m_mainLayer->setScale(1.0f);

        auto const winSize = CCDirector::sharedDirector()->getWinSize();
        m_mainLayer->setPosition((winSize.width / 2.0f) + 96.0f, winSize.height / 2.0f);

        m_mainLayer->runAction(
            CCEaseElasticOut::create(
                CCMoveTo::create(0.5f, winSize / 2.0f), 0.5f
            )
        );
    };
}

StatsOverviewPage* StatsOverviewPage::create(GJUserScore* score, srv::ProfileHeader const* header) {
    auto ret = new StatsOverviewPage();
    if (ret->init(score, header)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}