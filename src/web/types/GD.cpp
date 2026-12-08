#include "CommonMeta.hpp"
#include "GD.hpp"

template <>
struct glz::meta<gsv::model::GDUser> : glz::snake_case {
    using T = gsv::model::GDUser;
    static constexpr auto modify = glz::object(
        "ul_id", gsv::model::json::numStr<&T::ulID>(),
        "account_id", gsv::model::json::numStr<&T::accountID>(),
        "player_id", gsv::model::json::numStr<&T::playerID>(),
        "pointercrate_id", gsv::model::json::numStr<&T::pointercrateID>(),
        "region_id", gsv::model::json::numStr<&T::regionID>(),
        "country_id", gsv::model::json::numStr<&T::countryID>(),
        "subdivision_id", gsv::model::json::numStr<&T::subdivisionID>(),
        "gsv_refreshed_timestamp", gsv::model::json::numStr<&T::gsvRefreshedTimestamp>()
    );
};

GSV_JSON_IMPL(gsv::model::GDUser);
GSV_JSON_IMPL(gsv::model::GDWelcome);
