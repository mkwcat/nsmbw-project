// d_StaffCreditScore.cpp
// NSMBW   d_bases.text:  0x807ADAD0 - 0x807AF370

#include "d_StaffCreditScore.h"

#include "SndSceneMgr.h"
#include "d_a_player.h"
#include "d_a_player_demo_manager.h"
#include "d_game_common.h"
#include "d_lytbaseregistry.h"
#include "d_lyttextbox.h"
#include "d_message.h"
#include "d_mj2d_game.h"
#include <algorithm>

[[nsmbw(0x807ADAD0)]]
dStaffCreditScore_c* dStaffCreditScore_c_classInit() {
    return new dStaffCreditScore_c();
}

[[nsmbw(0x807ADB00)]]
dStaffCreditScore_c::dStaffCreditScore_c();

[[nsmbw(0x807ADF10)]]
bool dStaffCreditScore_c::createLayout() {
    if (!mLayout.ReadResource("staffCredit/staffCredit.arc", false)) {
        return false;
    }

    mLayout.build("staffCredit_00.brlyt");

    constexpr const char* cAnimeRes[] = {
        "staffCredit_00_inPlayerScore.brlan", "staffCredit_00_loopPlayerScore.brlan",
        "staffCredit_00_inHighScore.brlan",   "staffCredit_00_winPlayer.brlan",
        "staffCredit_00_newHighScore.brlan",
    };

    mLayout.AnimeResRegister(cAnimeRes);

    mLayout.GroupRegister({
        {"A00_1P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A01_2P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A02_3P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A03_4P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A04_5P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A05_6P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A06_7P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A07_8P", cAnimeRes, "staffCredit_00_inPlayerScore.brlan"},
        {"A00_1P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A01_2P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A02_3P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A03_4P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A04_5P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A05_6P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A06_7P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"A07_8P", cAnimeRes, "staffCredit_00_loopPlayerScore.brlan"},
        {"B00_score", cAnimeRes, "staffCredit_00_inHighScore.brlan"},
        {"A00_1P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"A01_2P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"A03_4P", cAnimeRes, "staffCredit_00_winPlayer.brlan"}, // Swapped to match character order
        {"A02_3P", cAnimeRes, "staffCredit_00_winPlayer.brlan"}, // ^
        {"A04_5P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"A05_6P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"A06_7P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"A07_8P", cAnimeRes, "staffCredit_00_winPlayer.brlan"},
        {"B00_score", cAnimeRes, "staffCredit_00_newHighScore.brlan"},
    });

    mpRootPane = mLayout.getRootPane();

    mLayout.AutoPaneRegister(mTPanePlr);

    mLayout.AutoPaneRegister(mTPaneHighScore);

    MsgRes_c* msgRes = dMessage_c::getMesRes();
    mTPaneHighScore[T_highScore_00]->setMessage(msgRes, 0x131, 1, 0);

    mLayout.AutoPaneRegister(mNPane);

    // Reset winPlayerCount anims
    for (int i = 0; i < cTPanePlrCount; i++) {
        mLayout.ReverseAnimeStartSetup(A00_1P_winPlayer + i);
    }

    return true;
}

[[nsmbw(0x807AE140)]]
void dStaffCreditScore_c::setCoinCount(
    int player
) {
    auto type = +daPyMng_c::mPlayerType[player];
    dGameCom::LayoutDispNumber(mCoinNum[player], 3, mTPanePlr.data()[type], true);
}

[[nsmbw(0x807AE1C0)]]
void dStaffCreditScore_c::updateCoinCounts() {
    for (int i = 0; i < cTPanePlrCount; i++) {
        if (mPrevCoinNum[i] != mCoinNum[i]) {
            mPrevCoinNum[i] = mCoinNum[i];
            setCoinCount(i);
        }
    }
}

[[nsmbw(0x807AE230)]]
void dStaffCreditScore_c::initializeState_OnStageWait() {
    mLayout.AllAnimeEndSetup();
    mpRootPane->SetVisible(false);

    for (int i = 0; i < cTPanePlrCount; i++) {
        mCoinNum[i]     = 0;
        mPrevCoinNum[i] = -1; // Set to -1 so the coin counters can be set
    }
    updateCoinCounts();

    mDoHighScoreCheck = false;
    mDoHighScoreAnime = false;
}

[[nsmbw(0x807AE300)]]
void dStaffCreditScore_c::initializeState_OnStageAnimeEndWait() {
    for (int i = 0; i < cTPanePlrCount; i++) {
        // Fixing a retail bug here:
        // The credits seems to have originally only included active players. Some leftover code
        // causes these animations to only play if mPlayerActive[i] is not false, however those are
        // never set to any value, they are ALWAYS false. As such, these appear animations for the
        // coin counters will never play in the retail game. How "fun"
        mLayout.AnimeStartSetup(A00_1P_inPlayerScore + i);
    }

    mLayout.AnimeStartSetup(B00_score_inHighScore);
    mpRootPane->SetVisible(true);
}

[[nsmbw(0x807AE520)]]
void dStaffCreditScore_c::initializeState_HighScoreCheck() {
    daPyDemoMng_c::mspInstance->onLandStopReq();
    mDoDemoLandPlayer = true;

    int winPlyID      = -1;
    for (int i = 0; i < cTPanePlrCount; i++) {
        mIsWinPlayer[i] = false;
        if (mMaxCoinNum <= mCoinNum[i]) {
            mMaxCoinNum = mCoinNum[i];
            winPlyID    = i;
        }
    }

    mWinPlayerID = winPlyID;
    if (winPlyID > -1) {
        for (int i = 0; i < cTPanePlrCount; i++) {
            if (mMaxCoinNum == mCoinNum[i]) {
                mIsWinPlayer[i] = true;
                if (mMaxCoinNum != 0) {
                    auto type = +daPyMng_c::mPlayerType[i];
                    mLayout.AnimeStartSetup(A00_1P_winPlayer + type);
                }
            }
        }

        SndSceneMgr::sInstance->startStaffCreditHiscore();
    }

    mHighScore = std::max(mHighScore, mMaxCoinNum);
}

[[nsmbw(0x807AE750)]]
void dStaffCreditScore_c::initializeState_HighScoreAnimeEndWait() {
    if (mWinPlayerID > -1 && mMaxCoinNum != 0) {
        dGameCom::LayoutDispNumber(mHighScore, 3, mTPaneHighScore[T_coin_04], true);
        mLayout.AnimeStartSetup(B00_score_newHighScore);
    }
}

[[nsmbw(0x807AE900)]]
void dStaffCreditScore_c::initializeState_No1PlayerKiMe() {
    if (mWinPlayerID > -1) {
        for (int i = 0; i < cTPanePlrCount; i++) {
            dAcPy_c* ply = daPyMng_c::getPlayer(i);
            if (mIsWinPlayer[i] && ply != nullptr) {
                ply->UNDEF_80052290(2);
            }
        }
    }
}

[[nsmbw(0x807AE980)]]
void dStaffCreditScore_c::executeState_No1PlayerKiMe() {
    bool delayEndWait = false;
    if (mWinPlayerID > -1) {
        for (int i = 0; i < cTPanePlrCount; i++) {
            dAcPy_c* ply = daPyMng_c::getPlayer(i);
            if (mIsWinPlayer[i] && ply != nullptr) {
                // Check if we're waiting on anims
                if (ply->mPyMdlMng.mModel->mCurrentAnm != 0) {
                    delayEndWait = true;
                    break;
                }
            }
        }
    }

    if (!delayEndWait) {
        mStateMgr.changeState(StateID_EndWait);
    }
}
