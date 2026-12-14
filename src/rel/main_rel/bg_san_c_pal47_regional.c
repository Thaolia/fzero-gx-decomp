/* PAL (GFZP01) code-only regional fragments of rel/main_rel/bg_san_c.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "mmu_addr.h"
#include "fzgx_layout.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/bg_san.h"
#include "rel/main_rel/bg_san_c_work.h"
#include "rel/main_rel/ord_tbl_work.h"
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern void fn_1_9A508(void);
extern void fn_1_DAF94(BgSanCWork *obj);
extern u32 fn_1_5910(void);
extern s16 fn_1_7B054(void);
extern s16 fn_1_3F0C8(void);
extern void fn_1_1067A8(void *arg0, f32 arg1, f32 arg2);
extern void *fn_1_548AC(s32);
extern void fn_1_5489C(void *, void *);
extern void lbl_8006DCA4(void);
extern void fn_1_DB53C(void *, f32);
extern void fn_1_105AB8(u8 *base, s32 value);

void fn_1_DAD68(void);
#include "rel/main_rel/bg_san.h"
void fn_1_DAD6C(void);
#include "types.h"
extern u32 fn_1_58C4(void);
extern void fn_1_5948(u32);
extern void fn_1_627C(s32 index);
void fn_1_DADA8(void);
extern u32 fn_1_58C4(void);
extern void fn_1_5948(u32);
extern void fn_1_106084(void *target, s32 index, f32 x, f32 y, f32 z);
extern void fn_1_627C(s32 index);
extern void fn_1_DB138(BgSanCWork *context);
void fn_1_DAE24(void);
void fn_1_DAEF8(void);
extern void fn_1_DB198(BgSanCWork *object, void *arg1);
void fn_1_DAF90(void);
extern u32 fn_1_58C4(void);
void fn_1_DAF94(BgSanCWork *obj);
extern u32 fn_1_58C4(void);
extern void fn_1_DB268(BgSanTrailEntry *effect);
void fn_1_DB138(BgSanCWork *context);
typedef struct BgSanPosition {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} BgSanPosition;
typedef struct BgSanAllocation {
    OrdTblNode node;
    void *unk_08;
} BgSanAllocation;
CHECK_SIZE(BgSanAllocation, 12);
extern u32 fn_1_58C4(void);
extern void *fn_1_5448C(BgSanPosition *position);
extern void fn_1_DB53C(void *, f32);
void fn_1_DB198(BgSanCWork *object, void *arg1);
extern u32 fn_1_58C4(void);
extern u32 lbl_801A66A0;
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D7DC(void *);
extern void mathutil_mtxA_rotate_z(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void lbl_8006E1B0(void *, void *);
void fn_1_DB268(BgSanTrailEntry *effect);
typedef Vec3 DB53CVec;
extern DB53CVec lbl_1_bss_7ADB8[4];
typedef struct DB53CTexHolder {
    u8 pad_0[0x24];
    u32 tex;
} DB53CTexHolder;
typedef struct DB53CScene {
    u8 pad_0[0x1C0];
    u32 holder;
} DB53CScene;
typedef struct DB53CRoot {
    u8 pad_0[0x8];
    DB53CScene *scene;
} DB53CRoot;
extern s32 lbl_1_data_3DC70;
extern uptr lbl_801A6D00;
extern u32 fn_1_58C4(void);
extern s32 fn_1_6F84(void);
extern f32 fn_1_DC084(Vec3 *pos);
extern s32 fn_1_54E34(DB53CVec *, f32);
extern s16 camera_get_mode(void);
extern s32 camera_get_flags(void);
extern u32 camera_forward_status(void);
extern void fn_1_862D4(s32, DB53CVec *);
extern u32 fn_1_864E8(s32);
extern u32 fn_1_1FC98(DB53CVec *, s32);
#include "game/main_rel/car_types.h"
extern CarProgress *fn_1_8627C(s32);
extern void fn_1_DB9B0(void *arg0, void *arg1);
extern void u_gxutil_upload_some_mtx(uptr, u32);
extern void fn_80072864(s32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80073778(void *, s32);
extern u32 fn_80036104(void *);
extern u16 GXGetTexObjHeight(void *);
extern u16 GXGetTexObjWidth(void *);
extern void *fn_800360D8(void *);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void fn_8007245C(u32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80072EDC(s32, s32);
extern void fn_80073678(u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_80073898(u32); /* Pool primer: reproduces the TU's shared literal pool layout (0.0f). */
void fn_1_DB53C(void *arg0, f32 arg1);
#include "psvec.h"
#include "rel/main_rel/bg_lig.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx.h"
#ifndef GAME_MAIN_REL_BG_SAN_TYPES_H
#define GAME_MAIN_REL_BG_SAN_TYPES_H
#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H
#endif  // GAME_MAIN_REL_SHARED_TYPES_H
#endif  // GAME_MAIN_REL_BG_SAN_TYPES_H
extern u32 fn_1_58C4(void);
extern void fn_1_DB9B0(void *arg0, void *arg1);
extern f32 lbl_8006D188(s32);
extern f32 lbl_8006D534(Vec3 *, Vec3 *);
extern f64 __fabs(f64);
extern u32 lbl_8006D46C(f32);
extern void lbl_8006D5F0(Vec3 *, Vec3 *, f32);
extern void fn_1_681C(u8, void *);
extern void fn_8003462C(u32 arg0, u32 arg1, u32 arg2);
void fn_1_5948(u32);
typedef BgSanTrailPoint DB9B0Point;
typedef BgSanTrailEntry DB9B0Item;
typedef BgSanTrail DB9B0Trail; /* Prime the module's shared literal pool in retail order. */
static inline void DB9B0_cross(Vec3 *a, Vec3 *b, Vec3 *out);
static inline void DB9B0_position_yzx(f32 y, f32 z, f32 x);
static inline void DB9B0_position(f64 x, f32 y, f32 z);
static inline void DB9B0_color(u8 r, u8 g, u8 b, u8 a);
static inline void DB9B0_tex(f32 s, f32 t); /* BgSanTrailSource::scale: retail's offset, the member's own where the course placement's pointer widens it */
#if FZGX_RETAIL_LAYOUT
#define BG_SAN_TRAIL_SCALE_OFS 32
#else
#define BG_SAN_TRAIL_SCALE_OFS LAYOUT_OFFSETOF(BgSanTrailSource, scale)
#endif
void fn_1_DB9B0(void *arg0, void *arg1);
extern u32 fn_1_58C4(void);
extern void fn_1_681C(u8, void *);
extern f32 lbl_8006D0B4(f32 value);
static inline f32 distance_squared(Vec3 *a, Vec3 *b);
f32 fn_1_DC084(Vec3 *pos);
int fn_1_DC1B8(void);
int fn_1_DC1C0(int arg0, BgSanTrailSource *arg1);

/* fzgx:begin fn_1_DAD68 */
void fn_1_DAD68(void) {
}
/* fzgx:end fn_1_DAD68 */

/* fzgx:begin fn_1_DAD6C */
#include "rel/main_rel/bg_san.h"
void fn_1_DAD6C(void) {
    BgSanCWork *obj;

    obj = lbl_1_data_2A7E0.unk_3C;
    fn_1_9A508();
    fn_1_DAF94(obj);
}
/* fzgx:end fn_1_DAD6C */

/* fzgx:begin fn_1_DADA8 */
#include "types.h"
void fn_1_DADA8(void) {
    BgSanCWork *v0;
    s32 v1;
    u32 t0;
    v0 = lbl_1_data_2A7E0.unk_3C;
    t0 = fn_1_58C4();
    v1 = 0;
    while (v1 < (s32)t0) {
    fn_1_5948(v1);
    fn_1_105AB8(v0->rib, v1);
    fn_1_627C(v1);
    v1++;
    }
}
/* fzgx:end fn_1_DADA8 */

/* fzgx:begin fn_1_DAE24 */
void fn_1_DAE24(void) {
    s32 count;
    f32 *value;
    s32 index;
    BgSanCWork *object;

    object = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    count = fn_1_58C4();
    value = object->vals;
    for (index = 0; index < count; index++) {
        fn_1_5948(index);
        if (fn_1_7B054() == 42) {
            if (fn_1_3F0C8() != 39) {
                fn_1_106084(object->rib, index,
                    0.0f, *value, 30.0f);
            }
        }
        fn_1_627C(index);
        value++;
    }
    fn_1_DB138(object);
}
/* fzgx:end fn_1_DAE24 */

/* fzgx:begin fn_1_DAEF8 */
void fn_1_DAEF8(void) {
}
/* fzgx:end fn_1_DAEF8 */

/* fzgx:begin fn_1_DAF90 */
void fn_1_DAF90(void) {
}
/* fzgx:end fn_1_DAF90 */

/* fzgx:begin fn_1_DAF94 */
void fn_1_DAF94(BgSanCWork *obj) {
    BgSanTrailEntry *e = obj->entries;
    if (fn_1_58C4() < 2) {
        f32 one;
        f32 zero;
        BgSanTrailSource *s;
        s32 n;
        zero = 0.0f;
        one = 1.0f;
        n = obj->count;
        for (; n > 0; n--) {
            s32 i;
            BgSanTrailPoint *p;
            s = e->source;
            obj->entries[0].trail.head = 0;
            obj->entries[0].trail.height = zero;
            for (i = 128, p = obj->entries[0].trail.upper; i != 0; i--, p++) {
                p->pos = s->pos;
                p->t = zero;
            }
            for (i = 128, p = obj->entries[0].trail.lower; i != 0; i--, p++) {
                p->pos = s->pos;
                p->t = zero;
            }
            e->pos = s->pos;
            e->age = 0;
            e->alpha = one;
            e++;
        }
    }
}
/* fzgx:end fn_1_DAF94 */

/* fzgx:begin fn_1_DB138 */
void fn_1_DB138(BgSanCWork *context) {
    BgSanTrailEntry *entry;
    s32 count;

    if (fn_1_58C4() < 2) {
        count = context->count;
        entry = context->entries;
        while (count > 0) {
            fn_1_DB268(entry);
            count -= 1;
            entry++;
        }
    }
}
/* fzgx:end fn_1_DB138 */

/* fzgx:begin fn_1_DB198 */
void fn_1_DB198(BgSanCWork *object, void *arg1) {
    BgSanPosition position;
    void *result;
    BgSanAllocation *allocation;

    if (fn_1_58C4() < 2 && object->count != 0) {
        position.unk_00 = (object->entries[0].source->pos.x + object->entries[0].trail.upper[127].pos.x) * 0.5f;
        position.unk_04 = (object->entries[0].source->pos.y + object->entries[0].trail.upper[127].pos.y) * 0.5f;
        position.unk_08 = (object->entries[0].source->pos.z + object->entries[0].trail.upper[127].pos.z) * 0.5f;
        lbl_8006DCA4();
        result = fn_1_5448C(&position);
        allocation = (BgSanAllocation *)fn_1_548AC(sizeof(BgSanAllocation));
        if (allocation != 0) {
            allocation->node.drawFunc = (void (*)(OrdTblNode *))fn_1_DB53C;
            allocation->unk_08 = arg1;
            fn_1_5489C(result, allocation);
        }
    }
}
/* fzgx:end fn_1_DB198 */

/* fzgx:begin fn_1_DC084 */
#ifndef FZGX_H_distance_squared
#define FZGX_H_distance_squared
static inline f32 distance_squared(Vec3 *a, Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;

    dx = dx * dx;
    FZGX_MADD_EQ(dx, dy, dy);
    FZGX_MADD_EQ(dx, dz, dz);
    return dx;
}
#endif
f32 fn_1_DC084(Vec3 *pos) {
    Vec3 point;
    u32 i;
    f32 best;
    u32 count;

    count = fn_1_58C4();
    fn_1_681C(0, &point);
    best = lbl_8006D0B4(distance_squared(pos, &point));
    for (i = 1; i < count; i++) {
        fn_1_681C(i, &point);
        best = best < lbl_8006D0B4(distance_squared(pos, &point))
                   ? best
                   : lbl_8006D0B4(distance_squared(pos, &point));
    }
    return best;
}
/* fzgx:end fn_1_DC084 */

/* fzgx:begin fn_1_DC1B8 */
int fn_1_DC1B8(void) {
    return 0;
}
/* fzgx:end fn_1_DC1B8 */

/* fzgx:begin fn_1_DC1C0 */
int fn_1_DC1C0(int arg0, BgSanTrailSource *arg1) {
    BgSanCWork *obj = lbl_1_data_2A7E0.unk_3C;
    switch (arg0) {
    case 0:
        if (obj->count < 20) {
            obj->entries[obj->count].source = arg1;
            obj->count = obj->count + 1;
        }
        break;
    default:
        break;
    }
    return 1;
}
/* fzgx:end fn_1_DC1C0 */
