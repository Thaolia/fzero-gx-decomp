#ifndef REL_MAIN_REL_BG_CAS_D_WORK_H
#define REL_MAIN_REL_BG_CAS_D_WORK_H

#include "types.h"
#include "layout_check.h"

/* The stage object lbl_1_data_2A7E0.unk_3C points to while bg_cas_d.c runs: a header, twenty
   dust particles and 100 rain entries. Hand-owned. Only the three texture words are pointers
   (uptr), so everything after 0x424 sits 12 bytes later on LP64: reach it through the members. */

typedef struct BgCasDVec {
    f32 x, y, z;
} BgCasDVec;

typedef struct BgCasDSpark {
    BgCasDVec pos;    /* 0x00 */
    BgCasDVec prev;   /* 0x0C */
    BgCasDVec vel;    /* 0x18 */
    f32 unk_24;
    f32 unk_28;       /* 0x28 */
    f32 unk_2C;       /* 0x2C */
    s32 life;         /* 0x30 */
} BgCasDSpark;

typedef struct BgCasDEntry {
    s32 active;       /* 0x00 */
    s32 life;         /* 0x04 */
    BgCasDVec pos;    /* 0x08 */
    BgCasDVec prev;   /* 0x14 */
    BgCasDVec vel;    /* 0x20 */
    s16 rot_x;        /* 0x2C */
    s16 rot_y;        /* 0x2E */
    s16 spin_x;       /* 0x30 */
    s16 spin_y;       /* 0x32 */
    f32 alpha;        /* 0x34 */
    f32 size;         /* 0x38 */
    u8 pad_3C[0x44C - 0x3C];
} BgCasDEntry;

typedef struct BgCasDWork {
    u32 unk_0;
    u32 unk_4;
    f32 unk_8;
    f32 unk_C;
    s32 unk_10;
    BgCasDSpark sparks[20];  /* 0x14 */
    uptr unk_424;
    uptr unk_428;
    uptr unk_42C;
    f32 unk_430;
    BgCasDEntry entries[100];
    s16 frames;
} BgCasDWork;

/* retail: the stage allocator's size for stage 14 (fn_1_9AABC) */
CHECK_SIZE(BgCasDWork, 0x1B1E8);

/* A member of the work object reached the way retail's pointer arithmetic reaches it. A typed
   store followed by a load of the same member makes MWCC consume one more @N number (the code
   is identical), so fn_1_FED34 and fn_1_FFE7C name their re-read members through this. */
#define BG_CAS_D_MEMBER(work, T, member) (*(T *)((u8 *)(work) + (uptr)&((BgCasDWork *)0)->member))

#endif
