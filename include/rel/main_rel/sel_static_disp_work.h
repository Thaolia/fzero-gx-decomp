#ifndef REL_MAIN_REL_SEL_STATIC_DISP_WORK_H
#define REL_MAIN_REL_SEL_STATIC_DISP_WORK_H

#include "types.h"
#include "rel/main_rel/cloth_entry.h"

/* One of the 64 display records at 0x1824 of the work object (fn_1_150F74, fn_1_151054,
   fn_1_151668). Retail's record is 0x3C bytes with a 4-byte `object` slot at 0x34; on a 64-bit
   target the pointer widens and so do the record and the work object (the stage allocator takes
   sizeof(SelStaticDispWork)). Nothing outside the display reaches the records by offset.
   `object` is written by bg_aur.c fn_1_15176C (the burner callback of the ELEV/aur stage objects, types
   4 to 8): the placed object's ColiSub54 as a pointer, the stage's own host pointer. */
struct DispObject;
typedef struct SelStaticDispEntry {
    f32 unk_1824;
    f32 unk_1828;
    f32 unk_182C;
    f32 unk_1830;
    f32 unk_1834;
    f32 unk_1838;
    f32 unk_183C;
    f32 unk_1840;
    f32 unk_1844;
    f32 unk_1848;
    f32 values[3];               /* 0x28 */
    struct DispObject *object;   /* 0x34 */
    u8 active;                   /* 0x38 */
    u8 scale_first;
    u8 scale_second;
    u8 clear_flag;
} SelStaticDispEntry;

CHECK_SIZE(SelStaticDispEntry, 0x3C);
CHECK_OFFSET(SelStaticDispEntry, object, 0x34);
CHECK_OFFSET(SelStaticDispEntry, active, 0x38);

/* The stage object lbl_1_data_2A7E0.unk_3C points to while sel_static_disp_c.c's display runs:
   the 32 light/cloth entries at 0x88, the display records at 0x1824 and the counters up to 0x2748.
   Hand-owned. */
typedef struct SelStaticDispWork {
    u32 unk_0;
    u8 pad_4[0x80];
    s32 count;                       /* 0x84 */
    LightClothEntry entries[32];     /* 0x88 */
    u8 pad_1608[0x1824 - 0x1608];
    SelStaticDispEntry table[64];    /* 0x1824 */
    s32 unk_2724;
    s32 unk_2728;
    s32 unk_272C;
    f32 unk_2730;
    f32 unk_2734;
    f32 unk_2738;
    f32 unk_273C;
    f32 unk_2740;
    f32 unk_2744;
} SelStaticDispWork;

/* retail: the stage allocator's size for stage 16 (fn_1_9AABC) */
CHECK_SIZE(SelStaticDispWork, 0x2748);

CHECK_OFFSET_FIXED(SelStaticDispWork, count, 0x84);
CHECK_OFFSET_FIXED(SelStaticDispWork, entries, 0x88);
CHECK_OFFSET(SelStaticDispWork, table, 0x1824);
CHECK_OFFSET(SelStaticDispWork, unk_2724, 0x2724);
CHECK_OFFSET(SelStaticDispWork, unk_2744, 0x2744);

#endif
