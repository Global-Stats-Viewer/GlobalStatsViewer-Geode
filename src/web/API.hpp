#pragma once

#include "types/Account.hpp"
#include "types/Common.hpp"
#include "types/Completions.hpp"
#include "types/GD.hpp"
#include "types/Geolocation.hpp"
#include "types/Leaderboard.hpp"
#include "types/Levels.hpp"
#include "types/Profile.hpp"
#include "types/Progress.hpp"
#include "types/Website.hpp"

#include <Geode/Result.hpp>
#include <Geode/utils/web.hpp>
#include <arc/future/Future.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gsv {
    struct APIError {
        enum class Kind : uint8_t {
            Network,
            BadRequest,
            Unauthorized,
            Forbidden,
            NotFound,
            RateLimited,
            Server,
            HTTP,
            Parse,
        };

        Kind kind = Kind::Network;
        int status = 0;
        std::string message;

        std::string toString() const;
    };

    template <class T>
    using APIResult = geode::Result<T, APIError>;

    class API final {
    public:
        enum class Auth : uint8_t {
            None,
            Optional,
            Required,
        };

        static API& get();

        void setToken(std::string token);
        void clearToken();
        bool hasToken() const noexcept;

        std::string_view getBaseURL() const noexcept;

        arc::Future<APIResult<std::vector<model::BadgeInfo>>> getBadges();

        arc::Future<APIResult<model::GDWelcome>> getGDWelcome();
        arc::Future<APIResult<model::GDUser>> getGDUser(std::string search, model::GDSearchType type = model::GDSearchType::Username);

        arc::Future<APIResult<std::vector<model::Country>>> getCountries();
        arc::Future<APIResult<std::vector<model::IntermediateRegion>>> getIntermediateRegions();
        arc::Future<APIResult<std::vector<model::Region>>> getRegions();
        arc::Future<APIResult<std::vector<model::Subdivision>>> getSubdivisions();
        arc::Future<APIResult<std::vector<model::Subregion>>> getSubregions();

        arc::Future<APIResult<model::LevelsPage>> getLevels(model::LevelsQuery const& query = {});
        arc::Future<APIResult<model::LevelsEnjoyment>> getLevelsEnjoyment(std::vector<int64_t> const& levelIDs);
        arc::Future<APIResult<model::LevelDetail>> getLevel(int64_t levelID);
        arc::Future<APIResult<model::LevelCompletionsPage>> getLevelCompletions(
            int64_t levelID, std::optional<uint32_t> limit = std::nullopt, std::optional<uint32_t> offset = std::nullopt
        );
        arc::Future<APIResult<model::RandomLevels>> getRandomLevels(model::RandomLevelQuery const& query = {});
        arc::Future<APIResult<model::SheetTiers>> getSheetTiers();
        arc::Future<APIResult<model::Thresholds>> getThresholds();

        arc::Future<APIResult<model::LeaderboardPage>> getLeaderboard(model::LeaderboardQuery const& query = {});

        arc::Future<APIResult<model::DiscordRoles>> getDiscordRoles();
        arc::Future<APIResult<model::FeaturedAchievements>> getFeaturedAchievements(std::optional<uint32_t> limit = std::nullopt);

        arc::Future<APIResult<model::ProfileHeader>> getProfileHeader(model::ProfileID const& id);
        arc::Future<APIResult<model::ProfileOverview>> getProfileOverview(model::ProfileID const& id);
        arc::Future<APIResult<model::ProfileCompletionsSummary>> getProfileCompletionsSummary(
            model::ProfileID const& id, model::GamemodeFilter gamemode = model::GamemodeFilter::Overall
        );
        arc::Future<APIResult<model::ProfileCompletionsPage>> getProfileCompletions(
            model::ProfileID const& id, model::ProfileCompletionsQuery const& query = {}
        );
        arc::Future<APIResult<model::ProfileCreatedSummary>> getProfileCreatedSummary(
            model::ProfileID const& id, model::GamemodeFilter gamemode = model::GamemodeFilter::Overall
        );
        arc::Future<APIResult<model::ProfileCreatedLevels>> getProfileCreatedLevels(
            model::ProfileID const& id, model::ProfileCreatedQuery const& query = {}
        );
        arc::Future<APIResult<model::ProfileComparison>> getProfileComparison(
            model::ProfileID const& id, std::string opponent, model::GamemodeFilter gamemode = model::GamemodeFilter::Overall
        );
        arc::Future<APIResult<model::ProfileOpinionsPage>> getProfileOpinions(
            model::ProfileID const& id, model::ProfileOpinionsQuery const& query = {}
        );
        arc::Future<APIResult<model::ProfileHistory>> getProfileHistory(
            model::ProfileID const& id, model::ProfileHistoryQuery const& query = {}
        );
        arc::Future<APIResult<std::vector<model::QuickSearchPlayer>>> quickSearch(
            std::string search, bool registeredOnly = false, std::optional<int64_t> excludeID = std::nullopt
        );

        arc::Future<APIResult<model::WebsiteStats>> getWebsiteStats();
        arc::Future<APIResult<model::Supporters>> getSupporters();
        arc::Future<APIResult<std::vector<model::StaffMember>>> getStaff();
        arc::Future<APIResult<model::DailyLevel>> getDailyLevel();

        arc::Future<APIResult<model::UserSearchPage>> searchUsers(model::UserSearchRequest const& request);

        // logged-in user; untested against the live API
        arc::Future<APIResult<model::AccountInfo>> identify();
        arc::Future<APIResult<model::PermissionLevelResult>> getPermissionLevel();
        arc::Future<APIResult<model::LinkedAccounts>> getLinkedAccounts();
        arc::Future<APIResult<model::LinkResult>> linkGD();
        arc::Future<APIResult<model::LinkResult>> linkAREDL();
        arc::Future<APIResult<model::LinkResult>> linkPointercrate();
        arc::Future<APIResult<model::LinkResult>> linkPemonlist();
        arc::Future<APIResult<model::MessageResponse>> unlinkAccount(model::LinkSource link);
        arc::Future<APIResult<model::PrivateProfile>> getPrivateProfile();
        arc::Future<APIResult<model::ProfileUpdateResult>> updateProfile(model::UpdateProfileRequest const& request);
        arc::Future<APIResult<model::ActionResult>> updateSettings(model::UserSettings const& settings);

        arc::Future<APIResult<model::RefreshResult>> refreshAccount();
        arc::Future<APIResult<model::CompletionsOverview>> getCompletionsOverview();
        arc::Future<APIResult<model::ManageData>> getManageData();
        arc::Future<APIResult<model::PrivateCompletions>> getPrivateCompletions();
        arc::Future<APIResult<model::UpdateCompletionsResult>> updateCompletions(std::vector<model::CompletionUpdate> completions);
        arc::Future<APIResult<model::ActionResult>> updateCustomPositions(model::UpdateCustomPositionsRequest const& request);
        arc::Future<APIResult<model::ActionResult>> updateDiffOpinions(model::UpdateDiffOpinionsRequest const& request);
        arc::Future<APIResult<model::StatusMessage>> updateCompletionValid(int64_t completionID, bool valid);
        arc::Future<APIResult<model::ImportCompletionsResult>> importCompletions(model::ImportCompletionsRequest const& request);
        arc::Future<APIResult<model::BinaryFile>> downloadSpreadsheet(model::SpreadsheetRequest const& request = {});

        arc::Future<APIResult<model::PlayerRanks>> getPlayerRanks();
        arc::Future<APIResult<model::PlayerAchievements>> getAchievements();
        arc::Future<APIResult<model::QualifyingDiscordRoles>> getDiscordQualifyingRoles();

    private:
        API();

        std::string m_baseURL;
        std::optional<std::string> m_token;

        geode::utils::web::WebRequest request(Auth auth = Auth::None) const;
        std::string url(std::string_view path) const;

        std::optional<APIError> authError(Auth auth) const;

        template <class T>
        arc::Future<APIResult<T>> get(std::string path, geode::utils::web::WebRequest req, Auth auth = Auth::None) const;
        template <class T>
        arc::Future<APIResult<T>> post(std::string path, geode::utils::web::WebRequest req, Auth auth = Auth::None) const;
        template <class T, class Body>
        arc::Future<APIResult<T>> postJSON(std::string path, Body const& body, Auth auth = Auth::None) const;
    };
}
