#include "LevelSearchNode.hpp"

#include <gsv.hpp>

#include <cue/Util.hpp>

#include <rhatt/ui/nodes/WebSprite.hpp>

#include <rhatt/util/strings.hpp>

#include <Geode/cocos/misc_nodes/CCClippingNode.h>

using namespace geode::prelude;
using namespace gsv::prelude;

bool LevelSearchNode::init(model::LevelSummary level, float width) {
    m_level = std::move(level);

    if (!CCNode::init()) return false;

    setAnchorPoint({ 0.5f, 0.5f });
    setContentSize({ width, 32.5f });

    auto bg = cue::attachBackground(
        this,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = -0.5f,
            .zOrder = -9,
        }
    );

    auto clip = CCClippingNode::create(bg);
    clip->setAnchorPoint({ 0.5f, 0.5f });
    clip->setContentSize(getContentSize());
    clip->setAlphaThreshold(0.0f);
    clip->setZOrder(-1);

    addChildAtPosition(clip, Anchor::Center);

    cue::attachBackground(
        clip,
        {
            .opacity = 255,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = 0.25f,
            .texture = "black-square.png"_gode,
            .zOrder = 9,
            .id = "",
        }
    );

    auto thumbnail = cw::WebSprite::create(clip->getContentSize());
    thumbnail->setID("level-thumbnail");
    thumbnail->setOpacity(50);

    thumbnail->load(
        fmt::format("https://levelthumbs.prevter.me/thumbnail/{}/small", m_level.levelID),
        [this, thumbnail](auto) {
            thumbnail->rescaleContainer();
            thumbnail->setScale(getContentWidth() / thumbnail->getScaledContentWidth());
        }
    );

    clip->addChildAtPosition(thumbnail, Anchor::Center);

    return true;
}

model::LevelSummary const& LevelSearchNode::getLevel() const noexcept {
    return m_level;
}

LevelSearchNode* LevelSearchNode::create(model::LevelSummary level, float width) {
    auto ret = new LevelSearchNode();
    if (ret->init(std::move(level), width)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}