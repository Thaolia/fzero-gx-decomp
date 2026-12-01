#ifndef REL_CUSTOMIZE_CUSTOMIZE_SLOT_H
#define REL_CUSTOMIZE_CUSTOMIZE_SLOT_H

#include "types.h"

/* Hand-owned: one of the four per-player machine contexts of lbl_3_bss_2C7C0 (.bss 0x41100,
 * 0x10440 bytes each on PowerPC). fn_3_4C58, fn_3_990C and fn_3_BA74 fill a slot (the part object,
 * its flags and the four callbacks) before handing it to fn_1_FD844. The generated headers type
 * lbl_3_bss_2C7C0 as Obj_3_bss_2C7C0 for the first slot only; the data unit defines the four
 * slots with this type outside MWCC, so the pointers below widen there and code steps between
 * slots with sizeof(CustomizeMachineSlot), never with the PowerPC stride. The layout checks are in
 * data/lbl_3_bss_2C7C0.c. */
typedef struct CustomizeMachineSlot {
    void *obj;
    u8 unk_4;
    u8 pad_5[0x7];
    u32 unk_C;
    u8 pad_10[0x10420 - 0x10];
    void *unk_10420;
    void *unk_10424;
    void *unk_10428;
    void *unk_1042C;
    u8 pad_10430[0x10];
} CustomizeMachineSlot;

#endif  // REL_CUSTOMIZE_CUSTOMIZE_SLOT_H
