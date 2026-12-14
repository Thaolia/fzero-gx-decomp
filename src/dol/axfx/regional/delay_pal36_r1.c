/* PAL (GFZP01) sub-range fragment of dol/axfx/delay.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include "types.h"
#include "version.h"

typedef struct AXFXDelaySrc {
    s32 *unk_0;
    s32 *unk_4;
    s32 *unk_8;
} AXFXDelaySrc;

typedef struct AXFXDelayElem {
    s32 unk_0;
    s32 unk_4;
} AXFXDelayElem;

typedef struct AXFXDelay {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    uptr unk_30;
    uptr unk_34;
    uptr unk_38;
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
} AXFXDelay;

extern void *(*lbl_801A64F8)(u32);
extern void (*lbl_801A64FC)(void *);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);

s32 fn_80025C70(AXFXDelay *arg0);

void fn_80025854(AXFXDelaySrc *arg0, AXFXDelay *arg1);

s32 fn_80025A24(AXFXDelay *arg0) {
    u32 i;
    u32 j;
    u32 t0;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    s32 old;

#if VERSION == VERSION_PAL
    /* PAL's AXFX validates the parameters (delays 10..5000 ms, feedback and output levels 0..100 %). */
    if (arg0->unk_3C < 10 || arg0->unk_3C > 5000 || arg0->unk_40 < 10 || arg0->unk_40 > 5000 ||
        arg0->unk_44 < 10 || arg0->unk_44 > 5000 || arg0->unk_48 < 0 || arg0->unk_48 > 100 ||
        arg0->unk_4C < 0 || arg0->unk_4C > 100 || arg0->unk_50 < 0 || arg0->unk_50 > 100 ||
        arg0->unk_54 < 0 || arg0->unk_54 > 100 || arg0->unk_58 < 0 || arg0->unk_58 > 100 ||
        arg0->unk_5C < 0 || arg0->unk_5C > 100) {
        return 0;
    }
#endif
    fn_80025C70(arg0);
    old = OSDisableInterrupts();

    arg0->unk_00 = (((arg0->unk_3C - 5) << 5) + 0x9f) / 160;
    arg0->unk_0C = 0;
    arg0->unk_18 = (arg0->unk_48 << 7) / 100;
    arg0->unk_24 = (arg0->unk_54 << 7) / 100;

    arg0->unk_04 = (((arg0->unk_40 - 5) << 5) + 0x9f) / 160;
    arg0->unk_10 = 0;
    arg0->unk_1C = (arg0->unk_4C << 7) / 100;
    arg0->unk_28 = (arg0->unk_58 << 7) / 100;

    arg0->unk_08 = (((arg0->unk_44 - 5) << 5) + 0x9f) / 160;
    arg0->unk_14 = 0;
    arg0->unk_20 = (arg0->unk_50 << 7) / 100;
    arg0->unk_2C = (arg0->unk_5C << 7) / 100;

    arg0->unk_30 = (uptr)lbl_801A64F8(arg0->unk_00 * 0x280);
    arg0->unk_34 = (uptr)lbl_801A64F8(arg0->unk_04 * 0x280);
    arg0->unk_38 = (uptr)lbl_801A64F8(arg0->unk_08 * 0x280);
#if VERSION == VERSION_PAL
    if (arg0->unk_30 == 0 || arg0->unk_34 == 0 || arg0->unk_38 == 0) {
        fn_80025C70(arg0);
#ifndef __MWERKS__
        OSRestoreInterrupts(old); /* retail returns here with interrupts still disabled; the host's lock is real */
#endif
        return 0;
    }
#endif

    p0 = (u32 *)arg0->unk_30;
    p1 = (u32 *)arg0->unk_34;
    p2 = (u32 *)arg0->unk_38;

    for (i = 0; i < arg0->unk_00 * 0xa0; i++) {
        *p0++ = 0;
    }
    i = 0;
    while (i < arg0->unk_04 * 0xa0) {
        *p1++ = 0;
        i++;
    }
    i = 0;
    while (i < arg0->unk_08 * 0xa0) {
        *p2++ = 0;
        i++;
    }

    OSRestoreInterrupts(old);
    return 1;
}

void fn_80025C28(AXFXDelay *state);

#pragma opt_propagation off
s32 fn_80025C70(AXFXDelay *arg0);
#pragma opt_propagation reset
