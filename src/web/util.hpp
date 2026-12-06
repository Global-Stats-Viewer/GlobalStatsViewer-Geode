#pragma once

using namespace geode::prelude;

namespace gsv::srv {
    web::WebRequest baseRequest();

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
    using APIResult = Result<T, ValidationError>;
};

template <>
struct matjson::Serialize<gsv::srv::ErrorDetail> final {
    static Result<gsv::srv::ErrorDetail> fromJson(Value const& value);
    static Value toJson(gsv::srv::ErrorDetail const& value);
};

template <>
struct matjson::Serialize<gsv::srv::ValidationError> final {
    static Result<gsv::srv::ValidationError> fromJson(Value const& value);
    static Value toJson(gsv::srv::ValidationError const& value);
};