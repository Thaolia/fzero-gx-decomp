/* PAL (GFZP01) sub-range fragment of dol/axfx/delay.c: the USA source without the functions PAL compiles differently or that need a device (fn_80025A24, fn_80025C28, fn_80025C70). USA does not build this file. */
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

void fn_80025854(AXFXDelaySrc *arg0, AXFXDelay *arg1) {
    AXFXDelayElem *d;
    AXFXDelayElem *e;
    AXFXDelayElem *f;
    AXFXDelayElem *a;
    AXFXDelayElem *b;
    AXFXDelayElem *c;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    a = (AXFXDelayElem *)arg0->unk_0;
    b = (AXFXDelayElem *)arg0->unk_4;
    c = (AXFXDelayElem *)arg0->unk_8;
    d = (AXFXDelayElem *)((u8 *)arg1->unk_30 + arg1->unk_0C * 0x280);
    e = (AXFXDelayElem *)((u8 *)arg1->unk_34 + arg1->unk_10 * 0x280);
    f = (AXFXDelayElem *)((u8 *)arg1->unk_38 + arg1->unk_14 * 0x280);

    for (i = 0; i < 80; i++) {
        x = d->unk_0;
        y = e->unk_0;
        z = f->unk_0;
        d->unk_0 = a->unk_0 + ((x * arg1->unk_18) >> 7);
        e->unk_0 = b->unk_0 + ((y * arg1->unk_1C) >> 7);
        f->unk_0 = c->unk_0 + ((z * arg1->unk_20) >> 7);
        a->unk_0 = (x * arg1->unk_24) >> 7;
        b->unk_0 = (y * arg1->unk_28) >> 7;
        c->unk_0 = (z * arg1->unk_2C) >> 7;

        x = d->unk_4;
        y = e->unk_4;
        z = f->unk_4;
        d->unk_4 = a->unk_4 + ((x * arg1->unk_18) >> 7);
        e->unk_4 = b->unk_4 + ((y * arg1->unk_1C) >> 7);
        f->unk_4 = c->unk_4 + ((z * arg1->unk_20) >> 7);
        a->unk_4 = (x * arg1->unk_24) >> 7;
        b->unk_4 = (y * arg1->unk_28) >> 7;
        c->unk_4 = (z * arg1->unk_2C) >> 7;

        a++;
        b++;
        c++;
        d++;
        e++;
        f++;
    }

    arg1->unk_0C = (arg1->unk_0C + 1) % arg1->unk_00;
    arg1->unk_10 = (arg1->unk_10 + 1) % arg1->unk_04;
    arg1->unk_14 = (arg1->unk_14 + 1) % arg1->unk_08;
}

s32 fn_80025A24(AXFXDelay *arg0);

void fn_80025C28(AXFXDelay *state);

#pragma opt_propagation off
s32 fn_80025C70(AXFXDelay *arg0);
#pragma opt_propagation reset
