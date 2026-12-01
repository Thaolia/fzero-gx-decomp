#ifndef REL_MAIN_REL_SEL_STATIC_DISP_BSS_H
#define REL_MAIN_REL_SEL_STATIC_DISP_BSS_H

#include "types.h"

/* Hand-owned: the .bss of the retail TU of sel_static_disp_b.c/sel_static_disp_c.c, 0x8E518-0x8E597.
 * Retail defines every object separately (src/rel/main_rel/data/lbl_1_bss_8E5*.c) and the TU's
 * functions address them off one section base, which the matching build's views and per-function
 * copies reproduce from &lbl_1_bss_8E518. Outside MWCC lbl_1_bss_8E518 is this one object, and the
 * other names are #defined to its members where they are declared, so no view depends on how the
 * linker places separate objects. 0x8E568 holds a pointer: past it the LP64 offsets differ from
 * retail's, so code reaches those members by name. */
#ifdef __MWERKS__
#define SEL_STATIC_DISP_BSS_TAG SelStaticDispLayout
#else
#define SEL_STATIC_DISP_BSS_TAG SelStaticDispBss
#endif
typedef struct SEL_STATIC_DISP_BSS_TAG {
    u32 unk_8E518;
    u8 unk_8E51C;       /* lbl_1_bss_8E518[4] */
    u8 unk_8E51D;
    u8 pad_6[2];
    u32 unk_8E520;
    u8 unk_8E524;
    u8 pad_D[3];
    u32 unk_8E528;
    u8 unk_8E52C;
    u8 pad_15[3];
    f32 unk_8E530;
    f32 unk_8E534;
    s32 unk_8E538;
    s32 unk_8E53C;
    u32 unk_8E540;
    u32 unk_8E544;
    u8 unk_8E548;
    u8 unk_8E549;
    u16 unk_8E54A;
    u32 unk_8E54C;
    u8 unk_8E550;
    u8 pad_39[3];
    u32 unk_8E554;
    u8 unk_8E558;
    u8 unk_8E559;
    u8 pad_42[2];
    u32 unk_8E55C;
    u32 unk_8E560;
    s32 unk_8E564;      /* fn_1_14C35C/fn_1_14C7F4: name length */
    char *unk_8E568;    /* the kana grid fn_1_14C35C selects (lbl_1_data_42F34) */
    s32 unk_8E56C;
    u32 unk_8E570[9];
    u8 unk_8E594;
} SelStaticDispState;

/* Layout checks: src/rel/main_rel/data/lbl_1_bss_8E518.c (sel_b.c, which includes this header,
 * defines its own CHECK_SIZE). */

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: under MWCC the declaration is the TU's .bss seen
 * from its base as 0x78 bytes; MWCC schedules the base-relative accesses of 8 sel_static_disp_c.c
 * units by that declared object. */
struct SelStaticDispBss {
    u8 bytes[0x78];
};
#endif

#ifndef __MWERKS__
extern struct SelStaticDispBss lbl_1_bss_8E518;
#endif

#endif  // REL_MAIN_REL_SEL_STATIC_DISP_BSS_H
