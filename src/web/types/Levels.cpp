#include "CommonMeta.hpp"
#include "Levels.hpp"

template <> struct glz::meta<gsv::model::LevelCreator> : glz::snake_case {};
template <> struct glz::meta<gsv::model::LevelStats> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::LevelAdditionalInfo> : glz::snake_case {
    using T = gsv::model::LevelAdditionalInfo;
    static constexpr auto modify = glz::object(
        "map_pack", gsv::model::json::raw<&T::mapPack>(),
        "gauntlet", gsv::model::json::raw<&T::gauntlet>()
    );
};

template <> struct glz::meta<gsv::model::LevelSummary> : glz::snake_case {};
template <> struct glz::meta<gsv::model::LevelSong> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::LevelDetail> : glz::snake_case {
    static constexpr auto modify = glz::object("song_info", &gsv::model::LevelDetail::songs);
};

template <> struct glz::meta<gsv::model::LevelCompletionUser> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::LevelsEnjoyment> {
    static constexpr auto modify = glz::object("enjoyment", &gsv::model::LevelsEnjoyment::levels);
};

template <> struct glz::meta<gsv::model::RandomLevel> : glz::snake_case {};

template <>
struct glz::meta<gsv::model::RandomLevels> {
    static constexpr auto modify = glz::object("levels", gsv::model::json::skipEmpty<&gsv::model::RandomLevels::levels>());
};

template <> struct glz::meta<gsv::model::SheetTier> : glz::snake_case {};
template <> struct glz::meta<gsv::model::PlatDiffchartTier> : glz::snake_case {};
template <> struct glz::meta<gsv::model::SheetTiers> : glz::snake_case {};

GSV_JSON_IMPL(gsv::model::LevelsPage);
GSV_JSON_IMPL(gsv::model::LevelsEnjoyment);
GSV_JSON_IMPL(gsv::model::LevelDetail);
GSV_JSON_IMPL(gsv::model::LevelCompletionsPage);
GSV_JSON_IMPL(gsv::model::RandomLevels);
GSV_JSON_IMPL(gsv::model::SheetTiers);
