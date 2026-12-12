#include "DiffMenu.hpp"

#include "../util.hpp"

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

DiffMenu* DiffMenu::create(float width, Mode mode, DiffMenuCallback callback) {
    auto ret = new DiffMenu();
    if (ret->init(width, mode, std::move(callback))) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}