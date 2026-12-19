#pragma once

#include "StatsNode.hpp"

#include "nodes/DiffNodes.hpp"

#include <web/API.hpp>

#include <Geode/utils/cocos.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/cocos/cocoa/CCGeometry.h>

#include <cstdint>

using namespace geode::prelude;

namespace gsv::model {
    enum class LeaderboardSection : uint8_t;
    struct ProfileOverview;
};

namespace gsv::ui {
    class StatsMenuBase : public CCNode {
    private:
        model::LeaderboardSection m_sectionType;

    protected:
        CCLayer* m_mainLayer;

        virtual void loadMode(model::LeaderboardSection mode);

        virtual void setupOverall() = 0;
        virtual void setupClassic() = 0;
        virtual void setupPlat() = 0;

        bool init(model::LeaderboardSection mode, CCSize const& size);

    public:
        void setMode(model::LeaderboardSection mode);

        model::LeaderboardSection getMode() const noexcept;
    };
};