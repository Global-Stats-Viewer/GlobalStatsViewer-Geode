#pragma once

#include "Geolocation.hpp"
#include "Glaze.hpp"

template <>
struct glz::meta<gsv::model::Country> {
    using T = gsv::model::Country;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "display_name", &T::displayName,
        "name", &T::name,
        "m49_code", &T::m49Code,
        "iso_alpha2", &T::isoAlpha2,
        "iso_alpha3", &T::isoAlpha3,
        "parent", &T::parentM49Code,
        "island", &T::island,
        "restricted", &T::restricted
    );
};

template <>
struct glz::meta<gsv::model::Subdivision> {
    using T = gsv::model::Subdivision;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "display_name", &T::displayName,
        "name", &T::name,
        "iso_code", &T::isoCode,
        "parent_country_id", &T::parentCountryID,
        "parent_country_m49_code", &T::parentCountryM49Code,
        "island", &T::island,
        "restricted", &T::restricted
    );
};

template <>
struct glz::meta<gsv::model::Region> {
    using T = gsv::model::Region;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "display_name", &T::displayName,
        "name", &T::name,
        "m49_code", &T::m49Code,
        "ul_geographic", &T::ulGeographic,
        "island", &T::island,
        "restricted", &T::restricted
    );
};

template <>
struct glz::meta<gsv::model::Subregion> {
    using T = gsv::model::Subregion;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "display_name", &T::displayName,
        "name", &T::name,
        "m49_code", &T::m49Code,
        "ul_geographic", &T::ulGeographic,
        "parent_region_m49_code", &T::parentRegionM49Code,
        "island", &T::island,
        "restricted", &T::restricted
    );
};

template <>
struct glz::meta<gsv::model::IntermediateRegion> {
    using T = gsv::model::IntermediateRegion;
    static constexpr auto value = glz::object(
        "id", &T::id,
        "display_name", &T::displayName,
        "name", &T::name,
        "m49_code", &T::m49Code,
        "ul_geographic", &T::ulGeographic,
        "all_subregion_m49_codes", &T::subregionM49Codes,
        "primary_subregion_m49_code", &T::primarySubregionM49Code,
        "island", &T::island,
        "restricted", &T::restricted
    );
};

