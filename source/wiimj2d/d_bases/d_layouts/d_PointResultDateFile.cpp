// d_PointResultDateFile.cpp
// NSMBW   d_bases.text:  0x807A3F50 - 0x807A7770

#include "d_PointResultDateFile.h"

#include "SndAudioMgr.h"
#include "SndID.h"
#include "d_a_player_manager.h"
#include "d_game_common.h"
#include "d_info.h"
#include "d_mj2d_game.h"
#include "d_multi_manager.h"
#include <algorithm>

constexpr u16 cPlayerClearVoice[4][2] = {
    {SndID::SE_VOC_MA_GET_PRIZE, SndID::SE_VOC_MA_CLEAR_MULTI},
    {SndID::SE_VOC_LU_GET_PRIZE, SndID::SE_VOC_LU_CLEAR_MULTI},
    {SndID::SE_VOC_KO_GET_PRIZE, SndID::SE_VOC_KO_CLEAR_MULTI},
    {SndID::SE_VOC_KO2_GET_PRIZE, SndID::SE_VOC_KO2_CLEAR_MULTI},
};

[[nsmbw(0x807A53A0)]]
void dPointResultDateFile_c::executeState_Initial() {
    const auto& multi = *dMultiMng_c::mspInstance;

    for (std::size_t i = 0; i < std::size(mRankInfo); i++) {
        auto& p    = mRankInfo[i];

        p.mRankNum = i;
        auto type = p.mPlayerType = daPyMng_c::mPlayerType[i];
        if (+type >= 4) {
            // TODO: Support more player types
            p.mPlayerType = PLAYER_TYPE_e::YELLOW_TOAD;
        }

        if (dGameCom::PlayerEnterCheck(i)) {
            p.mIsPlayerEntry = true;
            p.mScoreBackup = p.mScore = p.mScoreCopy = multi.mBattleCoin[i];
            p.mCollectionCoin                        = multi.mCollectionCoin[+type];
            p.mCoinBackup = p.mCoin = multi.mCoin[i];
            p.mRestNumBackup = p.mRestNumBackup = multi.mRest[i];
        } else {
            p.mCollectionCoin = p.mScore = p.mScoreBackup = p.mCoin = p.mCoinBackup = 0;
            p.mRestNum = p.mRestNumBackup = 0;
            p.mIsPlayerEntry = p.mCoinCountDone = false;
        }
        p.m_34              = 0.0f;
        p.mPlayOutRankAnime = false;
        CollectionCoinVisibleSet(i);
    }
    EmptyRankRemove();

    for (int group = 33; group < 45; group++) {
        mLayout.ReverseAnimeStartSetup(group);
    }

    RankInfoTextSet();
    RankSort();
    RankUpdate(true);

    m0x8AE = false;
    m0x8AD = true;
    m0x8B0 = false;

    mStateMgr.changeState(StateID_OnSatgeWait);
}

[[nsmbw(0x807A4A40)]] void dPointResultDateFile_c::CollectionCoinVisibleSet(int playerNo);
[[nsmbw(0x807A46D0)]] void dPointResultDateFile_c::RankInfoTextSet();
[[nsmbw(0x807A4990)]] void dPointResultDateFile_c::RankSort();
[[nsmbw(0x807A4C90)]] void dPointResultDateFile_c::RankUpdate(bool textUpdate);
[[nsmbw(0x807A50C0)]] void dPointResultDateFile_c::EmptyRankRemove();

[[nsmbw(0x807A6680)]]
void dPointResultDateFile_c::executeState_StarOnStage() {
    if (!mLayout.isAnime()) {
        return;
    }

    dInfo_c* info            = dInfo_c::m_instance;
    int      firstPlaceCount = 0;

    for (int i = 0; i < 4; i++) {
        if (mRankInfo[i].mRankNum == 0) {
            firstPlaceCount++;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (mRankInfo[i].mRankNum == 0 && mRankInfo[i].mIsPlayerEntry) {
            int playerType                   = +mRankInfo[i].mPlayerType;

            info->mCoinBattleWin[playerType] = std::min(info->mCoinBattleWin[playerType] + 1, 999);

            bool isMultiWin                  = firstPlaceCount > 1;
            SndAudioMgr::sInstance->startSystemSe(cPlayerClearVoice[playerType][isMultiWin], 1);
        }
    }

    mIsRankChange = false;
    mStateMgr.changeState(StateID_GoalDeMoEndWait);
}
