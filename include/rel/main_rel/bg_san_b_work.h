#ifndef REL_MAIN_REL_BG_SAN_B_WORK_H
#define REL_MAIN_REL_BG_SAN_B_WORK_H

#include "types.h"
#include "layout_check.h"

/* The stage object lbl_1_data_2A7E0.unk_3C points to while bg_san_b.c runs. Its list of 30 entries
   starts with a pointer, so on LP64 everything behind it (the 141 words, the sub-object at
   unk_BD8, unk_18AC) moves: reach it through the members. Hand-owned. */
typedef struct BgSanBEntry {
    uptr unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10[3];
    f32 unk_1C[3][4];
    f32 unk_4C;
} BgSanBEntry;

typedef struct BgSanBWork {
    u8 pad_0[0x10];
    s32 count;               /* 0x10 */
    BgSanBEntry e[30];       /* 0x14 */
    u8 pad_974[0x2C];
    u32 blk[141];            /* 0x9A0; blk[84] is a f32 at 0xAF0 */
    u32 unk_BD4;
    u32 unk_BD8;             /* a handle; &unk_BD8 starts a sub-object */
    u8 pad_BDC[0x18AC - 0xBDC];
    u32 unk_18AC;             /* model handle (fn_1_DAB5C case 4) */
} BgSanBWork;

/* retail: the stage allocator's size for stages 4 and 5 (fn_1_9AABC) */
CHECK_SIZE(BgSanBWork, 0x18B0);

#endif
