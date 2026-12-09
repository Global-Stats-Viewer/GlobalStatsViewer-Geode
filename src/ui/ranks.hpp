#pragma once

#include <Geode/cocos/include/ccTypes.h>
#include <Geode/utils/ZStringView.hpp>

#include <cstdint>
#include <functional>
#include <optional>

using namespace geode::prelude;

namespace gsv::ui {
    struct RankObject {
        uint64_t position;
        ccColor3B color;
        ZStringView sprite;
        std::optional<uint8_t> particles;
        std::optional<uint8_t> extraParticles;
        std::optional<uint8_t> sparkles;
    };

    std::optional<std::reference_wrapper<const RankObject>> getDataForRank(uint64_t rank);
};