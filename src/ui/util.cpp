#include "util.hpp"
#include "ranks.hpp"

#include <gsv.hpp>

#include <cue/Util.hpp>

#include <rhatt/ui/layout.hpp>
#include <rhatt/util/colors.hpp>

#include <Geode/loader/Mod.hpp>

#include <array>
#include <unordered_map>

using namespace geode::prelude;
using namespace gsv::prelude;

std::optional<ZStringView> gsv::ui::getBadgeSprite(model::Badge badge) noexcept {
    using model::Badge;

    static std::unordered_map<Badge, ZStringView> const BADGE_TO_SPRITE{
        { Badge::Owner, "owner.png"_spr },
        { Badge::Admin, "admin.png"_spr },
        { Badge::Moderator, "mod.png"_spr },
        { Badge::Helper, "helper.png"_spr },
        { Badge::Supporter, "supporter.png"_spr },
        { Badge::Verified, "verified.png"_spr },
        { Badge::Partner, "partner.png"_spr },
        { Badge::Developer, "dev.png"_spr },
    };

    if (auto const it = BADGE_TO_SPRITE.find(badge); it != BADGE_TO_SPRITE.end()) return it->second;
    return std::nullopt;
}

CCSprite* gsv::ui::createArrowBtn(ListPlatform type, float rotation) {
    rotation = std::clamp(rotation, 0.0f, 360.0f);

    static constexpr auto getBase = [](ListPlatform type) -> ZStringView {
        switch (type) {
            default: return "GJ_arrow_01_001.png";

            case ListPlatform::GSV: return "GSV_arrow.png"_spr;
            case ListPlatform::AREDL: return "AREDL_arrow.png"_spr;
            case ListPlatform::Pointercrate: return "DL_arrow.png"_spr;
            case ListPlatform::Pemonlist: return "PL_arrow.png"_spr;
            case ListPlatform::Champions: return "Champions_arrow.png"_spr;
        };
    };

    static constexpr auto getIcon = [](ListPlatform type) -> ZStringView {
        switch (type) {
            default: return "GJ_arrow_01_001.png";

            case ListPlatform::GSV: return "GSV_icon.png"_spr;
            case ListPlatform::AREDL: return "AREDL_icon.png"_spr;
            case ListPlatform::Pointercrate: return "DL_icon.png"_spr;
            case ListPlatform::Pemonlist: return "PL_icon.png"_spr;
            case ListPlatform::Champions: return "Champions_icon.png"_spr;
        };
    };

    auto base = CCSprite::createWithSpriteFrameName(getBase(type).c_str());
    base->setRotation(rotation);

    auto icon = CCSprite::createWithSpriteFrameName(getIcon(type).c_str());
    icon->setRotation(-rotation);

    base->addChildAtPosition(icon, Anchor::Center, { 3.75f, 1.0f });

    return base;
}

cue::PlayerIcon* gsv::ui::createPlayerIcon(GJUserScore* user, std::optional<model::IconSet> const& icons) {
    std::array ids = {
        user->m_playerCube,
        user->m_playerShip,
        user->m_playerBall,
        user->m_playerUfo,
        user->m_playerWave,
        user->m_playerRobot,
        user->m_playerSpider,
        user->m_playerSwing,
        user->m_playerJetpack
    };

    int glow = user->m_glowEnabled ? user->m_color3 : -1;

    int gamemode = icons.has_value() ? icons->gamemodeID : 0;
    if (gamemode < 0 || gamemode >= static_cast<int>(ids.size()) || ids[gamemode] <= 0) gamemode = 0;

    return cue::PlayerIcon::create(static_cast<IconType>(gamemode), ids[gamemode], user->m_color1, user->m_color2, glow);
}

std::optional<std::reference_wrapper<const RankObject>> gsv::ui::getDataForRank(uint64_t rank) {
    static constexpr auto ranks = std::to_array<std::pair<uint64_t, RankObject>>({
        { 10000, { 10000, { 156, 156, 156 }, "trophy_0.png"_spr, std::nullopt, std::nullopt, std::nullopt } },
        { 5000, { 5000, { 157, 102, 243 }, "trophy_1.png"_spr, std::nullopt, std::nullopt, std::nullopt } },
        { 2500, { 2500, { 19, 193, 175 }, "trophy_2.png"_spr, std::nullopt, std::nullopt, std::nullopt } },
        { 1000, { 1000, { 255, 106, 0 }, "trophy_3.png"_spr, std::nullopt, std::nullopt, std::nullopt } },
        { 500, { 500, { 185, 0, 179 }, "trophy_4.png"_spr, std::nullopt, std::nullopt, std::nullopt } },
        { 200, { 200, { 26, 160, 255 }, "trophy_5.png"_spr, 7, std::nullopt, std::nullopt } },
        { 100, { 100, { 23, 196, 0 }, "trophy_6.png"_spr, 8, std::nullopt, std::nullopt } },
        { 50, { 50, { 255, 157, 0 }, "trophy_7.png"_spr, 9, std::nullopt, std::nullopt } },
        { 10, { 10, { 255, 255, 255 }, "trophy_8.png"_spr, 10, 15, std::nullopt } },
        { 1, { 1, { 255, 221, 0 }, "trophy_9.png"_spr, 11, 20, 2 } },
        { 0, { 1, { 0, 255, 255 }, "trophy_10.png"_spr, 12, 25, 3 } },
    });

    for (auto const& [place, data] : ranks) {
        if (rank > place) return std::ref(data);
    };

    return std::nullopt;
}

ZStringView gsv::ui::getDiffSprite(model::LevelDifficultyFilter diff, bool na) noexcept {
    using model::LevelDifficultyFilter;

    if (na && diff == model::LevelDifficultyFilter::AnyDemon) return "diffIcon_00_btn_001.png";

    static std::unordered_map<LevelDifficultyFilter, ZStringView> const diffs{
        { LevelDifficultyFilter::Auto, "diffIcon_auto_btn_001.png" },
        { LevelDifficultyFilter::Easy, "diffIcon_01_btn_001.png" },
        { LevelDifficultyFilter::Normal, "diffIcon_02_btn_001.png" },
        { LevelDifficultyFilter::Hard, "diffIcon_03_btn_001.png" },
        { LevelDifficultyFilter::Harder, "diffIcon_04_btn_001.png" },
        { LevelDifficultyFilter::Insane, "diffIcon_05_btn_001.png" },
        { LevelDifficultyFilter::AnyDemon, "totalDemons.png"_spr },
        { LevelDifficultyFilter::EasyDemon, "diffIcon_07_btn_001.png" },
        { LevelDifficultyFilter::MediumDemon, "diffIcon_08_btn_001.png" },
        { LevelDifficultyFilter::HardDemon, "diffIcon_06_btn_001.png" },
        { LevelDifficultyFilter::InsaneDemon, "diffIcon_09_btn_001.png" },
        { LevelDifficultyFilter::ExtremeDemon, "diffIcon_10_btn_001.png" },
    };

    if (auto const it = diffs.find(diff); it != diffs.end()) return it->second;

    return "diffIcon_00_btn_001.png";
}

ccColor3B gsv::ui::getDiffColor(model::LevelDifficultyFilter diff) noexcept {
    using model::LevelDifficultyFilter;

    switch (diff) {
        default: return cw::colors::silver;

        case LevelDifficultyFilter::Auto: return cw::colors::gold;
        case LevelDifficultyFilter::Easy: return cw::colors::blue;
        case LevelDifficultyFilter::Normal: return cw::colors::lime;
        case LevelDifficultyFilter::Hard: return cw::colors::yellow;
        case LevelDifficultyFilter::Harder: return cw::colors::red;
        case LevelDifficultyFilter::Insane: return cw::colors::pink;
        case LevelDifficultyFilter::EasyDemon: return cw::colors::plum;
        case LevelDifficultyFilter::MediumDemon: return cw::colors::darkRose;
        case LevelDifficultyFilter::HardDemon: return cw::colors::maroon;
        case LevelDifficultyFilter::InsaneDemon: return cw::colors::darkCrimson;
        case LevelDifficultyFilter::ExtremeDemon: return cw::colors::darkMaroon;
    }
}

bool gsv::ui::isWindowWide() noexcept {
    auto const size = CCDirector::sharedDirector()->getWinSize();
    return (size.width / size.height) >= 1.7f;
}