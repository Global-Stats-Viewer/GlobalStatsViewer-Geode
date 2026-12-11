#pragma once

#include <web/types/Leaderboard.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>

using namespace geode::prelude;

namespace gsv::ui {
    class LeaderboardCell : public CCNode {
    private:
        model::LeaderboardEntry m_entry;

    protected:
        bool init(model::LeaderboardEntry entry, std::span<const model::LeaderboardStat> statTypes, CCSize const& size);

    public:
        static LeaderboardCell* create(model::LeaderboardEntry entry, std::span<const model::LeaderboardStat> statTypes, CCSize const& size);
    };
};