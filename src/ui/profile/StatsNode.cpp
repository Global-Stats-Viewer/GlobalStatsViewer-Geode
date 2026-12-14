#include "StatsNode.hpp"

#include <gsv.hpp>

#include <cue/Util.hpp>

#include <rhatt/ui/consts.hpp>
#include <rhatt/ui/layout.hpp>

#include <Geode/loader/Mod.hpp>

#include <Geode/binding/GameToolbox.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

std::optional<ZStringView> StatsNode::getSprite(model::LeaderboardStat type) noexcept {
    switch (type) {
        default: return std::nullopt;

        case model::LeaderboardStat::Stars: return "particle_47_001.png";
        case model::LeaderboardStat::Moons: return "particle_208_001.png";
        case model::LeaderboardStat::SecretCoins: return "particle_311_001.png";
        case model::LeaderboardStat::UserCoins: return "particle_312_001.png";
        case model::LeaderboardStat::Diamonds: return "particle_51_001.png";
        case model::LeaderboardStat::TotalDemons: return "particle_60_001.png";
        case model::LeaderboardStat::Dailies: return "particle_226_001.png";
        case model::LeaderboardStat::Weeklies: return "weeklyEmoji.png"_spr;
        case model::LeaderboardStat::Gauntlets: return "gauntletEmoji.png"_spr;
    };
}

bool StatsNode::init(uint64_t amount, model::LeaderboardStat type, CCSize const& size) {
    m_type = type;

    if (!CCNode::init()) return false;

    setContentSize(size);
    setAnchorPoint({ 0.5f, 0.5f });

    cue::attachBackground(
        this,
        {
            .opacity = 128,
            .sidePadding = 0.0f,
            .verticalPadding = 0.0f,
            .cornerRoundness = -0.25f,
            .texture = "black-square.png"_gode,
        }
    );

    auto icon = CCSprite::createWithSpriteFrameName(getSprite(type)->c_str());
    icon->setAnchorPoint({ 1.0f, 0.5f });

    icon->setScale((getContentHeight() - 5.0f) / icon->getScaledContentHeight());

    // we need a better func for commas probably
    auto label = Label::create(GameToolbox::pointsToString(amount), "bigFont.fnt");
    label->setLimitLabelWidth(getContentWidth() - icon->getScaledContentWidth() - 5.0f, 0.275f);

    auto node = CCNode::create();
    node->setID("main-container");
    node->setAnchorPoint({ 0.5f, 0.5f });
    node->setContentSize(getContentSize() - 1.25f);
    node->setLayout(cw::layout::createRow(2.5f));

    addChildAtPosition(node, Anchor::Center);

    node->addChild(label);
    node->addChild(icon);

    node->updateLayout();

    return true;
}

void StatsNode::toggleForMode(model::LeaderboardSection type) {
    static std::unordered_map<model::LeaderboardStat, model::LeaderboardSection> const types{
        { model::LeaderboardStat::Stars, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Moons, model::LeaderboardSection::Platformer },
        { model::LeaderboardStat::SecretCoins, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::UserCoins, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::Diamonds, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::TotalDemons, model::LeaderboardSection::Overall },
        { model::LeaderboardStat::Dailies, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Weeklies, model::LeaderboardSection::Classic },
        { model::LeaderboardStat::Gauntlets, model::LeaderboardSection::Classic },
    };

    if (auto const it = types.find(m_type); it != types.end()) return setVisible((type == model::LeaderboardSection::Overall || it->second == model::LeaderboardSection::Overall) || it->second == type);

    setVisible(false);
}

StatsNode* StatsNode::create(uint64_t amount, model::LeaderboardStat type, CCSize const& size) {
    auto ret = new StatsNode();
    if (ret->init(amount, type, size)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}