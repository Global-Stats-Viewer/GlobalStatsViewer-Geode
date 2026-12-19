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
        model::LevelDifficultyFilter m_diff = model::LevelDifficultyFilter::AnyDemon;

        DiffMenuCallback m_callback = nullptr;
        Mode m_mode;

        std::unordered_map<Mode, Ref<CCNode>> m_menus;
        std::unordered_map<Mode, std::unordered_map<model::LevelDifficultyFilter, Ref<Toggler>>> m_toggles;

        struct DiffData {
            ZStringView sprite;
            model::LevelDifficultyFilter diff;
        };

        template <size_t S>
        void addDiffBtns(CCNode* menu, Mode mode, std::array<DiffData, S> const& array) {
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
                        m_diff = toggled ? diff : model::LevelDifficultyFilter::AnyDemon;
                        m_callback(diff);

                        if (m_mode == Mode::All && diff == model::LevelDifficultyFilter::AnyDemon) {
                            for (auto& [d, menu] : m_menus) menu->setVisible(!menu->isVisible());

                            for (auto const& [menuMode, toggles] : m_toggles) {
                                if (auto const any = toggles.find(model::LevelDifficultyFilter::AnyDemon); any != toggles.end()) any->second->setToggled(menuMode == Mode::Demons);
                            };

                            return;
                        };

                        if (toggled) {
                            for (auto const& [d, t] : m_toggles[mode]) t->setToggled((diff == model::LevelDifficultyFilter::AnyDemon) ? mode == Mode::Demons : diff == d);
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

    protected:
        CCNode* createMenu(Mode mode, std::string id);

        bool init(float width, Mode mode, DiffMenuCallback callback);

    public:
        static DiffMenu* create(float width, Mode mode, DiffMenuCallback callback);

        model::LevelDifficultyFilter getDifficulty() const noexcept;
    };

    class DiffPortionNode final : public CCNode {
    private:
        CCSprite* m_diffSprite = nullptr;
        CCProgressTimer* m_progressRadius;

        void setupDiffSpr(model::LevelDifficultyFilter diff, bool anim = false);

    protected:
        bool init(model::LevelDifficultyFilter diff);

    public:
        static DiffPortionNode* create(model::LevelDifficultyFilter diff);

        void setDifficulty(model::LevelDifficultyFilter diff);
        void setPercent(float pc);
    };
};