#pragma once

#include "d_info.h"
#include "d_mj2d_game.h"
#include "d_player_model_manager.h"
#include "d_wm_lib.h"
#include "d_wm_player_base.h"
#include "d_wm_seManager.h"
#include "m_vec.h"

class dWmPyCamBase_c;
class daWmSubPlayer_c;

class daWmPlayer_c : public dWmPlayerBase_c {
    SIZE_ASSERT(0x30C);
    VTABLE(0x060, fBase_c, 0x809893F8);
    // 0x80988DDC g_profile_WM_PLAYER
    // 0x80902790 daWmPlayer_c_classInit

public:
    // Constants
    // ^^^^^^

    static constexpr u32 SUBPLAYER_COUNT = 8;

    enum class KeyDir_e {
        Up      = 0,
        Down    = 1,
        Left    = 2,
        Right   = 3,
        Invalid = 4,
    };

public:
    // Structors
    // ^^^^^^

    /* 0x809027C0 */
    daWmPlayer_c();

    /**
     * VT+0x48 0x80902890
     * Destroys the base.
     */
    ~daWmPlayer_c() override;

public:
    // Virtual Methods
    // ^^^^^^

    /**
     * VT+0x08 0x80902960
     * do method for the create operation.
     */
    PACK_RESULT_e create() override;

    /**
     * VT+0x14 0x80902B30
     * do method for the delete operation. This method was renamed due to conflict with the delete
     * C++ keyword.
     */
    PACK_RESULT_e doDelete() override;

    /**
     * VT+0x20 0x809029E0
     * do method for the execute operation.
     */
    PACK_RESULT_e execute() override;

    /**
     * VT+0x2C 0x80902AC0
     * do method for the draw operation.
     */
    PACK_RESULT_e draw() override;

    /* VT+0x60 0x80909940 */
    void VT_0x60() override;

    /* VT+0x70 0x8090BE30 */
    void VT_0x70() override;

    /* VT+0x74 0x8090C160 */
    void VT_0x74() override;

    /* VT+0x78 0x8090C8E0 */
    void VT_0x78() override;

    /* VT+0x7C 0x8090C940 */
    void procDemoLose() override;

    /* VT+0x80 0x8090C8C0 */
    void VT_0x80() override;

public:
    // Instance Methods
    // ^^^^^^

    /* 0x80902BD0 */
    void CreateSubPlayers();

    /* 0x80902C50 */
    void PlayerEntryInit();

    /* 0x80902CA0 */
    void PlayerEntryUpdate();

    /* 0x80902E30 */
    void SetPlayerEntry(int plr, bool update, bool enter);

    /* 0x80902ED0 */
    void updateSubPlayerModel(PLAYER_TYPE_e type, PLAYER_MODE_e mode, bool star);

    /* 0x80902FA0 */
    void updatePlayerMode();

    /* 0x80903380 */
    void initCamera();

    /* 0x80903930 */
    void initStartPoint();

    /* 0x80903ED0 */
    void initDemo();

    /* 0x80904120 */
    bool checkCsGuideKey();

    /* 0x80904370 */
    bool setKeyDir(bool i_isSwitchPosIndex);

    /* 0x80904440 */
    bool UNDEF_80904440();

    /* 0x80904810 */
    bool UNDEF_80904810();

    /* 0x80904960 */
    dWmLib::Dir_e getDirFromKeyDir() const;

    /* 0x80906FE0 */
    void initAnm(int, int);

    /* 0x80907590 */
    void updateCourseNode();

    /* 0x80907D10 */
    bool isRouteClosedByGate(int node);

    /* 0x80907D10 */
    bool isRouteClosedByGate2(int node);

    /* 0x80907A60 */
    dWmLib::Dir_e getMovementDirection();

    /* 0x809087A0 */
    bool UNDEF_809087A0();

    /* 0x80908DA0 */
    bool isW3SwitchPosIndex() const;

    /* 0x809093D0 */
    void initPlyConnectStage();

    /* 0x8090CE10 */
    bool startGame(dWmLib::WorldNo world, dWmLib::CourseNo stage, u8 nextGotoNo);

    // Instance Methods
    // ++++++

    [[nodiscard]] daWmSubPlayer_c* GetSubPlayer() const;

public:
    // Static Methods
    // ^^^^^^

    /* 0x80100A50 */
    static int getSubPlayerNum();

    /* 0x80100B60 @unofficial */
    static const char* getSkeletonRoot(dPyMdlMng_c::ModelType_e character);

    /* 0x80100C50 */
    static dWmSeManager_c::CourseSelectVoiceID_e getCourseInVoiceId(int node);

    /* 0x801011A0 */
    static bool isPlayerStarMode();

    /* 0x80101220 */
    static void startStarSound();

public:
    // Instance Variables
    // ^^^^^^

    /* 0x1CC */ dPyMdlMng_c     mModelManager;

    u8                          FILL(0x1D8, 0x1F0);

    /* 0x1F0 */ mVec3_c         m0x1F0;

    u8                          FILL(0x1FC, 0x22C);

    /* 0x22C */ int             m_PosIndex;

    u8                          FILL(0x230, 0x23C);

    /* 0x23C */ s32             m0x23C;
    /* 0x240 */ s32             m0x240;

    u8                          FILL(0x244, 0x259);

    /* 0x259 */ u8              m0x259;
    /* 0x25A */ u8              m0x25A;
    /* 0x25B */ u8              m0x25B;

    u8                          FILL(0x25C, 0x27C);

    /* 0x27C */ s32             m0x27C;

    u8                          FILL(0x280, 0x288);

    /* 0x288 */ KeyDir_e        m_KeyDir;
    /* 0x28C */ KeyDir_e        m_KeyDir2;

    u8                          FILL(0x290, 0x298);

    /* 0x298 */ float           m0x298;
    /* 0x29C */ dWmPyCamBase_c* mPyCamera;

    u8                          FILL(0x2A0, 0x2E0);

    /* 0x2E0 */ s32             m0x2E0;

    u8                          FILL(0x2E4, 0x2FC);

    /* 0x2FC */ u8              m0x2FC;

    u8                          FILL(0x2FD, 0x300);

    /* 0x300 */ u32             m0x300;

    u8                          FILL(0x304, 0x30C);

public:
    // Static Variables
    // ^^^^^^

    /* 0x8042A480 */ static daWmPlayer_c*              ms_instance;

    /* 0x809A0DB8 */ static dInfo_c::PlyConnectStage_e ms_plyConnectStage[SUBPLAYER_COUNT];
};
