#pragma once

EXTERN_C_START

struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct GXColorS10 {
    s16 r;
    s16 g;
    s16 b;
    s16 a;
};

struct GXTexObj;

struct GXTlutObj;

using GXFogAdjTable = struct _GXFogAdjTable {
    SIZE_ASSERT(0x14);
    /* 0x00 */ u16 r[10];
};

EXTERN_C_END
