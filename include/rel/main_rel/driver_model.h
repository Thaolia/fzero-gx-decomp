#ifndef REL_MAIN_REL_DRIVER_MODEL_H
#define REL_MAIN_REL_DRIVER_MODEL_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the driver's model object, a 0x30C-byte block allocated per driver in driver.c.
 * Retail reads it through several views; this is the one type for all of them, with retail's
 * offsets under a 4-byte pointer. Under LP64 the pointers widen, so every access must name a
 * member (the parts and vectors after 0xFC move). */
typedef struct DriverModelMtx {
    u8 pad[0x30];
} DriverModelMtx;

typedef struct DriverModelVec3 {
    f32 x;
    f32 y;
    f32 z;
} DriverModelVec3;

struct DriverModelEntry;
struct Resource;

typedef struct DriverModel {
    DriverModelMtx mtx[4];
    f32 unk_c0;
    f32 unk_c4;
    f32 unk_c8;
    f32 unk_cc;
    f32 unk_d0;
    f32 unk_d4;
    f32 unk_d8;
    f32 unk_dc;
    f32 unk_e0;
    f32 unk_e4;
    u8 unk_e8;
    u8 unk_e9;
    s16 unk_ea;
    s16 unk_ec;
    s16 unk_ee;
    f32 unk_f0;
    f32 unk_f4;
    f32 unk_f8;
    void *unk_fc;            /* entry table (fn_1_A8270_Entry[unk_100]) */
    s32 unk_100;
    void *unk_104;           /* model */
    struct Resource *unk_108; /* texture list */
    f32 unk_10c;
    f32 unk_110;
    DriverModelVec3 unk_114;
    f32 unk_120;
    f32 unk_124;
    f32 unk_128;
    DriverModelMtx parts[10];
} DriverModel;

#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(DriverModel, 0x30C);
CHECK_OFFSET(DriverModel, unk_e8, 0xE8);
CHECK_OFFSET(DriverModel, unk_f0, 0xF0);
CHECK_OFFSET(DriverModel, unk_fc, 0xFC);
CHECK_OFFSET(DriverModel, unk_100, 0x100);
CHECK_OFFSET(DriverModel, unk_104, 0x104);
CHECK_OFFSET(DriverModel, unk_108, 0x108);
CHECK_OFFSET(DriverModel, unk_10c, 0x10C);
CHECK_OFFSET(DriverModel, unk_114, 0x114);
CHECK_OFFSET(DriverModel, unk_120, 0x120);
CHECK_OFFSET(DriverModel, parts, 0x12C);
#endif

#endif
