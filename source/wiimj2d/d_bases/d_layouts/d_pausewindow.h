#pragma once

#include "d_base.h"
#include "d_game_common.h"
#include "d_lytbase.h"
#include "s_State.h"
#include "s_StateMgrDefault.h"
#include <nw4r/lyt/window.h>
#include <slu/array.hpp>
#include <slu/enum.hpp>

class Pausewindow_c : public dBase_c {
    SIZE_ASSERT(0x296);
    VTABLE(0x060, fBase_c, 0x80328078);
    // 0x80327D24 g_profile_PAUSEWINDOW
    // 0x8015A480 Pausewindow_c_classInit

public:
    // Structors
    // ^^^^^^

    /* 0x8015A4B0 */ Pausewindow_c();

private:
    // Constants
    // ^^^^^^

    enum class NPane_e {
        N_worldText_00   = 0,
        N_osusumeText_00 = 1,
        N_multiText_00   = 2,
    };

    enum class PPane_e {
        P_SBBase_00   = 0,
        P_SBBase_02   = 1,
        P_shadowBlack = 2,
        P_coin_00     = 3,
    };

    enum class TPane_e {
        T_tuzukeru_00    = 0,
        T_tuzukeru_01    = 1,
        T_modoru_00      = 2,
        T_modoru_01      = 3,
        T_worldNum_00    = 4,
        T_corseNum_00    = 5,
        T_corsePic_00    = 6,
        T_osusumeText_00 = 7,
    };

    enum class WPane_e {
        W_N_pauseMenu_00 = 0,
    };

    using enum NPane_e;
    using enum PPane_e;
    using enum TPane_e;
    using enum WPane_e;

    enum {
        c_N_count = slu::enum_count<NPane_e>(),
        c_P_count = slu::enum_count<PPane_e>(),
        c_T_count = slu::enum_count<TPane_e>(),
        c_W_count = slu::enum_count<WPane_e>(),
    };

public:
    // Virtual Methods
    // ^^^^^^

    /* 0x8015A750 */ PACK_RESULT_e create() override;

private:
    // Instance Methods
    // ^^^^^^

    /* 0x8015AC60 */ void TitleDispChkWrite();

private:
    // Instance Variables
    // ^^^^^^

    /* 0x070 */ LytBase_c                                           mLayout;
    /* 0x208 */ sStateMgrDefault_c<Pausewindow_c>                   mStateMgr;

    /* 0x244 */ slu::array<nw4r::lyt::Picture*, c_P_count, PPane_e> mPPane;
    /* 0x254 */ slu::array<nw4r::lyt::Window*, c_W_count, WPane_e>  mWPane;
    /* 0x258 */ slu::array<LytTextBox_c*, c_T_count, TPane_e>       mTPane;
    /* 0x278 */ slu::array<nw4r::lyt::Pane*, c_N_count, NPane_e>    mNPane;

public:
    /* 0x284 */ int m_NextButton;

private:
    /* 0x288 */ int  m_NowButton;
    /* 0x28C */ int  m_ColorID;

    /* 0x290 */ bool mReady;
    /* 0x291 */ bool mVisible;
    /* 0x292 */ bool m0x292;
    /* 0x293 */ bool m0x293;
    /* 0x294 */ bool m_IsAnime;
    /* 0x295 */ bool m_TextUpdate;

public:
    // Static Variables
    // ^^^^^^

    /* 0x8042A61C */ static Pausewindow_c* m_instance;

public:
    // State IDs
    // ^^^^^^

    /*
     * initializeState: 0x8015ADA0
     * executeState:    0x8015ADB0
     * finalizeState:   0x8015AEB0
     */
    sState_Extern(0x80377480, Pausewindow_c, InitWait);

    /*
     * initializeState: 0x8015AEC0
     * executeState:    0x8015AF30
     * finalizeState:   0x8015AF90
     */
    sState_Extern(0x803774C0, Pausewindow_c, OpenAnimeEndWait);

    /*
     * initializeState: 0x8015AFB0
     * executeState:    0x8015B020
     * finalizeState:   0x8015B080
     */
    sState_Extern(0x80377500, Pausewindow_c, ButtonChangeAnimeEndWait);

    /*
     * initializeState: 0x8015B090
     * executeState:    0x8015B0A0
     * finalizeState:   0x8015B160
     */
    sState_Extern(0x80377540, Pausewindow_c, PauseDisp);

    /*
     * initializeState: 0x8015B170
     * executeState:    0x8015B190
     * finalizeState:   0x8015B1F0
     */
    sState_Extern(0x80377580, Pausewindow_c, HitAnimeEndWait);

    /*
     * initializeState: 0x8015B200
     * executeState:    0x8015B220
     * finalizeState:   0x8015B280
     */
    sState_Extern(0x803775C0, Pausewindow_c, ClouseAnimeEndWait);
};
