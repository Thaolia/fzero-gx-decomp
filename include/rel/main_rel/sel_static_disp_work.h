#ifndef REL_MAIN_REL_SEL_STATIC_DISP_WORK_H
#define REL_MAIN_REL_SEL_STATIC_DISP_WORK_H

#include "types.h"
#include "rel/main_rel/cloth_entry.h"

/* The stage object lbl_1_data_2A7E0.unk_3C points to while sel_static_disp_c.c's display runs:
   the 32 light/cloth entries at 0x88, then the display's own tables (their PowerPC views stay in
   sel_static_disp_c.c) up to the counter at 0x2724. Everything shown is 32-bit data, so these
   offsets hold on LP64. Hand-owned. */
typedef struct SelStaticDispWork {
    u32 unk_0;
    u8 pad_4[0x80];
    s32 count;                       /* 0x84 */
    LightClothEntry entries[32];     /* 0x88 */
    u8 pad_1608[0x2724 - 0x1608];
    u32 unk_2724;
    u8 pad_2728[0x20];
} SelStaticDispWork;

CHECK_OFFSET_FIXED(SelStaticDispWork, count, 0x84);
CHECK_OFFSET_FIXED(SelStaticDispWork, entries, 0x88);
CHECK_OFFSET_FIXED(SelStaticDispWork, unk_2724, 0x2724);

#endif
