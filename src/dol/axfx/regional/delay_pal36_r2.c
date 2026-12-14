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

s32 fn_80025A24(AXFXDelay *arg0);

void fn_80025C28(AXFXDelay *state);

#pragma opt_propagation off
s32 fn_80025C70(AXFXDelay *arg0) {
    uptr v0;
    uptr v1;
    u32 t0;

    t0 = OSDisableInterrupts();
    v0 = arg0->unk_30;
    v1 = t0;
    if (v0 != 0) {
        v1 = v0;
        lbl_801A64FC((void *)v0);
    }
    if (arg0->unk_34 != 0) {
        lbl_801A64FC((void *)arg0->unk_34);
    }
    if (arg0->unk_38 != 0) {
        lbl_801A64FC((void *)arg0->unk_38);
    }
#if VERSION == VERSION_PAL
    arg0->unk_30 = 0;
    arg0->unk_34 = 0;
    arg0->unk_38 = 0;
#endif
    OSRestoreInterrupts(t0);
    return 1;
}
#pragma opt_propagation reset
