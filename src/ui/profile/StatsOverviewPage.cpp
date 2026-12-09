#include "StatsOverviewPage.hpp"

#include "../util.hpp"

#include <gsv.hpp>

#include <web/Countries.hpp>
#include <web/Leaderboard.hpp>
#include <web/Profile.hpp>
#include <web/Enums.hpp>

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
static constexpr ccColor3B NINESLICE_BROWN{ 104, 58, 35 };

bool StatsOverviewPage::init(GJUserScore* score, srv::ProfileHeader const* header) {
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
        LeaderboardSection mode;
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

    auto playerIcon = createPlayerIcon(score, header->icons);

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

    auto const createCountryBadge = [countryMenu, size](std::optional<Country> const& country) -> cw::WebSprite* {
        if (country.has_value()) {
            auto badge = cw::WebSprite::create({ size, size });

            badge->load(fmt::format("https://globalstatsviewer.com/assets/flags/badges/{}.png", string::toLower(country->isoAlpha2)), [badge, size](Result<ByteSpan> res) {
                if (res.isErr()) badge->load(COUNTRY_FALLBACK, [badge](auto) { badge->cancelLoad(); });
            });

            countryMenu->addChild(badge);
            return badge;
        };

        return nullptr;
    };

    createCountryBadge(header->locationData.country1);
    createCountryBadge(header->locationData.country2);

    if (header->locationData.subdivision.has_value()) {
        auto badge = cw::WebSprite::create({ size, size });

        badge->load(fmt::format("https://raw.githubusercontent.com/Patrick61804/circle-flags/refs/heads/gh-pages/flags_badge/{}.png", string::toLower(header->locationData.subdivision->isoCode)), [badge, size](Result<ByteSpan> res) {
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
            "advanced-overview-btn",
            "dtrack_pillar_001.png",
            ProfileTabs::Advanced,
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
                // TODO
                cw::showAlert(
                    "Profile",
                    "Would you like to <cc>view this profile page</c> on the GSV website?",
                    "No",
                    "Yes",
                    [this, header](auto, bool ok) {
                        static constexpr auto getGamemode = [](LeaderboardSection gm) -> std::string_view {
                            switch (gm) {
                                default: return "overall";

                                case LeaderboardSection::Classic: return "classic";
                                case LeaderboardSection::Platformer: return "platformer";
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

                        if (ok) web::openLinkInBrowser(fmt::format("https://globalstatsviewer.com/users/{}?gamemode={}&tab={}", header->info.id, getGamemode(m_tab), getTab(m_statTab)));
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
        srv::req::getProfileOverview(score->m_accountID),
        [this, paddedWidth](srv::APIResult<srv::ProfileOverview> res) {
            if (res.isErr()) return log::error("{}", res.unwrapErr().detail[0].message);

            m_profile = std::move(res).unwrap();
            auto const& ov = m_profile.overview;

            struct StatsMenuData {
                ProfileTabs tab;
                StatsMenuBase* node;
            };

            auto menus = std::array{
                StatsMenuData{
                    ProfileTabs::Overview,
                    StatsMenuOverall::create(&m_profile, m_tab, { paddedWidth, 110.0f }),
                }
            };

            for (auto const& menu : menus) addStatsMenu(menu.tab, menu.node);

            struct OverviewCellData {
                uint64_t amount;
                FilterType type;
            };

            auto const ovCells = std::array{
                OverviewCellData{
                    ov.stars,
                    FilterType::Stars,
                },
                OverviewCellData{
                    ov.moons,
                    FilterType::Moons,
                },
                OverviewCellData{
                    ov.secretCoins,
                    FilterType::SCoins,
                },
                OverviewCellData{
                    ov.userCoins,
                    FilterType::UCoins,
                },
                OverviewCellData{
                    ov.diamonds,
                    FilterType::Diamonds,
                },
                OverviewCellData{
                    ov.totalDemons,
                    FilterType::TotalDemons,
                },
                OverviewCellData{
                    ov.dailies,
                    FilterType::Dailies,
                },
                OverviewCellData{
                    ov.weeklyDemons,
                    FilterType::Weeklies,
                },
                OverviewCellData{
                    ov.gauntletClassics + ov.gauntletDemons,
                    FilterType::Gauntlets,
                },
            };

            for (auto const& data : ovCells) {
                auto cell = StatsNode::create(data.amount, data.type, { 45.0f, m_overviewRow->getContentHeight() });

                m_overviewRow->addChild(cell);
                m_overviewCells.emplace_back(cell);
            };

            toggleOverviewCells(m_tab);
        }
    );

    loadTab(LeaderboardSection::Overall);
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

void StatsOverviewPage::addStatsMenu(ProfileTabs type, StatsMenuBase* menu) {
    m_mainLayer->addChildAtPosition(menu, Anchor::Center, { 0.0f, -20.0f });
    m_statMenus[type] = menu;
}

void StatsOverviewPage::loadTab(LeaderboardSection type) {
    m_tab = type;

    for (auto const& [mode, spr] : m_tabs) spr->select(type == mode);
    // m_statMenus[m_statTab]->setMode(type);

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

void StatsOverviewPage::toggleOverviewCells(LeaderboardSection type) {
    for (auto& cell : m_overviewCells) cell->toggleForMode(type);
    m_overviewRow->updateLayout();

    if (auto const c = m_statMenus.find(m_statTab); c != m_statMenus.end()) c->second->setMode(type);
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

std::optional<ZStringView> StatsNode::getSprite(FilterType type) noexcept {
    switch (type) {
        default: return std::nullopt;

        case FilterType::Stars: return "particle_47_001.png";
        case FilterType::Moons: return "particle_208_001.png";
        case FilterType::SCoins: return "particle_311_001.png";
        case FilterType::UCoins: return "particle_312_001.png";
        case FilterType::Diamonds: return "particle_51_001.png";
        case FilterType::TotalDemons: return "particle_60_001.png";
        case FilterType::Dailies: return "particle_226_001.png";
        case FilterType::Weeklies: return "weeklyEmoji.png"_spr;
        case FilterType::Gauntlets: return "gauntletEmoji.png"_spr;
    };
}

bool StatsNode::init(uint64_t amount, FilterType type, CCSize const& size) {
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

void StatsNode::toggleForMode(LeaderboardSection type) {
    static std::unordered_map<FilterType, LeaderboardSection> const types{
        { FilterType::Stars, LeaderboardSection::Classic },
        { FilterType::Moons, LeaderboardSection::Platformer },
        { FilterType::SCoins, LeaderboardSection::Overall },
        { FilterType::UCoins, LeaderboardSection::Overall },
        { FilterType::Diamonds, LeaderboardSection::Overall },
        { FilterType::TotalDemons, LeaderboardSection::Overall },
        { FilterType::Dailies, LeaderboardSection::Classic },
        { FilterType::Weeklies, LeaderboardSection::Classic },
        { FilterType::Gauntlets, LeaderboardSection::Classic },
    };

    if (auto const it = types.find(m_type); it != types.end()) return setVisible((type == LeaderboardSection::Overall || it->second == LeaderboardSection::Overall) || it->second == type);

    setVisible(false);
}

StatsNode* StatsNode::create(uint64_t amount, FilterType type, CCSize const& size) {
    auto ret = new StatsNode();
    if (ret->init(amount, type, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}