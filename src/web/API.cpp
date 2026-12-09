#include "API.hpp"

#include <Geode/loader/Loader.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/general.hpp>
#include <arc/sync/Latch.hpp>
#include <fmt/format.h>
#include <matjson.hpp>

#include <algorithm>
#include <cctype>
#include <concepts>
#include <mutex>
#include <type_traits>
#include <unordered_map>
#include <utility>

#ifndef GSV_API_BASEURL
#define GSV_API_BASEURL "https://api.globalstatsviewer.com/v3"
#endif

namespace gsv::detail {
    class ResponseCache {
    public:
        using Clock = std::chrono::steady_clock;

        template <class T>
        arc::Future<APIResult<T>> get(std::string key, std::chrono::seconds ttl, bool fresh, arc::Future<APIResult<T>> request) {
            std::shared_ptr<Pending> pending;
            {
                std::lock_guard lock(m_mutex);
                if (!fresh) {
                    if (auto it = m_entries.find(key); it != m_entries.end()) {
                        if (!it->second.expires || Clock::now() < *it->second.expires) {
                            auto value = std::static_pointer_cast<APIResult<T> const>(it->second.value);
                            co_return APIResult<T>(*value);
                        }
                        m_entries.erase(it);
                    }
                    if (auto it = m_pending.find(key); it != m_pending.end()) pending = it->second;
                }
                if (!pending) {
                    pending = std::make_shared<Pending>();
                    m_pending[key] = pending;
                    (void)geode::async::spawn(this->run<T>(key, ttl, pending, std::move(request)));
                }
            }

            co_await pending->latch.wait();
            co_return APIResult<T>(*std::static_pointer_cast<APIResult<T> const>(pending->result));
        }

        void invalidate(std::vector<std::string_view> const& prefixes) {
            std::lock_guard lock(m_mutex);
            auto matches = [&](std::string const& key) {
                return std::ranges::any_of(prefixes, [&](std::string_view prefix) { return keyPath(key).starts_with(prefix); });
            };
            std::erase_if(m_entries, [&](auto const& kv) { return matches(kv.first); });
            std::erase_if(m_pending, [&](auto const& kv) { return matches(kv.first); });
        }

        void clear() {
            std::lock_guard lock(m_mutex);
            m_entries.clear();
            m_pending.clear();
        }

        static std::string makeKey(std::string_view path, geode::utils::web::WebRequest const& req) {
            std::vector<std::pair<std::string, std::string>> params(req.getUrlParams().begin(), req.getUrlParams().end());
            std::ranges::sort(params);

            std::string key(req.getHeaders().contains("Authorization") ? "A" : "-");
            key += path;
            for (auto const& [name, value] : params) {
                key += '\x1f';
                key += name;
                key += '=';
                key += value;
            }
            return key;
        }

    private:
        static constexpr size_t kMaxEntries = 256;

        struct Pending {
            arc::Latch latch{1};
            std::shared_ptr<void const> result;
        };

        struct Entry {
            std::shared_ptr<void const> value;
            std::optional<Clock::time_point> expires;
            uint64_t seq = 0;
        };

        std::mutex m_mutex;
        std::unordered_map<std::string, Entry> m_entries;
        std::unordered_map<std::string, std::shared_ptr<Pending>> m_pending;
        uint64_t m_seq = 0;

        static std::string_view keyPath(std::string_view key) {
            return key.substr(1);
        }

        template <class T>
        arc::Future<void> run(
            std::string key, std::chrono::seconds ttl, std::shared_ptr<Pending> pending, arc::Future<APIResult<T>> request
        ) {
            auto result = std::make_shared<APIResult<T> const>(co_await std::move(request));
            {
                std::lock_guard lock(m_mutex);
                if (auto it = m_pending.find(key); it != m_pending.end() && it->second == pending) {
                    m_pending.erase(it);
                    if (result->isOk()) this->store(std::move(key), result, ttl);
                }
            }
            pending->result = std::move(result);
            pending->latch.countDown();
        }

        void store(std::string key, std::shared_ptr<void const> value, std::chrono::seconds ttl) {
            if (m_entries.size() >= kMaxEntries && !m_entries.contains(key)) {
                auto now = Clock::now();
                std::erase_if(m_entries, [&](auto const& kv) { return kv.second.expires && now >= *kv.second.expires; });
                if (m_entries.size() >= kMaxEntries) {
                    m_entries.erase(std::ranges::min_element(m_entries, {}, [](auto const& kv) { return kv.second.seq; }));
                }
            }

            std::optional<Clock::time_point> expires;
            if (ttl != std::chrono::seconds::max()) expires = Clock::now() + ttl;
            m_entries[std::move(key)] = Entry{std::move(value), expires, ++m_seq};
        }
    };
}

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

    using TTL = std::optional<std::chrono::seconds>;

    constexpr TTL kNoCache = std::nullopt;
    constexpr TTL kShortTTL = std::chrono::minutes(1);
    constexpr TTL kDefaultTTL = std::chrono::minutes(5);
    constexpr TTL kLongTTL = std::chrono::minutes(30);
    constexpr TTL kSessionTTL = std::chrono::seconds::max();

    enum InvalidateGroup : uint8_t {
        InvalidateAccount = 1 << 0,
        InvalidateProfiles = 1 << 1,
        InvalidateLeaderboard = 1 << 2,
        InvalidateLevels = 1 << 3,
        InvalidateUserData = InvalidateAccount | InvalidateProfiles | InvalidateLeaderboard | InvalidateLevels,
    };

    void invalidateGroups(detail::ResponseCache& cache, uint8_t groups) {
        std::vector<std::string_view> prefixes;
        if (groups & InvalidateAccount) {
            prefixes.insert(prefixes.end(), {
                "/identify", "/getlinkedaccounts", "/getprivateprofile", "/getoverview", "/getmanagedata",
                "/getprivatecompletions", "/getplayerranks", "/getachievements", "/discordqualifyingroles",
            });
        }
        if (groups & InvalidateProfiles) prefixes.insert(prefixes.end(), {"/profile/", "/gd/u/"});
        if (groups & InvalidateLeaderboard) prefixes.insert(prefixes.end(), {"/leaderboard", "/quicksearch"});
        if (groups & InvalidateLevels) prefixes.push_back("/levels");
        cache.invalidate(prefixes);
    }

    template <class T>
    arc::Future<APIResult<T>> invalidateAfter(arc::Future<APIResult<T>> request, detail::ResponseCache& cache, uint8_t groups) {
        auto result = co_await std::move(request);
        invalidateGroups(cache, groups);
        co_return result;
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

API::API() : m_baseURL(GSV_API_BASEURL), m_cache(std::make_unique<detail::ResponseCache>()) {}

API::~API() = default;

void API::setToken(std::string token) {
    m_token = std::move(token);
    m_cache->clear();
}

void API::clearToken() {
    m_token.reset();
    m_cache->clear();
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
arc::Future<APIResult<T>> API::get(std::string path, web::WebRequest req, Auth auth, std::optional<std::chrono::seconds> ttl, bool fresh) const {
    auto early = this->authError(auth);
    if (early || !ttl) return fetch<T>(this->url(path), std::move(req), std::move(early));

    auto key = detail::ResponseCache::makeKey(path, req);
    return m_cache->get<T>(std::move(key), *ttl, fresh, fetch<T>(this->url(path), std::move(req), std::nullopt));
}

template <class T>
arc::Future<APIResult<T>> API::post(std::string path, web::WebRequest req, Auth auth, uint8_t invalidates) const {
    auto request = fetch<T>(this->url(path), std::move(req), this->authError(auth), true);
    if (!invalidates) return request;
    return invalidateAfter<T>(std::move(request), *m_cache, invalidates);
}

template <class T, class Body>
arc::Future<APIResult<T>> API::postJSON(std::string path, Body const& body, Auth auth, uint8_t invalidates) const {
    auto req = this->request(auth);
    req.header("Content-Type", "application/json");
    req.bodyString(json::dump(body));
    return this->post<T>(std::move(path), std::move(req), auth, invalidates);
}

arc::Future<APIResult<std::vector<BadgeInfo>>> API::getBadges(bool fresh) {
    return this->get<std::vector<BadgeInfo>>("/getbadges", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<GDWelcome>> API::getGDWelcome(bool fresh) {
    return this->get<GDWelcome>("/gd/u/", this->request(), Auth::None, kLongTTL, fresh);
}

arc::Future<APIResult<GDUser>> API::getGDUser(std::string search, GDSearchType type, bool fresh) {
    auto req = this->request();
    req.param("search_type", std::string(toString(type)));
    return this->get<GDUser>(fmt::format("/gd/u/{}", encodePathSegment(search)), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<std::vector<Country>>> API::getCountries(bool fresh) {
    return this->get<std::vector<Country>>("/getcountries", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<std::vector<IntermediateRegion>>> API::getIntermediateRegions(bool fresh) {
    return this->get<std::vector<IntermediateRegion>>("/getintregions", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<std::vector<Region>>> API::getRegions(bool fresh) {
    return this->get<std::vector<Region>>("/getregions", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<std::vector<Subdivision>>> API::getSubdivisions(bool fresh) {
    return this->get<std::vector<Subdivision>>("/getsubdivisions", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<std::vector<Subregion>>> API::getSubregions(bool fresh) {
    return this->get<std::vector<Subregion>>("/getsubregions", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<LevelsPage>> API::getLevels(LevelsQuery const& query, bool fresh) {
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

    return this->get<LevelsPage>("/levels", std::move(req), Auth::Optional, kDefaultTTL, fresh);
}

arc::Future<APIResult<LevelsEnjoyment>> API::getLevelsEnjoyment(std::vector<int64_t> const& levelIDs, bool fresh) {
    auto req = this->request();
    param(req, "level_ids", levelIDs);
    return this->get<LevelsEnjoyment>("/levels/enjoyment", std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<LevelDetail>> API::getLevel(int64_t levelID, bool fresh) {
    return this->get<LevelDetail>(fmt::format("/levels/{}", levelID), this->request(), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<LevelCompletionsPage>> API::getLevelCompletions(
    int64_t levelID, std::optional<uint32_t> limit, std::optional<uint32_t> offset, bool fresh
) {
    auto req = this->request();
    param(req, "limit", limit);
    param(req, "offset", offset);
    return this->get<LevelCompletionsPage>(fmt::format("/levels/{}/completions", levelID), std::move(req), Auth::None, kDefaultTTL, fresh);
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
    return this->get<RandomLevels>("/randomlevel", std::move(req), Auth::None, kNoCache, false);
}

arc::Future<APIResult<SheetTiers>> API::getSheetTiers(bool fresh) {
    return this->get<SheetTiers>("/getsheettiers", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<Thresholds>> API::getThresholds(bool fresh) {
    return this->get<Thresholds>("/getthresholds", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<LeaderboardPage>> API::getLeaderboard(LeaderboardQuery const& query, bool fresh) {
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
    return this->get<LeaderboardPage>("/leaderboard", std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<DiscordRoles>> API::getDiscordRoles(bool fresh) {
    return this->get<DiscordRoles>("/discordroles", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<FeaturedAchievements>> API::getFeaturedAchievements(std::optional<uint32_t> limit, bool fresh) {
    auto req = this->request();
    param(req, "limit", limit);
    return this->get<FeaturedAchievements>("/getfeaturedachievements", std::move(req), Auth::None, kLongTTL, fresh);
}

arc::Future<APIResult<ProfileHeader>> API::getProfileHeader(ProfileID const& id, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    return this->get<ProfileHeader>(profilePath(id, "header"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileOverview>> API::getProfileOverview(ProfileID const& id, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    return this->get<ProfileOverview>(profilePath(id, "overview"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileCompletionsSummary>> API::getProfileCompletionsSummary(ProfileID const& id, GamemodeFilter gamemode, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(gamemode));
    req.param("section", "summary");
    return this->get<ProfileCompletionsSummary>(profilePath(id, "completions"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileCompletionsPage>> API::getProfileCompletions(ProfileID const& id, ProfileCompletionsQuery const& query, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(query.gamemode));
    req.param("section", "completions");
    req.param("page", std::max<uint32_t>(query.page, 1));
    enumParam(req, "difficulty", query.difficulty);
    param(req, "search", query.search);
    return this->get<ProfileCompletionsPage>(profilePath(id, "completions"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileCreatedSummary>> API::getProfileCreatedSummary(ProfileID const& id, GamemodeFilter gamemode, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(gamemode));
    req.param("section", "summary");
    return this->get<ProfileCreatedSummary>(profilePath(id, "created"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileCreatedLevels>> API::getProfileCreatedLevels(ProfileID const& id, ProfileCreatedQuery const& query, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", gamemodeStr(query.gamemode));
    req.param("section", "levels");
    enumParam(req, "difficulty", query.difficulty);
    enumParam(req, "rating", query.rating);
    param(req, "search", query.search);
    return this->get<ProfileCreatedLevels>(profilePath(id, "created"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileComparison>> API::getProfileComparison(ProfileID const& id, std::string opponent, GamemodeFilter gamemode, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("opponent", std::move(opponent));
    req.param("gamemode", gamemodeStr(gamemode));
    return this->get<ProfileComparison>(profilePath(id, "compare"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileOpinionsPage>> API::getProfileOpinions(ProfileID const& id, ProfileOpinionsQuery const& query, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    req.param("gamemode", query.gamemode == Gamemode::Platformer ? "platformer" : "classic");
    req.param("section", "demonlist");
    req.param("page", std::max<uint32_t>(query.page, 1));
    enumParam(req, "difficulty", query.difficulty);
    param(req, "search", query.search);
    return this->get<ProfileOpinionsPage>(profilePath(id, "opinions"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileHistory>> API::getProfileHistory(ProfileID const& id, ProfileHistoryQuery const& query, bool fresh) {
    auto req = this->request();
    idParam(req, id);
    if (!query.stats.empty()) req.param("stats", join(query.stats, ",", [](auto const& s) { return s; }));
    param(req, "from", query.from);
    param(req, "to", query.to);
    return this->get<ProfileHistory>(profilePath(id, "history"), std::move(req), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<std::vector<QuickSearchPlayer>>> API::quickSearch(std::string search, bool registeredOnly, std::optional<int64_t> excludeID, bool fresh) {
    auto req = this->request();
    req.param("search", std::move(search));
    req.param("exclusive", std::string(boolStr(registeredOnly)));
    param(req, "exclude_id", excludeID);
    return this->get<std::vector<QuickSearchPlayer>>("/quicksearch", std::move(req), Auth::None, kShortTTL, fresh);
}

arc::Future<APIResult<WebsiteStats>> API::getWebsiteStats(bool fresh) {
    return this->get<WebsiteStats>("/websitestats", this->request(), Auth::None, kDefaultTTL, fresh);
}

arc::Future<APIResult<Supporters>> API::getSupporters(bool fresh) {
    return this->get<Supporters>("/getsupporters", this->request(), Auth::None, kLongTTL, fresh);
}

arc::Future<APIResult<std::vector<StaffMember>>> API::getStaff(bool fresh) {
    return this->get<std::vector<StaffMember>>("/getstaff", this->request(), Auth::None, kSessionTTL, fresh);
}

arc::Future<APIResult<DailyLevel>> API::getDailyLevel(bool fresh) {
    return this->get<DailyLevel>("/dailylevel", this->request(), Auth::None, kLongTTL, fresh);
}

arc::Future<APIResult<UserSearchPage>> API::searchUsers(UserSearchRequest const& request) {
    return this->postJSON<UserSearchPage>("/searchuser", request, Auth::None, 0);
}

arc::Future<APIResult<AccountInfo>> API::identify(bool fresh) {
    return this->get<AccountInfo>("/identify", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<PermissionLevelResult>> API::getPermissionLevel() {
    return this->post<PermissionLevelResult>("/getpermissionlvl", this->request(Auth::Required), Auth::Required, 0);
}

arc::Future<APIResult<LinkedAccounts>> API::getLinkedAccounts(bool fresh) {
    return this->get<LinkedAccounts>("/getlinkedaccounts", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<LinkResult>> API::linkGD() {
    return invalidateAfter<LinkResult>(this->get<LinkResult>("/linkgd", this->request(Auth::Required), Auth::Required, kNoCache, false), *m_cache, InvalidateUserData);
}

arc::Future<APIResult<LinkResult>> API::linkAREDL() {
    return invalidateAfter<LinkResult>(this->get<LinkResult>("/aredl", this->request(Auth::Required), Auth::Required, kNoCache, false), *m_cache, InvalidateUserData);
}

arc::Future<APIResult<LinkResult>> API::linkPointercrate() {
    return invalidateAfter<LinkResult>(this->get<LinkResult>("/pointercrate", this->request(Auth::Required), Auth::Required, kNoCache, false), *m_cache, InvalidateUserData);
}

arc::Future<APIResult<LinkResult>> API::linkPemonlist() {
    return invalidateAfter<LinkResult>(this->get<LinkResult>("/pemonlist", this->request(Auth::Required), Auth::Required, kNoCache, false), *m_cache, InvalidateUserData);
}

arc::Future<APIResult<MessageResponse>> API::unlinkAccount(LinkSource link) {
    return this->postJSON<MessageResponse>("/unlinkaccount", UnlinkRequest{link}, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<PrivateProfile>> API::getPrivateProfile(bool fresh) {
    return this->get<PrivateProfile>("/getprivateprofile", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<ProfileUpdateResult>> API::updateProfile(UpdateProfileRequest const& request) {
    return this->postJSON<ProfileUpdateResult>("/updateprofile", request, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<ActionResult>> API::updateSettings(UserSettings const& settings) {
    return this->postJSON<ActionResult>("/updatesettings", UpdateSettingsRequest{settings}, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<RefreshResult>> API::refreshAccount() {
    return this->post<RefreshResult>("/refreshaccount", this->request(Auth::Required), Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<CompletionsOverview>> API::getCompletionsOverview(bool fresh) {
    return this->get<CompletionsOverview>("/getoverview", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<ManageData>> API::getManageData(bool fresh) {
    return this->get<ManageData>("/getmanagedata", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<PrivateCompletions>> API::getPrivateCompletions(bool fresh) {
    return this->get<PrivateCompletions>("/getprivatecompletions", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<UpdateCompletionsResult>> API::updateCompletions(std::vector<CompletionUpdate> completions) {
    return this->postJSON<UpdateCompletionsResult>("/updatecompletions", UpdateCompletionsRequest{std::move(completions)}, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<ActionResult>> API::updateCustomPositions(UpdateCustomPositionsRequest const& request) {
    return this->postJSON<ActionResult>("/updatecustompositions", request, Auth::Required, InvalidateAccount | InvalidateProfiles);
}

arc::Future<APIResult<ActionResult>> API::updateDiffOpinions(UpdateDiffOpinionsRequest const& request) {
    return this->postJSON<ActionResult>("/updatediffopinions", request, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<StatusMessage>> API::updateCompletionValid(int64_t completionID, bool valid) {
    return this->postJSON<StatusMessage>("/updatecompletionvalid", UpdateCompletionValidRequest{completionID, valid}, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<ImportCompletionsResult>> API::importCompletions(ImportCompletionsRequest const& request) {
    return this->postJSON<ImportCompletionsResult>("/importcompletions", request, Auth::Required, InvalidateUserData);
}

arc::Future<APIResult<BinaryFile>> API::downloadSpreadsheet(SpreadsheetRequest const& request) {
    return this->postJSON<BinaryFile>("/downloadspreadsheet", request, Auth::Required, 0);
}

arc::Future<APIResult<PlayerRanks>> API::getPlayerRanks(bool fresh) {
    return this->get<PlayerRanks>("/getplayerranks", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<PlayerAchievements>> API::getAchievements(bool fresh) {
    return this->get<PlayerAchievements>("/getachievements", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}

arc::Future<APIResult<QualifyingDiscordRoles>> API::getDiscordQualifyingRoles(bool fresh) {
    return this->get<QualifyingDiscordRoles>("/discordqualifyingroles", this->request(Auth::Required), Auth::Required, kDefaultTTL, fresh);
}
