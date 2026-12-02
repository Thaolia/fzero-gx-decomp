#ifndef REL_MAIN_REL_STAGE_OBJECT_H
#define REL_MAIN_REL_STAGE_OBJECT_H

#include "types.h"

/* Hand-owned: the part of the stage object (lbl_1_data_2A7E0.unk_3C, 0x128 bytes, stage 20)
 * that ranking_d.c and interview.c reach: three counters each followed by a table of pointers to
 * flag words, and the five model pointers fn_1_15B698 fills in. Offsets are retail's under MWCC;
 * with wider pointers every member after the first table moves, so always reach it by member.
 * Layout checks: ranking_d.c. */
typedef struct StageObject {
    s32 unk_0;
    u32 words[15];
    u8 pad_40[0xC];
    u32 *held[4]; /* fn_1_15B70C: the four single placements (retail 0x4C..0x58) */
    u8 count_a;
    u8 count_b;
    u8 count_c;
    u8 pad_5F;
    u32 *table_a[5];
    u32 *table_b[20];
    u32 *table_c[20];
    void *models[5];
} StageObject;

#endif
