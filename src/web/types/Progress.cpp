#include "Glaze.hpp"
#include "Progress.hpp"

template <> struct glz::meta<gsv::model::Rank> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PlayerRankGroup> : glz::snake_case {};
template <> struct glz::meta<gsv::model::RankPlayerStats> : glz::snake_case {};
template <> struct glz::meta<gsv::model::RankGroup> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PlayerRanks> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PlayerAchievements> : glz::snake_case {};

GSV_JSON_IMPL(gsv::model::PlayerRanks);
GSV_JSON_IMPL(gsv::model::PlayerAchievements);
