#include "StatsMenus.hpp"

#include "DiffNodes.hpp"
#include "StatsOverviewPage.hpp"

#include <gsv.hpp>

#include <ui/ranks.hpp>

#include <web/types/Leaderboard.hpp>
#include <web/types/Profile.hpp>

#include <cue/Util.hpp>

#include <Geode/Bindings.hpp>
#include <Geode/ui/Label.hpp>

#include <Geode/cocos/misc_nodes/CCClippingNode.h>
#include <Geode/cocos/misc_nodes/CCProgressTimer.h>

#include <rhatt/util/colors.hpp>
#include <rhatt/util/strings.hpp>

#include <rhatt/ui/consts.hpp>
#include <rhatt/ui/layout.hpp>
#include <rhatt/ui/nodes/WebSprite.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsMenuBase::init(model::LeaderboardSection mode, CCSize const& size) {
    m_sectionType = mode;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.0f });
    ignoreAnchorPointForPosition(false);

    m_mainLayer = CCLayer::create();
    m_mainLayer->setID("main-layer");
    m_mainLayer->setAnchorPoint({ 0.5f, 0.5f });
    m_mainLayer->setContentSize(getContentSize());
    m_mainLayer->ignoreAnchorPointForPosition(false);

    addChildAtPosition(m_mainLayer, Anchor::Center);

    return true;
}

void StatsMenuBase::loadMode(model::LeaderboardSection mode) {
    m_mainLayer->removeAllChildren();

    switch (mode) {
        default: return;

        case model::LeaderboardSection::Overall: return setupOverall();
        case model::LeaderboardSection::Classic: return setupClassic();
        case model::LeaderboardSection::Platformer: return setupPlat();
    }
}

void StatsMenuBase::setMode(model::LeaderboardSection mode) {
    if (mode == m_sectionType) return;

    m_sectionType = mode;
    loadMode(mode);
}

model::LeaderboardSection StatsMenuBase::getMode() const noexcept {
    return m_sectionType;
}

bool StatsMenuOverall::init(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    if (!StatsMenuBase::init(mode, size)) return false;

    setID("overall-stats-menu");

    m_overviewRow = addGenericMenu(
        this,
        { getContentWidth(), 18.75f },
        { 0.5f, 1.0f },
        Anchor::Top
    );
    m_overviewRow->getParent()->setID("stats-overview-container");
    m_overviewRow->getLayout<SimpleAxisLayout>()->setGap(2.5f);

    m_task.spawn(
        API::get().getProfileOverview(model::ProfileID::gd(id)),
        [this](APIResult<model::ProfileOverview> res) {
            if (res.isErr()) return log::error("{}", res.unwrapErr().toString());

            m_profile = std::move(res).unwrap();
            auto const& ov = m_profile->overviewData.gd;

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
                    m_profile->overviewData.demonsTotal.value_or(0),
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

            loadMode(getMode());
        }
    );

    return true;
}

void StatsMenuOverall::toggleOverviewCells(model::LeaderboardSection type) {
    for (auto& cell : m_overviewCells) cell->toggleForMode(type);
    m_overviewRow->updateLayout();
}

CCNode* StatsMenuOverall::createScoreFrame(CCSize const& size, model::LeaderboardSection mode) {
    std::string id = [mode]() {
        switch (mode) {
            default: return "frame";

            case model::LeaderboardSection::Classic: return "classic-frame";
            case model::LeaderboardSection::Platformer: return "plat-frame";
        };
    }();

    auto frame = CCNode::create();
    frame->setID(std::move(id));
    frame->setAnchorPoint({ 0.5f, 0.0f });
    frame->setContentSize(size);

    auto bg = cue::attachBackground(
        frame,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = -0.5f,
            .zOrder = -9,
        }
    );

    auto clip = CCClippingNode::create(bg);
    clip->setAnchorPoint({ 0.5f, 0.5f });
    clip->setContentSize(frame->getContentSize());
    clip->setAlphaThreshold(0.0f);
    clip->setZOrder(-1);

    frame->addChildAtPosition(clip, Anchor::Center);

    cue::attachBackground(
        clip,
        {
            .opacity = 255,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = 0.25f,
            .texture = "black-square.png"_gode,
            .zOrder = 9,
            .id = "",
        }
    );

    auto overContainer = cue::createBackground(
        frame->getContentSize() - 8.75f,
        {
            .opacity = 165,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = -0.375f,
            .id = "overlay-container",
        }
    );

    frame->addChildAtPosition(overContainer, Anchor::Center);

    std::string sectionName = [mode]() {
        switch (mode) {
            default: return "Unknown error";

            case model::LeaderboardSection::Classic: return "Classic";
            case model::LeaderboardSection::Platformer: return "Platformer";
        };
    }();

    ccColor3B const labelColor = [mode]() {
        switch (mode) {
            default: return cw::colors::white;

            case model::LeaderboardSection::Classic: return cw::colors::yellow;
            case model::LeaderboardSection::Platformer: return cw::colors::cyan;
        };
    }();

    auto label = Label::create(std::move(sectionName), "bigFont.fnt");
    label->setID("title-label");
    label->setScale(0.625f);
    label->setAnchorPoint({ 0.5f, 1.0f });
    label->setColor(labelColor);

    overContainer->addChildAtPosition(label, Anchor::Top, { 0.0f, -4.25f });

    auto inner = CCNode::create();
    inner->setID("inner-container");
    inner->setAnchorPoint({ 0.5f, 0.5f });
    inner->setContentSize({ 225.0f, overContainer->getContentHeight() - 45.0f });

    overContainer->addChildAtPosition(inner, Anchor::Center, { 0.0f, -10.0f });

    auto hardest = [this, mode]() -> std::optional<int64_t> {
        switch (mode) {
            default: return std::nullopt;

            case model::LeaderboardSection::Classic: return m_profile->overviewData.hardestClassic;
            case model::LeaderboardSection::Platformer: return m_profile->overviewData.hardestPlatformer;
        };
    }();

    auto const levelIt = hardest.has_value() ? m_profile->levelData.find(*hardest) : m_profile->levelData.end();

    auto labelLayout = cw::layout::createRow()
                           ->setMainAxisScaling(AxisScaling::None);

    auto labelContainer = CCNode::create();
    labelContainer->setID("label-container");
    labelContainer->setAnchorPoint({ 0.5f, 0.0f });
    labelContainer->setContentWidth(inner->getContentWidth() - 12.5f);
    labelContainer->setLayout(labelLayout);

    inner->addChildAtPosition(labelContainer, Anchor::Bottom, { 0.0f, 2.5f });

    auto hardestLabel = Label::create("No hardest on record", cw::font::geode::bold);
    hardestLabel->setID("hardest-label");
    hardestLabel->setAnchorPoint({ 0.5f, 0.0f });
    hardestLabel->setLimitLabelWidth(labelContainer->getContentWidth() - 12.5f, 0.675f);

    if (levelIt != m_profile->levelData.end()) {
        auto thumbnail = cw::WebSprite::create(clip->getContentSize());
        thumbnail->setID("level-thumbnail");
        thumbnail->setOpacity(50);

        thumbnail->load(
            fmt::format("https://levelthumbs.prevter.me/thumbnail/{}/medium", *hardest),
            [thumbnail, frame](auto) {
                thumbnail->rescaleContainer();
                thumbnail->setScale(frame->getContentWidth() / thumbnail->getScaledContentWidth());
            }
        );

        clip->addChildAtPosition(thumbnail, Anchor::Center);

        auto const& level = levelIt->second;

        static constexpr auto getRealDiff = [](uint8_t gsvDiff) {
            if (gsvDiff == 10) return GJDifficulty::Demon;
            if (gsvDiff >= 8) gsvDiff--;

            return (GJDifficulty)(gsvDiff - 1);
        };

        auto hardestIcon = GJDifficultySprite::create((int)getRealDiff(static_cast<uint8_t>(level.difficulty.value_or(model::Difficulty::NA))), GJDifficultyName::Short);
        hardestIcon->updateFeatureState((GJFeatureState)level.rating.value_or(model::Rating::None));

        cue::rescaleToMatch(hardestIcon, 17.5f);

        labelContainer->addChild(hardestIcon);

        hardestLabel->setText(fmt::format("{}", level.levelName.value_or("")));

        labelContainer->addChild(hardestLabel);

        labelContainer->updateLayout();

        auto hLabel = Label::create("Hardest Level", "bigFont.fnt");
        hLabel->setScale(0.325f);
        hLabel->setAnchorPoint({ 0.5f, 0.0f });
        hLabel->setOpacity(150);

        inner->addChildAtPosition(hLabel, Anchor::Bottom, { 0.0f, (labelContainer->getScaledContentHeight() * 1.125f) + labelContainer->getPositionY() });

        auto levelPtsLabel = Label::create(fmt::format("{} Points", GameToolbox::pointsToString(level.points)), cw::font::geode::mono);
        levelPtsLabel->setID("level-points-label");
        levelPtsLabel->setAnchorPoint({ 0.5f, 0.0f });
        levelPtsLabel->setScale(0.5f);
        levelPtsLabel->setOpacity(225);
        levelPtsLabel->setColor(cw::colors::gray);

        overContainer->addChildAtPosition(levelPtsLabel, Anchor::Bottom, { 0.0f, 5.0f });
    } else {
        labelContainer->addChild(hardestLabel);
        labelContainer->updateLayout();
    };

    uint64_t points = [this, mode]() {
        switch (mode) {
            default: return (uint64_t)0;

            case model::LeaderboardSection::Classic: return static_cast<uint64_t>(m_profile->overviewData.points);
            case model::LeaderboardSection::Platformer: return static_cast<uint64_t>(m_profile->overviewData.pointsPlatformer);
        };
    }();

    auto pointsLabel = Label::create(fmt::format("GSV Points: {}", numToAbbreviatedString(points)), cw::font::geode::regular);
    pointsLabel->setID("points-label");
    pointsLabel->setScale(0.675f);
    pointsLabel->setAnchorPoint({ 0.0f, 1.0f });

    inner->addChildAtPosition(pointsLabel, Anchor::TopLeft, { 8.75f, -2.5f });

    uint64_t rank = [this, mode]() {
        switch (mode) {
            default: return (uint64_t)0;

            case model::LeaderboardSection::Classic: return m_profile->ranks.rankClassic.value_or(0);
            case model::LeaderboardSection::Platformer: return m_profile->ranks.rankPlatformer.value_or(0);
        };
    }();

    auto rankLabel = Label::create(fmt::format("Rank: #{}", rank), cw::font::geode::bold);
    rankLabel->setID("rank-label");
    rankLabel->setScale(0.75f);
    rankLabel->setAnchorPoint({ 0.0f, 1.0f });

    inner->addChildAtPosition(rankLabel, Anchor::TopLeft, { 8.75f, -20.0f });

    if (auto data = getDataForRank(rank); data.has_value()) {
        auto const& obj = (*data).get();

        rankLabel->setColor(obj.color);

        auto rankTrophy = CCSprite::createWithSpriteFrameName(obj.sprite.c_str());
        rankTrophy->setID("rank-icon");
        rankTrophy->setAnchorPoint({ 1.0f, 0.5f });

        cue::rescaleToMatch(rankTrophy, 75.0f);

        inner->addChildAtPosition(rankTrophy, Anchor::TopRight, { 0.0f, -20.0f });
    };

    return frame;
}

void StatsMenuOverall::loadMode(model::LeaderboardSection mode) {
    if (!m_profile.has_value()) return;

    toggleOverviewCells(mode);
    StatsMenuBase::loadMode(mode);
}

void StatsMenuOverall::setupOverall() {
    CCSize const size{ (getContentWidth() / 2.0f) - 2.5f, getContentHeight() - m_overviewRow->getParent()->getScaledContentHeight() - 2.5f };

    auto classic = createScoreFrame(size, model::LeaderboardSection::Classic);
    classic->setAnchorPoint({ 0.0f, 0.0f });

    auto plat = createScoreFrame(size, model::LeaderboardSection::Platformer);
    plat->setAnchorPoint({ 1.0f, 0.0f });

    m_mainLayer->addChildAtPosition(classic, Anchor::BottomLeft);
    m_mainLayer->addChildAtPosition(plat, Anchor::BottomRight);
}

void StatsMenuOverall::setupClassic() {
    auto classic = createScoreFrame({ getContentWidth(), getContentHeight() - m_overviewRow->getParent()->getScaledContentHeight() - 2.5f }, model::LeaderboardSection::Classic);
    m_mainLayer->addChildAtPosition(classic, Anchor::Bottom);
}

void StatsMenuOverall::setupPlat() {
    auto plat = createScoreFrame({ getContentWidth(), getContentHeight() - m_overviewRow->getParent()->getScaledContentHeight() - 5.0f }, model::LeaderboardSection::Platformer);
    m_mainLayer->addChildAtPosition(plat, Anchor::Bottom);
}

StatsMenuOverall* StatsMenuOverall::create(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    auto ret = new StatsMenuOverall();
    if (ret->init(id, mode, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

bool StatsMenuCompletions::init(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    if (!StatsMenuBase::init(mode, size)) return false;

    setID("completions-stats-menu");

    m_task.spawn(
        API::get().getProfileCompletionsSummary(
            model::ProfileID::gd(id)
        ),
        [this](APIResult<model::ProfileCompletionsSummary> res) {
            if (res.isOk()) m_profile = std::move(res).unwrap();

            loadMode(getMode());
        }
    );

    m_diffMenu = DiffMenu::create(
        getContentWidth(),
        DiffMenu::Mode::All,
        [this](model::LevelDifficultyFilter diff) {
            m_diffPercent->setDifficulty(diff);
        }
    );
    m_diffMenu->setID("difficulty-menu");
    m_diffMenu->setAnchorPoint({ 0.5f, 0.0f });

    addChildAtPosition(m_diffMenu, Anchor::Bottom);

    return true;
}

void StatsMenuCompletions::createInterface() {
    auto bg = cue::createBackground(
        { m_mainLayer->getContentWidth() / 2.0f, m_mainLayer->getContentHeight() - m_diffMenu->getScaledContentHeight() - 2.5f },
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .texture = "black-square.png"_gode,
            .zOrder = 9,
            .id = "",
        }
    );
    bg->setAnchorPoint({ 0.0f, 1.0f });

    m_mainLayer->addChildAtPosition(bg, Anchor::TopLeft);

    m_diffPercent = DiffPortionNode::create(m_diffMenu->getDifficulty());
    m_diffPercent->setAnchorPoint({ 0.0f, 0.5f });
    m_diffPercent->setPercent(65.0f);

    bg->addChildAtPosition(m_diffPercent, Anchor::Left, { 8.75f, 0.0f });

    auto completionsIcon = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
    completionsIcon->setAnchorPoint({ 1.0f, 0.5f });

    cue::rescaleToMatch(completionsIcon, 27.5f);

    bg->addChildAtPosition(completionsIcon, Anchor::Right, { -8.75f, 0.0f });

    m_completionsLabel = Label::create(GameToolbox::pointsToString(m_profile->player.na.value_or(67727)), "bigFont.fnt");
    m_completionsLabel->setScale(0.625f);
    m_completionsLabel->setAnchorPoint({ 1.0f, 0.5f });

    bg->addChildAtPosition(m_completionsLabel, Anchor::Right, { -(completionsIcon->getScaledContentWidth()) - 12.5f, 0.0f });
}

void StatsMenuCompletions::loadMode(model::LeaderboardSection mode) {
    if (!m_profile.has_value()) return;
    StatsMenuBase::loadMode(mode);
}

void StatsMenuCompletions::setupOverall() {
    createInterface();
}

void StatsMenuCompletions::setupClassic() {
}

void StatsMenuCompletions::setupPlat() {
}

StatsMenuCompletions* StatsMenuCompletions::create(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    auto ret = new StatsMenuCompletions();
    if (ret->init(id, mode, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

bool StatsMenuCreated::init(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    if (!StatsMenuBase::init(mode, size)) return false;

    setID("completions-stats-menu");

    m_task.spawn(
        API::get().getProfileCreatedSummary(
            model::ProfileID::gd(id)
        ),
        [this](APIResult<model::ProfileCreatedSummary> res) {
            if (res.isOk()) m_profile = std::move(res).unwrap();
            loadMode(getMode());
        }
    );

    m_diffMenu = DiffMenu::create(
        getContentWidth(),
        DiffMenu::Mode::All,
        [this](model::LevelDifficultyFilter diff) {
            m_diffPercent->setDifficulty(diff);
        }
    );
    m_diffMenu->setID("difficulty-menu");
    m_diffMenu->setAnchorPoint({ 0.5f, 0.0f });

    addChildAtPosition(m_diffMenu, Anchor::Bottom);

    return true;
}

void StatsMenuCreated::createInterface() {
    auto bg = cue::createBackground(
        { m_mainLayer->getContentWidth() / 2.0f, m_mainLayer->getContentHeight() - m_diffMenu->getScaledContentHeight() - 2.5f },
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .texture = "black-square.png"_gode,
            .zOrder = 9,
            .id = "",
        }
    );
    bg->setAnchorPoint({ 0.0f, 1.0f });

    m_mainLayer->addChildAtPosition(bg, Anchor::TopLeft);

    m_diffPercent = DiffPortionNode::create(m_diffMenu->getDifficulty());
    m_diffPercent->setAnchorPoint({ 0.0f, 0.5f });
    m_diffPercent->setPercent(65.0f);

    bg->addChildAtPosition(m_diffPercent, Anchor::Left, { 8.75f, 0.0f });

    auto createdsIcon = CCSprite::createWithSpriteFrameName("GJ_backBtn_001.png");
    createdsIcon->setAnchorPoint({ 1.0f, 0.5f });
    createdsIcon->setFlipX(true);

    cue::rescaleToMatch(createdsIcon, 27.5f);

    bg->addChildAtPosition(createdsIcon, Anchor::Right, { -8.75f, 0.0f });

    m_createdsLabel = Label::create(GameToolbox::pointsToString(m_profile->player.allRatings.na.value_or(69420)), "bigFont.fnt");
    m_createdsLabel->setScale(0.625f);
    m_createdsLabel->setAnchorPoint({ 1.0f, 0.5f });

    bg->addChildAtPosition(m_createdsLabel, Anchor::Right, { -(createdsIcon->getScaledContentWidth()) - 12.5f, 0.0f });
}

void StatsMenuCreated::loadMode(model::LeaderboardSection mode) {
    if (!m_profile.has_value()) return;
    StatsMenuBase::loadMode(mode);
}

void StatsMenuCreated::setupOverall() {
    createInterface();
}

void StatsMenuCreated::setupClassic() {
}

void StatsMenuCreated::setupPlat() {
}

StatsMenuCreated* StatsMenuCreated::create(int64_t id, model::LeaderboardSection mode, CCSize const& size) {
    auto ret = new StatsMenuCreated();
    if (ret->init(id, mode, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}