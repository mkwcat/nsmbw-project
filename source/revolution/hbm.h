#pragma once

#include "revolution/hbm/HBMBase.h"
#include <revolution/kpad.h>
#include <revolution/mem.h>
#include <revolution/mtx.h>

enum HBMAllocatorType {
    HBM_ALLOCATOR_APPLI = 0,
    HBM_ALLOCATOR_LOCAL = 1,
    HBM_ALLOCATOR_NW4R  = 2,
};

enum HBMSelectBtnNum {
    HBM_SELECT_NULL    = -1,
    HBM_SELECT_HOMEBTN = 0,
    HBM_SELECT_BTN1    = 1,
    HBM_SELECT_BTN2    = 2,
    HBM_SELECT_BTN3    = 3,
    HBM_SELECT_BTN4    = 4,
    HBM_SELECT_MAX     = 5,
};

using HBMSoundCallback = int(int, int);

struct HBMDataInfo {
    SIZE_ASSERT(0x40);
    /* 0x00 */ void*             layoutBuf;
    /* 0x04 */ void*             spkSeBuf;
    /* 0x08 */ void*             msgBuf;
    /* 0x0C */ void*             configBuf;
    /* 0x10 */ void*             mem;
    /* 0x14 */ HBMSoundCallback* sound_callback;
    /* 0x18 */ int               backFlag;
    /* 0x1C */ int               region;
    /* 0x20 */ int               cursor;
    /* 0x24 */ int               messageFlag;
    /* 0x28 */ u32               configBufSize;
    /* 0x2C */ u32               memSize;
    /* 0x30 */ float             frameDelta;
    /* 0x34 */ Vec2              adjust;
    /* 0x3C */ MEMAllocator*     pAllocator;
};

struct HBMKPadData {
    SIZE_ASSERT(0x10);
    /* 0x00 */ KPADStatus* kpad;
    /* 0x04 */ Vec2        pos;
    /* 0x0C */ u32         use_devtype;
};

struct HBMControllerData {
    SIZE_ASSERT(0x40);
    /* 0x00 */ HBMKPadData wiiCon[4];
};
