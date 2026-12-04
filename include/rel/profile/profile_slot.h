#ifndef REL_PROFILE_PROFILE_SLOT_H
#define REL_PROFILE_PROFILE_SLOT_H

#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_size.h"

/* Hand-owned: the car slots of lbl_1_bss_8B614 (main_rel .data 0x140C bytes; profile.c and
 * src/rel/main_rel/data/lbl_1_bss_8B5F0.c). Each slot is a handle pointer and a model id (the
 * 8 bytes PROFILE_SLOT_HEAD) followed by a Rob object (Fn8E7D0Car, FZGX_ROB_SIZE bytes), so slots
 * lie PROFILE_SLOT_SIZE apart: 0x4E8 in retail, where a Rob object plus the next slot's head is also
 * what profile.c's per-object view steps over. On LP64 the handle widens and the Rob object does too. */
#if FZGX_RETAIL_LAYOUT
#define PROFILE_SLOT_HEAD 8
#else
#define PROFILE_SLOT_HEAD 16
#endif
#define PROFILE_SLOT_SIZE (PROFILE_SLOT_HEAD + FZGX_ROB_SIZE)

/* Bytes from the end of unk_60 (+0x64) to the first Rob object, for views that name the object instead
 * of the slot head: retail has the function pointer and unk_68 (8 bytes) and the head (8) between; on
 * LP64 the pointer and the head widen and subs[0] aligns to +0x78, so the object lies at +0x88. */
#if FZGX_RETAIL_LAYOUT
#define PROFILE_CAR0_PAD 0x10
#else
#define PROFILE_CAR0_PAD 0x24
#endif

#ifdef __MWERKS__
#define PROFILE_OFFSETOF(T, m) ((uptr)&((T *)0)->m)
#else
#define PROFILE_OFFSETOF(T, m) __builtin_offsetof(T, m)
#endif

struct ProfileSub {
    u8 *handle;
    s16 id;
    u8 pad6[PROFILE_SLOT_SIZE - sizeof(u8 *) - 2];
};

typedef struct {
    s16 unk_00;
    u8 pad_02[2];
    u32 unk_04;
    s16 unk_08;
    s16 unk_0a;
    s16 unk_0c;
    s16 unk_0e;
    f32 unk_10, unk_14, unk_18, unk_1c, unk_20, unk_24;
    s16 unk_28;
    s16 unk_2a;
    u32 unk_2c;
    s16 unk_30;
    u8 pad_32[0x1a];
    u32 unk_4c;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
    s16 unk_5a;
    u32 unk_5c;
    u32 unk_60;
    void *(*unk_64)(void);
    u32 unk_68;
    struct ProfileSub subs[3];
    u8 pad_F24[PROFILE_SLOT_SIZE]; /* the fourth slot: 0x140C bytes in all on PowerPC */
#if !FZGX_RETAIL_LAYOUT
    /* profile.c's slot view (fn_16_14D4_State) ends one slot head past the fourth slot; retail
     * runs into the next object there, the host object keeps the bytes so the view fits. */
    u8 pad_tail[PROFILE_SLOT_HEAD];
#endif
} Struct_lbl_1_bss_8B614;

#endif  // REL_PROFILE_PROFILE_SLOT_H
