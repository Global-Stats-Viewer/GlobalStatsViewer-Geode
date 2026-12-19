#include "StatsOverviewPage.hpp"

#include "stats/Menus.hpp"

#include <ui/util.hpp>

#include <gsv.hpp>

#include <web/API.hpp>

#include <rhatt/ui/utils.hpp>
#include <rhatt/ui/layout.hpp>
#include <rhatt/ui/LinkButton.hpp>
#include <rhatt/ui/nodes/WebSprite.hpp>

#include <cue/Util.hpp>
#include <cue/RepeatingBackground.hpp>

#include <Geode/ui/Style.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

static constexpr auto PADDING_X = 17.5f;

bool StatsOverviewPage::init(GJUserScore* score, model::ProfileHeader const* header) {
    m_gdID = score->m_accountID;

    if (!Popup::init({ 455.0f, 270.0f })) return false;

    setID("stats-overview"_spr);

    m_closeBtn->setVisible(false);
    m_closeBtn->setEnabled(false);

    addBackButton(this, [this](auto) { onClose(m_closeBtn); }, BackButtonStyle::Green);

    auto tabMenuLayout = cw::layout::createRow()
                             ->setMainAxisScaling(AxisScaling::Scale)
                             ->setCrossAxisScaling(AxisScaling::None)
                             ->setMaxRelativeScale(0.25f);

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
        model::LeaderboardSection mode;
    };

    auto tabs = std::array{
        TabData{
            "overall-stats-btn",
            "particle_213_001.png",
            "Overall",
            model::LeaderboardSection::Overall,
        },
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
    };

    m_tabs.reserve(tabs.size());

    for (auto& t : tabs) {
        auto spr = GeodeTabSprite::create(t.sprite, std::move(t.text), 225.0f);
        m_tabs[t.mode] = spr;

        auto tab = Button::createWithNode(
            spr,
            [this, type = t.mode](auto) {
                if (type != m_tab) loadTab(type);
            }
        );
        tab->setID(std::move(t.id));
        tab->setScaleMultiplier(1.05f);

        tabMenu->addChild(tab);
    };

    tabMenu->updateLayout();

    auto playerNode = CCNode::create();
    playerNode->setID("player-info-container");
    playerNode->setAnchorPoint({ 0.5f, 1.0f });
    playerNode->setContentSize({ paddedWidth, 30.0f });

    cue::attachBackground(
        playerNode,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = 0.75f,
            .texture = "black-square.png"_gode,
        }
    );

    m_mainLayer->addChildAtPosition(playerNode, Anchor::Top, { 0.0f, -35.0f });

    auto playerIcon = createPlayerIcon(score, header->gdIcons);

    cue::rescaleToMatch(playerIcon, playerNode->getContentHeight() - 10.0f);

    playerNode->addChildAtPosition(playerIcon, Anchor::Left, { (playerIcon->getScaledContentWidth() * 0.5f) + 5.0f, 0.0f });

    auto playerName = Label::create(score->m_userName, "bigFont.fnt");
    playerName->setAnchorPoint({ 0.0f, 0.5f });
    playerName->setLimitLabelWidth(playerNode->getContentWidth() - 65.0f, 0.6f);

    playerNode->addChildAtPosition(playerName, Anchor::Left, { playerIcon->getScaledContentWidth() + 10.0f, 0.0f });

    auto countryMenuLayout = cw::layout::createRow(2.5f);

    auto countryMenu = CCNode::create();
    countryMenu->setAnchorPoint({ 1.0f, 0.5f });
    countryMenu->setLayout(countryMenuLayout);

    playerNode->addChildAtPosition(countryMenu, Anchor::Right, { -5.0f, 0.0f });

    auto size = playerNode->getContentHeight() - 10.0f;

    static constexpr auto COUNTRY_FALLBACK = "https://api.globalstatsviewer.com/v3/images/flags/badges/xx.png";

    auto const createCountryBadge = [countryMenu, size](std::optional<model::Country> const& country) -> cw::WebSprite* {
        if (country.has_value()) {
            auto badge = cw::WebSprite::create({ size, size });

            badge->load(fmt::format("https://api.globalstatsviewer.com/v3/images/flags/badges/{}.png", string::toLower(country->isoAlpha2.value_or("xx"))), [badge, size](Result<ByteSpan> res) {
                if (res.isErr()) badge->load(COUNTRY_FALLBACK, [badge](auto) { badge->cancelLoad(); });
            });

            countryMenu->addChild(badge);
            return badge;
        };

        return nullptr;
    };

    createCountryBadge(header->locationData.country);
    createCountryBadge(header->locationData.country_2);

    if (header->locationData.subdivision.has_value()) {
        auto badge = cw::WebSprite::create({ size, size });

        badge->load(fmt::format("https://globalstatsviewer.com/assets/flags/badges/{}.png", string::toLower(header->locationData.subdivision->isoCode)), [badge, size](Result<ByteSpan> res) {
            if (res.isErr()) badge->load(COUNTRY_FALLBACK, [badge](auto) { badge->cancelLoad(); });
        });

        countryMenu->addChild(badge);
    };

    countryMenu->updateLayout();

    auto statsTabMenu = addGenericMenu(
        m_mainLayer,
        { paddedWidth - 115.0f, 40.0f },
        {},
        Anchor::BottomLeft,
        { PADDING_X / 2.0f, 10.0f }
    );
    statsTabMenu->getParent()->setID("stats-tabs-container");

    struct StatsMenuTabData {
        std::string id;
        ZStringView icon;
        ProfileStatsTabs tab;
    };

    auto statsTabs = std::array{
        StatsMenuTabData{
            "overview-btn",
            "GSV_overview.png"_spr,
            ProfileStatsTabs::Overview,
        },
        StatsMenuTabData{
            "completions-btn",
            "dtrack_full_001.png",
            ProfileStatsTabs::Completions,
        },
        StatsMenuTabData{
            "opinions-btn",
            "GSV_opinions.png"_spr,
            ProfileStatsTabs::Opinions,
        },
        StatsMenuTabData{
            "created-btn",
            "GSV_created.png"_spr,
            ProfileStatsTabs::Created,
        },
        StatsMenuTabData{
            "compare-btn",
            "GSV_compare.png"_spr,
            ProfileStatsTabs::Compare,
        },
        StatsMenuTabData{
            "history-btn",
            "GSV_history.png"_spr,
            ProfileStatsTabs::History,
        },
    };

    auto const createSpr = [](ZStringView icon, bool on) {
        auto spr = CCSprite::createWithSpriteFrameName(icon.c_str());
        if (!on) spr->setColor({ 100, 100, 100 });

        return spr;
    };

    m_statTabs.reserve(statsTabs.size());

    for (auto& tab : statsTabs) {
        auto btn = Toggler::create(
            createSpr(tab.icon, false),
            createSpr(tab.icon, true),
            [this, type = tab.tab](Toggler* sender, bool toggled) {
                if (toggled) loadStatTab(type);
            }
        );
        btn->setID(std::move(tab.id));
        btn->setScaleMultiplier(1.125f);

        m_statTabs[tab.tab] = btn;

        statsTabMenu->addChild(btn);
    };

    statsTabMenu->updateLayout();

    auto linksMenu = addGenericMenu(
        m_mainLayer,
        { 105.0f, 40.0f },
        { 1.0f, 0.0f },
        Anchor::BottomRight,
        { -(PADDING_X / 2.0f), 10.0f }
    );
    linksMenu->getParent()->setID("links-container");

    auto linkBtns = std::array{
        cw::LinkButton{
            "website-btn",
            "gsvIcon.png"_spr,
            [this, header](auto) {
                static constexpr auto getGamemode = [](model::LeaderboardSection gm) -> std::string_view {
                    switch (gm) {
                        default: return "overall";

                        case model::LeaderboardSection::Classic: return "classic";
                        case model::LeaderboardSection::Platformer: return "platformer";
                    };
                };

                static constexpr auto getTab = [](ProfileStatsTabs tab) -> std::string_view {
                    switch (tab) {
                        default: return "overview";

                        case ProfileStatsTabs::Completions: return "completions";
                        case ProfileStatsTabs::Opinions: return "opinions";
                        case ProfileStatsTabs::Created: return "created";
                        case ProfileStatsTabs::Compare: return "compare";
                    };
                };

                cw::showAlert(
                    "Profile",
                    "Would you like to <cc>view this profile page</c> on the <cp>GSV website</c>?",
                    "No",
                    "Yes",
                    [this, header](auto, bool ok) {
                        if (ok) web::openLinkInBrowser(fmt::format("https://globalstatsviewer.com/users/{}?gamemode={}&tab={}", header->playerInfo.id, getGamemode(m_tab), getTab(m_statTab)));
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
        btn->setScaleMultiplier(1.125f);

        linksMenu->addChild(btn);
    };

    linksMenu->updateLayout();

    loadTab(model::LeaderboardSection::Overall);
    loadStatTab(ProfileStatsTabs::Overview);

    return true;
}

Ref<StatsMenuBase> StatsOverviewPage::lazyLoadStatMenu(ProfileStatsTabs tab) {
    if (auto const it = m_statMenus.find(tab); it != m_statMenus.end()) return it->second;

    CCSize const menuSize{ m_mainLayer->getContentWidth() - PADDING_X, 150.0f };

    switch (tab) {
        default: return nullptr;

#define ADD_MENU(T) addStatMenu(tab, T::create(m_gdID, m_tab, menuSize))

        case ProfileStatsTabs::Overview: ADD_MENU(StatsMenuOverall); break;
        case ProfileStatsTabs::Completions: ADD_MENU(StatsMenuCompletions); break;
        case ProfileStatsTabs::Created: ADD_MENU(StatsMenuCreated); break;
    };

    if (auto const it = m_statMenus.find(tab); it != m_statMenus.end()) return it->second;
    return nullptr;
}

void StatsOverviewPage::addStatMenu(ProfileStatsTabs tab, StatsMenuBase* menu) {
    menu->setVisible(false);
    m_mainLayer->addChildAtPosition(menu, Anchor::Bottom, { 0.0f, 52.5f });
    m_statMenus[tab] = menu;
}

void StatsOverviewPage::loadTab(model::LeaderboardSection type) {
    m_tab = type;

    for (auto const& [mode, spr] : m_tabs) spr->select(type == mode);
    if (auto const c = m_statMenus.find(m_statTab); c != m_statMenus.end()) c->second->setMode(type);
}

void StatsOverviewPage::loadStatTab(ProfileStatsTabs type) {
    if (auto tabMenu = lazyLoadStatMenu(type)) {
        if (auto const c = m_statMenus.find(m_statTab); c != m_statMenus.end()) c->second->setVisible(false);

        tabMenu->setVisible(true);
        tabMenu->setMode(m_tab);
    } else {
        type = m_statTab;
    };

    m_statTab = type;

    for (auto& [section, toggler] : m_statTabs) {
        if (type != section) toggler->setToggled(false, true);
        if (type == section && !toggler->isToggled()) toggler->setToggled(true);

        toggler->setEnabled(!toggler->isToggled());
    };
}

void StatsOverviewPage::onEnter() {
    Popup::onEnter();

    if (!GameManager::sharedState()->getGameVariable(GameVar::FastMenu)) {
        m_mainLayer->stopAllActions();
        m_mainLayer->setScale(1.0f);

        auto const winSize = CCDirector::sharedDirector()->getWinSize();

        auto const pos = isWindowWide() ? CCPoint{ (winSize.width / 2.0f) + 96.0f, winSize.height / 2.0f } : CCPoint{ winSize.width / 2.0f, (winSize.height / 2.0f) - 96.0f };
        m_mainLayer->setPosition(pos);

        m_mainLayer->runAction(
            CCEaseElasticOut::create(
                CCMoveTo::create(0.5f, winSize / 2.0f), 0.5f
            )
        );
    };
}

StatsOverviewPage* StatsOverviewPage::create(GJUserScore* score, model::ProfileHeader const* header) {
    auto ret = new StatsOverviewPage();
    if (ret->init(score, header)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

CCNode* gsv::ui::addGenericMenu(CCNode* to, CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset) {
    auto container = CCNode::create();
    container->setAnchorPoint(anchorPoint);
    container->setContentSize(size);

    auto bg = cue::attachBackground(
        container,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .texture = "GJ_square06.png",
        }
    );
    bg->setColor(NINESLICE_BROWN);

    to->addChildAtPosition(container, anchorPos, anchorOffset);

    auto menuLayout = cw::layout::createRow()
                          ->setMainAxisAlignment(MainAxisAlignment::Even)
                          ->setMainAxisScaling(AxisScaling::None)
                          ->setCrossAxisScaling(AxisScaling::None)
                          ->setMinRelativeScale(0.475f);

    auto menu = CCNode::create();
    menu->setID("main-menu");
    menu->setAnchorPoint({ 0.5f, 0.5f });
    menu->setContentSize(container->getContentSize() - 5.0f);
    menu->setLayout(menuLayout);

    container->addChildAtPosition(menu, Anchor::Center);

    return menu;
}