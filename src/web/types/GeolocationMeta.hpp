#pragma once

#include "Geolocation.hpp"
#include "Glaze.hpp"

template <> struct glz::meta<gsv::model::Country> : glz::snake_case {};
template <> struct glz::meta<gsv::model::Subdivision> : glz::snake_case {};
template <> struct glz::meta<gsv::model::Region> : glz::snake_case {};
template <> struct glz::meta<gsv::model::Subregion> : glz::snake_case {};
template <> struct glz::meta<gsv::model::IntermediateRegion> : glz::snake_case {};

