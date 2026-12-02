#ifndef REL_MAIN_REL_BG_CAS_STATE_H
#define REL_MAIN_REL_BG_CAS_STATE_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: bg_cas_c.c's state, .bss 0x850C0-0x85204 (lbl_1_bss_850C0, 850D4, 850D8, 850E0,
 * 851E0). fn_1_FC414 initialises it, fn_1_FE5C4 selects the model fn_1_FE014 draws, fn_1_FC760
 * renders the 128x128 texture with the near/far planes below; fn_1_FC760 reads the run off one
 * base. Under MWCC the retail objects keep their definitions (data/lbl_1_bss_850C0.c, 850D8.c,
 * 850E0.c) and BG_CAS_STATE views lbl_1_bss_850C0. Elsewhere the run is one BgCasState, since the
 * two pointers widen on LP64, and every retail name of the run names its member. The layout
 * checks are in data/lbl_1_bss_850C0.c.
 *
 * Members are named by their retail offset from lbl_1_bss_850C0. */
typedef struct BgCasState {
    u32 unk_0;            /* lbl_1_bss_850C0 */
    u8 unk_4;             /* fn_1_FE5C4: draw every view */
    u8 unk_5;             /* fn_1_FE5C4: the view drawn */
    u8 unk_6;             /* lbl_1_bss_850C6: fn_1_FDFF4/fn_1_FE004 */
    u8 pad_7;
    void *unk_8;          /* fn_1_FE5C4: the selection (8-byte entries) */
    u8 *unk_C;            /* fn_1_FE5C4: 0xA20-byte part records */
    u32 unk_10;
    f32 unk_14;           /* lbl_1_bss_850D4: near plane */
    f32 unk_18;           /* lbl_1_bss_850D8: far plane */
    u32 unk_1C;
#if FZGX_RETAIL_LAYOUT
    u8 unk_20[0x100];     /* lbl_1_bss_850E0: 16x16 I8 texture (fn_1_FC60C) */
    u8 unk_120[0x20];     /* lbl_1_bss_851E0: 8x4 texture (fn_1_FC51C) */
#else
    u8 unk_20[0x100] __attribute__((aligned(32)));
    u8 unk_120[0x20] __attribute__((aligned(32)));
#endif
    u32 unk_140;          /* size of fn_1_FC760's 128x128 texture */
} BgCasState;

#ifdef __MWERKS__
#define BG_CAS_STATE (*(BgCasState *)&lbl_1_bss_850C0)
#else
extern BgCasState bg_cas_state;
#define BG_CAS_STATE bg_cas_state
#define lbl_1_bss_850C0 bg_cas_state
#define lbl_1_bss_850D4 (bg_cas_state.unk_14)
#define lbl_1_bss_850D8 (bg_cas_state.unk_18)
#define lbl_1_bss_850E0 (bg_cas_state.unk_20)
#define lbl_1_bss_851E0 (bg_cas_state.unk_120)
#endif

#endif  // REL_MAIN_REL_BG_CAS_STATE_H
