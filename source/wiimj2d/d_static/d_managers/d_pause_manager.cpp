// d_pause_manager.cpp
// NSMBW .text: 0x800D0A90 - 0x800D15F0

#include "d_pause_manager.h"

#include "d_game_common.h"
#include "d_gamerule.h"
#include "d_info.h"
#include "d_pausewindow.h"
#include <algorithm>

[[nsmbw_data(0x8042A2B8)]]
PauseManager_c* PauseManager_c::m_instance;

[[nsmbw_data(0x8042A2C2)]]
bool PauseManager_c::m_OtasukeAfter;

[[nsmbw(0x800D0C10)]]
void PauseManager_c::setPauseEnable(bool enable);

[[nsmbw(0x800D0CF0)]]
void PauseManager_c::SelectSoundSet(
    int button
) {
    button = std::clamp(button, 0, 1);
    if (button == m_Button) {
        return;
    }
    if (button == 1 && !dGameRule_s::current.always_can_exit_course &&
        (!dGameCom::isNowCourseClear() || dInfo_c::m_startGameInfo.stage1.isEnemy())) {
        return;
    }

    Pausewindow_c::m_instance->m_NextButton = m_Button = button;
}

[[nsmbw(0x800D1350)]]
void PauseManager_c::setPause();
