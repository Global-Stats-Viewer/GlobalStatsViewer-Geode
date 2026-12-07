#pragma once

#include "Json.hpp"

namespace gsv::model {
    struct Country {
        int64_t id = 0;
        std::string displayName;
        std::string name;
        std::string m49Code;
        std::optional<std::string> isoAlpha2;
        std::optional<std::string> isoAlpha3;
        std::optional<std::string> parentM49Code;
        bool island = false;
        bool restricted = false;
    };

    struct Subdivision {
        int64_t id = 0;
        std::string displayName;
        std::string name;
        std::string isoCode;
        std::optional<int64_t> parentCountryID;
        std::optional<std::string> parentCountryM49Code;
        bool island = false;
        bool restricted = false;
    };

    struct Region {
        int64_t id = 0;
        std::string displayName;
        std::string name;
        std::string m49Code;
        std::optional<std::string> ulGeographic;
        bool island = false;
        bool restricted = false;
    };

    struct Subregion {
        int64_t id = 0;
        std::string displayName;
        std::string name;
        std::string m49Code;
        std::optional<std::string> ulGeographic;
        std::optional<std::string> parentRegionM49Code;
        bool island = false;
        bool restricted = false;
    };

    struct IntermediateRegion {
        int64_t id = 0;
        std::string displayName;
        std::string name;
        std::string m49Code;
        std::optional<std::string> ulGeographic;
        std::vector<std::string> subregionM49Codes;
        std::optional<int64_t> primarySubregionM49Code;
        bool island = false;
        bool restricted = false;
    };
}

GSV_JSON_TYPE(std::vector<gsv::model::Country>);
GSV_JSON_TYPE(std::vector<gsv::model::Subdivision>);
GSV_JSON_TYPE(std::vector<gsv::model::Region>);
GSV_JSON_TYPE(std::vector<gsv::model::Subregion>);
GSV_JSON_TYPE(std::vector<gsv::model::IntermediateRegion>);
