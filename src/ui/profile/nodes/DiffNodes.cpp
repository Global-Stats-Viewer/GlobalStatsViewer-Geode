#include "DiffNodes.hpp"

#include <ui/util.hpp>

#include <gsv.hpp>

#include <cue/Util.hpp>

#include <rhatt/ui/layout.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

bool DiffMenu::init(float width, Mode mode, DiffMenuCallback callback) {
    m_callback = std::move(callback);
    m_mode = mode;

    if (!CCNode::init()) return false;

    setAnchorPoint({ 0.5f, 0.5f });
    setContentSize({ width, 37.5f });

    auto bg = cue::attachBackground(
        this,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .texture = "GJ_square06.png",
        }
    );
    bg->setColor(NINESLICE_BROWN);

    auto menu = createMenu(Mode::Regular, "button-menu");

    static constexpr auto diffs = std::array{
        DiffData{
            "diffIcon_auto_btn_001.png",
            model::LevelDifficultyFilter::Auto,
        },
        DiffData{
            "diffIcon_01_btn_001.png",
            model::LevelDifficultyFilter::Easy,
        },
        DiffData{
            "diffIcon_02_btn_001.png",
            model::LevelDifficultyFilter::Normal,
        },
        DiffData{
            "diffIcon_03_btn_001.png",
            model::LevelDifficultyFilter::Hard,
        },
        DiffData{
            "diffIcon_04_btn_001.png",
            model::LevelDifficultyFilter::Harder,
        },
        DiffData{
            "diffIcon_05_btn_001.png",
            model::LevelDifficultyFilter::Insane,
        },
        DiffData{
            nullptr,
            model::LevelDifficultyFilter::AnyDemon,
        },
    };

    auto demonMenu = createMenu(Mode::Demons, "demon-button-menu");

    static constexpr auto demonDiffs = std::array{
        DiffData{
            "diffIcon_07_btn_001.png",
            model::LevelDifficultyFilter::EasyDemon,
        },
        DiffData{
            "diffIcon_08_btn_001.png",
            model::LevelDifficultyFilter::MediumDemon,
        },
        DiffData{
            "diffIcon_06_btn_001.png",
            model::LevelDifficultyFilter::HardDemon,
        },
        DiffData{
            "diffIcon_09_btn_001.png",
            model::LevelDifficultyFilter::InsaneDemon,
        },
        DiffData{
            "diffIcon_10_btn_001.png",
            model::LevelDifficultyFilter::ExtremeDemon,
        },
        DiffData{
            "totalDemons.png"_spr,
            model::LevelDifficultyFilter::AnyDemon,
        },
    };

    addDiffBtns(menu, Mode::Regular, diffs);
    addDiffBtns(demonMenu, Mode::Demons, demonDiffs);

    return true;
}

CCNode* DiffMenu::createMenu(Mode mode, std::string id) {
    auto layout = cw::layout::createRow()
                      ->setMainAxisScaling(AxisScaling::Scale)
                      ->setCrossAxisScaling(AxisScaling::None)
                      ->setMainAxisAlignment(MainAxisAlignment::Even)
                      ->setMaxRelativeScale(0.825f);

    auto menu = CCNode::create();
    menu->setID(std::move(id));
    menu->setContentSize(getContentSize() - 12.5f);
    menu->setAnchorPoint({ 0.5f, 0.5f });
    menu->setLayout(layout);

    addChildAtPosition(menu, Anchor::Center);

    menu->setVisible(mode == m_mode || (m_mode == Mode::All && mode == Mode::Regular));

    return menu;
}

void DiffMenu::addDiffBtns(CCNode* menu, Mode mode, std::span<const DiffData> array) {
    m_menus[mode] = menu;

    static auto const createSpr = [](ZStringView data, bool on) {
        auto spr = CCSprite::createWithSpriteFrameName(data.c_str());
        if (!on) spr->setColor(cw::colors::gray);

        return spr;
    };

    for (DiffData const& data : array) {
        auto const spr = [this, mode, &data]() -> ZStringView {
            if (data.sprite.empty()) {
                if (data.diff == model::LevelDifficultyFilter::AnyDemon) return (m_mode == Mode::All && mode != Mode::Demons) ? "totalDemons.png"_spr : "diffIcon_06_btn_001.png";
            };

            return data.sprite;
        }();

        auto toggle = Toggler::create(
            createSpr(spr, false),
            createSpr(spr, true),
            [this, mode, diff = data.diff](Toggler*, bool toggled) {
                m_diff = toggled ? std::optional{ diff } : std::nullopt;
                if (!toggled) m_diff = (m_mode == Mode::All && diff != model::LevelDifficultyFilter::AnyDemon) ? std::optional{ diff } : std::nullopt;

                if (m_mode == Mode::All && diff == model::LevelDifficultyFilter::AnyDemon) {
                    for (auto& [d, menu] : m_menus) menu->setVisible(!menu->isVisible());

                    for (auto const& [menuMode, toggles] : m_toggles) {
                        if (auto const any = toggles.find(model::LevelDifficultyFilter::AnyDemon); any != toggles.end()) any->second->setToggled(menuMode == Mode::Demons);

                        if (!m_diff.has_value()) {
                            for (auto const& [d, toggle] : toggles) {
                                if (toggle->isToggled()) {
                                    m_diff = d;
                                    break;
                                };
                            };
                        };
                    };

                    return m_callback(m_diff);
                };

                m_callback(m_diff);

                if (toggled) {
                    for (auto const& [d, t] : m_toggles[mode]) t->setToggled((diff != model::LevelDifficultyFilter::AnyDemon && d != model::LevelDifficultyFilter::AnyDemon) ? diff == d : mode == Mode::Demons);
                };
            }
        );
        toggle->setScaleMultiplier(1.25f);

        m_toggles[mode][data.diff] = toggle;

        if (data.diff == model::LevelDifficultyFilter::AnyDemon) toggle->setToggled(mode == Mode::Demons);

        menu->addChild(toggle);
    };

    menu->updateLayout();
}

std::optional<model::LevelDifficultyFilter> DiffMenu::getDifficulty() const noexcept {
    return m_diff;
}

DiffMenu* DiffMenu::create(float width, Mode mode, DiffMenuCallback callback) {
    auto ret = new DiffMenu();
    if (ret->init(width, mode, std::move(callback))) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

bool DiffPortionNode::init(model::LevelDifficultyFilter diff) {
    if (!CCNode::init()) return false;

    setAnchorPoint({ 0.5f, 0.5f });

    auto progressSpr = CCSprite::createWithSpriteFrameName("d_circle_01_001.png");

    m_progressRadius = CCProgressTimer::create(progressSpr);
    m_progressRadius->setAnchorPoint({ 0.5f, 0.5f });
    m_progressRadius->ignoreAnchorPointForPosition(false);
    m_progressRadius->setType(kCCProgressTimerTypeRadial);
    m_progressRadius->setColor(getDiffColor(diff));

    auto progressFg = CCSprite::createWithSpriteFrameName("d_circle_01_001.png");
    progressFg->setColor(cw::colors::charcoal);

    auto progressBg = CCSprite::createWithSpriteFrameName("d_circle_01_001.png");
    progressBg->setColor(cw::colors::black);

    cue::rescaleToMatch(m_progressRadius, 65.0f);
    cue::rescaleToMatch(progressFg, 65.0f);
    cue::rescaleToMatch(progressBg, 75.0f);

    addChildAtPosition(progressBg, Anchor::Center);
    addChildAtPosition(progressFg, Anchor::Center);
    addChildAtPosition(m_progressRadius, Anchor::Center);

    setupDiffSpr(diff, true);

    setContentSize(progressBg->getScaledContentSize());
    updateLayout();

    return true;
}

void DiffPortionNode::setupDiffSpr(model::LevelDifficultyFilter diff, bool anim) {
    cue::resetNode(m_diffSprite);

    m_diffSprite = CCSprite::createWithSpriteFrameName(getDiffSprite(diff, true).c_str());
    m_diffSprite->setID("difficulty-icon");
    m_diffSprite->setScale(anim ? 0.0f : 2.0f);
    m_diffSprite->setZOrder(9);

    addChildAtPosition(m_diffSprite, Anchor::Center);

    if (anim) m_diffSprite->runAction(
        CCEaseExponentialInOut::create(
            CCScaleTo::create(0.325f, 2.0f)
        )
    );
}

void DiffPortionNode::setDifficulty(model::LevelDifficultyFilter diff) {
    setupDiffSpr(diff);
    m_progressRadius->setColor(getDiffColor(diff));
}

void DiffPortionNode::setPercent(float pc) {
    m_progressRadius->setPercentage(pc);
}

DiffPortionNode* DiffPortionNode::create(model::LevelDifficultyFilter diff) {
    auto ret = new DiffPortionNode();
    if (ret->init(diff)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}