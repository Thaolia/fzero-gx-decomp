#ifndef REL_MAIN_REL_BG_SAN_C_WORK_H
#define REL_MAIN_REL_BG_SAN_C_WORK_H

#include "types.h"
#include "layout_check.h"
#include "fzgx_layout.h"
#include "game/vec3.h"

/* A course placement (ColiSub54, coli_course.h) as the stage handler receives it: the pointer at 0x8
   widens, and with it pos, the angles and scale move on the host (0x10, 0x1C.., 0x24). */
typedef struct BgSanTrailSource {
    u32 unk_0;
    u32 mask;
    uptr unk_8;
    Vec3 pos;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    f32 scale;
} BgSanTrailSource;
CHECK_OFFSET(BgSanTrailSource, pos, 0xC);
CHECK_OFFSET(BgSanTrailSource, scale, 0x20);
#if !FZGX_RETAIL_LAYOUT
typedef char bg_san_trail_source_host_check[(__builtin_offsetof(BgSanTrailSource, pos) == 0x10
                                             && __builtin_offsetof(BgSanTrailSource, rot_x) == 0x1C
                                             && __builtin_offsetof(BgSanTrailSource, scale) == 0x24) ? 1 : -1];
#endif

typedef struct BgSanTrailPoint {
    Vec3 pos;
    f32 t;
} BgSanTrailPoint;

typedef struct BgSanTrail {
    s16 head;
    f32 height;
    BgSanTrailPoint upper[128];
    BgSanTrailPoint lower[128];
} BgSanTrail;

typedef struct BgSanTrailEntry {
    BgSanTrailSource *source;
    Vec3 pos;
    s32 age;
    f32 alpha;
    BgSanTrail trail;
} BgSanTrailEntry;

#define BG_SAN_C_EFFECTS 12

/* The stage object lbl_1_data_2A7E0.unk_3C points to while bg_san_c.c runs: four floats, the
   number of trail effects, the effects, and the ribbon object that fn_1_106084/fn_1_1067A8 drive.
   An effect starts with a pointer, so on LP64 it is 8 bytes longer than on PowerPC (0x1020):
   reach the effects and what follows through the members. Hand-owned. */
typedef struct BgSanCWork {
    f32 vals[4];
    s32 count;
    BgSanTrailEntry entries[BG_SAN_C_EFFECTS];
    u8 pad_gap[0x142A0 - 0x14 - BG_SAN_C_EFFECTS * 0x1020];
    u8 rib[0xC020];  /* the ribbon object: 32-bit data addressed by offset from here (bg_common.c) */
} BgSanCWork;

/* retail: the stage allocator's size for stages 2 and 3 (fn_1_9AABC) */
CHECK_SIZE(BgSanCWork, 0x202C0);

#endif
