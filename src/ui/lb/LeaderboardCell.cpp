#include "LeaderboardCell.hpp"

#include <gsv.hpp>

using namespace geode::prelude;
using namespace gsv::ui;

bool LeaderboardCell::init(model::LeaderboardEntry entry, std::span<const model::LeaderboardStat> statTypes, CCSize const& size) {
    m_entry = std::move(entry);

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 1.0f });
    ignoreAnchorPointForPosition(false);

    return true;
}

LeaderboardCell* LeaderboardCell::create(model::LeaderboardEntry entry, std::span<const model::LeaderboardStat> statTypes, CCSize const& size) {
    auto ret = new LeaderboardCell();
    if (ret->init(std::move(entry), statTypes, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}