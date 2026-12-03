#ifndef REL_CUSTOMIZE_CUSTOMIZE_SLOT_H
#define REL_CUSTOMIZE_CUSTOMIZE_SLOT_H

#include "types.h"

/* Hand-owned: one of the four per-player machine contexts of lbl_3_bss_2C7C0 (.bss 0x41100,
 * 0x10440 bytes each on PowerPC). fn_3_4C58, fn_3_990C and fn_3_BA74 fill a slot (the part object,
 * its flags and the four callbacks) before handing it to fn_1_FD844. The generated headers type
 * lbl_3_bss_2C7C0 as the incomplete struct CustomizeMachineSlots (typedefs.json "type"); it is
 * completed below as the four slots, so the pointers widen outside MWCC and code steps between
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

struct CustomizeMachineSlots {
    CustomizeMachineSlot slot[4];
};

#ifdef __MWERKS__
/* What a slot's part object (obj) holds that toolkit_b reads: the generated views the 32-bit
 * target uses; the host takes Car from customize_entry.h. */
#ifndef FZGX_TYPEDEF_Obj_3_bss_2C7C0_At0
#define FZGX_TYPEDEF_Obj_3_bss_2C7C0_At0
typedef struct {
    u8 pad_0[0x390];
    u32 unk_390;
    u8 pad_394[0xC];
    u32 unk_3A0;
    u32 unk_3A4;
} Obj_3_bss_2C7C0_At0;
#endif
#endif

#endif  // REL_CUSTOMIZE_CUSTOMIZE_SLOT_H
