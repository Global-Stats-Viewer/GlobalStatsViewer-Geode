#pragma once

#include <cue/PlayerIcon.hpp>

namespace gsv::ui {
    inline auto createPlayerIconFromScore(GJUserScore* user) {
        unsigned int iconID = user->m_iconID;
        switch (user->m_iconType) {
            default:
            case IconType::Cube:
                iconID = user->m_playerCube;
                break;
            case IconType::Ship:
                iconID = user->m_playerShip;
                break;
            case IconType::Ball:
                iconID = user->m_playerBall;
                break;
            case IconType::Ufo:
                iconID = user->m_playerUfo;
                break;
            case IconType::Wave:
                iconID = user->m_playerWave;
                break;
            case IconType::Robot:
                iconID = user->m_playerRobot;
                break;
            case IconType::Spider:
                iconID = user->m_playerSpider;
                break;
            case IconType::Swing:
                iconID = user->m_playerSwing;
                break;
            case IconType::Jetpack:
                iconID = user->m_playerJetpack;
                break;
        }
        return cue::PlayerIcon::create(user->m_iconType, iconID, user->m_color1, user->m_color2, user->m_color3);
    }
};
