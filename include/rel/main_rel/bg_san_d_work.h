#ifndef REL_MAIN_REL_BG_SAN_D_WORK_H
#define REL_MAIN_REL_BG_SAN_D_WORK_H

#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/cloth_entry.h"

/* The stage object lbl_1_data_2A7E0.unk_3C points to while bg_san_d.c runs: 32 entries of 0xAC
   bytes (the views in bg_san_d.c), the sub-object fn_1_103D28 sets up at 0x1588, and two model
   handles (32-bit words: bg_common.c reads them through FZGX_MMU_ADDR). Hand-owned. */
typedef struct BgSanDWork {
    s32 count;                /* 0x0 */
    LightClothEntry entries[32];  /* 0x4 */
    u32 unk_1584;
    u8 sub[0x225C - 0x1588];  /* 0x1588 */
    u32 unk_225C;
    u32 unk_2260;             /* model handle, read through FZGX_MMU_ADDR */
    s16 unk_2264[4];
} BgSanDWork;

/* retail: the stage allocator's size for stage 10 (fn_1_9AABC) */
CHECK_SIZE(BgSanDWork, 0x226C);

#endif
