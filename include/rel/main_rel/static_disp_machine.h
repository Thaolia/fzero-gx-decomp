#ifndef REL_MAIN_REL_STATIC_DISP_MACHINE_H
#define REL_MAIN_REL_STATIC_DISP_MACHINE_H

#include "types.h"

/* One of the 75 machine catalogue entries (lbl_1_rodata_9CDC). fn_1_14E9E4 copies an entry out whole,
 * overwriting unk_4, and its callers (customize, sel_static_disp, pilotpoint, sound) read unk_0, unk_2,
 * unk_4, unk_8 and unk_A natively, so the data unit defines the table with these member types. */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    f32 unk_4;
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[4];
} StaticDispMachineEntry;

#endif
