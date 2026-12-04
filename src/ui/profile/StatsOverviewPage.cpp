#include "StatsOverviewPage.hpp"

#include <gsv.hpp>

#include <rhatt/prelude.h>

#include <cue/RepeatingBackground.hpp>

using namespace geode::prelude;
using namespace gsv::ui;

bool StatsOverviewPage::init(GJUserScore* score, srv::ProfileHeader const& header) {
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

    createCountryBadge(header.locationData.country1);
    createCountryBadge(header.locationData.country2);

    if (header.locationData.subdivision.has_value()) {
        auto badge = LazySprite::create({ size, size });

        badge->setLoadCallback([badge, size](Result<> res) {
            if (res.isErr()) badge->loadFromUrl(COUNTRY_FALLBACK);
            if (res.isOk()) cue::rescaleToMatch(badge, size);
        });

        badge->loadFromUrl(fmt::format("https://raw.githubusercontent.com/Patrick61804/circle-flags/refs/heads/gh-pages/flags_badge/{}.png", string::toLower(header.locationData.subdivision->isoCode)));

        countryMenu->addChild(badge);
    };

    countryMenu->updateLayout();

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

StatsOverviewPage* StatsOverviewPage::create(GJUserScore* score, srv::ProfileHeader const& header) {
    auto ret = new StatsOverviewPage();
    if (ret->init(score, header)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}