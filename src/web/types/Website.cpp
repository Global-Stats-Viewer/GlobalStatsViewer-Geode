#include "Glaze.hpp"
#include "Website.hpp"

template <> struct glz::meta<gsv::model::WebsiteStats> : glz::snake_case {};
template <> struct glz::meta<gsv::model::Supporter> : glz::snake_case {};
template <> struct glz::meta<gsv::model::StaffMember> : glz::snake_case {};
template <> struct glz::meta<gsv::model::DailyLevel> : glz::snake_case {};
template <> struct glz::meta<gsv::model::DiscordRole> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::FeaturedAchievement> {
    static constexpr auto modify = glz::object("image", &gsv::model::FeaturedAchievement::images);
};

GSV_JSON_IMPL(gsv::model::WebsiteStats);
GSV_JSON_IMPL(gsv::model::Supporters);
GSV_JSON_IMPL(std::vector<gsv::model::StaffMember>);
GSV_JSON_IMPL(gsv::model::DailyLevel);
GSV_JSON_IMPL(std::vector<gsv::model::BadgeInfo>);
GSV_JSON_IMPL(gsv::model::Thresholds);
GSV_JSON_IMPL(gsv::model::DiscordRoles);
GSV_JSON_IMPL(gsv::model::FeaturedAchievements);
