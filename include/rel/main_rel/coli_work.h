#ifndef REL_MAIN_REL_COLI_WORK_H
#define REL_MAIN_REL_COLI_WORK_H

#include "types.h"
#include "game/vec3.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the collision work area that lbl_801A66CC points to while main_rel runs
 * (coli.c defines its users, fn_1_14F04 returns &radius). Callers that only hold that radius
 * pointer view it as a ColiArea; the retail offsets from radius (total +0x1C, hits +0x34,
 * probes +0x400, ctx +0x700) do not hold where ColiContact widens its link pointer. */
struct fn_1_1C0D0_Ctx;

/* One collision contact (hit or candidate) of the collision work area, 0x48 bytes. */
typedef struct {
    s32 unk_0;
    s32 unk_4;
    f32 unk_8;
    u32 flags;
    f32 t;
    Vec3 point;
    Vec3 normal;
    Vec3 correction;
    Vec3 position;
    u32 *link;
} ColiContact;

/* One probe record of the collision work area, 0x80 bytes. */
typedef struct {
    u8 pad_0[0x30];
    Vec3 pos;
    f32 ax;
    f32 ay;
    Vec3 v0;
    Vec3 e;
    Vec3 m;
    f32 d0;
    f32 d1;
    Vec3 o;
    u32 mask;
} ColiProbe;

/* One box volume of the collision work area, 0x40 bytes. */
typedef struct {
    f32 mtx[3][4];
    Vec3 scale;
    f32 height;
} ColiVolume;

/* The part of the collision work area from radius on. fn_1_14F04 returns its address and several
 * files view it through their own structs (total at +0x1C, hits at +0x34, probes at +0x400, ctx at
 * +0x700 at retail's layout, which widening pointers move). They name ColiArea instead, so every
 * member is where ColiWork has it. ColiWork repeats the members through this list. */
#define COLI_AREA_MEMBERS \
    f32 radius; \
    f32 unk_1B4; \
    s32 count; \
    s32 index; \
    s32 segment; \
    f32 time; \
    u32 unk_1C8; \
    s32 total; \
    s32 num_volumes; \
    u32 flags; \
    s32 enabled; \
    f32 unk_1DC; \
    f32 unk_1E0; \
    ColiContact hits[5]; \
    ColiContact contacts[8]; \
    s32 contact_ids[8]; \
    s32 num_contacts; \
    ColiProbe probes[4]; \
    ColiVolume volumes[4]; \
    struct fn_1_1C0D0_Ctx *ctx;

typedef struct {
    COLI_AREA_MEMBERS
} ColiArea;

/* The collision work area that lbl_801A66CC points to. */
typedef struct {
    u8 pad_0[0xD4];
    Vec3 delta;
    u8 pad_e0[0x1B0 - 0xE0];
    COLI_AREA_MEMBERS
    /* Three race-time bytes game.c keeps right after the area (retail offset 0x8B4). */
    u8 unk_8B4;
    u8 unk_8B5;
    u16 unk_8B6;
} ColiWork;

/* What fn_1_14F04 returns (&ColiWork.radius), as the area. */
#define COLI_AREA(radius_ptr) ((ColiArea *)(radius_ptr))
/* area->probes[index] with the sum formed as (base + index * stride) + displacement */
#define COLI_AREA_PROBE(radius_ptr, index) \
    ((ColiProbe *)((u8 *)(radius_ptr) + (index) * sizeof(ColiProbe) + LAYOUT_OFFSETOF(ColiArea, probes)))

#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(ColiContact, 0x48);
CHECK_SIZE(ColiProbe, 0x80);
CHECK_SIZE(ColiVolume, 0x40);
CHECK_OFFSET(ColiProbe, mask, 0x7C);
CHECK_SIZE(ColiArea, 0x704);
CHECK_OFFSET(ColiArea, total, 0x1C);
CHECK_OFFSET(ColiArea, hits, 0x34);
CHECK_OFFSET(ColiArea, probes, 0x400);
CHECK_OFFSET(ColiArea, ctx, 0x700);
CHECK_SIZE(ColiWork, 0x8B8);
CHECK_OFFSET(ColiWork, unk_8B4, 0x8B4);
CHECK_OFFSET(ColiWork, radius, 0x1B0);
CHECK_OFFSET(ColiWork, probes, 0x5B0);
#else
/* ColiArea is ColiWork from radius on: the views that take fn_1_14F04's result reach the members
 * ColiWork's own users do. */
#define COLI_AREA_SAME(m) \
    _Static_assert(__builtin_offsetof(ColiWork, m) - __builtin_offsetof(ColiWork, radius) == \
                       __builtin_offsetof(ColiArea, m), "ColiArea." #m " is ColiWork." #m)
COLI_AREA_SAME(total);
COLI_AREA_SAME(flags);
COLI_AREA_SAME(hits);
COLI_AREA_SAME(contacts);
COLI_AREA_SAME(num_contacts);
COLI_AREA_SAME(probes);
COLI_AREA_SAME(volumes);
COLI_AREA_SAME(ctx);
_Static_assert(__builtin_offsetof(ColiWork, unk_8B4) ==
                   __builtin_offsetof(ColiWork, radius) + sizeof(ColiArea),
               "the race time bytes follow the area");
_Static_assert(__builtin_offsetof(ColiWork, radius) % _Alignof(ColiArea) == 0,
               "the area is aligned where it sits in ColiWork");
_Static_assert(sizeof(ColiProbe) == 0x80 && __builtin_offsetof(ColiProbe, mask) == 0x7C,
               "ColiProbe is 0x80 bytes with the mask at 0x7C");
#endif

#endif
