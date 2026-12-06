#include "util.hpp"

#include <gsv.hpp>

#include <Geode/utils/web.hpp>
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

web::WebRequest srv::baseRequest() {
    auto loader = Loader::get();

    return web::WebRequest()
        .userAgent(
            fmt::format(
                "GSV-Geode/{} ({}, Geode {}, GD {})",
                Mod::get()->getVersion().toVString(false),
                platform::getString(),
                loader->getVersion(),
                loader->getGameVersion()
            )
        )
        .timeout(asp::Duration::fromSecs(15));
}

Result<srv::ErrorDetail> matjson::Serialize<srv::ErrorDetail>::fromJson(Value const& value) {
    srv::ErrorDetail out;

    GEODE_UNWRAP_INTO(out.message, value["msg"].asString());
    GEODE_UNWRAP_INTO(out.type, value["type"].asString());
    GEODE_UNWRAP_INTO(out.input, value["input"].asString());

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<srv::ErrorDetail>::toJson(srv::ErrorDetail const& value) {
    Value out;
    out["msg"] = value.message;
    out["type"] = value.type;
    out["input"] = value.input;

    return out;
}

Result<srv::ValidationError> matjson::Serialize<srv::ValidationError>::fromJson(Value const& value) {
    srv::ValidationError out;

    GEODE_UNWRAP_INTO(auto _detail, value["msg"].asArray());

    out.detail.reserve(_detail.size());
    for (auto& val : _detail) {
        GEODE_UNWRAP_INTO(auto _det, val.as<srv::ErrorDetail>());
        out.detail.push_back(std::move(_det));
    };

    return Ok(std::move(out));
}

matjson::Value matjson::Serialize<srv::ValidationError>::toJson(srv::ValidationError const& value) {
    Value out;
    out["detail"] = value.detail;

    return out;
}