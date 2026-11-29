#pragma once

#include "d_CharacterChangeSelectBase.h"
#include "d_base.h"
#include "d_lytbase.h"
#include "d_lyttextbox.h"
#include "magic_enum/magic_enum.hpp"
#include "s_State.h"
#include "slu/array.hpp"
#include <nw4r/lyt/pane.h>

class dCharacterChangeIndicator_c;

class dCharacterChangeSelectContents_c : public dBase_c {
    // Original size: 0x2B8
    VTABLE(0x060, fBase_c, 0x8093F530);
    // 0x8093F3B0 g_profile_CHARACTER_CHANGE_SELECT_CONTENTS
    // 0x80772A50 dCharacterChangeSelectContents_c_classInit

public:
    // Constants
    // ^^^^^^

    using Icon_e = dCharacterChangeSelectBase_c::Icon_e;

    enum class NPane_e {
        N_cSelectCon_00,
        N_cSelectCon_01,
    };

    enum class PPane_e {
        PbuttonShadow_00,
        PbuttonShadow_01,
        P_lui_00,
        P_lui_01,
        P_kinoB_00,
        P_kinoB_01,
        P_kinoY_00,
        P_kinoY_01,
    };

    enum class PPaneEx_e {
        P_mar_00,
        P_mar_01,
        P_kco_00,
        P_kco_01,
        P_kcoU_00,
        P_kcoU_01,
        P_kinoO_00,
        P_kinoO_01,
        P_kinoL_00,
        P_kinoL_01,
    };

    enum class TPane_e {
        T_zanki_01,
        T_zanki_00,
        T_kakeru_00,
        T_kakeru_01,
    };

    using enum NPane_e;
    using enum PPane_e;
    using enum PPaneEx_e;
    using enum TPane_e;

    enum {
        c_N_count    = slu::enum_count<NPane_e>(),
        c_P_count    = slu::enum_count<PPane_e>(),
        c_P_ex_count = slu::enum_count<PPaneEx_e>(),
        c_T_count    = slu::enum_count<TPane_e>(),
    };

public:
    // Instance Methods
    // ^^^^^^

    /* 0x80772A80 */
    dCharacterChangeSelectContents_c();

    /* 0x80772E30 */
    bool createLayout();

    /* 0x80773220 */
    void dispNextConPicture(Icon_e iconNext, int direction);

public:
    // Instance Variables
    // ^^^^^^

    /* 0x070 */ LytBase_c                                           mLayout;
    /* 0x208 */ dCharacterChangeIndicator_c*                        mpCcIndicator;

    u8                                                              FILL(0x20C, 0x248);

    /* 0x248 */ nw4r::lyt::Pane*                                    mpRootPane;

    /* 0x24C */ slu::array<nw4r::lyt::Pane*, c_N_count, NPane_e>    mNPane;
    /* 0x254 */ slu::array<nw4r::lyt::Picture*, c_P_count, PPane_e> mPPane;
    /* 0x274 */ slu::array<LytTextBox_c*, c_T_count, TPane_e>       mTPane;

    /* 0x284 */ int    mPlayerNo; // Set to m0x288 in create
    /* 0x288 */ int    m0x288;
    /* 0x28C */ Icon_e m0x28C; // Set 6 in create
    /* 0x290 */ Icon_e m0x290; // Set 6 in create
    /* 0x294 */ Icon_e m0x294; // Set 6 in create
    /* 0x298 */ Icon_e m0x298; // Set 2 in create

    /* 0x29C */ bool   m0x29C; // Set true in create
    /* 0x29D */ bool   m0x29D; // Set false in create
    /* 0x29E */ bool   m0x29E; // Set false in create
    /* 0x29F */ bool   m0x29F; // Set false in create
    /* 0x2A0 */ bool   m0x2A0; // Set false in create
    /* 0x2A1 */ bool   mEasyPairingWait;

    /* 0x2A4 */ u32    mLives[4];
    /* 0x2B4 */ float  m0x2B4;

    OFFSET_ASSERT(0x2B8);

    // Instance Variables
    // ++++++

    /* 0x2B8 */ slu::array<nw4r::lyt::Picture*, c_P_ex_count, PPaneEx_e> mPPaneEx;

public:
    // State IDs
    // ^^^^^^

    sState_Extern(0x80990E60, dCharacterChangeSelectContents_c, OnStageWait);
    sState_Extern(0x80990EA0, dCharacterChangeSelectContents_c, AnimeWait);
    sState_Extern(0x80990EE0, dCharacterChangeSelectContents_c, HitAnimeEndWait);
};
