#pragma once

#include <array>

#include <cue/PlayerIcon.hpp>
#include <web/Profile.hpp>

namespace gsv::ui {
    inline auto createPlayerIcon(GJUserScore* user, PlayerIconSet const& icons) {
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

        int gamemode = icons.gamemode;
        if (gamemode < 0 || gamemode >= static_cast<int>(ids.size()) || ids[gamemode] <= 0) gamemode = 0;

        return cue::PlayerIcon::create(static_cast<IconType>(gamemode), ids[gamemode], user->m_color1, user->m_color2, glow);
    }
};
