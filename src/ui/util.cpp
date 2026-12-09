#include "util.hpp"
#include "ranks.hpp"

#include <gsv.hpp>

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
