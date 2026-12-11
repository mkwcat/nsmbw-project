// d_hbm.cpp
// NSMBW .text: 0x80109020 - 0x8010A3D0

#include "d_hbm.h"

#include "m_pad.h"
#include <algorithm>
#include <cmath>
#include <egg/core/eggController.h>
#include <revolution/hbm.h>
#include <revolution/wpad.h>

namespace dHbm {

[[nsmbw(0x80109C30)]]
void Manage_c::SetContData() {
    for (int channel = WPAD_CHAN0; channel < WPAD_MAX_CHANNELS; channel++) {
        HBMKPadData&         a_KPadData = m_contData.wiiCon[channel];
        EGG::CoreController* a_core = EGG::CoreControllerMgr::instance()->getNthController(channel);

        if (!a_core->connected()) {
            a_KPadData.kpad        = nullptr;
            a_KPadData.use_devtype = WPAD_DEV_NULL;
            continue;
        }

        a_KPadData.use_devtype = WPAD_DEV_CORE;

        if (a_core->mReadStatusIdx < 1) {
            a_KPadData.kpad = &m_dummyKpadStatus;
            continue;
        }

        EGG::CoreStatus& a_Status = a_core->mStatus[0];
        a_KPadData.kpad           = &a_Status;

        if (a_Status.getDpdValidFlag()) {
            a_KPadData.pos = a_Status.pos;
        } else if (a_Status.isClassic()) {
            nw4r::math::VEC2 lstick = {
                a_Status.ex_status.cl.lstick.x, a_Status.ex_status.cl.lstick.y
            };
            Vec2& a_pos = a_KPadData.pos;
            if (lstick.x * lstick.x + lstick.y * lstick.y > 0.0036f) {
                if (std::fabsf(a_pos.x) > 1.01f || std::fabsf(a_pos.y) > 1.01f) {
                    a_pos = {0.0f, 0.0f};
                }
                a_pos.x = std::clamp(a_pos.x + lstick.x * 0.05f, -1.0f, 1.0f);
                a_pos.y = std::clamp(a_pos.y - lstick.y * 0.05f, -1.0f, 1.0f);
            }
            a_KPadData.use_devtype = WPAD_DEV_CLASSIC;
        }
    }
}

} // namespace dHbm
