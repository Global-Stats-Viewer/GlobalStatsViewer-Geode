#pragma once

#include <web/types/Levels.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>

using namespace geode::prelude;

namespace gsv::ui {
    class LevelSearchNode final : public CCNode {
        model::LevelSummary m_level;

    protected:
        bool init(model::LevelSummary level, float width);

    public:
        static LevelSearchNode* create(model::LevelSummary level, float width);

        model::LevelSummary const& getLevel() const noexcept;
    };
};