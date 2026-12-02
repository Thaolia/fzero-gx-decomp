#ifndef SOFDEC_SFX_HANDLE_H
#define SOFDEC_SFX_HANDLE_H

#include "types.h"
#include "sofdec/sfx.h"

/* Hand-owned: the SFX library's handle slot (sfx_lib.c fn_12_3148 fills one, mwsfdsfx.c
 * fn_12_35D94 returns it) and the library state that holds the slots.
 *
 * Retail: a slot is 0x90 bytes, the state 0x4B0 (`lbl_12_bss_10`, .bss 0x10). Every address a
 * slot holds is a pointer member, so on LP64 the slot is wider and no raw offset reaches its
 * fields: readers name the member. The layout checks are in data/lbl_12_bss_10.c. Members are
 * named by their retail offset. */
typedef struct SfxHandle {
    s32 active;                /* 0x00: 1 while the slot is in use */
    s32 stream_info;           /* 0x04: the compo/format the converters switch on */
    s32 field_count;           /* 0x08 */
    s32 field_0c;
    u32 tag_state;             /* 0x10: fn_12_818 */
    u8 *tag_src;               /* 0x14: the tag source as given */
    s32 tag_src_size;          /* 0x18 */
    u8 reserved_1c[4];
    SFXZObject *zobject;       /* 0x20: fn_12_48C4's object (z clip and tag state) */
    u32 unk_24;
    u32 unk_28;
    void *alpha;               /* 0x2C: fn_12_3570's object */
    u32 unk_30;
    u32 table_compo;           /* 0x34: the compo the work tables were last built for */
    uptr work_38;              /* 0x38..0x44: 32-byte aligned addresses in the work buffer */
    uptr work_3c;
    uptr work_40;
    uptr work_44;
    u8 reserved_48[8];
    uptr work_50;              /* the work buffer as given */
    s32 work_size;             /* 0x54 */
    u8 *unk_58;                /* fn_12_49EC */
    s32 unk_5c;
    s32 unk_60;                /* -1 until set */
    s32 unk_64;
    u8 reserved_68[0x28];
} SfxHandle;

#define SFX_SLOT_COUNT 8

typedef void (*SfxErrorCallback)(void *value, void *text);

typedef struct SfxLibState {
    s32 count;                 /* live slots */
    u32 max_slots;             /* SFX_SLOT_COUNT */
    SfxErrorCallback callback; /* fn_12_33BC */
    void *value;               /* the callback's first argument */
    u32 error_count;
    u32 unk_14;                /* fn_12_308C */
    SfxHandle slots[SFX_SLOT_COUNT];
    u8 reserved_498[0x10];
    const void *rodata;        /* 0x4A8: the module's rodata 0x448 */
    u32 unk_4ac;
} SfxLibState;

#endif
