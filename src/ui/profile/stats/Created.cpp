#include "Created.hpp"

#include <gsv.hpp>

#include <ui/util.hpp>

#include <cue/Util.hpp>

#include <rhatt/util/strings.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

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
        [this](std::optional<model::LevelDifficultyFilter> diff) {
            if (m_diffPercent) m_diffPercent->setDifficulty(diff.value_or(model::LevelDifficultyFilter::AnyDemon));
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

    m_diffPercent = DiffPortionNode::create(m_diffMenu->getDifficulty().value_or(model::LevelDifficultyFilter::AnyDemon));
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