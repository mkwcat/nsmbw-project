#pragma once

#include "d_cyuukan.h"
#include "d_mj2d_game.h"
#include "d_save_manager.h"
#include "d_start_info.h"
#include <slu/enum.hpp>

class dInfo_c {
    VTABLE(0x000, dInfo_c, 0x80315EA0);

public:
    // Constants and Types
    // ^^^^^^

    /* @unofficial */
    enum class DemoType_e {
        NONE         = 0,
        SUPER_GUIDE  = 1,
        TITLE        = 2,
        TITLE_REPLAY = 3,
        HINT_MOVIE   = 4,
    };

    enum class OtehonType_e : u8 {
        SUPER_SKILLS = 0,
        ENDLESS_1UPS = 1,
        STAR_COIN    = 2,
        SECRET_EXIT  = 3,
    };

    /* @unofficial */
    enum class MultiClearState_e {
        NONE           = 0, // Course is uncleared
        NOW_CLEAR      = 1, // Cleared by some players, activates the button frame
        CLEAR          = 2, // Cleared by some players, button frame is already active
        NOW_TEAM_CLEAR = 3, // Cleared by all players, activates the button frame
        TEAM_CLEAR     = 4, // Cleared by all players, button frame is already active
    };

    enum class IbaraMode_e {};

    /* @unofficial */
    enum class PlyConnectStage_e {
        OFF    = 0,
        SETUP  = 1,
        SELECT = 2,
        ENTER  = 3,
    };

    enum class GameFlag_e : u32 {
        MULTI_MODE   = 4_bit,
        FREE_FOR_ALL = 5_bit,
        COIN_BATTLE  = 6_bit,
    };

    // Code compatibility
    using StageNo_s = ::StageNo_s;

    struct StartGameInfo_s {
        SIZE_ASSERT(0x10);

        /**
         * Time the demo will end after.
         */
        /* 0x00 */ u32 demoTime;

        /**
         * Hint movie kind.
         */
        /* 0x04 */ OtehonType_e otehonType;

        /**
         * NextGoto number (a.k.a. entrance).
         */
        /* 0x05 */ u8 nextGotoNo;

        /**
         * Course number (a.k.a. area).
         */
        /* 0x06 */ u8 courseNo;

        /**
         * Is a replay/demo.
         */
        /* 0x07 */ bool isDemo;

        /**
         * The type of the demo.
         */
        /* 0x08 */ DemoType_e demoType;

        /* 0x0C */ StageNo_s  stage1;
        /* 0x0E */ StageNo_s  stage2;
    };

    struct enemy_s {
        SIZE_ASSERT(0x10);

        /* 0x00 */ int mSceneNo;
        /* 0x04 */ int mPosIndex;
        /* 0x08 */ int mWalkDir;
        /* 0x0C */ u8  mRevivalCnt;
    };

    /* @unofficial */
    struct MultiCourse_s {
        SIZE_ASSERT(0x8);

        /* 0x00 */ StageNo_s         mStage;

        /* 0x04 */ MultiClearState_e mClearState;

        void reset() {
            mStage      = {WORLD_e::COUNT, STAGE_e::COUNT};
            mClearState = MultiClearState_e::NONE;
        }
    };

    static constexpr u32 ORIGINAL_SIZE = 0xB5C;

public:
    // Structors
    // ^^^^^^

    /* 0x800BB0E0 */
    dInfo_c();

    /* VT+0x8 0x800BB130 */
    virtual ~dInfo_c();

    /**
     * Recreate the dInfo_c instance for the mod.
     */
    dInfo_c(dInfo_c* old);

public:
    // Instance Methods
    // ^^^^^^

    /* 0x800BB180 */
    void PlayerStateInit();

    /* 0x800BB1C0 */
    void CourseSelectInit();

    /* 0x800BB330 */
    void addStockItem(int item);

    /* 0x800BB380 */
    void subStockItem(int item);

    /* 0x800BB3D0 */
    u8 getStockItem(int item) const;

    /* 0x800BB410 */
    void clsStockItem(int item);

    /* 0x800BB5B0 */
    void initMultiMode();

    /* 0x800BB7D0 */
    void startGame(const StartGameInfo_s& startGameInfo);

    /* 0x800BB8D0 */
    void startStaffCredit();

    /* 0x800BB940 */
    void initStage();

    /* 0x800BBBC0 */
    void SetWorldMapEnemy(int world, int index, const enemy_s& enemy);

    /* 0x800BBC00 */
    const dInfo_c::enemy_s& GetWorldMapEnemy(int world, int index);

    /* 0x800BBCA0 */
    void SetIbaraNow(int i, IbaraMode_e mode);

    /* 0x800BBCB0 */
    void SetIbaraOld(int i, IbaraMode_e mode);

    /* 0x800BBCC0 */
    IbaraMode_e GetIbaraNow(int i);

    /* 0x800BBCD0 */
    IbaraMode_e GetIbaraOld(int i);

public:
    // Static Inline Methods
    // ^^^^^^

    /* 0x807823C0 */
    static void clearGameFlag(
        GameFlag_e flag
    ) {
        mGameFlag = static_cast<GameFlag_e>(static_cast<u32>(mGameFlag) & ~static_cast<u32>(flag));
    }

    static bool isGameFlag(
        GameFlag_e flag
    ) {
        return (static_cast<u32>(mGameFlag) & static_cast<u32>(flag)) != 0;
    }

    /* 0x800B2350 */
    static WORLD_e getWorldNo() { return m_startGameInfo.stage1.world; }

    /* 0x800B2360 */
    static STAGE_e getCourseNo() { return m_startGameInfo.stage1.stage; }

    // Static Inline Methods
    // ++++++

    static StageNo_s getStageNo() { return m_startGameInfo.stage1; }

public:
    // Inline Instance Methods
    // ++++++

    PlyConnectStage_e getPlyConnectStage(
        u32 index
    ) {
        if (index < 4) {
            return mPlyConnectStage[index];
        } else {
            return mExPlyConnectStage[index - 4];
        }
    }

    PlyConnectStage_e& setPlyConnectStage(
        u32 index, PlyConnectStage_e value
    ) {
        if (index < 4) {
            return mPlyConnectStage[index] = value;
        } else {
            return mExPlyConnectStage[index - 4] = value;
        }
    }

    bool getFukidashiActionPerformed(
        int plrNo, int action
    ) {
        if (plrNo < 4) {
            return mFukidashiActionPerformed[plrNo][action];
        } else {
            return mExFukidashiActionPerformed[plrNo - 4][action];
        }
    }

    bool& setFukidashiActionPerformed(
        int plrNo, int action, bool set
    ) {
        if (plrNo < 4) {
            return mFukidashiActionPerformed[plrNo][action] = set;
        } else {
            return mExFukidashiActionPerformed[plrNo - 4][action] = set;
        }
    }

    bool isFukidashiHidePropeller(
        int plrNo
    ) {
        if (plrNo < 4) {
            return mFukidashiHidePropeller[plrNo];
        } else {
            return mExFukidashiHidePropeller[plrNo - 4];
        }
    }

    bool& setFukidashiHidePropeller(
        int plrNo, bool set
    ) {
        if (plrNo < 4) {
            return mFukidashiHidePropeller[plrNo] = set;
        } else {
            return mExFukidashiHidePropeller[plrNo - 4] = set;
        }
    }

    static bool isPipeRandomizer() {
        return dSaveMng_c::m_instance->getSaveGame()->getPipeRandomizerMode() !=
               dMj2dGame_c::PIPE_RANDOMIZER_MODE_e::DISABLED;
    }

public:
    // Instance Variables
    // ^^^^^^

    /* 0x004 */ s32        m0x004;

    /* 0x008 */ dCyuukan_c mCyuukan;

    /* 0x03C */ int        mWmMapNo;
    /* 0x040 */ int        mWmSceneNo;
    /* 0x044 */ int        mWmNode;
    /* 0x048 */ int        mWmCourseNode;
    /* 0x04C */ int        m0x04C; // @unused
    /* 0x050 */ int        mCurrentWorldNo;
    /* 0x054 */ int        mCurrentStageNo;
    /* 0x058 */ int        mEnemyClearStageNo;
    /* 0x05C */ int        mStartKinokoKind;
    /* 0x060 */ int        mLastClearStageType;

    /* 0x064 */ int        m_zoromeTime;
    /* 0x068 */ int        m_fireworksKind;
    /* 0x06C */ bool       m_isKinopioInChukan;
    /* 0x06D */ bool       m_isOtasuke; // Is Super Guide

    u8                     FILL(0x06E, 0x380);

    /**
     * The status of the World 3 switch.
     */
    /* 0x380 */ bool              mSwitchOn;

    /* 0x384 */ PlyConnectStage_e mPlyConnectStage[4];
    /* 0x394 */ u8                m0x394;
    /* 0x395 */ STAGE_e           mKinopioCourseNo[WORLD_COUNT];
    /* 0x39F */ STAGE_e           mStage0x39F[WORLD_COUNT];
    /* 0x3A9 */ bool              mKinopioCourseInvalid[WORLD_COUNT];

    u8                            FILL(0x3B3, 0x3CC);

    /* 0x3CC */ int               mPlayerCount;

    u8                            FILL(0x3D0, 0x3E4);

    /* 0x3E4 */ int               mMultiCurrPage;
    /* 0x3E8 */ int               mMultiCurrButton;
    /* 0x3EC */ int               mCoinBattleWin[4];

    u8                            FILL(0x3FC, 0x400);

    /* 0x400 */ MultiCourse_s     mCoinCourse[10][10];
    /* 0x720 */ MultiCourse_s     mCoinFavorite[10];
    /* 0x770 */ MultiCourse_s     mFreeCourse[10][10];
    /* 0xA90 */ MultiCourse_s     mFreeFavorite[10];

    u8                            FILL(0xAE0, 0xAF4);

    /* 0xAF4 */ int               mCyuukanIndex;

    u8                            FILL(0xAF8, 0xAFC);

    /* 0xAFC */ u8                m0xAFC;

    u8                            FILL(0xAFD, 0xAFE);

    /* 0xAFE */ bool              mFukidashiActionPerformed[4][22];
    /* 0xB56 */ bool              mFukidashiHidePropeller[4];
    /* 0xB57 */ bool              mOtehonClearDisablePause;
    /* 0xB58 */ bool              mEasyPairingActive;

    OFFSET_ASSERT(0xB5C);

    PlyConnectStage_e mExPlyConnectStage[PLAYER_COUNT - 4] = {};
    int               mExCoinBattleWin[PLAYER_COUNT - 4];
    bool              mExFukidashiActionPerformed[PLAYER_COUNT - 4][22] = {};
    bool              mExFukidashiHidePropeller[PLAYER_COUNT - 4]       = {};

public:
    // Static Variables
    // ^^^^^^

    /* 0x80315E98 */ static StartGameInfo_s m_startGameInfo;

    /* 0x80359054 */ static dStartInfo_c    m_startInfo;

    /* 0x8042A25C */ static dInfo_c*        m_instance;

    /* 0x8042A260 */ static GameFlag_e      mGameFlag;
};

ENUM_ALLOW_BITWISE(
    dInfo_c::GameFlag_e
)
