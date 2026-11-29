#include "util.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;

web::WebRequest gsv::srv::baseRequest() {
    auto mod = Mod::get();
    auto loader = Loader::get();

    return web::WebRequest()
        .userAgent(
            fmt::format(
                "{}/{} ({}, Geode {}, GD {})",
                string::remove(mod->getName(), " "),
                mod->getVersion().toVString(false),
                platform::getString(),
                loader->getVersion(),
                loader->getGameVersion()
            )
        )
        .timeout(asp::Duration::fromSecs(15));
}

Result<gsv::srv::ErrorDetail> matjson::Serialize<gsv::srv::ErrorDetail>::fromJson(Value const& value) {
    gsv::srv::ErrorDetail out;

    // TODO: "loc"
    GEODE_UNWRAP_INTO(out.message, value["msg"].asString());
    GEODE_UNWRAP_INTO(out.type, value["type"].asString());
    GEODE_UNWRAP_INTO(out.input, value["input"].asString());
    // TODO: "ctx"

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<gsv::srv::ErrorDetail>::toJson(gsv::srv::ErrorDetail const& value) {
    Value out;
    out["msg"] = value.message;
    out["type"] = value.type;
    out["input"] = value.input;

    return out;
}

Result<gsv::srv::ValidationError> matjson::Serialize<gsv::srv::ValidationError>::fromJson(Value const& value) {
    gsv::srv::ValidationError out;

    GEODE_UNWRAP_INTO(auto _detail, value["msg"].asArray());

    out.detail.reserve(_detail.size());
    for (auto& val : _detail) {
        GEODE_UNWRAP_INTO(auto _det, val.as<gsv::srv::ErrorDetail>());
        out.detail.push_back(std::move(_det));
    };

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<gsv::srv::ValidationError>::toJson(gsv::srv::ValidationError const& value) {
    Value out;
    out["detail"] = value.detail;

    return out;
}