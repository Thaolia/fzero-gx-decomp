#ifndef REL_TITLE_TITLE_STATE_H
#define REL_TITLE_TITLE_STATE_H

#include "types.h"

/* Hand-owned: the title module's state, .bss 0x0-0x2A8 (lbl_8_bss_0 .. the end of lbl_8_bss_238).
 * Retail defines eleven objects there (src/rel/title/data/lbl_8_bss_{0,20,228,230,238}.c), but
 * title.c's functions address the run off one base: _prolog stores both task pools through a view
 * of &lbl_8_bss_0, fn_8_AA8 reads them back by name. Under MWCC the retail objects keep their own
 * definitions and TITLE_STATE is a view of lbl_8_bss_0 (the includer declares it). Elsewhere the
 * run is one TitleState: every retail name, and title.c's per-function copies, name its members,
 * since the pointers below widen on LP64. The layout checks are in data/lbl_8_bss_0.c.
 *
 * Members are named by their retail offset from lbl_8_bss_0. */
typedef struct TitleState {
    u8 unk_0;          /* lbl_8_bss_0 */
    u8 unk_1;
    u8 unk_2;          /* lbl_8_bss_2 */
    u8 pad_3[0x1];
    f32 unk_4;         /* lbl_8_bss_4 */
    void *unk_8;       /* light-set buffer: fn_8_4E90/fn_8_5218 allocate it (fn_1_7BA08 size) */
    u8 unk_C;          /* lbl_8_bss_C: the half of unk_20 fn_8_0 draws next */
    u8 pad_D[0x13];
    u8 unk_20[0x200];  /* lbl_8_bss_20: fn_8_0's two 16x16 I8 fire textures */
    f32 unk_220;
    s16 unk_224;       /* lbl_8_bss_224 */
    u8 pad_226[0x2];
    u32 unk_228;       /* lbl_8_bss_228: fn_8_4D8's countdown to its next step */
    u32 unk_22C;       /* lbl_8_bss_22C: fn_8_4D8's step index */
    u8 unk_230;        /* lbl_8_bss_230 */
    u8 pad_231[0x3];
    uptr unk_234;      /* lbl_8_bss_234: task pool (fn_1_3CF0), selected with fn_1_435C */
    uptr unk_238;      /* lbl_8_bss_238: second task pool */
    u8 unk_23C;
    u8 unk_23D;
    u16 unk_23E;       /* fn_8_EC4: logo timer */
    u8 unk_240;        /* fn_8_EC4: logo step */
    u8 unk_241;
    u8 unk_242;
    u8 pad_243[0x1];
    s32 unk_244;
    u8 unk_248;
    u8 pad_249[0x3];
    u32 unk_24C;
    u8 unk_250;        /* fn_8_2660's state */
    u8 pad_251[0x1];
    u8 unk_252;
    u8 pad_253[0x1];
    s32 unk_254;
    s32 unk_258;
    s32 unk_25C;
    u8 unk_260;
    u8 pad_261[0x3];
    s32 unk_264;
#if defined(VERSION_GFZJ01) && defined(__MWERKS__)
    /* JP has unk_288 / unk_28C at 0x284 / 0x288 (retail code); taking the 4 bytes from the name buffer is an inference.
     * MWCC only: the host JP build still runs the USA fn_8_2660, which writes 0x20 bytes here, and takes title_state
     * from the USA object. */
    char unk_268[0x1C];  /* the entered name */
#else
    char unk_268[0x20];  /* the entered name */
#endif
    u32 unk_288;       /* task ids (fn_1_3F8C), released with fn_1_426C */
    u32 unk_28C;
#if defined(VERSION_GFZJ01) && defined(__MWERKS__)
    u8 pad_290[0x1C];
#else
    u8 pad_290[0x18];
#endif
} TitleState;

#ifdef __MWERKS__
#define TITLE_STATE (*(TitleState *)&lbl_8_bss_0)
#else
extern TitleState title_state;
#define TITLE_STATE title_state
#define lbl_8_bss_0 (title_state.unk_0)
#define lbl_8_bss_2 (title_state.unk_2)
#define lbl_8_bss_4 (title_state.unk_4)
#define lbl_8_bss_C (title_state.unk_C)
#define lbl_8_bss_20 (title_state.unk_20)
#define lbl_8_bss_224 (title_state.unk_224)
#define lbl_8_bss_228 (title_state.unk_228)
#define lbl_8_bss_22C (title_state.unk_22C)
#define lbl_8_bss_230 (title_state.unk_230)
#define lbl_8_bss_234 (title_state.unk_234)
#define lbl_8_bss_238 (title_state.unk_238)
#endif

#endif  // REL_TITLE_TITLE_STATE_H
