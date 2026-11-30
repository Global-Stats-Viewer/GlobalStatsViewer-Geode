#pragma once

#include <matjson.hpp>

#include <Geode/utils/web.hpp>

namespace gsv::srv {
    geode::utils::web::WebRequest baseRequest();

    struct ErrorDetail {
        // TODO: "loc"
        std::string message;
        std::string type;
        std::string input;
        // TODO: "ctx"
    };

    struct ValidationError {
        std::vector<ErrorDetail> detail;
    };

    template <class T>
    using APIResult = geode::Result<T, ValidationError>;
};

template <>
struct matjson::Serialize<gsv::srv::ErrorDetail> final {
    static geode::Result<gsv::srv::ErrorDetail> fromJson(matjson::Value const& value);
    static matjson::Value toJson(gsv::srv::ErrorDetail const& value);
};

template <>
struct matjson::Serialize<gsv::srv::ValidationError> final {
    static geode::Result<gsv::srv::ValidationError> fromJson(matjson::Value const& value);
    static matjson::Value toJson(gsv::srv::ValidationError const& value);
};