#pragma once

#include <cstdint>

namespace gsv {
    enum class FilterType : uint8_t {
        ClassicPoints,
        PlatformerPoints,

        Auto,
        Easy,
        Normal,
        Hard,
        Harder,
        Insane,
        EasyDemon,
        MediumDemon,
        HardDemon,
        InsaneDemon,
        ExtremeDemon,

        TotalDemons,

        Stars,
        Moons,

        SCoins,
        UCoins,

        Dailies,
        Weeklies,
        Gauntlets,

        HardestComps = 24,
        CreatorPoints,
        StarRates,
        Features,
        Epics,
        Legendaries,
        Mythics,

        CreatedDailies,
        CreatedWeeklies,
        CreatedEvents,

        CompletedRates,
        Diamonds,
    };
};