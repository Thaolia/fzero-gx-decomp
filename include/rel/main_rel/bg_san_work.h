#ifndef REL_MAIN_REL_BG_SAN_WORK_H
#define REL_MAIN_REL_BG_SAN_WORK_H

#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/cloth_entry.h"

/* The stage object lbl_1_data_2A7E0.unk_3C points to while bg_san.c runs (the light stage).
   Everything before the two data pointers at the end is 32-bit data, so the per-function views of
   it in bg_san.c (LigSeg, LigLightObj, the 0xAC-byte entries) keep retail's offsets on LP64.
   Hand-owned. */
typedef struct BgSanWork {
    u8 pad_0[0x6C0];
    f32 unk_6C0;
    u8 pad_6C4[8];
    u32 unk_6CC;
    u32 unk_6D0;
    s32 unk_6D4;
    LightClothEntry entries[32];  /* from 0x6D8 */
    uptr unk_1C58;
    uptr unk_1C5C;
} BgSanWork;

/* retail: the stage allocator's size for stages 8 and 9 (fn_1_9AABC) */
CHECK_SIZE(BgSanWork, 0x1C60);

#endif
