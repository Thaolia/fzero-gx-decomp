#ifndef REL_MAIN_REL_SCREEN_FADE_H
#define REL_MAIN_REL_SCREEN_FADE_H

#include "types.h"

/* Hand-owned: the screen fade state, .bss 0x6D620-0x6D770 (lbl_1_bss_6D620 .. the end of
 * lbl_1_bss_6D758). One ScreenFx is a fade key plus the preset it heads to (24 bytes on PowerPC,
 * 32 on LP64: `unk_14` is a pointer). Retail addresses the run off one base: fn_1_789E8 (the
 * per-frame update) and fn_1_79948 (the reset) walk the current/previous/next channels, a preset
 * and the idle key as one block, fn_1_7E8F4/fn_1_7E9C4 read the current channel and fn_1_D47F0
 * clears one. Under MWCC the retail objects keep their own definitions (screen_effect_b.c,
 * data/lbl_1_bss_6D620.c, data/lbl_1_bss_6D758.c). Elsewhere the run is one ScreenFadeState, and
 * every retail name, per-function copy and PowerPC-offset read names its members. The layout
 * checks are in data/lbl_1_bss_6D620.c. */
typedef struct ScreenFx {
    s8 type;
    u8 pad_1[3];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 active;
    u32 unk_10;
    void *unk_14;
} ScreenFx;

typedef struct ScreenFadeState {
    ScreenFx cur[4];     /* lbl_1_bss_6D620: what each of the four channels shows */
    ScreenFx prev[4];    /* 6D620 + 0x60: the key each channel left */
    ScreenFx next[4];    /* 6D620 + 0xC0: the key each channel heads to */
    ScreenFx preset;     /* 6D620 + 0x120: the stage's preset */
    ScreenFx idle;       /* lbl_1_bss_6D758: the default key */
} ScreenFadeState;

#ifdef __MWERKS__
/* the current channels as bytes, for the readers that index by the PowerPC stride */
#define SCREEN_FADE_CUR_BYTES ((u8 *)&lbl_1_bss_6D620)
#define SCREEN_FADE_STRIDE 0x18
#else
extern ScreenFadeState screen_fade;
#define SCREEN_FADE_CUR_BYTES ((u8 *)screen_fade.cur)
#define SCREEN_FADE_STRIDE sizeof(ScreenFx)
#endif

#endif  // REL_MAIN_REL_SCREEN_FADE_H
