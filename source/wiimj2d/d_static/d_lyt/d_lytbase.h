#pragma once

#include "d_2d.h"
#include "d_lyttextbox.h"
#include "f_base.h"
#include "m_2d.h"
#include <concepts>
#include <nw4r/lyt/types.h>
#include <slu/array.hpp>
#include <slu/concepts.hpp>

class LytBase_c : public d2d::Multi_c {
    SIZE_ASSERT(0x198);

public:
    /* 0x800C89A0 */
    LytBase_c();

    /* VT+0x08 0x800C89F0 */
    ~LytBase_c() override;

    /* VT+0x14 0x800C8A60 */
    bool build(const char* lytName, d2d::ResAccMult_c* resAcc = nullptr) override;

    /* 0x800C8D00 */
    bool ReadResource(const char* arcName, bool param2);

    /* 0x800C8E50 */
    void NPaneRegister(const char* const* paneNames, nw4r::lyt::Pane** nullPanes, int count);

    template <std::size_t N>
    void NPaneRegister(nw4r::lyt::Pane** nullPanes, const char* const (&paneNames)[N]);

    /* 0x800C8EC0 */
    void WPaneRegister(const char* const* paneNames, nw4r::lyt::Window** windowPanes, int count);

    template <std::size_t N>
    void WPaneRegister(nw4r::lyt::Window** windowPanes, const char* const (&paneNames)[N]);

    /* 0x800C8F30 */
    void PPaneRegister(const char* const* paneNames, nw4r::lyt::Picture** picturePanes, int count);

    template <std::size_t N>
    void PPaneRegister(nw4r::lyt::Picture** picturePanes, const char* const (&paneNames)[N]);

    /* 0x800C8FA0 */
    void TPaneRegister(const char* const* paneNames, LytTextBox_c** textBoxPanes, int count);

    template <std::size_t N>
    void TPaneRegister(LytTextBox_c** textBoxPanes, const char* const (&paneNames)[N]);

    /* 0x800C9010 */
    void
    TPaneNameRegister(const char* const* paneNames, const int* msgNoLow, int msgNoHigh, int count);

    template <std::size_t N>
    void
    TPaneNameRegister(int msgNoHigh, const char* const (&paneNames)[N], const int (&msgNoLow)[N]);

    struct TPaneName_s;

    template <std::size_t N>
    void TPaneNameRegister(int msgNoHigh, const TPaneName_s (&entries)[N]);

    template <slu::concepts::enumerator E>
    void AutoPaneRegister(nw4r::lyt::Pane** nullPanes);

    template <slu::concepts::enumerator E>
    void AutoPaneRegister(nw4r::lyt::Window** windowPanes);

    template <slu::concepts::enumerator E>
    void AutoPaneRegister(nw4r::lyt::Picture** picturePanes);

    template <slu::concepts::enumerator E>
    void AutoPaneRegister(LytTextBox_c** textBoxPanes);

    template <std::derived_from<nw4r::lyt::Pane> T, std::size_t N, slu::concepts::enumerator E>
    void AutoPaneRegister(slu::array<T*, N, E>& panes);

    /* 0x800C90A0 */
    void AnimeResRegister(const char* const* animNames, int count);

    template <std::size_t N>
    void AnimeResRegister(const char* const (&animNames)[N]);

    /* 0x800C91E0 */
    void GroupRegister(const char* const* groupNames, const int* animeRes, int count);

    struct GroupInfo_s;

    template <std::size_t N>
    void GroupRegister(const GroupInfo_s (&groups)[N]);

    /* 0x800C93E0 */
    void AnimeStartSetup(int group, bool param2 = false);

    /* 0x800C9470 */
    void LoopAnimeStartSetup(int group);

    /* 0x800C94C0 */
    void ReverseAnimeStartSetup(int group, bool param2 = false);

    /* 0x800C9580 */
    void AnimeEndSetup(int param1);

    /* 0x800C95F0 */
    void AllAnimeEndSetup();

    /* 0x800C9650 */
    void AnimePlay();

    /* 0x800C9700 const added */
    [[nodiscard]] bool isAnime(int group = -1) const;

    /* 0x800C9730 const added */
    [[nodiscard]] bool isAllAnime() const;

    /* 0x800C9A20 */
    fBase_c::PACK_RESULT_e doDelete();

public:
    // Instance Variables
    // ^^^^^^

    /* 0x0AC */ d2d::ResAccMultLoader_c mResAccLoader;

    /* 0x180 */ u8                      FILL(0x180, 0x184);

    /* 0x184 */ m2d::AnmGroup_c*        mpAnmGroups;
    /* 0x188 */ bool*                   mpAnmGroupEnabled;

    /* 0x18C */ u8                      FILL(0x18C, 0x198);
};
