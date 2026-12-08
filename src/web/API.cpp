#include "API.hpp"

#include <Geode/loader/Loader.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/utils/general.hpp>
#include <fmt/format.h>
#include <matjson.hpp>

#include <algorithm>
#include <cctype>
#include <concepts>
#include <type_traits>
#include <utility>

#ifndef GSV_API_BASEURL
#define GSV_API_BASEURL "https://api.globalstatsviewer.com/v3"
#endif

using namespace gsv;
using namespace gsv::model;
namespace web = geode::utils::web;

namespace {
    std::string_view kindName(APIError::Kind kind) {
        switch (kind) {
            case APIError::Kind::Network: return "Network error";
            case APIError::Kind::BadRequest: return "Bad request";
            case APIError::Kind::Unauthorized: return "Unauthorized";
            case APIError::Kind::Forbidden: return "Forbidden";
            case APIError::Kind::NotFound: return "Not found";
            case APIError::Kind::RateLimited: return "Rate limited";
            case APIError::Kind::Server: return "Server error";
            case APIError::Kind::HTTP: return "HTTP error";
            case APIError::Kind::Parse: return "Invalid response";
        }
        return "Error";
    }

    APIError::Kind kindForStatus(int status) {
        switch (status) {
            case 400:
            case 422: return APIError::Kind::BadRequest;
            case 401: return APIError::Kind::Unauthorized;
            case 403: return APIError::Kind::Forbidden;
            case 404: return APIError::Kind::NotFound;
            case 429: return APIError::Kind::RateLimited;
            default: return status >= 500 ? APIError::Kind::Server : APIError::Kind::HTTP;
        }
    }

    std::string detailMessage(matjson::Value const& detail) {
        if (detail.isString()) return detail.asString().unwrap();
        if (!detail.isArray()) return {};

        std::string out;
        for (auto const& item : detail) {
            auto msg = item["msg"].asString().unwrapOr("");
            if (msg.empty()) continue;

            std::string field;
            if (auto loc = item["loc"].asArray(); loc && !loc.unwrap().empty()) {
                auto const& last = loc.unwrap().back();
                field = last.isString() ? last.asString().unwrap() : last.dump();
            }

            if (!out.empty()) out += "; ";
            out += field.empty() ? msg : fmt::format("{}: {}", field, msg);
        }
        return out;
    }

    std::string bodyMessage(web::WebResponse const& res) {
        auto json = res.json();
        if (json) {
            auto const& value = json.unwrap();
            if (value.isString()) return value.asString().unwrap();
            if (value.isObject()) {
                for (auto key : {"error", "reason", "message"}) {
                    if (value[key].isString()) return value[key].asString().unwrap();
                }
                if (auto msg = detailMessage(value["detail"]); !msg.empty()) return msg;
                if (value["content"]["message"].isString()) return value["content"]["message"].asString().unwrap();
            }
        }

        auto str = res.string().unwrapOr("");
        if (!str.empty() && str.size() <= 200 && str.find('<') == std::string::npos) return str;
        return {};
    }

    APIError responseError(web::WebResponse const& res) {
        int status = res.code();
        if (res.cancelled()) return {APIError::Kind::Network, status, "Request cancelled"};
        if (status <= 0) {
            auto msg = std::string(res.errorMessage());
            return {APIError::Kind::Network, status, msg.empty() ? "Could not reach the server" : std::move(msg)};
        }

        auto msg = bodyMessage(res);
        if (msg.empty()) msg = fmt::format("HTTP {}", status);
        return {kindForStatus(status), status, std::move(msg)};
    }

    std::optional<std::string> dispositionFilename(std::string_view header) {
        auto pos = header.find("filename=");
        if (pos == std::string_view::npos) return std::nullopt;
        auto name = header.substr(pos + 9);
        name = name.substr(0, name.find(';'));
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"') name = name.substr(1, name.size() - 2);
        if (name.empty()) return std::nullopt;
        return std::string(name);
    }

    template <class T>
    APIResult<T> parseResponse(web::WebResponse const& res) {
        if (!res.ok()) return geode::Err(responseError(res));

        if constexpr (std::is_same_v<T, BinaryFile>) {
            BinaryFile file;
            file.data = res.data();
            if (auto type = res.header("Content-Type")) file.contentType = std::string(*type);
            if (auto disposition = res.header("Content-Disposition")) file.filename = dispositionFilename(*disposition);
            return geode::Ok(std::move(file));
        } else {
            auto body = res.string();
            if (!body) return geode::Err(APIError{APIError::Kind::Parse, res.code(), fmt::format("Invalid response body: {}", body.unwrapErr())});

            auto parsed = json::parse<T>(body.unwrap());
            if (!parsed) return geode::Err(APIError{APIError::Kind::Parse, res.code(), std::move(parsed).unwrapErr()});

            return geode::Ok(std::move(parsed).unwrap());
        }
    }

    template <class T>
    arc::Future<APIResult<T>> fetch(std::string url, web::WebRequest req, std::optional<APIError> early, bool post = false) {
        if (early) co_return geode::Err(std::move(*early));
        if (post) co_return parseResponse<T>(co_await req.post(std::move(url)));
        co_return parseResponse<T>(co_await req.get(std::move(url)));
    }

    std::string encodePathSegment(std::string_view str) {
        std::string out;
        out.reserve(str.size());
        for (unsigned char c : str) {
            if (std::isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~') {
                out += static_cast<char>(c);
            } else {
                out += fmt::format("%{:02X}", c);
            }
        }
        return out;
    }

    std::string_view boolStr(bool value) {
        return value ? "true" : "false";
    }

    template <class T, class F>
    std::string join(std::vector<T> const& values, std::string_view sep, F&& toStr) {
        std::string out;
        for (auto const& value : values) {
            if (!out.empty()) out += sep;
            out += toStr(value);
        }
        return out;
    }

    template <class E>
    std::string enumNum(E value) {
        return fmt::to_string(static_cast<int>(value));
    }

    template <std::integral T>
        requires(!std::is_same_v<T, bool>)
    void param(web::WebRequest& req, std::string name, std::optional<T> value) {
        if (value) req.param(std::move(name), *value);
    }

    void param(web::WebRequest& req, std::string name, std::optional<bool> value) {
        if (value) req.param(std::move(name), std::string(boolStr(*value)));
    }

    void param(web::WebRequest& req, std::string name, std::optional<std::string> const& value) {
        if (value) req.param(std::move(name), *value);
    }

    void param(web::WebRequest& req, std::string name, std::vector<int64_t> const& values) {
        if (!values.empty()) req.param(std::move(name), join(values, ",", [](int64_t v) { return fmt::to_string(v); }));
    }

    void param(web::WebRequest& req, std::string name, std::vector<LevelLengthCategory> const& values) {
        if (!values.empty()) req.param(std::move(name), join(values, ",", enumNum<LevelLengthCategory>));
    }

    template <class E>
    void enumParam(web::WebRequest& req, std::string name, std::optional<E> value) {
        if (!value) return;
        if constexpr (StringEnum<E>) req.param(std::move(name), std::string(toString(*value)));
        else req.param(std::move(name), enumNum(*value));
    }

    void rangeParam(web::WebRequest& req, std::string_view name, IntRange const& range) {
        param(req, fmt::format("{}_min", name), range.min);
        param(req, fmt::format("{}_max", name), range.max);
    }

    void idParam(web::WebRequest& req, ProfileID const& id) {
        req.param("id_type", std::string(toString(id.type)));
    }

    std::string profilePath(ProfileID const& id, std::string_view section) {
        return fmt::format("/profile/{}/{}", encodePathSegment(id.id), section);
    }

    std::string gamemodeStr(GamemodeFilter gamemode) {
        if (gamemode == GamemodeFilter::Unknown) gamemode = GamemodeFilter::Overall;
        return std::string(toString(gamemode));
    }
}

std::string APIError::toString() const {
    if (status > 0 && kind != Kind::Network) return fmt::format("{} ({}): {}", kindName(kind), status, message);
    return fmt::format("{}: {}", kindName(kind), message);
}

API& API::get() {
    static API instance;
    return instance;
}

API::API() : m_baseURL(GSV_API_BASEURL) {}

void API::setToken(std::string token) {
    m_token = std::move(token);
}

void API::clearToken() {
    m_token.reset();
}

bool API::hasToken() const noexcept {
    return m_token.has_value() && !m_token->empty();
}

std::string_view API::getBaseURL() const noexcept {
    return m_baseURL;
}

std::string API::url(std::string_view path) const {
    return fmt::format("{}{}", m_baseURL, path);
}

web::WebRequest API::request(Auth auth) const {
    auto loader = geode::Loader::get();

    auto req = web::WebRequest()
        .userAgent(fmt::format(
            "GSV-Geode/{} ({}, Geode {}, GD {})",
            geode::Mod::get()->getVersion().toVString(false),
            geode::utils::platform::getString(),
            loader->getVersion(),
            loader->getGameVersion()
        ))
        .timeout(asp::Duration::fromSecs(15));

    if (auth != Auth::None && this->hasToken()) req.header("Authorization", fmt::format("Bearer {}", *m_token));
    return req;
}

std::optional<APIError> API::authError(Auth auth) const {
    if (auth == Auth::Required && !this->hasToken()) return APIError{APIError::Kind::Unauthorized, 0, "Not logged in"};
    return std::nullopt;
}

template <class T>
arc::Future<APIResult<T>> API::get(std::string path, web::WebRequest req, Auth auth) const {
    return fetch<T>(this->url(path), std::move(req), this->authError(auth));
}

template <class T>
arc::Future<APIResult<T>> API::post(std::string path, web::WebRequest req, Auth auth) const {
    return fetch<T>(this->url(path), std::move(req), this->authError(auth), true);
}

template <class T, class Body>
arc::Future<APIResult<T>> API::postJSON(std::string path, Body const& body, Auth auth) const {
    auto req = this->request(auth);
    req.header("Content-Type", "application/json");
    req.bodyString(json::dump(body));
    return this->post<T>(std::move(path), std::move(req), auth);
}

arc::Future<APIResult<std::vector<BadgeInfo>>> API::getBadges() {
    return this->get<std::vector<BadgeInfo>>("/getbadges", this->request());
}

arc::Future<APIResult<GDWelcome>> API::getGDWelcome() {
    return this->get<GDWelcome>("/gd/u/", this->request());
}

arc::Future<APIResult<GDUser>> API::getGDUser(std::string search, GDSearchType type) {
    auto req = this->request();
    req.param("search_type", std::string(toString(type)));
    return this->get<GDUser>(fmt::format("/gd/u/{}", encodePathSegment(search)), std::move(req));
}

arc::Future<APIResult<std::vector<Country>>> API::getCountries() {
    return this->get<std::vector<Country>>("/getcountries", this->request());
}

arc::Future<APIResult<std::vector<IntermediateRegion>>> API::getIntermediateRegions() {
    return this->get<std::vector<IntermediateRegion>>("/getintregions", this->request());
}

arc::Future<APIResult<std::vector<Region>>> API::getRegions() {
    return this->get<std::vector<Region>>("/getregions", this->request());
}

arc::Future<APIResult<std::vector<Subdivision>>> API::getSubdivisions() {
    return this->get<std::vector<Subdivision>>("/getsubdivisions", this->request());
}

arc::Future<APIResult<std::vector<Subregion>>> API::getSubregions() {
    return this->get<std::vector<Subregion>>("/getsubregions", this->request());
}

arc::Future<APIResult<LevelsPage>> API::getLevels(LevelsQuery const& query) {
    auto req = this->request(Auth::Optional);

    param(req, "search", query.search);
    enumParam(req, "gamemode", query.gamemode);
    enumParam(req, "rating", query.rating);
    enumParam(req, "difficulty", query.difficulty);
    enumParam(req, "special", query.special);
    param(req, "has_showcase", query.hasShowcase);
    param(req, "on_list", query.onList);
    param(req, "length", query.length);
    rangeParam(req, "reward", query.reward);
    rangeParam(req, "game_version", query.gameVersion);
    rangeParam(req, "object_count", query.objectCount);
    rangeParam(req, "downloads", query.downloads);
    rangeParam(req, "likes", query.likes);
    rangeParam(req, "dislikes", query.dislikes);
    param(req, "coins_verified", query.coinsVerified);
    param(req, "coins", query.coins);
    param(req, "rating_date_from", query.ratingDateFrom);
    param(req, "rating_date_to", query.ratingDateTo);
    param(req, "sheet_tiers", query.sheetTiers);
    param(req, "gddl_tiers", query.gddlTiers);
    param(req, "reward_neq", query.rewardNeq);
    param(req, "game_version_neq", query.gameVersionNeq);
    param(req, "object_count_neq", query.objectCountNeq);
    param(req, "downloads_neq", query.downloadsNeq);
    param(req, "likes_neq", query.likesNeq);
    param(req, "dislikes_neq", query.dislikesNeq);
    param(req, "length_eq", query.lengthEq);
    param(req, "length_neq", query.lengthNeq);
    param(req, "sheet_tiers_neq", query.sheetTiersNeq);
    param(req, "gddl_tiers_neq", query.gddlTiersNeq);
    param(req, "coins_neq", query.coinsNeq);
    param(req, "completed", query.completed);
    param(req, "show_deleted", query.showDeleted);
    enumParam(req, "sort_by", query.sortBy);
    enumParam(req, "sort_order", query.sortOrder);
    param(req, "limit", query.limit);
    param(req, "offset", query.offset);

    return this->get<LevelsPage>("/levels", std::move(req), Auth::Optional);
}

arc::Future<APIResult<LevelsEnjoyment>> API::getLevelsEnjoyment(std::vector<int64_t> const& levelIDs) {
    auto req = this->request();
    param(req, "level_ids", levelIDs);
    return this->get<LevelsEnjoyment>("/levels/enjoyment", std::move(req));
}

arc::Future<APIResult<LevelDetail>> API::getLevel(int64_t levelID) {
    return this->get<LevelDetail>(fmt::format("/levels/{}", levelID), this->request());
}

arc::Future<APIResult<LevelCompletionsPage>> API::getLevelCompletions(
    int64_t levelID, std::optional<uint32_t> limit, std::optional<uint32_t> offset
) {
    auto req = this->request();
    param(req, "limit", limit);
    param(req, "offset", offset);
    return this->get<LevelCompletionsPage>(fmt::format("/levels/{}/completions", levelID), std::move(req));
}

arc::Future<APIResult<RandomLevels>> API::getRandomLevels(RandomLevelQuery const& query) {
    auto req = this->request();
    param(req, "gddl_tier", query.gddlTier);
    enumParam(req, "gamemode", query.gamemode);
    enumParam(req, "difficulty", query.difficulty);
    param(req, "two_player", query.twoPlayer);
    param(req, "rated", query.rated);
    param(req, "count", query.count);
    param(req, "reward", query.reward);
    enumParam(req, "difficulty_min", query.difficultyMin);
    enumParam(req, "difficulty_max", query.difficultyMax);
    param(req, "gddl_min", query.gddlMin);
    param(req, "gddl_max", query.gddlMax);
    return this->get<RandomLevels>("/randomlevel", std::move(req));
}

arc::Future<APIResult<SheetTiers>> API::getSheetTiers() {
    return this->get<SheetTiers>("/getsheettiers", this->request());
}

arc::Future<APIResult<Thresholds>> API::getThresholds() {
    return this->get<Thresholds>("/getthresholds", this->request());
}

arc::Future<APIResult<LeaderboardPage>> API::getLeaderboard(LeaderboardQuery const& query) {
    auto req = this->request();
    req.param("section", enumNum(query.section));
    req.param("leaderboard_ids", join(query.stats, "_", enumNum<model::LeaderboardStat>));
    if (!query.countries.empty()) req.param("countries", join(query.countries, "_", [](auto const& s) { return s; }));
    if (!query.subdivisions.empty()) req.param("subdivisions", join(query.subdivisions, "_", [](auto const& s) { return s; }));
    req.param("include_secondary", std::string(boolStr(query.includeSecondary)));
    req.param("exclusive", std::string(boolStr(query.exclusive)));
    req.param("per_page", query.perPage);
    req.param("page", std::max<uint32_t>(query.page, 1));
    if (!query.search.empty()) req.param("search", query.search);
    return this->get<LeaderboardPage>("/leaderboard", std::move(req));
}

arc::Future<APIResult<DiscordRoles>> API::getDiscordRoles() {
    return this->get<DiscordRoles>("/discordroles", this->request());
}

arc::Future<APIResult<FeaturedAchievements>> API::getFeaturedAchievements(std::optional<uint32_t> limit) {
    auto req = this->request();
    param(req, "limit", limit);
    return this->get<FeaturedAchievements>("/getfeaturedachievements", std::move(req));
}

arc::Future<APIResult<ProfileHeader>> API::getProfileHeader(ProfileID const& id) {
    auto req = this->request();
    idParam(req, id);
    return this->get<ProfileHeader>(profilePath(id, "header"), std::move(req));
}

arc::Future<APIResult<ProfileOverview>> API::getProfileOverview(ProfileID const& id) {
    auto req = this->request();
    idParam(req, id);
    return this->get<ProfileOverview>(profilePath(id, "overview"), std::move(req));
}

arc::Future<APIResult<ProfileCompletionsSummary>> API::getProfileCompletionsSummary(ProfileID const& id, GamemodeFilter gamemode) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(gamemode));
    req.param("section", "summary");
    return this->get<ProfileCompletionsSummary>(profilePath(id, "completions"), std::move(req));
}

arc::Future<APIResult<ProfileCompletionsPage>> API::getProfileCompletions(ProfileID const& id, ProfileCompletionsQuery const& query) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(query.gamemode));
    req.param("section", "completions");
    req.param("page", std::max<uint32_t>(query.page, 1));
    enumParam(req, "difficulty", query.difficulty);
    param(req, "search", query.search);
    return this->get<ProfileCompletionsPage>(profilePath(id, "completions"), std::move(req));
}

arc::Future<APIResult<ProfileCreatedSummary>> API::getProfileCreatedSummary(ProfileID const& id, GamemodeFilter gamemode) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(gamemode));
    req.param("section", "summary");
    return this->get<ProfileCreatedSummary>(profilePath(id, "created"), std::move(req));
}

arc::Future<APIResult<ProfileCreatedLevels>> API::getProfileCreatedLevels(ProfileID const& id, ProfileCreatedQuery const& query) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(query.gamemode));
    req.param("section", "levels");
    enumParam(req, "difficulty", query.difficulty);
    enumParam(req, "rating", query.rating);
    param(req, "search", query.search);
    return this->get<ProfileCreatedLevels>(profilePath(id, "created"), std::move(req));
}

arc::Future<APIResult<ProfileComparison>> API::getProfileComparison(ProfileID const& id, std::string opponent, GamemodeFilter gamemode) {
    auto req = this->request();
    idParam(req, id);
    req.param("opponent", std::move(opponent));
    req.param("gamemode", gamemodeStr(gamemode));
    return this->get<ProfileComparison>(profilePath(id, "compare"), std::move(req));
}

arc::Future<APIResult<ProfileOpinionsPage>> API::getProfileOpinions(ProfileID const& id, ProfileOpinionsQuery const& query) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", query.gamemode == Gamemode::Platformer ? "platformer" : "classic");
    req.param("section", "demonlist");
    req.param("page", std::max<uint32_t>(query.page, 1));
    enumParam(req, "difficulty", query.difficulty);
    param(req, "search", query.search);
    return this->get<ProfileOpinionsPage>(profilePath(id, "opinions"), std::move(req));
}

arc::Future<APIResult<ProfileHistory>> API::getProfileHistory(ProfileID const& id, ProfileHistoryQuery const& query) {
    auto req = this->request();
    idParam(req, id);
    if (!query.stats.empty()) req.param("stats", join(query.stats, ",", [](auto const& s) { return s; }));
    param(req, "from", query.from);
    param(req, "to", query.to);
    return this->get<ProfileHistory>(profilePath(id, "history"), std::move(req));
}

arc::Future<APIResult<std::vector<QuickSearchPlayer>>> API::quickSearch(std::string search, bool registeredOnly, std::optional<int64_t> excludeID) {
    auto req = this->request();
    req.param("search", std::move(search));
    req.param("exclusive", std::string(boolStr(registeredOnly)));
    param(req, "exclude_id", excludeID);
    return this->get<std::vector<QuickSearchPlayer>>("/quicksearch", std::move(req));
}

arc::Future<APIResult<WebsiteStats>> API::getWebsiteStats() {
    return this->get<WebsiteStats>("/websitestats", this->request());
}

arc::Future<APIResult<Supporters>> API::getSupporters() {
    return this->get<Supporters>("/getsupporters", this->request());
}

arc::Future<APIResult<std::vector<StaffMember>>> API::getStaff() {
    return this->get<std::vector<StaffMember>>("/getstaff", this->request());
}

arc::Future<APIResult<DailyLevel>> API::getDailyLevel() {
    return this->get<DailyLevel>("/dailylevel", this->request());
}

arc::Future<APIResult<UserSearchPage>> API::searchUsers(UserSearchRequest const& request) {
    return this->postJSON<UserSearchPage>("/searchuser", request);
}

arc::Future<APIResult<AccountInfo>> API::identify() {
    return this->get<AccountInfo>("/identify", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<PermissionLevelResult>> API::getPermissionLevel() {
    return this->post<PermissionLevelResult>("/getpermissionlvl", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<LinkedAccounts>> API::getLinkedAccounts() {
    return this->get<LinkedAccounts>("/getlinkedaccounts", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<LinkResult>> API::linkGD() {
    return this->get<LinkResult>("/linkgd", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<LinkResult>> API::linkAREDL() {
    return this->get<LinkResult>("/aredl", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<LinkResult>> API::linkPointercrate() {
    return this->get<LinkResult>("/pointercrate", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<LinkResult>> API::linkPemonlist() {
    return this->get<LinkResult>("/pemonlist", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<MessageResponse>> API::unlinkAccount(LinkSource link) {
    return this->postJSON<MessageResponse>("/unlinkaccount", UnlinkRequest{link}, Auth::Required);
}

arc::Future<APIResult<PrivateProfile>> API::getPrivateProfile() {
    return this->get<PrivateProfile>("/getprivateprofile", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<ProfileUpdateResult>> API::updateProfile(UpdateProfileRequest const& request) {
    return this->postJSON<ProfileUpdateResult>("/updateprofile", request, Auth::Required);
}

arc::Future<APIResult<ActionResult>> API::updateSettings(UserSettings const& settings) {
    return this->postJSON<ActionResult>("/updatesettings", UpdateSettingsRequest{settings}, Auth::Required);
}

arc::Future<APIResult<RefreshResult>> API::refreshAccount() {
    return this->post<RefreshResult>("/refreshaccount", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<CompletionsOverview>> API::getCompletionsOverview() {
    return this->get<CompletionsOverview>("/getoverview", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<ManageData>> API::getManageData() {
    return this->get<ManageData>("/getmanagedata", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<PrivateCompletions>> API::getPrivateCompletions() {
    return this->get<PrivateCompletions>("/getprivatecompletions", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<UpdateCompletionsResult>> API::updateCompletions(std::vector<CompletionUpdate> completions) {
    return this->postJSON<UpdateCompletionsResult>("/updatecompletions", UpdateCompletionsRequest{std::move(completions)}, Auth::Required);
}

arc::Future<APIResult<ActionResult>> API::updateCustomPositions(UpdateCustomPositionsRequest const& request) {
    return this->postJSON<ActionResult>("/updatecustompositions", request, Auth::Required);
}

arc::Future<APIResult<ActionResult>> API::updateDiffOpinions(UpdateDiffOpinionsRequest const& request) {
    return this->postJSON<ActionResult>("/updatediffopinions", request, Auth::Required);
}

arc::Future<APIResult<StatusMessage>> API::updateCompletionValid(int64_t completionID, bool valid) {
    return this->postJSON<StatusMessage>("/updatecompletionvalid", UpdateCompletionValidRequest{completionID, valid}, Auth::Required);
}

arc::Future<APIResult<ImportCompletionsResult>> API::importCompletions(ImportCompletionsRequest const& request) {
    return this->postJSON<ImportCompletionsResult>("/importcompletions", request, Auth::Required);
}

arc::Future<APIResult<BinaryFile>> API::downloadSpreadsheet(SpreadsheetRequest const& request) {
    return this->postJSON<BinaryFile>("/downloadspreadsheet", request, Auth::Required);
}

arc::Future<APIResult<PlayerRanks>> API::getPlayerRanks() {
    return this->get<PlayerRanks>("/getplayerranks", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<PlayerAchievements>> API::getAchievements() {
    return this->get<PlayerAchievements>("/getachievements", this->request(Auth::Required), Auth::Required);
}

arc::Future<APIResult<QualifyingDiscordRoles>> API::getDiscordQualifyingRoles() {
    return this->get<QualifyingDiscordRoles>("/discordqualifyingroles", this->request(Auth::Required), Auth::Required);
}
