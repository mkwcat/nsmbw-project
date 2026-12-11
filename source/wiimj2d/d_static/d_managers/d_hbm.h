#pragma once

#include "d_dvd.h"
#include <egg/core/eggHeap.h>
#include <revolution/hbm.h>
#include <revolution/kpad.h>
#include <revolution/os/OSTime.h>

namespace dHbm {

class Manage_c {
    SIZE_ASSERT(0x1F4);

public:
    // Constants
    // ^^^^^^

    enum ProcState_e {
        ProcState_Finish = 1,
        ProcState_Init   = 2,
    };

    enum ForceFinish_e {
        ForceFinish_Non   = 0,
        ForceFinish_Reset = 1,
        ForceFinish_Power = 2,
    };

    enum Flag_e {};

public:
    // Nested Types
    // ^^^^^^

    using Callback = void();

public:
    // Instance Methods
    // ^^^^^^

    /* 0x80109C30 */ void SetContData();

private:
    // Instance Variables
    // ^^^^^^

    /* 0x000 */ EGG::Heap*        m_pHeap;
    /* 0x004 */ dDvd::loader_c    m_regionLayoutLoader;
    /* 0x018 */ dDvd::loader_c    m_spkNameLoader;
    /* 0x02C */ dDvd::loader_c    m_msgLoader;
    /* 0x040 */ dDvd::loader_c    m_configLoader;
    /* 0x054 */ dDvd::loader_c    m_iconLoader;
    /* 0x068 */ dDvd::loader_c    m_soundLoader;
    /* 0x07C */ void*             m_pIconBuf;
    /* 0x080 */ void*             m_pSoundResBuf;
    /* 0x084 */ void*             m_pSoundBuf;
    /* 0x088 */ const char*       m_regionLayoutName;
    /* 0x08C */ const char*       m_spkNameName;
    /* 0x090 */ const char*       m_msgName;
    /* 0x094 */ const char*       m_configName;
    /* 0x098 */ const char*       m_iconName;
    /* 0x09C */ const char*       m_soundName;
    /* 0x0A0 */ HBMDataInfo       m_dataInfo;
    /* 0x0E0 */ HBMControllerData m_contData;
    /* 0x120 */ KPADStatus        m_dummyKpadStatus;
    /* 0x1D0 */ ProcState_e       m_procState;
    /* 0x1D4 */ ForceFinish_e     m_forceFinish;
    /* 0x1D8 */ Flag_e            m_flag;
    /* 0x1DC */ OSTick            m_iconTick;
    /* 0x1E0 */ float             m_iconAlpha;
    /* 0x1E4 */ Callback*         m_pCbInit;
    /* 0x1E8 */ Callback*         m_pCbStart;
    /* 0x1EC */ Callback*         m_pCbFinish;
    /* 0x1F0 */ int               m_getWPADInfoInterval;
};

} // namespace dHbm
