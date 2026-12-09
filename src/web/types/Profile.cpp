#include "CommonMeta.hpp"
#include "GeolocationMeta.hpp"
#include "Profile.hpp"

#include <fmt/format.h>

template <>
struct glz::meta<gsv::model::ProfileInfo> : glz::snake_case {
    using T = gsv::model::ProfileInfo;
    static constexpr auto modify = glz::object(
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateAccID>()
    );
};

template <> struct glz::meta<gsv::model::ProfileHeader> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::ProfileStats> {
    using T = gsv::model::ProfileStats;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.platformer, "_platformer"),
        GSV_GD_STAT_COUNT_FIELDS(.gd),
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "hardest_classic_difficulty", &T::hardestClassicDifficulty,
        "hardest_platformer_difficulty", &T::hardestPlatformerDifficulty,
        "demons_total", &T::demonsTotal
    );
};

template <> struct glz::meta<gsv::model::ProfileLevel> : glz::snake_case {};
template <> struct glz::meta<gsv::model::ProfileRanks> : glz::snake_case {};
template <> struct glz::meta<gsv::model::ProfileOverview> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCompletionsSummary>> {
    static constexpr auto value = glz::object(
        "player", [](auto&& n) -> auto& { return n.self.player; },
        "total", [](auto&& n) -> auto& { return n.self.total; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCompletionsSummary> {
    using T = gsv::model::ProfileCompletionsSummary;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "completions", gsv::model::json::nested()
    );
};

template <> struct glz::meta<gsv::model::ProfileCompletion> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCompletionsPage>> {
    static constexpr auto value = glz::object(
        "completions_data", [](auto&& n) -> auto& { return n.self.completions; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "per_page", [](auto&& n) -> auto& { return n.self.perPage; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCompletionsPage> {
    using T = gsv::model::ProfileCompletionsPage;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "page", &T::page,
        "completions", gsv::model::json::nested()
    );
};

template <> struct glz::meta<gsv::model::CreatedCounts> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileCreatedSummary>> {
    static constexpr auto value = glz::object(
        "player", [](auto&& n) -> auto& { return n.self.player; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "player_total", [](auto&& n) -> auto& { return n.self.playerTotal; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileCreatedSummary> {
    using T = gsv::model::ProfileCreatedSummary;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "summary", gsv::model::json::nested()
    );
};

template <> struct glz::meta<gsv::model::CreatedLevel> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::ProfileCreatedLevels> {
    static constexpr auto modify = glz::object("created", &gsv::model::ProfileCreatedLevels::levels);
};

template <> struct glz::meta<gsv::model::CompareInfo> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::CompareStats> {
    using T = gsv::model::CompareStats;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.counts, ""),
        GSV_GD_STAT_COUNT_FIELDS(.gd),
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "hardest_classic_difficulty", &T::hardestClassicDifficulty,
        "hardest_platformer_difficulty", &T::hardestPlatformerDifficulty
    );
};

template <> struct glz::meta<gsv::model::CompareLevel> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ComparePlayer>> {
    static constexpr auto value = glz::object(
        "classic", [](auto&& n) -> auto& { return n.self.hardestClassic; },
        "platformer", [](auto&& n) -> auto& { return n.self.hardestPlatformer; }
    );
};

template <>
struct glz::meta<gsv::model::ComparePlayer> {
    using T = gsv::model::ComparePlayer;
    static constexpr auto value = glz::object(
        "info", &T::info,
        "stats", &T::stats,
        "hardest_data", gsv::model::json::nested()
    );
};

template <> struct glz::meta<gsv::model::CustomDemonlistEntry> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::json::Nested<gsv::model::ProfileOpinionsPage>> {
    static constexpr auto value = glz::object(
        "custom_demonlist", [](auto&& n) -> auto& { return n.self.entries; },
        "total", [](auto&& n) -> auto& { return n.self.total; },
        "per_page", [](auto&& n) -> auto& { return n.self.perPage; },
        "inbetweenTiers", [](auto&& n) -> auto& { return n.self.inBetweenTiers; }
    );
};

template <>
struct glz::meta<gsv::model::ProfileOpinionsPage> {
    using T = gsv::model::ProfileOpinionsPage;
    static constexpr auto value = glz::object(
        "gamemode", &T::gamemode,
        "difficulty", &T::difficulty,
        "page", &T::page,
        "custom_demonlist", gsv::model::json::nested()
    );
};

template <> struct glz::meta<gsv::model::QuickSearchPlayer> : glz::snake_case {};

GSV_JSON_IMPL(gsv::model::ProfileHeader);
GSV_JSON_IMPL(gsv::model::ProfileOverview);
GSV_JSON_IMPL(gsv::model::ProfileCompletionsSummary);
GSV_JSON_IMPL(gsv::model::ProfileCompletionsPage);
GSV_JSON_IMPL(gsv::model::ProfileCreatedSummary);
GSV_JSON_IMPL(gsv::model::ProfileCreatedLevels);
GSV_JSON_IMPL(gsv::model::ProfileComparison);
GSV_JSON_IMPL(gsv::model::ProfileOpinionsPage);
GSV_JSON_IMPL(gsv::model::ProfileHistory);
GSV_JSON_IMPL(std::vector<gsv::model::QuickSearchPlayer>);

using namespace gsv::model;

ProfileID ProfileID::gsv(int64_t id) {
    return {fmt::to_string(id), IdType::GSV};
}

ProfileID ProfileID::gd(int64_t accountID) {
    return {fmt::to_string(accountID), IdType::GD};
}
