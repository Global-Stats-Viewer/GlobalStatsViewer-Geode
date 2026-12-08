#pragma once

#include <web/types/Common.hpp>

#include <Geode/Bindings.hpp>
#include <Geode/utils/ZStringView.hpp>
#include <cue/PlayerIcon.hpp>

#include <optional>

namespace gsv::ui {
    std::optional<geode::ZStringView> getBadgeSprite(model::Badge badge) noexcept;

    inline auto createPlayerIconFromScore(GJUserScore* user) {
        return cue::PlayerIcon::create(user->m_iconType, user->m_iconID, user->m_color1, user->m_color2, user->m_color3);
    }
};
