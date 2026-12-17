#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_aur.h"
#include "rel/main_rel/sel_static_disp_work.h"
#include "rel/main_rel/coli_course.h"
#include "layout_check.h"
#include "fzgx_layout.h"

extern void OSPanic(const char *, int, const char *, ...);
extern int fn_8003BE1C(void *arg0, void *arg1);
extern int fn_8003C1A4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
extern void fn_8003C6D0(void *handle, u8 *dst, u32 width, u32 height);
extern void fn_8003CBB0(void *arg0, void *arg1, void *arg2, void *arg3);
extern void fn_8003CE74(void *arg0, void *arg1, int arg2);
#include "dol/av_callbacks.h"

#define CELL_HIDDEN 0x80000000
#define CELL_LOCKED 0x40000000

#include "rel/main_rel/game_task.h"
#include "rel/main_rel/data_str_at.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "dolphin/types.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/fmi_swap.h"
#include "rel/main_rel/sel_static_disp_bss.h"
#include "game/main_rel/car_types.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#define lbl_1_bss_8E520 (lbl_1_bss_8E518.unk_8E520)
#define lbl_1_bss_8E528 (lbl_1_bss_8E518.unk_8E528)
#define lbl_1_bss_8E52C (lbl_1_bss_8E518.unk_8E52C)
#define lbl_1_bss_8E540 (lbl_1_bss_8E518.unk_8E540)
#define lbl_1_bss_8E544 (lbl_1_bss_8E518.unk_8E544)
#define lbl_1_bss_8E548 (lbl_1_bss_8E518.unk_8E548)
#endif

typedef float f32;

typedef unsigned char u8;

typedef LightClothEntry fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

/* a course placement (ColiSub54): `value` is its pos.y and `children` its unk_34 (the pair pointers);
   the pointer at 0x8 moves both where it widens */
typedef struct DispObject {
    u32 flags;
    u8 pad0[LAYOUT_OFFSETOF(ColiSub54, pos) + sizeof(f32) - sizeof(u32)];
    f32 value;
    u8 pad1[LAYOUT_OFFSETOF(ColiSub54, unk_34) - LAYOUT_OFFSETOF(ColiSub54, pos) - 2 * sizeof(f32)];
    DispChildList *children;
} DispObject;
#if !FZGX_RETAIL_LAYOUT

#endif

typedef unsigned short u16;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef CarProgress CameraState151054;

typedef LightClothEntry fn_1_150D3C_Entry;

typedef struct Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150D3C_Entry entries[1];
} Object;

typedef struct Rotation151054 {
    u32 unk_0;
    f32 unk_4;
} Rotation151054;

/* the same course placement as DispObject below (ColiSub54): unk_10 is its pos.y and unk_34 its pair pointers; the
   pointer at 0x8 moves both where it widens */
typedef struct Display151054 {
    u32 unk_0;
    u8 pad_4[LAYOUT_OFFSETOF(ColiSub54, pos) + sizeof(f32) - sizeof(u32)];
    f32 unk_10;
    u8 pad_14[LAYOUT_OFFSETOF(ColiSub54, unk_34) - LAYOUT_OFFSETOF(ColiSub54, pos) - 2 * sizeof(f32)];
    Rotation151054 **unk_34;
} Display151054;
#if !FZGX_RETAIL_LAYOUT

#endif

#include "rel/main_rel/data/lbl_1_rodata_9B04.h"

#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"

#include "rel/main_rel/data/lbl_1_rodata_CB98.h"

extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(SelStaticDispWork *self);
extern f32 lbl_1_rodata_CF70[54];
extern u32 lbl_801A63C0;
#include "rel/main_rel/data/lbl_1_rodata_B884.h"

extern void fn_1_9A508(void);
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Object *obj, void *arg);
extern void fn_1_150654(void);
struct fn_1_150CEC_Object;
extern void fn_1_150CEC(struct fn_1_150CEC_Object *obj);
struct fn_1_150ED0_Object;
extern void fn_1_150ED0(struct fn_1_150ED0_Object *obj, void *arg);
extern void fn_1_9AD88(void);
extern void fn_1_151054(SelStaticDispWork *arg0);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(SelStaticDispWork *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(SelStaticDispWork *self);
extern u32 lbl_801A66A0;
#ifdef __MWERKS__

#else

#endif

#ifdef __MWERKS__

#else

/* fn_1_14EE00 + 0x64..0x88 are the targets of the jump table MWCC builds for the switch in
   fn_1_14EE00; the only table that names them is the retail .data copy read by the MWCC layout
   primer fn_1_14FEAC_fzgx_data_layout. Other compilers build their own table from the switch. */
#endif

extern s16 fn_1_3F0C8(void);
extern void fn_1_1507C4(Fn183D28Vec3 *pos, Fn183D28Vec3 *vel);
extern s32 fn_1_58C4(void);
extern void fn_1_5948(u32 arg0);
extern s16 camera_get_mode(void);
extern void fn_1_627C(s32 index);
extern uptr fn_1_8627C(s32 index);
#include "rel/main_rel/data/lbl_1_rodata_A894.h"

extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_58E3C(void *source);
extern u32 lbl_8006DCA4(void);
extern u32 lbl_8006D5F0(void *, void *, f32);
extern void *memset(void *, int, size_t);
extern void fn_1_1030D4(void *entry, void *arg);
extern f32 lbl_8006D188(s32 value);

/* fzgx:begin fn_1_150500 */
void fn_1_150500(void) {
    ((SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C)->unk_0 = 0;
}
/* fzgx:end fn_1_150500 */

/* fzgx:begin fn_1_150518 */
// Reset the active object's counters and re-run its two setup passes.
void fn_1_150518(void) {
    SelStaticDispWork *obj = (SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C;

    obj->count = 0;
    obj->unk_2724 = 0;
    fn_1_9A508();
    fn_1_150C8C( (fn_1_150C8C_Object *)obj);
    fn_1_150F30(obj);
    obj->unk_0 = 1;
}
/* fzgx:end fn_1_150518 */

/* fzgx:begin fn_1_150570 */
// fn_1_150570: empty in retail (single blr).
void fn_1_150570(void) {
}
/* fzgx:end fn_1_150570 */

/* fzgx:begin fn_1_150574 */
// Initializes the static display object referenced by the main state.
void fn_1_150574(void) {
    SelStaticDispWork *display = (SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C;

    fn_1_150CEC((struct fn_1_150CEC_Object *)display);
    fn_1_151668(display);
}
/* fzgx:end fn_1_150574 */

/* fzgx:begin fn_1_1505B4 */
// Refreshes the static display state and applies the current object selection.
void fn_1_1505B4(void) {
    SelStaticDispWork *display_state;
    u32 result;

    display_state = (SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    result = fn_1_9D260();
    fn_1_150D3C((Object *)display_state, (void *)(uptr)result);
    fn_1_150654();
    fn_1_151054(display_state);
}
/* fzgx:end fn_1_1505B4 */

/* fzgx:begin fn_1_150608 */
// Prepare the static display state and pass it to the display routine.
void fn_1_150608(void) {
    SelStaticDispWork *value;
    u32 result;

    value = (SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD88();
    result = fn_1_9D260();
    fn_1_150ED0((struct fn_1_150ED0_Object *)value, (void *)(uptr)result);
}
/* fzgx:end fn_1_150608 */

/* fzgx:begin fn_1_150650 */
// fn_1_150650: empty in retail (single blr).
void fn_1_150650(void) {
}
/* fzgx:end fn_1_150650 */

/* fzgx:begin fn_1_150654 */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} fn_1_150654_Vec3;

typedef struct {
    u8 pad[0x24];
} fn_1_150654_Entry24;


void fn_1_150654(void) {
    s32 *counters;
    s32 i;
    fn_1_150654_Entry24 *entries;
    s32 *base;
    s32 x;

    base = (s32 *)lbl_1_data_2A7E0.unk_3C;
    if (fn_1_3F0C8() == 40) {
        return;
    }

    counters = base;

#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c coli_host_free cleared it) */
        return;
    }
#endif
    entries = (fn_1_150654_Entry24 *)lbl_1_bss_3BE0->unk_A8;
    i = 0;
    while (i < (s32)lbl_1_bss_3BE0->unk_A4) {
        u32 n = lbl_801A63C0 * 0x676A4B6B + 0x33CB;

{
    u32 *seed = &lbl_801A63C0;
        *seed = n;
}
        x = (n >> 16) & 0x7FFF;
        if (x % 70 == 0) {
            u32 m = n * 0x676A4B6B + 0x33CB;

            lbl_801A63C0 = m;
            x = (m >> 16) & 0x7FFF;
            counters[1] = (s16)(20.0f + (10.0f * (x / 32767.0f)));
        }
        if (((s32 *)(counters))[1] != 0) {
            counters[1] = ((s32 *)(counters))[1] - 1;
            {
                fn_1_150654_Vec3 v = {0x00000000u, 0xBF800000u, 0x00000000u};

                fn_1_1507C4((Fn183D28Vec3 *)entries, (Fn183D28Vec3 *)&v);
            }
        }
        counters = counters + 1;
        i = i + 1;
        entries = (fn_1_150654_Entry24 *)((u8 *)entries + 0x24);
    }
}
/* fzgx:end fn_1_150654 */

/* fzgx:begin fn_1_1507C4 */


/* begin game/main_rel/car_test_types.h (fork-deltawave784/windows-and-types@b1e6f2df) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H

/* end game/main_rel/car_test_types.h */


typedef struct {
    u8 pad_0[0x8];
    u32 flags;
    u16 unk_C;
    u8 pad_E[0x2];
    s32 life;
    u8 pad_14[0x6];
    u16 unk_1A;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[0x14];
    Fn183D28Vec3 pos;
    Fn183D28Vec3 vel;
    u8 pad_54[0xc];
    Fn183D28Vec3 prev;
    u8 pad_6C[0x1c];
    f32 unk_88;
    f32 unk_8C;
    u8 pad_90[0xe8 - 0x90];
} Fn1507C4Particle;


static inline s32 fn_1_1507C4_rand(void) {
    lbl_801A63C0 = (lbl_801A63C0) * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

/* Pool primer: fixes retail's literal-pool order for this TU (dropped at integration). */
#ifdef __MWERKS__
static const u32 fn_1_1507C4__fzgx_pool_table_0[4] = {0x00000000, 0xBF800000, 0x00000000, 0x41A00000};

#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_primer(f32 *out, f64 *dout, s32 n) {
    out[0] = *(f32 *)&fn_1_1507C4__fzgx_pool_table_0[0];
    out[1] = 10.0f;
    out[2] = 32767.0f;
    dout[1] = 4503601774854144.0;
    out[4] = -1.1920929e-07f;
    out[5] = 2400.0f;
    out[6] = 50.0f;
    out[7] = 0.5f;
    out[8] = 60.0f;
    out[9] = 0.2f;
    out[10] = 0.8f;
    out[11] = 0.7f;
    out[12] = 0.3f;
    out[13] = 7.0f;
    dout[0] = 0.5;
    out[14] = 255.0f;
    out[15] = 1.0f;
    out[16] = 102.0f;
    out[17] = 0.0f;
    out[18] = 0.0005f;
    out[19] = 0.003f;
}
#endif

static inline f32 RANDF(void) {
    return fn_1_1507C4_rand() / 32767.0f;
}

static inline f32 fn_1_1507C4_random_range(f32 base, f32 range) {
    return base + range * RANDF();
}

static inline void fn_1_1507C4_copy_vec(const Fn183D28Vec3 *src, Fn183D28Vec3 *dst) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_1_1507C4(Fn183D28Vec3 *pos, Fn183D28Vec3 *vel) {
    Fn183D28Vec3 view;
    Fn1507C4Particle p;
    f32 size;
    f32 t;
    f32 spread;
    u8 i;

    spread = 7.0f;

    lbl_8006DCA4();
    if (fn_1_54E34(pos, 10.0f) == 0) {
        return;
    }
    lbl_8006E1B0(pos, &view);
    if (view.z > -1.1920929e-07f) {
        return;
    }
    size = 2400.0f / (-view.z * fn_1_A71AC());
    if (size < 10.0f) {
        if (lbl_801A66A0 % 3 != 0) {
            return;
        }
    } else if (size < 50.0f) {
        if (lbl_801A66A0 & 1) {
            return;
        }
    }

    memset(&p, 0, sizeof(p));
    p.unk_C = 15;
    p.unk_1A = 0xFFFF;
    p.flags |= 0x1000;
    for (i = 2; i != 0; i--) {
        fn_1_1507C4_copy_vec(pos, &p.pos);
        p.life = 0.5f * (60.0f * fn_1_1507C4_random_range(0.2f, 0.8f));
        p.prev = p.pos;
        t = 10.0f * fn_1_1507C4_random_range(0.7f, 0.3f);
        lbl_8006D5F0(vel, vel, t);
        p.vel.x = vel->x;
        p.vel.y = vel->y;
        p.vel.z = vel->z;
        p.vel.x += spread * (RANDF() - 0.5);
        p.vel.y += spread * (RANDF() - 0.5);
        p.vel.z += spread * (RANDF() - 0.5);
        p.pos.x -= p.vel.x;
        p.pos.y -= p.vel.y;
        p.pos.z -= p.vel.z;
        t = 0.8f + 0.2f * RANDF();
        p.unk_1C = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
        p.unk_20 = (102.0f * t) / 255.0f;
        p.unk_24 = 0.0f;
        p.unk_88 = 0.0005f * RANDF();
        p.unk_8C = 0.003f;
        fn_1_58E3C(&p);
    }
}
/* fzgx:end fn_1_1507C4 */

/* fzgx:begin fn_1_150C8C */
// Marks each static display entry active before updating it.
void fn_1_150C8C(fn_1_150C8C_Object *obj) {
    s32 count;
    fn_1_150C8C_Entry *entry;

    count = obj->count;
    entry = obj->entries;
    while (count > 0) {
        entry->count = 1;
        fn_1_103090(entry);
        count -= 1;
        entry += 1;
    }
}
/* fzgx:end fn_1_150C8C */

/* fzgx:begin fn_1_150CEC */
typedef LightClothEntry fn_1_150CEC_Entry;

typedef struct fn_1_150CEC_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150CEC_Entry entries[1];
} fn_1_150CEC_Object;

void fn_1_150CEC(fn_1_150CEC_Object *obj) {
    s32 count;
    fn_1_150CEC_Entry *entry;

    count = obj->count;
    entry = obj->entries;
    while (count > 0) {
        fn_1_1030A4(entry);
        count -= 1;
        entry += 1;
    }
}
/* fzgx:end fn_1_150CEC */

/* fzgx:begin fn_1_150D3C */


#pragma section code_type ".fzgxpool"
static const u32 fn_1_150D3C_fzgx_pool_table1[3] = {0x00000000, 0xBF800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_150D3C_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_150D3C_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_150D3C_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 32767.0f;
    d = 4503601774854144.0;
    s = -1.1920928955078125e-07f;
    s = 2400.0f;
    s = 50.0f;
    s = 0.5f;
    s = 60.0f;
    s = 0.20000000298023224f;
    s = 0.800000011920929f;
    s = 0.699999988079071f;
    s = 0.30000001192092896f;
    s = 7.0f;
    d = 0.5;
    s = 255.0f;
    s = 1.0f;
    s = 102.0f;
    s = 0.0f;
    s = 0.0005000000237487257f;
    s = 0.003000000026077032f;
    s = 0.6499999761581421f;
    s = 0.75f;
    s = 182.04444885253906f;
}
static const u32 fn_1_150D3C_fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_150D3C_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_150D3C_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_150D3C_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 2.0;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"
void fn_1_150D3C(Object *obj, void *arg) {
    s32 count;
    fn_1_150D3C_Entry *entry;

    count = obj->count;
    entry = obj->entries;
    while (count > 0) {
        if (((entry->flags >> 28) & 1) != 0) {
            entry->color[0] = (0.649999976f);
            entry->color[1] = (0.75f);
            entry->color[2] = (1.0f);
        } else if (((entry->flags >> 29) & 1) != 0) {
            entry->color[0] = (1.0f);
            entry->color[1] = (0.0f);
            entry->color[2] = (0.0f);
        } else {
            entry->color[0] = __fabs(
                lbl_8006D188(((182.044449f) * lbl_801A66A0)));
            entry->color[1] = __fabs(
                lbl_8006D188(((182.044449f) * lbl_801A66A0 * (0.5))));
            entry->color[2] = __fabs(
                lbl_8006D188(((182.044449f) * lbl_801A66A0 * (2.0))));
        }
        fn_1_1030D4(entry, arg);
        count -= 1;
        entry += 1;
    }
}
/* fzgx:end fn_1_150D3C */

/* fzgx:begin fn_1_150ED0 */
typedef LightClothEntry fn_1_150ED0_Entry;

typedef struct fn_1_150ED0_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150ED0_Entry entries[1];
} fn_1_150ED0_Object;

void fn_1_150ED0(fn_1_150ED0_Object *obj, void *arg) {
    s32 count;
    fn_1_150ED0_Entry *entry;

    count = obj->count;
    entry = obj->entries;
    while (count > 0) {
        fn_1_103264(entry, arg);
        count -= 1;
        entry += 1;
    }
}
/* fzgx:end fn_1_150ED0 */

/* fzgx:begin fn_1_150F30 */
// Reset the display state before rebuilding its static entries.
void fn_1_150F30(SelStaticDispWork *self) {
    self->unk_2728 = 0;
    self->unk_272C = -1;
    fn_1_150F74(self);
    fn_1_151668(self);
}
/* fzgx:end fn_1_150F30 */

/* fzgx:begin fn_1_150F74 */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail steps a pointer that starts at the work
 * object and reaches the record through displacements 0x1824 and up; a pointer to the first record
 * is folded into `addi r5, r3, 0x1824` and changes the bytes. */
typedef struct fn_1_150F74_Row {
    u8 pad_0[0x1824];
    SelStaticDispEntry rec;
} fn_1_150F74_Row;
#define ROW_FIRST(work) ((fn_1_150F74_Row *)(work))
#define ROW_NEXT(row) ((fn_1_150F74_Row *)((u8 *)(row) + 0x3c))
#define ROW_REC(row) ((row)->rec)
#else
typedef SelStaticDispEntry fn_1_150F74_Row;
#define ROW_FIRST(work) ((work)->table)
#define ROW_NEXT(row) ((row) + 1)
#define ROW_REC(row) (*(row))
#endif

// Initialize display values and propagate enabled display flags across all entries.
void fn_1_150F74(SelStaticDispWork *self) {
    SelStaticDispWork *obj;
    const f32 *constants;
    fn_1_150F74_Row *row;
    DispObject *bit_flags;
    s32 index;

    obj = self;
    constants = lbl_1_rodata_CF40;
    obj->unk_2730 = constants[58];
    obj->unk_2734 = constants[23];
    obj->unk_2738 = constants[23];
    obj->unk_273C = constants[59];
    obj->unk_2744 = constants[60];

    row = ROW_FIRST(obj);
    for (index = 0; index < 0x40; index++) {
        SelStaticDispEntry *entry = &ROW_REC(row);
        bit_flags = entry->object;
        if (entry->active != 0) {
            entry->unk_1824 = obj->unk_2730;
            entry->unk_1828 = constants[23];
            entry->unk_182C = constants[23];
            bit_flags->flags |= ((u32)1 << 31);
        }
        if (entry->scale_first != 0) {
            entry->unk_1824 = constants[23];
            entry->unk_1828 = constants[23];
            entry->unk_182C = constants[23];
            entry->unk_1830 = constants[23];
        }
        if (entry->scale_first != 0 || entry->scale_second != 0) {
            entry->unk_1834 = constants[23];
            entry->unk_1840 = constants[23];
            entry->unk_1838 = constants[23];
            entry->unk_1844 = constants[23];
            entry->unk_183C = constants[23];
            entry->unk_1848 = constants[23];
        }
        if (entry->clear_flag != 0) {
            bit_flags->flags &= 0x7fffffff;
        }
        row = ROW_NEXT(row);
    }
}
/* fzgx:end fn_1_150F74 */

/* fzgx:begin fn_1_151054 */
#define clamp151054(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

void fn_1_151054(SelStaticDispWork *arg0) {
    s32 i;
    s32 count;
    const f32 *pool = (((const f32 *)&lbl_1_rodata_CF40));
    CameraState151054 *camera;

    if (arg0->unk_2728 == 0 && arg0->unk_272C == -1) {
        count = fn_1_58C4();
        if (count == 1) {
            for (i = 0; i < count; i++) {
                fn_1_5948(i);
                {
                    s32 mode = camera_get_mode();
                    if (mode >= 0) {
                        camera = ((CameraState151054 *)fn_1_8627C(mode));
                        if (camera != 0 && camera->unk_118 + 1 == 3) {
                            arg0->unk_272C = 0;
                            break;
                        }
                    }
                }
                fn_1_627C(i);
            }
        }
    }
    if (arg0->unk_2728 == 0 && arg0->unk_272C != -1) {
        arg0->unk_272C++;
        if (arg0->unk_272C > 1000) {
            arg0->unk_2728 = 1;
            arg0->unk_272C = -1;
        }
    }
    if (arg0->unk_2728 != 0) {
        arg0->unk_2740 = clamp151054(pool[0x54/4] + arg0->unk_2740, pool[0x5C/4], pool[0xF4/4]);
    }
    if (arg0->unk_2728 != 0) {
        for (i = 0; i < arg0->unk_2724; i++) {
            SelStaticDispEntry *entry = &arg0->table[i];
            Display151054 *display = (Display151054 *)entry->object;
            if (entry->active || entry->scale_first) {
                f32 duration;
                f32 elapsed;
                elapsed = arg0->unk_2740;
                duration = arg0->unk_2744;
                if (elapsed < duration) {
                    entry->unk_1828 = pool[0xF8/4] * elapsed / duration;
                } else {
                    f32 speed = (pool[0xF8/4] * elapsed / duration) +
                        (pool[0x90/4] * (elapsed - duration) / duration);
                    f32 limit = pool[0x5C/4];
                    if (entry->active) {
                        limit = pool[0xFC/4] * (arg0->unk_2734 - entry->unk_1824);
                    } else if (entry->scale_first) {
                        limit = pool[0xFC/4] * (arg0->unk_273C - entry->unk_1824);
                    }
                    entry->unk_1828 = speed > limit ? speed : limit;
                }
                if (entry->unk_1828 > pool[0x5C/4] || entry->unk_182C != pool[0x5C/4]) {
                    /* Keep the reset's independent pool read; do not reuse the comparison load. */
                    entry->unk_1828 = *(const f32 *)&pool[0x5C/4];
                }
                if (entry->active) {
                    entry->unk_1824 = clamp151054(entry->unk_1828 + entry->unk_1824, arg0->unk_2734, arg0->unk_2730);
                    if (entry->unk_1824 == arg0->unk_2734) {
                        entry->unk_182C = pool[0x54/4];
                    }
                } else if (entry->scale_first) {
                    entry->unk_1824 = clamp151054(entry->unk_1828 + entry->unk_1824, arg0->unk_273C, arg0->unk_2738);
                    if (entry->unk_1824 == arg0->unk_273C) {
                        entry->unk_182C = pool[0x54/4];
                    }
                }
            }
            if (entry->scale_first || entry->scale_second) {
                if (entry->scale_first) {
                    s32 axis;
                    struct { f32 value; } zero;
                    zero.value = pool[0x5C/4];
                    for (axis = 0; axis < 3; axis++) {
                        f32 elapsed = arg0->unk_2740;
                        f32 duration = arg0->unk_2744;
                        if (elapsed < duration) {
                            f32 initial = entry->values[axis];
                            elapsed = initial * elapsed;
                            elapsed /= duration;
                            elapsed = initial - elapsed;
                            (&entry->unk_1840)[axis] = elapsed;
                        } else {
                            (&entry->unk_1840)[axis] = zero.value;
                        }
                    }
                }
                if (entry->scale_second) {
                    s32 axis;
                    f32 zero;
                    f32 factor = pool[0x100/4];
                    zero = pool[0x5C/4];
                    for (axis = 0; axis < 3; axis++) {
                        f32 duration = arg0->unk_2744;
                        if (factor * arg0->unk_2740 < duration) {
                            (&entry->unk_1840)[axis] = entry->values[axis];
                        } else {
                            f32 initial = entry->values[axis];
                            f32 value = initial - initial * (factor * arg0->unk_2740 - duration) / duration;
                            if (zero > value) value = zero;
                            (&entry->unk_1840)[axis] = value;
                        }
                    }
                }
                {
                    f32 scale = pool[0x30/4];
                    entry->unk_1834 += entry->unk_1840;
                    entry->unk_1838 += entry->unk_1844;
                    entry->unk_183C += entry->unk_1848;
                    if (display->unk_34 != 0 && display->unk_34[0] != 0) {
                        display->unk_34[0]->unk_4 = scale * entry->unk_1834 / lbl_1_data_2A7E0.unk_1C;
                    }
                    if (display->unk_34 != 0 && display->unk_34[1] != 0) {
                        display->unk_34[1]->unk_4 = scale * entry->unk_1838 / lbl_1_data_2A7E0.unk_1C;
                    }
                    if (display->unk_34 != 0 && display->unk_34[2] != 0) {
                        display->unk_34[2]->unk_4 = scale * entry->unk_183C / lbl_1_data_2A7E0.unk_1C;
                    }
                }
            }
            if (entry->active) {
                display->unk_0 &= 0x7FFFFFFF;
            }
            if (entry->clear_flag) {
                display->unk_0 |= 0x80000000;
            }
        }
    }
    for (i = 0; i < arg0->unk_2724; i++) {}
    for (i = 0; i < arg0->unk_2724; i++) {
        SelStaticDispEntry *entry = &arg0->table[i];
        Display151054 *display = (Display151054 *)entry->object;
        if (entry->active || entry->scale_first) {
            display->unk_10 = entry->unk_1830 + entry->unk_1824;
        }
    }
}
#undef clamp151054
/* fzgx:end fn_1_151054 */

/* fzgx:begin fn_1_151668 */
void fn_1_151668(SelStaticDispWork *self) {
    s32 i;
    s32 j;

    self->unk_2728 = 0;
    self->unk_272C = -1;
    for (i = 0; i < self->unk_2724; i++) {
        SelStaticDispEntry *entry = &self->table[i];
        DispObject *object = entry->object;

        if (entry->active != 0) {
            object->value = entry->unk_1830;
            object->flags |= (u32)1 << 31;
        }
        if (entry->scale_first != 0 || entry->scale_second != 0) {
            f32 scale = lbl_1_rodata_CF70[0];
            for (j = 0; j < 3; j++) {
                if (object->children != 0 && object->children->child[j] != 0) {
                    object->children->child[j]->value = scale * entry->values[j];
                }
            }
        }
        if (entry->clear_flag != 0) {
            object->flags &= ~((u32)1 << 31);
        }
    }
}
/* fzgx:end fn_1_151668 */

/* fzgx:begin fn_1_151764 */
// fn_1_151764: returns a constant.
int fn_1_151764(void) {
    return 1;
}
/* fzgx:end fn_1_151764 */

/* fzgx:begin fn_1_15176C */
typedef struct {
    u8 pad_0[0x4];
    f32 unk_4;
} AurParam;

/* a course placement (ColiSub54): its pointers move the fields after unk_8 where they widen */
typedef struct {
    u8 pad_0[LAYOUT_OFFSETOF(ColiSub54, pos) + sizeof(f32)];
    f32 unk_10;
    u8 pad_14[LAYOUT_OFFSETOF(ColiSub54, unk_34) - LAYOUT_OFFSETOF(ColiSub54, pos) - 2 * sizeof(f32)];
    AurParam **unk_34;
    u8 pad_38[LAYOUT_OFFSETOF(ColiSub54, unk_3C) - LAYOUT_OFFSETOF(ColiSub54, unk_34) - sizeof(void *)];
    uptr unk_3C;
} AurObj;

/* the work object is SelStaticDispWork (sel_static_disp_work.h): light entries at 0x88, display records at 0x1824 */

s32 fn_1_15176C(s32 type, AurObj *obj) {
    SelStaticDispWork *mgr;
    SelStaticDispEntry *e;

    if (obj == NULL) {
        return 1;
    }
    mgr = (SelStaticDispWork *)lbl_1_data_2A7E0.unk_3C;
    switch (type) {
    case 0:
        mgr->entries[mgr->count].flags |= 0x40000000;
        mgr->entries[mgr->count].flags |= 0x10000000;
        mgr->entries[mgr->count].light.ptr = obj;
        mgr->count++;
        if (mgr->count >= 32) {
            OSPanic("bg_aur.c", 0x542, "SPOT LIGHT OVER!");
        }
        break;
    case 1:
        mgr->entries[mgr->count].flags |= 0x40000000;
        mgr->entries[mgr->count].flags |= 0x20000000;
        mgr->entries[mgr->count].light.ptr = obj;
        mgr->count++;
        if (mgr->count >= 32) {
            OSPanic("bg_aur.c", 0x549, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        mgr->entries[mgr->count].flags |= 0x40000000;
        mgr->entries[mgr->count].flags |= 0x10000000;
        mgr->entries[mgr->count].flags |= 0x08000000;
        mgr->entries[mgr->count].light.ptr = obj;
        mgr->count++;
        if (mgr->count >= 32) {
            OSPanic("bg_aur.c", 0x551, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        mgr->entries[mgr->count].flags |= 0x40000000;
        mgr->entries[mgr->count].flags |= 0x20000000;
        mgr->entries[mgr->count].flags |= 0x08000000;
        mgr->entries[mgr->count].light.ptr = obj;
        mgr->count++;
        if (mgr->count >= 32) {
            OSPanic("bg_aur.c", 0x559, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        e = &mgr->table[mgr->unk_2724];
        obj->unk_3C = 0;
        e->object = (struct DispObject *)obj;
        if (type == 4 || type == 5) {
            e->active = 1;
        } else if (type == 6) {
            e->scale_first = 1;
        } else if (type == 7) {
            e->scale_second = 1;
        } else if (type == 8) {
            e->clear_flag = 1;
        }
        if ((s32)mgr->unk_0 == 0) {
            s32 i;
            e->unk_1830 = obj->unk_10;
            /* frame counts -> seconds */
            for (i = 0; i < 3; i++) {
                if (obj->unk_34 != NULL && obj->unk_34[i] != NULL) {
                    e->values[i] = obj->unk_34[i]->unk_4 / 60.0f;
                }
            }
        }
        mgr->unk_2724++;
        if (mgr->unk_2724 >= 64) {
            OSPanic("bg_aur.c", 0x57F, "ELEV STOP OVER! in bg_aur.c");
        }
        break;
    }
    return 1;
}
/* fzgx:end fn_1_15176C */

/* fzgx:begin fn_1_151AF0 */
/* arg3/arg4: the two pointers of mode 1, the width and height of mode 2 */
int fn_1_151AF0(void *arg0, int mode, void *arg2, uptr arg3, uptr arg4, void *arg5) {
    u8 local_8[4];
    u8 local_c[8];
#if FZGX_RETAIL_LAYOUT
    u8 local_14[12];
#else
    uptr local_14[2];  /* the JPEG context holds two pointers */
#endif

    if (fn_8003BE1C(arg0, local_c) == 0) {
        return 0;
    }
    if (fn_8003C1A4(local_14, local_8, arg5, arg0, local_c) == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        fn_8003CE74(local_14, arg2, 0xff);
        break;
    case 1:
        fn_8003CBB0(local_14, arg2, (void *)arg3, (void *)arg4);
        break;
    case 2:
        fn_8003C6D0(local_14, arg2, (u32)arg3, (u32)arg4);
        break;
    }
    return 1;
}
/* fzgx:end fn_1_151AF0 */
