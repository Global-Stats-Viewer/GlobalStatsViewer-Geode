#include "StatsMenus.hpp"

#include "DiffMenu.hpp"

#include <gsv.hpp>

#include <ui/ranks.hpp>

#include <web/types/Leaderboard.hpp>
#include <web/types/Profile.hpp>

#include <cue/Util.hpp>

#include <Geode/Bindings.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/cocos/misc_nodes/CCClippingNode.h>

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
    setAnchorPoint({ 0.5f, 0.5f });
    ignoreAnchorPointForPosition(false);

    return true;
}

void StatsMenuBase::loadMode(model::LeaderboardSection mode) {
    m_sectionType = mode;
    removeAllChildren();

    switch (mode) {
        default: return;

        case model::LeaderboardSection::Overall: return setupOverall();
        case model::LeaderboardSection::Classic: return setupClassic();
        case model::LeaderboardSection::Platformer: return setupPlat();
    }
}

void StatsMenuBase::setMode(model::LeaderboardSection mode) {
    loadMode(mode);
}

model::LeaderboardSection StatsMenuBase::getMode() const noexcept {
    return m_sectionType;
}

bool StatsMenuOverall::init(model::ProfileOverview const* profile, model::LeaderboardSection mode, cocos2d::CCSize const& size) {
    m_profile = profile;

    if (!StatsMenuBase::init(mode, size)) return false;

    setID("overall-stats-menu");

    return true;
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
    frame->setAnchorPoint({ 0.5f, 0.5f });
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

void StatsMenuOverall::setupOverall() {
    CCSize const size{ (getContentWidth() / 2.0f) - 2.5f, getContentHeight() };

    auto classic = createScoreFrame(size, model::LeaderboardSection::Classic);
    classic->setAnchorPoint({ 0.0f, 0.5f });

    auto plat = createScoreFrame(size, model::LeaderboardSection::Platformer);
    plat->setAnchorPoint({ 1.0f, 0.5f });

    addChildAtPosition(classic, Anchor::Left);
    addChildAtPosition(plat, Anchor::Right);
}

void StatsMenuOverall::setupClassic() {
    auto classic = createScoreFrame(getContentSize(), model::LeaderboardSection::Classic);
    addChildAtPosition(classic, Anchor::Center);
}

void StatsMenuOverall::setupPlat() {
    auto plat = createScoreFrame(getContentSize(), model::LeaderboardSection::Platformer);
    addChildAtPosition(plat, Anchor::Center);
}

StatsMenuOverall* StatsMenuOverall::create(model::ProfileOverview const* profile, model::LeaderboardSection mode, cocos2d::CCSize const& size) {
    auto ret = new StatsMenuOverall();
    if (ret->init(profile, mode, size)) {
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
        [](APIResult<model::ProfileCompletionsSummary> res) {

        }
    );

    auto diffs = DiffMenu::create(getContentWidth(), DiffMenu::Mode::All, nullptr);
    diffs->setID("difficulty-menu");
    diffs->setAnchorPoint({ 0.5f, 0.0f });

    addChildAtPosition(diffs, Anchor::Bottom);

    return true;
}

void StatsMenuCompletions::setupOverall() {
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