// d_pausewindow.cpp
// NSMBW .text: 0x8015A480 - 0x8015BA70

#include "d_pausewindow.h"

#include "d_game_common.h"
#include "d_gamerule.h"
#include "d_info.h"
#include "d_lytbaseregistry.h"
#include "d_scene.h"
#include <nw4r/lyt/picture.h>

[[nsmbw_data(0x8042A61C)]]
Pausewindow_c* Pausewindow_c::m_instance;

[[nsmbw(0x8015A750)]]
fBase_c::PACK_RESULT_e Pausewindow_c::create() {
    if (mReady) {
        return PACK_RESULT_e::SUCCEEDED;
    }

    if (!mLayout.ReadResource("pauseMenu/pauseMenu.arc", false)) {
        return PACK_RESULT_e::NOT_READY;
    }

    mLayout.build("pauseMenu_16.brlyt");

    constexpr const char* cAnimeRes[] = {
        "pauseMenu_16_inWindow.brlan",   "pauseMenu_16_loopWindow.brlan",
        "pauseMenu_16_outWindow.brlan",  "pauseMenu_16_onButton.brlan",
        "pauseMenu_16_idleButton.brlan", "pauseMenu_16_offButon.brlan",
        "pauseMenu_16_hitButton.brlan",
    };

    mLayout.AnimeResRegister(cAnimeRes, std::size(cAnimeRes));
    mLayout.GroupRegister({
        {"A00_inWindow", cAnimeRes, "pauseMenu_16_inWindow.brlan"},
        {"A00_inWindow", cAnimeRes, "pauseMenu_16_loopWindow.brlan"},
        {"A00_inWindow", cAnimeRes, "pauseMenu_16_outWindow.brlan"},
        {"B00_tuzukuButton", cAnimeRes, "pauseMenu_16_onButton.brlan"},
        {"B02_menuButton", cAnimeRes, "pauseMenu_16_onButton.brlan"},
        {"B00_tuzukuButton", cAnimeRes, "pauseMenu_16_idleButton.brlan"},
        {"B02_menuButton", cAnimeRes, "pauseMenu_16_idleButton.brlan"},
        {"B00_tuzukuButton", cAnimeRes, "pauseMenu_16_offButon.brlan"},
        {"B02_menuButton", cAnimeRes, "pauseMenu_16_offButon.brlan"},
        {"B00_tuzukuButton", cAnimeRes, "pauseMenu_16_hitButton.brlan"},
        {"B02_menuButton", cAnimeRes, "pauseMenu_16_hitButton.brlan"},
    });

    mLayout.TPaneNameRegister(
        1, {
               {"T_tuzukeru_00", 0},
               {"T_tuzukeru_01", 0},
               {"T_modoru_00", 1},
               {"T_modoru_01", 1},
           }
    );

    mLayout.TPaneNameRegister(
        2, {
               {"T_world_00", 80},
               {"T_hyphen_00", 96},
               {"T_multiText_00", 98},
           }
    );

    mLayout.AutoPaneRegister(mPPane);
    mLayout.AutoPaneRegister(mWPane);
    mLayout.AutoPaneRegister(mTPane);
    mLayout.AutoPaneRegister(mNPane);

    mLayout.mPriority = 141;
    mVisible          = false;
    mReady            = true;
    m_IsAnime         = false;
    m_ColorID         = 0;
    m_TextUpdate      = false;
    m0x293            = false;

    bool exitAllowed  = dGameRule_s::current.always_can_exit_course;
    if (!exitAllowed) {
        const StageNo_s& stage = dInfo_c::m_startGameInfo.stage1;
        exitAllowed = dScene_c::m_nowScene != dProf::STAGE || stage.stage == STAGE_e::CANNON ||
                      dGameCom::isNowCourseClear();
        exitAllowed &= !stage.isEnemy();
    }
    mPPane[P_shadowBlack]->SetVisible(!exitAllowed);

    TitleDispChkWrite();
    mLayout.AllAnimeEndSetup();

    return PACK_RESULT_e::SUCCEEDED;
}

[[nsmbw(0x8015AC60)]]
void Pausewindow_c::TitleDispChkWrite();
