#pragma once

#include <web/types/Common.hpp>

#include <Geode/Bindings.hpp>
#include <Geode/utils/ZStringView.hpp>
#include <cue/PlayerIcon.hpp>

#include <optional>

using namespace geode::prelude;

namespace gsv::ui {
    std::optional<ZStringView> getBadgeSprite(model::Badge badge) noexcept;

    cue::PlayerIcon* createPlayerIcon(GJUserScore* user, std::optional<model::IconSet> const& icons);

    static constexpr ccColor3B NINESLICE_BROWN{ 104, 58, 35 };

};