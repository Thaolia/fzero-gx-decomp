#ifndef REL_MAIN_REL_CLOTH_ENTRY_H
#define REL_MAIN_REL_CLOTH_ENTRY_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the 0xAC-byte light/cloth entry the stage objects hold in arrays of 32
 * (cloth.c, bg_common.c fn_1_103264, bg_lig.c, bg_san.c, bg_san_d.c, sel_static_disp_c.c; mdlload.c
 * and the stage allocators still walk it by `0xAC`).
 *
 * The stride is retail's on every target: the stage objects that hold the arrays and the raw
 * offsets that reach them (bg_lig.c, mdlload.c) keep PowerPC's layout. A pointer member therefore
 * takes the room retail gives it and the type is packed where pointers are 8 bytes:
 *   +0x00  `light`: host pointer to the lit object (8-byte slot, retail uses the first 4)
 *   +0x70  `node`: the list node fn_1_9E598 links into the background chain (retail: 4 bytes)
 *   +0x7C  the four screen points fn_1_9E29C fills. Retail also keeps a self pointer to them at
 *          +0x78 and a copy of `count` at +0x74 (fn_1_103090); neither is read where pointers are
 *          wider, the array is addressed directly. */
#if FZGX_RETAIL_LAYOUT
#define LIGHT_CLOTH_PACKED
#else
#define LIGHT_CLOTH_PACKED __attribute__((packed))
#endif

typedef struct LightClothNode {
    struct LightClothNode *next;
} LightClothNode;

typedef struct {
    s16 x;
    s16 y;
    u32 flags;
    u32 pad;
} LightClothPoint;

typedef struct LightClothEntry {
    union {
        void *ptr;
        u8 pad_0[8];
    } LIGHT_CLOTH_PACKED light;  /* 0x00 */
    u32 flags;               /* 0x08 */
    f32 unk_0C[4];           /* 0x0C: the 16 bytes lbl_8006D9D8 reads; [3] is the scale used without a light */
    f32 unk_1C;
    f32 unk_20;
    s16 rot_x;               /* 0x24 */
    s16 rot_y;
    s16 rot_z;
    u8 pad_2A[2];
    f32 color[3];            /* 0x2C */
    f32 points3[4][3];       /* 0x38: the camera-space points projected into `points` */
    s32 count;               /* 0x68 */
    f32 unk_6C;
    union {
        LightClothNode node;
        u8 pad_70[0xC];
    } LIGHT_CLOTH_PACKED link;   /* 0x70 */
    LightClothPoint points[4];  /* 0x7C */
} LIGHT_CLOTH_PACKED LightClothEntry;

#define LIGHT_CLOTH_ENTRY_SIZE 0xAC

CHECK_SIZE_FIXED(LightClothEntry, LIGHT_CLOTH_ENTRY_SIZE);
CHECK_OFFSET_FIXED(LightClothEntry, flags, 0x8);
CHECK_OFFSET_FIXED(LightClothEntry, rot_x, 0x24);
CHECK_OFFSET_FIXED(LightClothEntry, color, 0x2C);
CHECK_OFFSET_FIXED(LightClothEntry, points3, 0x38);
CHECK_OFFSET_FIXED(LightClothEntry, count, 0x68);
CHECK_OFFSET_FIXED(LightClothEntry, link, 0x70);
CHECK_OFFSET_FIXED(LightClothEntry, points, 0x7C);

#endif
