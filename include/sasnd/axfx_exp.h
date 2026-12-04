#ifndef SASND_AXFX_EXP_H
#define SASND_AXFX_EXP_H

/* GFZP01 only: PAL's AXFX library has a fifth effect, the expanded high reverb (Dolby Pro Logic II, four
 * output channels), selectable on aux A when the sound state's +0x463 byte is 3. USA and Japan have no such unit. */

#include "types.h"
#include "layout_check.h"
#include "version.h"

#if VERSION == VERSION_PAL

/* One delay line: positions and length are byte offsets into `buf`. */
typedef struct AXFXExpDelay {
    s32 wpos;
    s32 rpos;
    s32 size;
    u8 *buf;
    f32 val;
} AXFXExpDelay;

typedef struct AXFXReverbHiExp {
    AXFXExpDelay ap[12];    /* 0x000: three all-passes per channel */
    AXFXExpDelay comb[12];  /* 0x0F0: three combs per channel */
    f32 coloration;         /* 0x1E0 */
    f32 gain[12];           /* 0x1E4 */
    f32 lp[4];              /* 0x214 */
    f32 mix;                /* 0x224 */
    f32 damping;            /* 0x228 */
    s32 preLen;             /* 0x22C */
    s32 pad_230;            /* 0x230: never accessed */
    f32 *preBuf[4];         /* 0x234 */
    f32 *prePos[4];         /* 0x244 */
} AXFXReverbHiExp;

/* The effect's work area (lbl_801964A8): the reverb plus its parameters. */
typedef struct SndFx4 {
    AXFXReverbHiExp rv;     /* 0x000 */
    u8 active;              /* 0x254 */
    f32 coloration;         /* 0x258 */
    f32 mix;                /* 0x25C */
    f32 time;               /* 0x260 */
    f32 damping;            /* 0x264 */
    f32 predelay;           /* 0x268 */
} SndFx4;

/* The four buffers (160 samples each) handed to the aux callback. */
typedef struct AXFXExpBuf {
    s32 *left;
    s32 *right;
    s32 *surLeft;
    s32 *surRight;
} AXFXExpBuf;

CHECK_SIZE(AXFXExpDelay, 0x14);
CHECK_SIZE(AXFXReverbHiExp, 0x254);
CHECK_OFFSET(AXFXReverbHiExp, comb, 0xF0);
CHECK_OFFSET(AXFXReverbHiExp, coloration, 0x1E0);
CHECK_OFFSET(AXFXReverbHiExp, gain, 0x1E4);
CHECK_OFFSET(AXFXReverbHiExp, lp, 0x214);
CHECK_OFFSET(AXFXReverbHiExp, mix, 0x224);
CHECK_OFFSET(AXFXReverbHiExp, damping, 0x228);
CHECK_OFFSET(AXFXReverbHiExp, preLen, 0x22C);
CHECK_OFFSET(AXFXReverbHiExp, preBuf, 0x234);
CHECK_OFFSET(AXFXReverbHiExp, prePos, 0x244);
CHECK_SIZE(SndFx4, 0x26C);
CHECK_OFFSET(SndFx4, active, 0x254);
CHECK_OFFSET(SndFx4, predelay, 0x268);

s32 fn_80026D0C(AXFXReverbHiExp *rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay);
void fn_8002727C(uptr input, uptr rv, u32 channel);
void fn_80027788(AXFXReverbHiExp *rv);
s32 fn_800278AC(SndFx4 *fx);
s32 fn_80027918(SndFx4 *fx);
void fn_80027964(AXFXExpBuf *buf, SndFx4 *fx);

extern SndFx4 lbl_801964A8;

#endif
#endif
