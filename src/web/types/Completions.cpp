#include "Completions.hpp"
#include "CommonMeta.hpp"

template <>
struct glz::meta<gsv::model::StatCounts> {
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.platformer, "_platformer"),
        GSV_GD_STAT_COUNT_FIELDS(.gd)
    );
};

template <>
struct glz::meta<gsv::model::GamemodeDifficultyCounts> {
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.platformer, "_platformer")
    );
};

template <>
struct glz::meta<gsv::model::AccountOverview> {
    using T = gsv::model::AccountOverview;
    static constexpr auto value = glz::object(
        GSV_DIFFICULTY_FIELDS(.stats.classic, "_classic"),
        GSV_DIFFICULTY_FIELDS(.stats.platformer, "_platformer"),
        GSV_GD_STAT_COUNT_FIELDS(.stats.gd),
        "points", &T::points,
        "points_platformer", &T::pointsPlatformer,
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccID>(),
        "hardest_classic", &T::hardestClassic,
        "hardest_platformer", &T::hardestPlatformer,
        "global_rank_classic", &T::globalRankClassic,
        "global_rank_platformer", &T::globalRankPlatformer,
        "global_rank_creator", &T::globalRankCreator
    );
};

template <>
struct glz::meta<gsv::model::OverviewCompletion> : glz::snake_case {
    using T = gsv::model::OverviewCompletion;
    static constexpr auto modify = glz::object("gsv_added_date", gsv::model::json::numStr<&T::gsvAddedDate>());
};

template <> struct glz::meta<gsv::model::OverviewLevel> : glz::snake_case {};
template <> struct glz::meta<gsv::model::RatedLevel> : glz::snake_case {};
template <> struct glz::meta<gsv::model::OverviewAdditionalData> : glz::snake_case {};
template <> struct glz::meta<gsv::model::CompletionsOverview> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::ManagedCompletion> : glz::snake_case {
    using T = gsv::model::ManagedCompletion;
    static constexpr auto modify = glz::object(
        "gsv_added_date", gsv::model::json::numStr<&T::gsvAddedDate>(),
        "plat_diffchart_o", &T::platDiffchartOpinion
    );
};

template <>
struct glz::meta<gsv::model::ManagePlayerData> : glz::snake_case {
    using T = gsv::model::ManagePlayerData;
    static constexpr auto modify = glz::object(
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateAccID>()
    );
};

template <> struct glz::meta<gsv::model::ManageData> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::PrivateCompletion> : glz::snake_case {
    using T = gsv::model::PrivateCompletion;
    static constexpr auto modify = glz::object("level_id", gsv::model::json::numStr<&T::levelID>());
};

template <> struct glz::meta<gsv::model::CompletionUpdate> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PlacedCompletion> : glz::snake_case {};
template <> struct glz::meta<gsv::model::CustomPositions> : glz::snake_case {};
template <> struct glz::meta<gsv::model::DiffOpinion> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::SaveFileLevel> : gsv::model::json::OmitNull {
    using T = gsv::model::SaveFileLevel;
    static constexpr auto modify = glz::object("worst_fail", &T::worstFail);
};

template <> struct glz::meta<gsv::model::SpreadsheetRequest> : glz::snake_case {};
template <> struct glz::meta<gsv::model::UpdateCompletionValidRequest> : glz::snake_case {};
template <> struct glz::meta<gsv::model::RefreshData> : glz::snake_case {};

GSV_JSON_IMPL(gsv::model::CompletionsOverview);
GSV_JSON_IMPL(gsv::model::ManageData);
GSV_JSON_IMPL(gsv::model::PrivateCompletions);
GSV_JSON_IMPL(gsv::model::UpdateCompletionsResult);
GSV_JSON_IMPL(gsv::model::ImportCompletionsResult);
GSV_JSON_IMPL(gsv::model::RefreshResult);

GSV_JSON_BODY_IMPL(gsv::model::UpdateCompletionsRequest);
GSV_JSON_BODY_IMPL(gsv::model::UpdateCustomPositionsRequest);
GSV_JSON_BODY_IMPL(gsv::model::UpdateDiffOpinionsRequest);
GSV_JSON_BODY_IMPL(gsv::model::ImportCompletionsRequest);
GSV_JSON_BODY_IMPL(gsv::model::SpreadsheetRequest);
GSV_JSON_BODY_IMPL(gsv::model::UpdateCompletionValidRequest);
