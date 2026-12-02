#ifndef REL_MAIN_REL_ACCESSORY_WORK_H
#define REL_MAIN_REL_ACCESSORY_WORK_H

/* The accessory record (cloth, rope and hair objects of accessory.c / accessory_b.c) as every one
 * of their functions reaches it: retail size 0x68 with the pointer slots at 0xC, 0x10, 0x24, 0x28,
 * 0x2C, 0x30 and 0x64. Each function keeps its own typed view of the members it uses; the views
 * place their padding through ACC_AT/ACC_GAP so that on wider pointers every member lands where
 * this type puts it (a view with a fixed 0x8 pad after `owner` read `count` 4 bytes early). */
#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "game/vec3.h"

typedef struct AccessoryWork {
    u8 flags;
    u8 pad_1[7];
    u32 kind;
    void *owner;
    void *model;
    u32 timer;
    u32 count;
    u32 linkCount;
    u32 pad_20;
    u8 *nodes;
    u8 *links;
    void *aux;
    void *src;
    u8 pad_34[0x30];
    Vec3 *positions;
} AccessoryWork;

#if FZGX_RETAIL_LAYOUT
CHECK_OFFSET(AccessoryWork, kind, 0x8);
CHECK_OFFSET(AccessoryWork, owner, 0xC);
CHECK_OFFSET(AccessoryWork, model, 0x10);
CHECK_OFFSET(AccessoryWork, timer, 0x14);
CHECK_OFFSET(AccessoryWork, count, 0x18);
CHECK_OFFSET(AccessoryWork, linkCount, 0x1C);
CHECK_OFFSET(AccessoryWork, nodes, 0x24);
CHECK_OFFSET(AccessoryWork, links, 0x28);
CHECK_OFFSET(AccessoryWork, aux, 0x2C);
CHECK_OFFSET(AccessoryWork, src, 0x30);
CHECK_OFFSET(AccessoryWork, positions, 0x64);
CHECK_SIZE(AccessoryWork, 0x68);
#endif

/* the offset of a member, and the bytes between two members' starts */
#define ACC_AT(m) LAYOUT_OFFSETOF(AccessoryWork, m)
#define ACC_GAP(a, b) (ACC_AT(b) - ACC_AT(a))
#define ACC_TAIL(a) (sizeof(AccessoryWork) - ACC_AT(a))

#endif
