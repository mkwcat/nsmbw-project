#pragma once

#include "d_lytbase.h"
#include <slu/array.hpp>
#include <slu/misc.hpp>
#include <slu/to_string.hpp>

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::NPaneRegister(
    nw4r::lyt::Pane** nullPanes, const char* const (&paneNames)[N]
) {
    return NPaneRegister(paneNames, nullPanes, N);
}

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::WPaneRegister(
    nw4r::lyt::Window** windowPanes, const char* const (&paneNames)[N]
) {
    return WPaneRegister(paneNames, windowPanes, N);
}

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::PPaneRegister(
    nw4r::lyt::Picture** picturePanes, const char* const (&paneNames)[N]
) {
    return PPaneRegister(paneNames, picturePanes, N);
}

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::TPaneRegister(
    LytTextBox_c** textBoxPanes, const char* const (&paneNames)[N]
) {
    return TPaneRegister(paneNames, textBoxPanes, N);
}

template <std::size_t N>
inline void LytBase_c::TPaneNameRegister(
    int msgNoHigh, const char* const (&paneNames)[N], const int (&msgNoLow)[N]
) {
    return TPaneNameRegister(paneNames, msgNoLow, msgNoHigh, N);
}

struct LytBase_c::TPaneName_s {
    const char* name;
    int         msgNoLow;

    constexpr operator const char*() const { return name; }

    constexpr operator int() const { return msgNoLow; }
};

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::TPaneNameRegister(
    int msgNoHigh, const TPaneName_s (&entries)[N]
) {
    return TPaneNameRegister(
        slu::to_array<const char*>(entries).data(), slu::to_array<int>(entries).data(), msgNoHigh, N
    );
}

template <slu::concepts::enumerator E>
[[gnu::always_inline]]
inline void LytBase_c::AutoPaneRegister(
    nw4r::lyt::Pane** nullPanes
) {
    constexpr auto& names = slu::to_string_array<E>();
    return NPaneRegister(names.data(), nullPanes, names.size());
}

template <slu::concepts::enumerator E>
[[gnu::always_inline]]
inline void LytBase_c::AutoPaneRegister(
    nw4r::lyt::Window** windowPanes
) {
    constexpr auto& names = slu::to_string_array<E>();
    return WPaneRegister(names.data(), windowPanes, names.size());
}

template <slu::concepts::enumerator E>
[[gnu::always_inline]]
inline void LytBase_c::AutoPaneRegister(
    nw4r::lyt::Picture** picturePanes
) {
    constexpr auto& names = slu::to_string_array<E>();
    return PPaneRegister(names.data(), picturePanes, names.size());
}

template <slu::concepts::enumerator E>
[[gnu::always_inline]]
inline void LytBase_c::AutoPaneRegister(
    LytTextBox_c** textBoxPanes
) {
    constexpr auto& names = slu::to_string_array<E>();
    return TPaneRegister(names.data(), textBoxPanes, names.size());
}

template <std::derived_from<nw4r::lyt::Pane> T, std::size_t N, slu::concepts::enumerator E>
[[gnu::always_inline]]
inline void LytBase_c::AutoPaneRegister(
    slu::array<T*, N, E>& panes
) {
    return AutoPaneRegister<E>(panes.data());
}

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::AnimeResRegister(
    const char* const (&animNames)[N]
) {
    return AnimeResRegister(animNames, N);
}

struct LytBase_c::GroupInfo_s {
    const char* name;
    int         animeRes;

    constexpr GroupInfo_s(
        const char* name, int animeRes
    )
        : name(name)
        , animeRes(animeRes) {}

    consteval GroupInfo_s(
        const char* name, const slu::concepts::array_of<const char*> auto& animeResArray,
        const char* animeResStr
    )
        : name(name)
        , animeRes(slu::misc::string_index(animeResArray, animeResStr)) {}

    constexpr operator const char*() const { return name; }

    constexpr operator int() const { return animeRes; }
};

template <std::size_t N>
[[gnu::always_inline]]
inline void LytBase_c::LytBase_c::GroupRegister(
    const GroupInfo_s (&groups)[N]
) {
    const auto names    = slu::to_array<const char*>(groups);
    const auto animeRes = slu::to_array<int>(groups);
    return GroupRegister(names.data(), animeRes.data(), N);
}
