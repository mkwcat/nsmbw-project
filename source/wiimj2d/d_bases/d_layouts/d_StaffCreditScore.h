#pragma once

#include "d_base.h"
#include "d_lytbase.h"
#include "d_lyttextbox.h"
#include "d_mj2d_game.h"
#include "s_FStateFct.h"
#include "s_State.h"
#include "s_StateInterfaces.h"
#include "s_StateMethodUsr_FI.h"
#include "s_StateMgr.h"
#include <nw4r/lyt/pane.h>
#include <nw4r/lyt/picture.h>
#include <slu/enum.hpp>

class dStaffCreditScore_c : public dBase_c {
    // Original size: 0x2B8
    VTABLE(0x060, fBase_c, 0x8094F328);
    // 0x8094F0D8 g_profile_STAFF_CREDIT_SCORE
    // 0x807ADAD0 dStaffCreditScore_c_classInit

public:
    // Structors
    // ^^^^^^

    /* 0x807ADB00 */
    dStaffCreditScore_c();

public:
    // Constants
    // ^^^^^^

    enum class NPane_e {
        N_proportionL_00,
        N_proportionR_00,
    };

    enum class TPanePlr_e {
        T_coin_00,
        T_coin_01,
        T_coin_03, // Swapped to match character order
        T_coin_02, // ^
#if PLAYER_COUNT > 4
        T_coin_05,
#endif
#if PLAYER_COUNT > 5
        T_coin_06,
#endif
#if PLAYER_COUNT > 6
        T_coin_07,
#endif
#if PLAYER_COUNT > 7
        T_coin_08,
#endif
    };

    enum class TPaneHighScore_e {
        T_coin_04,
        T_highScore_00,
    };

    using enum NPane_e;
    using enum TPanePlr_e;
    using enum TPaneHighScore_e;

    enum {
        cNPaneCount          = slu::enum_count<NPane_e>(),
        cTPanePlrCount       = slu::enum_count<TPanePlr_e>(),
        cTPaneHighScoreCount = slu::enum_count<TPaneHighScore_e>(),
    };

    enum Group_e {
        A00_1P_inPlayerScore,
        A01_2P_inPlayerScore,
        A02_3P_inPlayerScore,
        A03_4P_inPlayerScore,
        A04_5P_inPlayerScore,
        A05_6P_inPlayerScore,
        A06_7P_inPlayerScore,
        A07_8P_inPlayerScore,
        A00_1P_loopPlayerScore,
        A01_2P_loopPlayerScore,
        A02_3P_loopPlayerScore,
        A03_4P_loopPlayerScore,
        A04_5P_loopPlayerScore,
        A05_6P_loopPlayerScore,
        A06_7P_loopPlayerScore,
        A07_8P_loopPlayerScore,
        B00_score_inHighScore,
        A00_1P_winPlayer,
        A01_2P_winPlayer,
        A03_4P_winPlayer, // Swapped to match character order
        A02_3P_winPlayer, // ^
        A04_5P_winPlayer,
        A05_6P_winPlayer,
        A06_7P_winPlayer,
        A07_8P_winPlayer,
        B00_score_newHighScore,
    };

public:
    // Instance Methods
    // ^^^^^^

    /* 0x807ADF10 */
    bool createLayout();

    /* 0x807AE140 */
    void setCoinCount(int player);

    /* 0x807AE1C0 */
    void updateCoinCounts();

public:
    // Instance Variables
    // ^^^^^^

    /* 0x070 */ LytBase_c mLayout;
    /* 0x208 */
    sStateMgr_c<dStaffCreditScore_c, sStateMethodUsr_FI_c, sFStateFct_c, sStateIDChk_c> mStateMgr;

    //
    /* 0x244 */ nw4r::lyt::Pane* mpRootPane;
    /* 0x248 */ LytTextBox_c*    REMOVED(mTCoin)[4];
    /* 0x254 */ slu::array<LytTextBox_c*, cTPaneHighScoreCount, TPaneHighScore_e> mTPaneHighScore;
    /* 0x260 */ nw4r::lyt::Pane*                                   REMOVED(mNPane)[4]; // Unused
    /* 0x270 */ slu::array<nw4r::lyt::Pane*, cNPaneCount, NPane_e> mNPane;

    //
    /* 0x278 */ bool mReady;
    /* 0x279 */ bool mIsVisible;
    /* 0x27A */ bool mPlayerActive[4]; // Partially unused
    /* 0x27E */ bool mDoHighScoreCheck;
    /* 0x27F */ bool mDoHighScoreAnime;
    /* 0x280 */ bool mIsPlayerKiMe;
    /* 0x281 */ bool REMOVED(mIsWinPlayer)[4];
    /* 0x285 */ bool mDoDemoLandPlayer;
    /* 0x286 */ bool mIsAllPlayerControl_maybe;

    /* 0x288 */ int  REMOVED(mCoinNum)[4];
    /* 0x298 */ int  REMOVED(mPrevCoinNum)[4];
    /* 0x2A8 */ int  mInitialHighScore;
    /* 0x2AC */ int  mHighScore;
    /* 0x2B0 */ int  mMaxCoinNum;
    /* 0x2B4 */ int  mWinPlayerID;

    OFFSET_ASSERT(0x2B8);

    // Instance Variables
    // ++++++

    /* 0x2B8 */ slu::array<LytTextBox_c*, cTPanePlrCount, TPanePlr_e> mTPanePlr;

    //
    /* 0x2D8 */ int  mCoinNum[cTPanePlrCount];
    /* 0x2F8 */ int  mPrevCoinNum[cTPanePlrCount];
    /* 0x318 */ bool mIsWinPlayer[cTPanePlrCount];
    u8               FILL(0x070, 0x2B8);

public:
    // State IDs
    // ^^^^^^

    /*
     * initializeState: 0x807AE230
     * executeState:    0x807AE2B0
     * finalizeState:   0x807AE2F0
     */
    sState_Extern(0x809955C0, dStaffCreditScore_c, OnStageWait);

    /*
     * initializeState: 0x807AE300
     * executeState:    0x807AE390
     * finalizeState:   0x807AE3F0
     */
    sState_Extern(0x80995600, dStaffCreditScore_c, OnStageAnimeEndWait);

    /*
     * initializeState: 0x807AE400
     * executeState:    0x807AE460
     * finalizeState:   0x807AE510
     */
    sState_Extern(0x80995640, dStaffCreditScore_c, NowDisp);

    /*
     * initializeState: 0x807AE520
     * executeState:    0x807AE6C0
     * finalizeState:   0x807AE740
     */
    sState_Extern(0x80995680, dStaffCreditScore_c, HighScoreCheck);

    /*
     * initializeState: 0x807AE750
     * executeState:    0x807AE7C0
     * finalizeState:   0x807AE850
     */
    sState_Extern(0x809956C0, dStaffCreditScore_c, HighScoreAnimeEndWait);

    /*
     * initializeState: 0x807AE8B0
     * executeState:    0x807AE8C0
     * finalizeState:   0x807AE8F0
     */
    sState_Extern(0x80995700, dStaffCreditScore_c, No1PlayerKiMeStartWait);

    /*
     * initializeState: 0x807AE900
     * executeState:    0x807AE980
     * finalizeState:   0x807AEA40
     */
    sState_Extern(0x80995740, dStaffCreditScore_c, No1PlayerKiMe);

    /*
     * initializeState: 0x807AEA50
     * executeState:    0x807AEA60
     * finalizeState:   0x807AEA70
     */
    sState_Extern(0x80995780, dStaffCreditScore_c, EndWait);
};
