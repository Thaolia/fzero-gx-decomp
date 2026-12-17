/* Previously matched Japan/PAL units of bg_for.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/phys_elem.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "game/vec3.h"
#include "mathutil_vec_dot_prod.h"


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgForVec;

/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */
#include "rel/main_rel/cloth_entry.h"

/* A camera (0xA0 bytes). */
typedef struct {
    BgForVec pos; /* 0x00 */
    BgForVec prevPos; /* 0x0C */
    BgForVec target; /* 0x18 */
    BgForVec up; /* 0x24 */
    f32 fovy; /* 0x30 */
    f32 aspect; /* 0x34 */
    f32 near; /* 0x38 */
    f32 far; /* 0x3C */
    f32 projMtx[3][4]; /* 0x40 */
    f32 viewMtx[3][4]; /* 0x70 */
} BgForCamera;



typedef Vec3 Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} E1408Vec;

typedef struct E1408Object {
    u8 pad0[0x18];
    f32 field18;
    f32 field1C;
    u8 pad20[0x24];
    E1408Vec field44;
    f32 field50;
    E1408Vec pos;
    E1408Vec vel;
    u8 pad6C[0x18];
    f32 field84;
    u8 pad88[0x6c];
    f32 fieldF4;
    u8 padF8[0x40];
    union {
        u64 flags;
        struct {
            u32 hi;
            u32 lo;
        } w;
    } f138;
    PHYS_KIND_HIT_FIELDS(void, mask140, other)
    PHYS_HIT_TAIL(void, other, 0x180 - 0x148)
} E1408Object;
CHECK_OFFSET_FIXED(E1408Object, mask140, 0x140);
PHYS_HIT_CHECK(E1408Object, other);

#ifdef __MWERKS__
extern const f32 lbl_1_rodata_6780[];
#else
/* the literal pool the views below run through is one object (phys_pool.h) */
#include "rel/main_rel/phys_pool.h"
extern const f32 lbl_1_rodata_6780[sizeof(PhysLiteralPool) / sizeof(f32)];
#endif
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_DDF80(Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale);
extern f32 lbl_8006D0B4(f32);
extern s32 fn_1_E1408(E1408Object *a, E1408Object *b);
extern f32 lbl_8006D534(Vec *, Vec *);
extern void lbl_8006D5F0(Vec *, Vec *, f32);
extern f32 lbl_8006D668(Vec *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void fn_1_DF6AC(Vec *, Vec *, Vec *, Vec *, Vec *, f32, f32, f32, f32, f32, f32);

/* fzgx:begin fn_1_DDF80 */
#include "fzgx_ppcfp_expr.h"
/* bg_for.c's literal pool: -1.0f at 0x0, 0.0f at 0x20, 1.0f at 0x28 */
typedef struct {
    f32 neg_one;
    u8 pad_4[0x1C];
    f32 zero;
    u8 pad_24[0x4];
    f32 one;
} Pool;


/* opt_common_subs off as in fn_1_DE180, which repeats this code; opt_propagation off keeps the pool pointer
 * in one register from the start, as retail does */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 10 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 28 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_propagation off

static inline void cross(Vec *a, Vec *b, Vec *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 dot(Vec *a, Vec *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

/* a helper of its own gives the -1.0 and the final scale retail's register order */
static inline void flip(const Pool *pool, Vec *v) {
    psvec_scale(v, pool->neg_one, v);
}

void fn_1_DDF80(Vec *a, Vec *b, Vec *along, Vec *side, f32 along_scale, f32 side_scale) {
    const Pool *pool = (const Pool *)lbl_1_rodata_6780;
    Vec pos;
    f32 c;
    f32 s;

    c = lbl_8006D534(a, b);
    s = lbl_8006D0B4(pool->one - FZGX_FMULS_CAST(c, c));
    fn_80008BA8(along, b, sizeof(Vec));
    lbl_8006D5F0(along, along, along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec));
    cross(&pos, b, side);
    cross(side, b, side);
    if (dot(side, side) > pool->zero) {
        lbl_8006D668(side);
    }
    if (!(dot(&pos, side) > pool->zero)) {
        flip(pool, side);
    }
    psvec_scale(side, side_scale * s, side);
}

#pragma opt_propagation reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DDF80 */

/* fzgx:begin fn_1_DE180 */
#include "fzgx_ppcfp_expr.h"
typedef struct fn_1_DE180_Obj {
    u8 pad_0[0x18];
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    u8 pad_24[0x20];
    Vec3 pos;
    f32 unk_50;
    u8 pad_54[0x18];
    Vec3 vel;
    u8 pad_78[0xC0];
    u64 flags;
} fn_1_DE180_Obj;

typedef Pool fn_1_DE180_Pool;


/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 270 disassembly lines (bg_for/fn_1_DDF80.c) */
#pragma opt_common_subs off

static inline void fn_1_DE180_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by;
    f32 bz = b->z;
    f32 ax = a->x;
    f32 x;
    f32 z;
    f32 y;
    by = b->y;
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DE180_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    FZGX_MADD_EQ(result, ay, by);
    FZGX_MADD_EQ(result, az, bz);
    return result;
}

static inline void fn_1_DE180_perp(const fn_1_DE180_Pool *pool, Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;
    fn_1_DE180_cross(a, b, out);
    fn_1_DE180_cross(out, b, out);
    if (fn_1_DE180_dot(out, out) > pool->zero) {
        lbl_8006D668( (Vec *)(Vec3 *)(n));
    }
}

static inline BOOL fn_1_DE180_clamp(const fn_1_DE180_Pool *pool, Vec3 *v, f32 r) {
    Vec3 *p;
    if (r < pool->zero) {
        return FALSE;
    }
    p = v;
    if (fn_1_DE180_dot(v, v) <= r * r) {
        fn_80008BEC(p, 0, sizeof(Vec3));
        return TRUE;
    }
    return FALSE;
}

void fn_1_DE180(fn_1_DE180_Obj *obj, Vec3 *dir, f32 radius) {
    f32 damping;
    f32 side_scale;
    /* WARNING: compiler-diff device, not original code: f32 constant carrier; passing pool->neg_one directly changes 18 disassembly lines */
    f32 fzgx_live;
    f32 scale;
    const fn_1_DE180_Pool *pool;
    Vec3 push;
    Vec3 side;
    Vec3 pos;
    f32 s;
    f32 k;
    f32 dist;

    pool = (const fn_1_DE180_Pool *)lbl_1_rodata_6780;
    if ((obj->flags & 0x8000) != 0) {
        return;
    }
    dist = lbl_8006D534( (Vec *)(Vec3 *)(&obj->pos), (Vec *)(Vec3 *)(dir));
    if (dist > pool->zero) {
        return;
    }
    s = lbl_8006D0B4(pool->one - FZGX_FMULS_CAST(dist, dist));
    k = obj->unk_50;
    scale = k * -obj->unk_18;
    fn_80008BA8(&push, dir, sizeof(Vec3));
    lbl_8006D5F0( (Vec *)(Vec3 *)(&push), (Vec *)(Vec3 *)(&push), scale * dist);
    fn_80008BA8(&pos, &obj->pos, sizeof(Vec3));

    fn_1_DE180_perp(pool, &pos, dir, &side);
    if (!(fn_1_DE180_dot(&pos, &side) > pool->zero)) {
        fzgx_live = pool->neg_one;
        psvec_scale(&side, fzgx_live, &side);
    }
    side_scale = k * s;
    psvec_scale(&side, side_scale, &side);
    if (fn_1_DE180_clamp(pool, &push, radius) == TRUE) {
        obj->flags |= 0x8000;
        if ((obj->flags & 0x8000000) == 0) {
            obj->flags |= 0x100000000ULL;
        }
    }
    psvec_add(&push, &side, &obj->pos);
    damping = pool->one - obj->unk_20;
    psvec_scale(&obj->vel, damping, &obj->vel);
}

#pragma opt_common_subs reset
/* fzgx:end fn_1_DE180 */

/* fzgx:begin fn_1_E1408 */
#include "fzgx_ppcfp_expr.h"
typedef struct {
    f32 unk_0;
    u8 pad4[0x1c];
    f32 unk_20;
    u8 pad24[0x10];
    f32 unk_34;
    u8 pad38[0x3c];
    f32 unk_74;
    u8 pad78[0x4];
    f32 unk_7C;
    u8 pad80[0x34];
    f32 unk_B4;
    u8 padB8[0x14];
    f32 unk_CC;
} E1408Pool;


/* Earliest time t at which two moving spheres of combined radius r touch. */
/* WARNING: compiler-diff device, not original code: opt_lifetimes off; removal changes 38 disassembly lines (bg_for/fn_1_E1408.c) */
#pragma opt_lifetimes off
static inline s32 E1408_sweep(const E1408Pool *pool, E1408Vec *dp, E1408Vec *dv, f32 r, f32 *t) {
    f32 B;
    f32 A;
    f32 C;
    f32 length;
    f32 u;
    f32 zero;
    f32 disc;
    f32 y = dp->y;
    f32 x = dp->x;
    f32 z = dp->z;

    A = x * x;
    FZGX_MADD_EQ(A, y, y);
    FZGX_MADD_EQ(A, z, z);
    if (A < pool->unk_7C) {
        return 0;
    }

    {
        f32 v = dv->y;
        f32 w = dv->z;
        /* WARNING: compiler-diff device, not original code: volatile first load; a plain dv->x changes 12 disassembly lines */
        u = *(volatile f32 *)&dv->x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
        length = u * u;
        FZGX_MADD_EQ(length, v, v);
        FZGX_MADD_EQ(length, w, w);
        B = u * x;
        FZGX_MADD_EQ(B, v, y);
        FZGX_MADD_EQ(B, w, z);
        C = length - FZGX_FMULS_CAST(r, r);
    }
    zero = pool->unk_20;
    disc = FZGX_FMULS_CAST(B, B) - FZGX_FMULS_CAST(A, C);
    if (disc < zero) {
        return 0;
    }
    if (C <= zero) {
        *t = zero;
        return 1;
    }
    if (C + (B + (A + B)) > zero) {
        if (B >= zero) {
            return 0;
        }
        if (-B >= A) {
            return 0;
        }
    }
    *t = -(B + lbl_8006D0B4(disc)) / A;
    return 1;
}

/* Whether `me` may push `other` out of the way. */

static inline u64 E1408_flags(u32 pb, u32 pa, u32 fb, u64 fa) {
    fa = (u32)fa;
    if (((fa & 0x80000) != 0 && ((u64)fb & 0x80000) == 0) || ((fa & 0x40000) == 0 && ((u64)fb & 0x40000) != 0)) {
        pa = 1;
    }
    if ((((u64)fb & 0x80000) != 0 && (fa & 0x80000) == 0) || (((u64)fb & 0x40000) == 0 && (fa & 0x40000) != 0)) {
        pb = 1;
    }
    return pb | ((u64)pa << 32);
}

static inline f32 fn_1_E1408_read_pointer(E1408Object * owner) { return owner->fieldF4; }
static inline void E1408_separate(E1408Vec *a, E1408Vec *b, E1408Vec *delta, f32 scale) {
    psvec_add(a, delta, a);
    psvec_scale(delta, scale, delta);
    psvec_add(b, delta, b);
}
s32 fn_1_E1408(E1408Object *a, E1408Object *b) {
    E1408Vec n;
    E1408Vec dp;
    E1408Vec dv;
    E1408Vec t20;
    E1408Vec t14;
    E1408Vec t8;
    const E1408Pool *pool;
    u32 pushA;
    u32 pushB;
    f32 r;
    f32 t;
    u64 fa;
    u64 fb;

    pool = (const E1408Pool *)lbl_1_rodata_6780;
    if ((a->f138.flags & 0x40) != 0 || (b->f138.flags & 0x40) != 0) {
        return 0;
    }
    if ((a->mask140 & b->mask140) == 0) {
        return 0;
    }

    psvec_sub(&a->vel, &b->vel, &dv);
    psvec_sub(&a->pos, &b->pos, &dp);
    psvec_sub(&dp, &dv, &dp);
    r = FZGX_FMULS_CAST(pool->unk_CC * a->field84, fn_1_E1408_read_pointer(a)) + FZGX_FMULS_CAST(pool->unk_CC * b->field84, fn_1_E1408_read_pointer(b));
    if (E1408_sweep(pool, &dp, &dv, r, &t) == 0) {
        return 0;
    }

    lbl_8006D5A4( (Vec3 *)(void *)(&a->vel), (Vec3 *)(void *)(&a->pos), (Vec3 *)(void *)(&a->pos), t);
    lbl_8006D5A4( (Vec3 *)(void *)(&b->vel), (Vec3 *)(void *)(&b->pos), (Vec3 *)(void *)(&b->pos), t);
    psvec_sub(&b->pos, &a->pos, &n);

    fa = E1408_flags(0, 0, b->f138.flags, (u64)(u32)a->f138.flags);
    pushA = (fa >> 32);
    pushB = fa;

    if (pushB == 1) {
        lbl_8006D5F0((Vec *)(&n), (Vec *)(&t20), pool->unk_74 * r);
        psvec_add(&a->pos, &t20, &b->pos);
    } else if (pushA == 1) {
        lbl_8006D5F0((Vec *)(&n), (Vec *)(&t14), -(pool->unk_74 * r));
        psvec_add(&b->pos, &t14, &a->pos);
    } else {
        lbl_8006D5F0((Vec *)(&n), (Vec *)(&t8), -(pool->unk_B4 * r));
        E1408_separate(&a->pos, &b->pos, &t8, pool->unk_0);
    }

    if ((a->f138.flags & 0x800000) != 0 || (b->f138.flags & 0x800000) != 0) {
        return 0;
    }
    fn_1_DF6AC( (Vec *)(void *)(&n), (Vec *)(void *)(&a->field44), (Vec *)(void *)(&b->field44), (Vec *)(void *)(&a->field44), (Vec *)(void *)(&b->field44), a->field50, b->field50, a->field1C,
               b->field1C, pool->unk_34 * (a->field18 + b->field18), pool->unk_20);
    a->f138.flags |= 0x20000000;
    b->f138.flags |= 0x20000000;
    a->other = b;
    b->other = a;
    return 1;
}
/* fzgx:end fn_1_E1408 */

/* fzgx:begin fn_1_E1934 */
struct E1408Object;

typedef struct {
    u8 pad0[0x8];
    s16 field8;
    s16 fieldA;
    u8 padC[0x12c];
    u64 field138;
    u8 pad140[0x68];
} Fn1E1934Object;

void fn_1_E1934(Fn1E1934Object *obj, Fn1E1934Object *base, s16 limit) {
    s16 index;

    if ((obj->field138 & 0x40) != 0) {
        return;
    }

    if (obj->fieldA != base->fieldA) {
        index = 0;
    } else {
        index = obj->field8 + 1;
    }

    while (index < limit) {
        fn_1_E1408( (E1408Object *)((struct E1408Object *)obj), (E1408Object *)((struct E1408Object *)&base[index]));
        index++;
    }
}
/* fzgx:end fn_1_E1934 */
