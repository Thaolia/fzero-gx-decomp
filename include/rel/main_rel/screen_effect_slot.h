#ifndef REL_MAIN_REL_SCREEN_EFFECT_SLOT_H
#define REL_MAIN_REL_SCREEN_EFFECT_SLOT_H

#include "types.h"

/* Hand-owned: one slot of screen_effect.c's table, lbl_1_bss_6C8EC (eight slots, 0x860 bytes).
 * Retail's functions view the table through a dozen private layouts at a stride of 0x10C. The
 * image buffers and the callback are pointers, so outside MWCC the slot widens and the table is
 * eight ScreenEffectSlots (src/rel/main_rel/data/lbl_1_bss_6C8E8.c defines it under the retail
 * symbol); strides and offsets come from the type. Members are named by their retail offset.
 * The size check is in the data unit. */
typedef struct ScreenEffectSlot {
    u8 unk_0[5][0x20];   /* GXTexObj of each image */
    void *unk_A0[5];     /* image buffers (heap), one per sub-image */
    u32 unk_B4[5];       /* their sizes */
    s32 unk_C8[5];       /* 1: the buffer is the caller's, 0: allocated here */
    s32 unk_DC;          /* effect kind, 0: slot free */
    s32 unk_E0;          /* frame counter */
    f32 unk_E4;
    s16 unk_E8;          /* destination rectangle ... */
    s16 unk_EA;
    s16 unk_EC;
    s16 unk_EE;
    s16 unk_F0;
    s16 unk_F2;
    u32 unk_F4;          /* ... 16 bytes copied from fn_1_76704's argument */
    s16 unk_F8;
    s16 unk_FA;
    s16 unk_FC;
    s16 unk_FE;
    s16 unk_100;
    s16 unk_102;
    void (*unk_104)(void *);
    u8 unk_108;
    u8 pad_109[0x3];
} ScreenEffectSlot;

#ifdef __MWERKS__
#define SCREEN_EFFECT_SLOTS ((ScreenEffectSlot *)&lbl_1_bss_6C8EC)
#else
extern ScreenEffectSlot screen_effect_slots[8] __asm__("lbl_1_bss_6C8EC");
#define SCREEN_EFFECT_SLOTS screen_effect_slots
#endif

#endif  // REL_MAIN_REL_SCREEN_EFFECT_SLOT_H
