/* PAL (GFZP01) sub-range fragment of dol/axfx/delay.c: the USA source without the functions PAL compiles differently or that need a device (fn_80025854, fn_80025A24, fn_80025C70). USA does not build this file. */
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

s32 fn_80025A24(AXFXDelay *arg0);

void fn_80025C28(AXFXDelay *state) {
    u32 interrupts;

    interrupts = OSDisableInterrupts();
    state->unk_30 = 0;
    state->unk_34 = 0;
    state->unk_38 = 0;
    OSRestoreInterrupts(interrupts);
    fn_80025A24(state);
}

#pragma opt_propagation off
s32 fn_80025C70(AXFXDelay *arg0);
#pragma opt_propagation reset
