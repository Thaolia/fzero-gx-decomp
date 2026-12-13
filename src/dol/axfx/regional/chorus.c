/* PAL (GFZP01) regional piece of dol/axfx/chorus.c: the USA source of fn_800251F0, fn_800253F0, fn_80025440, fn_80025504; the other functions of the USA unit sit in another PAL range or are PAL-specific. USA does not build this file. */
#include "types.h"
#include "version.h"

typedef struct AXFXChorusSrc {
    u32 *unk_0;
    u32 *unk_4;
    u32 *unk_8;
} AXFXChorusSrc;

typedef struct AXFXChorus {
    s32 *lastLeft[3];
    s32 *lastRight[3];
    s32 *lastSur[3];
    u8 currentLast;
    u8 pad_25[3];
    s32 oldLeft[4];
    s32 oldRight[4];
    s32 oldSur[4];
    u32 unk_58;
    u32 unk_5c;
    s32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 *unk_6c;
    u32 *unk_70;
    void *unk_74;
    u32 unk_78;
    u32 unk_7c;
    u32 unk_80;
    s32 unk_84;
    u32 trigger;
    u32 target;
    u32 unk_90;
    u32 unk_94;
    u32 unk_98;
} AXFXChorus;

extern void *(*lbl_801A64F8)(u32);
extern u32 (*lbl_801A64FC)(void *);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
extern const f64 lbl_801A6FF8;
extern f32 lbl_80128190[];

/* Dolphin SDK axfx/chorus.c: the two delay-line resampling kernels are CodeWarrior asm
 * functions in the original (hand-scheduled FPR code with their own frames and the 2^52
 * int-to-float bias); the rest is C. */
#ifdef __MWERKS__
asm void fn_80024E6C(register void *info);

asm void fn_80025004(register void *info);
#else
/* `info` is &chorus->unk_6c: destination, history buffer, the three carried samples, then the
   32-bit resampling phase, history index, phase step, wrap index and wrap target. Each output
   sample is the 4-tap filter row selected by the phase's top 7 bits over a sliding window of
   history samples; a phase carry advances the window. */
static AXFXChorus *fn_80024E6C_chorus(void *info) {
    return (AXFXChorus *)((u8 *)info - (uptr)&((AXFXChorus *)0)->unk_6c);
}

/* Pitch step below 1: the window advances by at most one sample per output sample. */
void fn_80024E6C(void *info) {
    AXFXChorus *c = fn_80024E6C_chorus(info);
    s32 *dest = (s32 *)c->unk_6c;
    s32 *src = (s32 *)c->unk_70;
    s32 *old = (s32 *)c->unk_74;
    u32 pos = c->unk_78;
    u32 idx = c->unk_7c;
    f32 s0 = (f32)old[0];
    f32 s1 = (f32)old[1];
    f32 s2 = (f32)old[2];
    f32 s3 = (f32)src[idx];
    const f32 *tab;
    u32 next;
    s32 i;

    for (i = 0; i < 160; i++) {
        tab = &lbl_80128190[(pos >> 25) * 4];
        next = pos + c->unk_80;
        dest[i] = (s32)(s0 * tab[0] + s1 * tab[1] + s2 * tab[2] + s3 * tab[3]);
        if (next < pos) {
            if (++idx == c->trigger) {
                idx = c->target;
            }
            s0 = s1;
            s1 = s2;
            s2 = s3;
            s3 = (f32)src[idx];
        }
        pos = next;
    }
    old[0] = (s32)s0;
    old[1] = (s32)s1;
    old[2] = (s32)s2;
    c->unk_78 = pos;
    c->unk_7c = idx;
}

/* Pitch step of 1 or more: the window advances by one sample, or two on a phase carry. */
void fn_80025004(void *info) {
    AXFXChorus *c = fn_80024E6C_chorus(info);
    s32 *dest = (s32 *)c->unk_6c;
    s32 *src = (s32 *)c->unk_70;
    s32 *old = (s32 *)c->unk_74;
    u32 pos = c->unk_78;
    u32 idx = c->unk_7c;
    f32 s0 = (f32)old[0];
    f32 s1 = (f32)old[1];
    f32 s2 = (f32)old[2];
    f32 s3 = (f32)src[idx];
    const f32 *tab;
    u32 next;
    u32 first;
    s32 i;

    for (i = 0; i < 160; i++) {
        tab = &lbl_80128190[(pos >> 25) * 4];
        next = pos + c->unk_80;
        idx++;
        dest[i] = (s32)(s0 * tab[0] + s1 * tab[1] + s2 * tab[2] + s3 * tab[3]);
        if (idx == c->trigger) {
            idx = c->target;
        }
        if (next < pos) {
            first = idx++;
            if (idx == c->trigger) {
                idx = c->target;
            }
            s0 = s2;
            s1 = s3;
            s2 = (f32)src[first];
        } else {
            s0 = s1;
            s1 = s2;
            s2 = s3;
        }
        s3 = (f32)src[idx];
        pos = next;
    }
    old[0] = (s32)s0;
    old[1] = (s32)s1;
    old[2] = (s32)s2;
    c->unk_78 = pos;
    c->unk_7c = idx;
}
#endif

u32 fn_80025440(AXFXChorus *arg0);

s32 fn_800251F0(AXFXChorus *c) {
    s32 *left;
    s32 *right;
    s32 *sur;
    u32 i;
    BOOL old;

#if VERSION == VERSION_PAL
    /* PAL's AXFX validates the parameters (base delay 5..15 ms, variation 0..5 ms, period 500..10000 ms). */
    if (c->unk_90 < 5 || c->unk_90 > 15 || c->unk_94 < 0 || c->unk_94 > 5 || c->unk_98 < 500 ||
        c->unk_98 > 10000) {
        return 0;
    }
#endif
    old = OSDisableInterrupts();
    c->lastLeft[0] = lbl_801A64F8(0x1680);
    if (c->lastLeft[0] != NULL) {
        c->lastRight[0] = c->lastLeft[0] + 480;
        c->lastSur[0] = c->lastRight[0] + 480;
        for (i = 1; i < 3; i++) {
            c->lastLeft[i] = c->lastLeft[0] + i * 160;
            c->lastRight[i] = c->lastRight[0] + i * 160;
            c->lastSur[i] = c->lastSur[0] + i * 160;
        }
        left = c->lastLeft[0];
        right = c->lastRight[0];
        sur = c->lastSur[0];
        for (i = 0; i < 320; i++) {
            *left++ = 0;
            *right++ = 0;
            *sur++ = 0;
        }
        c->currentLast = 1;
        c->oldLeft[0] = c->oldLeft[1] = c->oldLeft[2] = c->oldLeft[3] = 0;
        c->oldRight[0] = c->oldRight[1] = c->oldRight[2] = c->oldRight[3] = 0;
        c->oldSur[0] = c->oldSur[1] = c->oldSur[2] = c->oldSur[3] = 0;
        c->trigger = 480;
        c->target = 0;
        OSRestoreInterrupts(old);
        return fn_80025440(c);
    }
    OSRestoreInterrupts(old);
    return 0;
}

s32 fn_800253F0(AXFXChorus *arg0) {
    u32 t0;
    t0 = OSDisableInterrupts();
    lbl_801A64FC(arg0->lastLeft[0]);
    OSRestoreInterrupts(t0);
    return 1;
}

u32 fn_80025440(AXFXChorus *arg0) {
    u32 t0;

#if VERSION == VERSION_PAL
    if (arg0->unk_90 < 5 || arg0->unk_90 > 15 || arg0->unk_94 < 0 || arg0->unk_94 > 5 || arg0->unk_98 < 500 ||
        arg0->unk_98 > 10000) {
        return 0;
    }
#endif
    t0 = OSDisableInterrupts();
    arg0->unk_5c = 0x140 - ((arg0->unk_90 - 5) * 32);
    arg0->unk_58 = 0;
    arg0->unk_5c = (arg0->unk_5c + ((arg0->currentLast - 1) * 160)) % 480;
    arg0->unk_68 = (((arg0->unk_98 / 5) + 1) & ~1);
    arg0->unk_64 = arg0->unk_68 / 2;
    arg0->unk_60 = (arg0->unk_94 << 16) / (arg0->unk_68 * 5);
    OSRestoreInterrupts(t0);
    return 1;
}

#pragma opt_dead_assignments off
void fn_80025504(AXFXChorusSrc *arg0, AXFXChorus *arg1) {
    u32 v0;
    s32 v1;
    u8 v5;

    u32 *v12;
    u32 *v13;
    u32 *v14;
    u32 *v15;
    u32 *v16;
    u32 *v17;
    u32 v11;
    u32 v42;
    s32 v43;

    v1 = arg1->currentLast + 1;
    v15 = arg0->unk_0;
    v16 = arg0->unk_4;
    v17 = arg0->unk_8;
    v5 = v1 % 3;
    v12 = (u32 *)arg1->lastLeft[v5];
    v13 = (u32 *)arg1->lastRight[v5];
    v14 = (u32 *)arg1->lastSur[v5];
    for (v11 = 0; v11 < 160; v11++) {
        *v12++ = *v15++;
        *v13++ = *v16++;
        *v14++ = *v17++;
    }
    arg1->unk_84 = ((arg1->unk_60 >> 16) + 1);
    arg1->unk_80 = ((arg1->unk_60 & 0xFFFF) << 16);
    v42 = (arg1->unk_64 - 1);
    arg1->unk_64 = v42;
    if (v42 == 0) {
        arg1->unk_64 = arg1->unk_68;
        arg1->unk_60 = (-arg1->unk_60);
    }
    for (v43 = 0; (u32)v43 < 3; v43++) {
        arg1->unk_7c = arg1->unk_5c;
        arg1->unk_78 = arg1->unk_58;
        switch (v43) {
        case 0:
            arg1->unk_70 = (u32 *)arg1->lastLeft[0];
            arg1->unk_6c = arg0->unk_0;
            arg1->unk_74 = arg1->oldLeft;
            break;
        case 1:
            arg1->unk_70 = (u32 *)arg1->lastRight[0];
            arg1->unk_6c = arg0->unk_4;
            arg1->unk_74 = arg1->oldRight;
            break;
        case 2:
            arg1->unk_70 = (u32 *)arg1->lastSur[0];
            arg1->unk_6c = arg0->unk_8;
            arg1->unk_74 = arg1->oldSur;
            break;
        }
        switch (arg1->unk_84) {
        case 0:
            fn_80024E6C(&arg1->unk_6c);
            break;
        case 1:
            fn_80025004(&arg1->unk_6c);
            break;
        }
    }
    arg1->unk_5c = arg1->unk_7c % 480;
    arg1->unk_58 = arg1->unk_78;
    arg1->currentLast = v5;
}
#pragma opt_dead_assignments reset
