#include "Countries.hpp"

#include <gsv.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

Result<Country> matjson::Serialize<Country>::fromJson(Value const& value) {
    Country out;

    GEODE_UNWRAP_INTO(out.id, value["id"].asUInt());
    GEODE_UNWRAP_INTO(out.displayName, value["display_name"].asString());
    GEODE_UNWRAP_INTO(out.name, value["name"].asString());
    GEODE_UNWRAP_INTO(out.m49, value["m49_code"].asString());
    GEODE_UNWRAP_INTO(out.isoAlpha2, value["iso_alpha2"].asString());
    GEODE_UNWRAP_INTO(out.isoAlpha3, value["iso_alpha3"].asString());

    GEODE_UNWRAP_INTO_IF_OK(out.parent, value["parent"].asString());

    GEODE_UNWRAP_INTO(out.island, value["island"].asBool());
    GEODE_UNWRAP_INTO(out.restricted, value["restricted"].asBool());

    return Ok(std::move(out));
}

Result<Subdivision> matjson::Serialize<Subdivision>::fromJson(Value const& value) {
    Subdivision out;

    GEODE_UNWRAP_INTO(out.id, value["id"].asUInt());
    GEODE_UNWRAP_INTO(out.displayName, value["display_name"].asString());
    GEODE_UNWRAP_INTO(out.name, value["name"].asString());

    GEODE_UNWRAP_INTO_IF_OK(out.parentId, value["parent_id"].asUInt());
    GEODE_UNWRAP_INTO_IF_OK(out.parentm49, value["parent_m49"].asString());

    GEODE_UNWRAP_INTO(out.island, value["island"].asBool());
    GEODE_UNWRAP_INTO(out.restricted, value["restricted"].asBool());

    return Ok(std::move(out));
}