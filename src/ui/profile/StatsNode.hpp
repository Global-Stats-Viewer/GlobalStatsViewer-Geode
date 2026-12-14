#pragma once

#include <web/types/Leaderboard.hpp>

#include <Geode/cocos/base_nodes/CCNode.h>

using namespace geode::prelude;

namespace gsv::ui {
    class StatsNode final : public CCNode {
        model::LeaderboardStat m_type;

    protected:
        static std::optional<ZStringView> getSprite(model::LeaderboardStat type) noexcept;

        bool init(uint64_t amount, model::LeaderboardStat type, CCSize const& size);

    public:
        static StatsNode* create(uint64_t amount, model::LeaderboardStat type, CCSize const& size);

        void toggleForMode(model::LeaderboardSection type);
    };
};