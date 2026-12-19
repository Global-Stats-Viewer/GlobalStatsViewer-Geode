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
        using DiffMenuCallback = Function<void(std::optional<model::LevelDifficultyFilter>)>;

        enum class Mode : uint8_t {
            All,
            Regular,
            Demons,
        };

    private:
        std::optional<model::LevelDifficultyFilter> m_diff = model::LevelDifficultyFilter::AnyDemon;

        DiffMenuCallback m_callback = nullptr;
        Mode m_mode;

        std::unordered_map<Mode, Ref<CCNode>> m_menus;
        std::unordered_map<Mode, std::unordered_map<model::LevelDifficultyFilter, Ref<Toggler>>> m_toggles;

        struct DiffData {
            ZStringView sprite;
            model::LevelDifficultyFilter diff;
        };

        void addDiffBtns(CCNode* menu, Mode mode, std::span<const DiffData> array);

    protected:
        CCNode* createMenu(Mode mode, std::string id);

        bool init(float width, Mode mode, DiffMenuCallback callback);

    public:
        static DiffMenu* create(float width, Mode mode, DiffMenuCallback callback);

        std::optional<model::LevelDifficultyFilter> getDifficulty() const noexcept;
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