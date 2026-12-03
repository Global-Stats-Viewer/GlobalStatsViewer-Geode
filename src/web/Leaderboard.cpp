#include "Leaderboard.hpp"

#include <gsv.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

Result<srv::Leaderboard> matjson::Serialize<srv::Leaderboard>::fromJson(Value const& value) {
    srv::Leaderboard out;

    GEODE_UNWRAP_INTO(auto _lb, value["leaderboard"].asArray());
    out.leaderboard.reserve(_lb.size());

    for (auto const& val : _lb) {
        GEODE_UNWRAP_INTO(auto _player, val.as<LeaderboardPlayer>());
        out.leaderboard.push_back(std::move(_player));
    };

    GEODE_UNWRAP_INTO(out.totalRows, value["total_rows"].asUInt());
    GEODE_UNWRAP_INTO(out.totalPages, value["total_pages"].asUInt());
    GEODE_UNWRAP_INTO(out.isFiltered, value["is_filtered"].asBool());

    GEODE_UNWRAP_INTO(auto const _lastRefStr, value["last_refreshed"].asString());
    GEODE_UNWRAP_INTO(auto _lastRef, numFromString<double>(_lastRefStr));

    out.lastRefreshed = asp::SystemTime::fromUnix(_lastRef);

    return Ok(std::move(out));
}

// matjson::Value matjson::Serialize<srv::Leaderboard>::toJson(srv::Leaderboard const& value) {
//     Value out;
//     out["leaderboard"] = value.leaderboard;
//     out["total_rows"] = value.totalRows;
//     out["total_pages"] = value.totalPages;
//     out["is_filtered"] = value.isFiltered;
//     out["last_refreshed"] = fmt::to_string(value.lastRefreshed.timeSinceEpoch().seconds());

//     return out;
// }