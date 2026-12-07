#pragma once

#include <array>

#include <cue/PlayerIcon.hpp>

#include <web/Profile.hpp>

namespace gsv::ui {
    inline auto createPlayerIcon(GJUserScore* user, PlayerIconSet const& icons) {
        std::array ids { icons.cube, icons.ship, icons.ball, icons.ufo, icons.dart, icons.robot, icons.spider, icons.swing, icons.jetpack };
        int glow = user->m_glowEnabled ? user->m_color3 : -1;

        if (icons.gamemode < 0 || icons.gamemode >= static_cast<int>(ids.size()) || ids[icons.gamemode] <= 0)
            return cue::PlayerIcon::create(IconType::Cube, user->m_playerCube, user->m_color1, user->m_color2, glow);

        return cue::PlayerIcon::create(static_cast<IconType>(icons.gamemode), ids[icons.gamemode], user->m_color1, user->m_color2, glow);
    }
};
