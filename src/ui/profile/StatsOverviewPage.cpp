#include "StatsOverviewPage.hpp"

#include "../util.hpp"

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
    if (!Popup::init({ 455.0f, 270.0f })) return false;

    setID("stats-overview"_spr);

    m_closeBtn->setVisible(false);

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

    m_mainLayer->addChildAtPosition(playerNode, Anchor::Top, { 0.0f, -37.5f });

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

    static constexpr auto COUNTRY_FALLBACK = "https://globalstatsviewer.com/assets/flags/badges/xx.png";

    auto const createCountryBadge = [countryMenu, size](std::optional<model::Country> const& country) -> cw::WebSprite* {
        if (country.has_value()) {
            auto badge = cw::WebSprite::create({ size, size });

            badge->load(fmt::format("https://globalstatsviewer.com/assets/flags/badges/{}.png", string::toLower(country->isoAlpha2.value_or("xx"))), [badge, size](Result<ByteSpan> res) {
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

    auto statsTabMenu = createMenu(
        { paddedWidth - 115.0f, 40.0f },
        {},
        Anchor::BottomLeft,
        { PADDING_X / 2.0f, 10.0f }
    );
    statsTabMenu->getParent()->setID("stats-tabs-container");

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
        StatsMenuTabData{
            "compare-btn",
            "GSV_compare.png"_spr,
            ProfileTabs::Compare,
        },
        StatsMenuTabData{
            "history-btn",
            "GSV_history.png"_spr,
            ProfileTabs::History,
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

    auto linksMenu = createMenu(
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

                static constexpr auto getTab = [](ProfileTabs tab) -> std::string_view {
                    switch (tab) {
                        default: return "overview";

                        case ProfileTabs::Completions: return "completions";
                        case ProfileTabs::Opinions: return "opinions";
                        case ProfileTabs::Created: return "created";
                        case ProfileTabs::Compare: return "compare";
                    };
                };

                // TODO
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

    m_overviewRow = createMenu(
        { paddedWidth, 18.75f },
        { 0.5f, 1.0f },
        Anchor::Top,
        { 0.0f, -72.5f }
    );
    m_overviewRow->getParent()->setID("stats-overview-container");
    m_overviewRow->getLayout<SimpleAxisLayout>()->setGap(2.5f);

    m_overviewTask.spawn(
        API::get().getProfileOverview(model::ProfileID::gd(score->m_accountID)),
        [this, score, paddedWidth](APIResult<model::ProfileOverview> res) {
            if (res.isErr()) return log::error("{}", res.unwrapErr().toString());

            m_profile = std::move(res).unwrap();
            auto const& ov = m_profile.overviewData.gd;

            struct StatsMenuData {
                ProfileTabs tab;
                StatsMenuBase* node;
            };

            CCSize const menuSize{ paddedWidth, 115.0f };

            auto menus = std::array{
                StatsMenuData{
                    ProfileTabs::Overview,
                    StatsMenuOverall::create(&m_profile, m_tab, menuSize),
                },
                StatsMenuData{
                    ProfileTabs::Completions,
                    StatsMenuCompletions::create(score->m_accountID, m_tab, menuSize),
                },
            };

            for (auto& menu : menus) addStatMenu(menu.tab, menu.node);

            struct OverviewCellData {
                uint64_t amount;
                model::LeaderboardStat type;
            };

            auto const ovCells = std::array{
                OverviewCellData{
                    ov.stars,
                    model::LeaderboardStat::Stars,
                },
                OverviewCellData{
                    ov.moons,
                    model::LeaderboardStat::Moons,
                },
                OverviewCellData{
                    ov.secretCoins,
                    model::LeaderboardStat::SecretCoins,
                },
                OverviewCellData{
                    ov.userCoins,
                    model::LeaderboardStat::UserCoins,
                },
                OverviewCellData{
                    ov.diamonds,
                    model::LeaderboardStat::Diamonds,
                },
                OverviewCellData{
                    m_profile.overviewData.demonsTotal.value_or(0),
                    model::LeaderboardStat::TotalDemons,
                },
                OverviewCellData{
                    ov.dailies,
                    model::LeaderboardStat::Dailies,
                },
                OverviewCellData{
                    ov.weeklyDemons,
                    model::LeaderboardStat::Weeklies,
                },
                OverviewCellData{
                    ov.gauntlets + ov.gauntletDemons,
                    model::LeaderboardStat::Gauntlets,
                },
            };

            for (auto const& data : ovCells) {
                auto cell = StatsNode::create(data.amount, data.type, { 45.0f, m_overviewRow->getContentHeight() });

                m_overviewRow->addChild(cell);
                m_overviewCells.emplace_back(cell);
            };

            loadTab(m_tab);
            loadStatTab(m_statTab);
        }
    );

    loadTab(model::LeaderboardSection::Overall);
    loadStatTab(ProfileTabs::Overview);

    return true;
}

CCNode* StatsOverviewPage::createMenu(CCSize const& size, CCPoint const& anchorPoint, Anchor anchorPos, CCPoint const& anchorOffset) {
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

    m_mainLayer->addChildAtPosition(container, anchorPos, anchorOffset);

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

void StatsOverviewPage::addStatMenu(ProfileTabs tab, StatsMenuBase* menu) {
    menu->setVisible(false);
    m_mainLayer->addChildAtPosition(menu, Anchor::Center, { 0.0f, -20.0f });
    m_statMenus[tab] = menu;
}

void StatsOverviewPage::loadTab(model::LeaderboardSection type) {
    m_tab = type;

    for (auto const& [mode, spr] : m_tabs) spr->select(type == mode);
    if (auto const c = m_statMenus.find(m_statTab); c != m_statMenus.end()) c->second->setMode(type);

    toggleOverviewCells(type);
}

void StatsOverviewPage::loadStatTab(ProfileTabs type) {
    if (auto const it = m_statMenus.find(type); it != m_statMenus.end()) {
        if (auto const c = m_statMenus.find(m_statTab); c != m_statMenus.end()) c->second->setVisible(false);
        it->second->setVisible(true);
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

void StatsOverviewPage::toggleOverviewCells(model::LeaderboardSection type) {
    for (auto& cell : m_overviewCells) cell->toggleForMode(type);
    m_overviewRow->updateLayout();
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

StatsOverviewPage* StatsOverviewPage::create(GJUserScore* score, model::ProfileHeader const* header) {
    auto ret = new StatsOverviewPage();
    if (ret->init(score, header)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

std::optional<ZStringView> StatsNode::getSprite(model::LeaderboardStat type) noexcept {
    switch (type) {
        default: return std::nullopt;

        case model::LeaderboardStat::Stars: return "particle_47_001.png";
        case model::LeaderboardStat::Moons: return "particle_208_001.png";
        case model::LeaderboardStat::SecretCoins: return "particle_311_001.png";
        case model::LeaderboardStat::UserCoins: return "particle_312_001.png";
        case model::LeaderboardStat::Diamonds: return "particle_51_001.png";
        case model::LeaderboardStat::TotalDemons: return "particle_60_001.png";
        case model::LeaderboardStat::Dailies: return "particle_226_001.png";
        case model::LeaderboardStat::Weeklies: return "weeklyEmoji.png"_spr;
        case model::LeaderboardStat::Gauntlets: return "gauntletEmoji.png"_spr;
    };
}

bool StatsNode::init(uint64_t amount, model::LeaderboardStat type, CCSize const& size) {
    m_type = type;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.5f });

    cue::attachBackground(
        this,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = -0.25f,
            .texture = "black-square.png"_gode,
        }
    );

    auto icon = CCSprite::createWithSpriteFrameName(getSprite(type)->c_str());
    icon->setAnchorPoint({ 1.0f, 0.5f });

    icon->setScale((getContentHeight() - 5.0f) / icon->getScaledContentHeight());

    // we need a better func for commas probably
    auto label = Label::create(GameToolbox::pointsToString(amount), "bigFont.fnt");
    label->setLimitLabelWidth(getContentWidth() - icon->getScaledContentWidth() - 5.0f, 0.275f);

    auto node = CCNode::create();
    node->setID("main-container");
    node->setAnchorPoint({ 0.5f, 0.5f });
    node->setContentSize(getContentSize() - 1.25f);
    node->setLayout(cw::layout::createRow(2.5f));

    addChildAtPosition(node, Anchor::Center);

    node->addChild(label);
    node->addChild(icon);

    node->updateLayout();

    return true;
}

void StatsNode::toggleForMode(model::LeaderboardSection type) {
    static std::unordered_map<model::LeaderboardStat, model::LeaderboardSection> const types{
        { model::LeaderboardStat::Stars, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Moons, model::LeaderboardSection::Platformer },
        { model::LeaderboardStat::SecretCoins, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::UserCoins, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::Diamonds, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::TotalDemons, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::Dailies, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Weeklies, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Gauntlets, model::LeaderboardSection::Classic },
    };

    if (auto const it = types.find(m_type); it != types.end()) return setVisible((type == model::LeaderboardSection::Overall || it->second == model::LeaderboardSection::Overall) || it->second == type);

    setVisible(false);
}

StatsNode* StatsNode::create(uint64_t amount, model::LeaderboardStat type, CCSize const& size) {
    auto ret = new StatsNode();
    if (ret->init(amount, type, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}