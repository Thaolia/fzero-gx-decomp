#ifndef REL_CUSTOMIZE_BSS0_RUN_H
#define REL_CUSTOMIZE_BSS0_RUN_H

#include "types.h"

/* Hand-owned: lbl_3_bss_0 (.bss 0x8) heads the run fn_3_368C reaches: lbl_3_bss_F0 at +0xF0 and lbl_3_bss_120 at
 * +0x120. Retail orders the accesses of the run by one declared object, so under MWCC the object spans it (the
 * generated globals.h declares lbl_3_bss_0 with this tag, from typedefs.json); elsewhere the objects behind the
 * head are separate and only the two head words exist. Obj_3_bss_0 is the 8-byte head the per-function copies
 * of _prolog.c are sized with. */
typedef struct CustomizeBss0Run {
    u32 unk_0;
    u32 unk_4;
#ifdef __MWERKS__
    u8 pad_8[0xE8];
    u32 unk_F0;
    u8 pad_F4[0x2C];
    u32 unk_120;
#endif
} CustomizeBss0Run;

#ifdef __MWERKS__
typedef struct {
    u32 unk_0;
    u32 unk_4;
} Obj_3_bss_0;
#else
typedef CustomizeBss0Run Obj_3_bss_0;
#endif

#endif  // REL_CUSTOMIZE_BSS0_RUN_H
