#pragma once

#include <web/types/Levels.hpp>

#include <rhatt/util/colors.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h>

#include <Geode/ui/Toggler.hpp>
#include <Geode/utils/cocos.hpp>
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;

namespace gsv::ui {
    class DiffMenu final : public CCNode {
    public:
        using DiffMenuCallback = Function<void(model::LevelDifficultyFilter)>;

        enum class Mode : uint8_t {
            All,
            Regular,
            Demons,
        };

    private:
        DiffMenuCallback m_callback = nullptr;
        Mode m_mode;

        std::unordered_map<Mode, Ref<CCNode>> m_menus;
        std::unordered_map<model::LevelDifficultyFilter, Ref<Toggler>> m_toggles;

        struct DiffData {
            ZStringView sprite;
            model::LevelDifficultyFilter diff;
        };

        template <size_t S>
        void addDiffBtns(CCNode* menu, Mode mode, std::array<DiffData, S> const& array) {
            m_menus[mode] = menu;

            auto const createSpr = [](ZStringView data, bool on) {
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
                    [this, mode, diff = data.diff](Toggler* sender, bool toggled) {
                        if (m_mode == Mode::All && diff == model::LevelDifficultyFilter::AnyDemon) {
                            sender->setToggled(false);
                            for (auto& [d, menu] : m_menus) menu->setVisible(!menu->isVisible());
                        } else {
                            if (m_callback) m_callback(diff);
                        };

                        if (toggled) {
                            for (auto const& [d, t] : m_toggles) t->setToggled(diff == d);
                        };
                    }
                );
                toggle->setScaleMultiplier(1.25f);

                m_toggles[data.diff] = toggle;

                menu->addChild(toggle);
            };

            menu->updateLayout();
        }

    protected:
        CCNode* createMenu(Mode mode, std::string id);

        bool init(float width, Mode mode, DiffMenuCallback callback);

    public:
        static DiffMenu* create(float width, Mode mode, DiffMenuCallback callback);
    };
};