#include "StatsMenus.hpp"

#include <gsv.hpp>

#include <web/Leaderboard.hpp>
#include <web/Profile.hpp>

#include <cue/Util.hpp>

#include <rhatt/util/colors.hpp>
#include <rhatt/util/strings.hpp>
#include <rhatt/ui/nodes/WebSprite.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool StatsMenuBase::init(LeaderboardSection mode, CCSize const& size) {
    m_sectionType = mode;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.5f });
    ignoreAnchorPointForPosition(false);

    return true;
}

void StatsMenuBase::loadMode(LeaderboardSection mode) {
    m_sectionType = mode;
    removeAllChildren();

    switch (mode) {
        default: return;

        case LeaderboardSection::Overall: return setupOverall();
        case LeaderboardSection::Classic: return setupClassic();
        case LeaderboardSection::Platformer: return setupPlat();
    }
}

void StatsMenuBase::setMode(LeaderboardSection mode) {
    loadMode(mode);
}

LeaderboardSection StatsMenuBase::getMode() const noexcept {
    return m_sectionType;
}

bool StatsMenuOverall::init(srv::ProfileOverview const* profile, LeaderboardSection mode, cocos2d::CCSize const& size) {
    m_profile = profile;

    if (!StatsMenuBase::init(mode, size)) return false;

    setID("overall-stats-menu");

    return true;
}

CCNode* StatsMenuOverall::createScoreFrame(CCSize const& size, LeaderboardSection mode) {
    auto frame = CCNode::create();
    frame->setAnchorPoint({ 0.5f, 0.5f });
    frame->setContentSize(size);
    frame->ignoreAnchorPointForPosition(false);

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

    std::optional<int> hardest = [this, mode]() {
        switch (mode) {
            default: return std::optional<int>{ std::nullopt };

            case LeaderboardSection::Classic: return m_profile->overview.hardestClassic;
            case LeaderboardSection::Platformer: return m_profile->overview.hardestPlat;
        };
    }();

    if (hardest.has_value()) {
        auto thumbnail = cw::WebSprite::create(clip->getContentSize());
        thumbnail->setID("level-thumbnail");
        thumbnail->setOpacity(50);

        thumbnail->load(fmt::format("https://levelthumbs.prevter.me/thumbnail/{}/medium", *hardest), nullptr);
        thumbnail->setScale(1.25f);

        clip->addChildAtPosition(thumbnail, Anchor::Center);
    };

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

            case LeaderboardSection::Classic: return "Classic";
            case LeaderboardSection::Platformer: return "Platformer";
        };
    }();

    ccColor3B const labelColor = [mode]() {
        switch (mode) {
            default: return cw::colors::white;

            case LeaderboardSection::Classic: return cw::colors::yellow;
            case LeaderboardSection::Platformer: return cw::colors::cyan;
        };
    }();

    auto label = Label::create(std::move(sectionName), "bigFont.fnt");
    label->setID("title-label");
    label->setScale(0.625f);
    label->setAnchorPoint({ 0.5f, 1.0f });
    label->setColor(labelColor);

    overContainer->addChildAtPosition(label, Anchor::Top, { 0.0f, -4.25f });

    uint64_t points = [this, mode]() {
        switch (mode) {
            default: return (uint64_t)0;

            case LeaderboardSection::Classic: return m_profile->overview.pointsClassic;
            case LeaderboardSection::Platformer: return m_profile->overview.pointsPlat;
        };
    }();

    auto pointsLabel = Label::create(fmt::format("GSV Points: {}", numToAbbreviatedString(points)), "chatFont.fnt");
    pointsLabel->setID("points-label");
    pointsLabel->setScale(0.755f);

    overContainer->addChildAtPosition(pointsLabel, Anchor::Center, { 0.0f, 22.5f });

    return frame;
}

void StatsMenuOverall::setupOverall() {
    CCSize const size{ (getContentWidth() / 2.0f) - 2.5f, getContentHeight() };

    auto classic = createScoreFrame(size, LeaderboardSection::Classic);
    classic->setAnchorPoint({ 0.0f, 0.5f });

    auto plat = createScoreFrame(size, LeaderboardSection::Platformer);
    plat->setAnchorPoint({ 1.0f, 0.5f });

    addChildAtPosition(classic, Anchor::Left);
    addChildAtPosition(plat, Anchor::Right);
}

void StatsMenuOverall::setupClassic() {}

void StatsMenuOverall::setupPlat() {}

StatsMenuOverall* StatsMenuOverall::create(srv::ProfileOverview const* profile, LeaderboardSection mode, cocos2d::CCSize const& size) {
    auto ret = new StatsMenuOverall();
    if (ret->init(profile, mode, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}