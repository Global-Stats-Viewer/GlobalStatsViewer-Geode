#include "util.hpp"

#include <Geode/loader/Mod.hpp>

#include <unordered_map>

using namespace geode::prelude;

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
