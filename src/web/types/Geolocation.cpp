#include "Geolocation.hpp"

using namespace gsv::model;

geode::Result<Country> matjson::Serialize<Country>::fromJson(Value const& value) {
    Country out;
    json::Reader r(value);
    r("id", out.id)
        ("display_name", out.displayName)
        ("name", out.name)
        ("m49_code", out.m49Code)
        ("iso_alpha2", out.isoAlpha2)
        ("iso_alpha3", out.isoAlpha3)
        ("parent", out.parentM49Code)
        ("island", out.island)
        ("restricted", out.restricted);
    return r.finish(std::move(out));
}

geode::Result<Subdivision> matjson::Serialize<Subdivision>::fromJson(Value const& value) {
    Subdivision out;
    json::Reader r(value);
    r("id", out.id)
        ("display_name", out.displayName)
        ("name", out.name)
        ("iso_code", out.isoCode)
        ("parent_country_id", out.parentCountryID)
        ("parent_country_m49_code", out.parentCountryM49Code)
        ("island", out.island)
        ("restricted", out.restricted);
    return r.finish(std::move(out));
}

geode::Result<Region> matjson::Serialize<Region>::fromJson(Value const& value) {
    Region out;
    json::Reader r(value);
    r("id", out.id)
        ("display_name", out.displayName)
        ("name", out.name)
        ("m49_code", out.m49Code)
        ("ul_geographic", out.ulGeographic)
        ("island", out.island)
        ("restricted", out.restricted);
    return r.finish(std::move(out));
}

geode::Result<Subregion> matjson::Serialize<Subregion>::fromJson(Value const& value) {
    Subregion out;
    json::Reader r(value);
    r("id", out.id)
        ("display_name", out.displayName)
        ("name", out.name)
        ("m49_code", out.m49Code)
        ("ul_geographic", out.ulGeographic)
        ("parent_region_m49_code", out.parentRegionM49Code)
        ("island", out.island)
        ("restricted", out.restricted);
    return r.finish(std::move(out));
}

geode::Result<IntermediateRegion> matjson::Serialize<IntermediateRegion>::fromJson(Value const& value) {
    IntermediateRegion out;
    json::Reader r(value);
    r("id", out.id)
        ("display_name", out.displayName)
        ("name", out.name)
        ("m49_code", out.m49Code)
        ("ul_geographic", out.ulGeographic)
        ("all_subregion_m49_codes", out.subregionM49Codes)
        ("primary_subregion_m49_code", out.primarySubregionM49Code)
        ("island", out.island)
        ("restricted", out.restricted);
    return r.finish(std::move(out));
}
