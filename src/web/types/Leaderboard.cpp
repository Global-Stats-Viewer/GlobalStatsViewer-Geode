#include "CommonMeta.hpp"
#include "Leaderboard.hpp"

template <>
struct glz::meta<gsv::model::LeaderboardEntry> : glz::snake_case {
    using T = gsv::model::LeaderboardEntry;
    static constexpr auto modify = glz::object(
        "gd_acc_id", gsv::model::json::numStr<&T::gdAccID>(),
        "pointercrate_acc_id", gsv::model::json::numStr<&T::pointercrateAccID>()
    );
};

template <>
struct glz::meta<gsv::model::LeaderboardPage> : glz::snake_case {
    using T = gsv::model::LeaderboardPage;
    static constexpr auto modify = glz::object(
        "leaderboard", &T::entries,
        "last_refreshed", gsv::model::json::numStr<&T::lastRefreshed>()
    );
};

GSV_JSON_IMPL(gsv::model::LeaderboardPage);
