#include "types.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "fzgx_layout.h"
#include "layout_check.h"
extern void fn_1_F5D94(void *);
struct fn_1_F65A0_Arg0;
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "rel/main_rel/game_task.h"
#include "fzgx_ppcfp.h"

/* begin game/main_rel/car_test_types.h (fork-deltawave784/windows-and-types@f88123fa) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H

/* end game/main_rel/car_test_types.h */

extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern void fn_1_F56F8(f32 *out, f32 *in);
extern void fn_1_F57A8(f32 *out, f32 *in);
extern f64 fn_80088538(f64);
extern f64 fn_800883E8(f64);
extern f32 lbl_8006D0B4(f32);
extern f64 fn_80087E80(f64);
extern void fn_8006E8DC(void *);
extern void fn_1_9A508(void);
typedef struct F65Vec { f32 x, y, z; } F65Vec;

typedef struct F65Node {
    F65Vec pos;     /* 0x00 */
    F65Vec unk_C;   /* 0x0C */
    F65Vec prev;    /* 0x18 */
    f32 alpha;      /* 0x24 */
    f32 size;       /* 0x28 */
    f32 unk_2C;
    s32 unk_30;
} F65Node; /* 0x34 */

/* lbl_1_data_2A7E0.unk_3C while the spline effect runs: the sprite's two texture pointers, the
   viewer distance, the visible fraction, an enable flag and 36 particles. */
struct fn_1_F65A0_Arg0 {
    void *unk_0;
    void *unk_4;
    f32 unk_8;
    f32 unk_C;
    s32 unk_10;
    F65Node nodes[36];
};
typedef struct fn_1_F65A0_Arg0 SplineEffect;

extern void fn_1_F5B88(struct fn_1_F65A0_Arg0 *arg0);
extern void fn_1_9AD88(void);
extern void fn_1_F65A0(struct fn_1_F65A0_Arg0 *effect);
extern void fn_1_9AD54(void);

/* fzgx:begin fn_1_F4E3C */

f32 fn_1_F4E3C(s32 count, f32 *x, f32 *z, f32 *y, f32 value) {
    s32 lo;
    s32 hi;
    s32 mid;
    f32 x0;
    f32 y0;
    f32 y1;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 t;
    f32 two;
    f32 dy;
    f32 dx;
    f32 thr;
    f32 tdy;
    f32 dz;
    f32 u;
    f32 s;
    f32 v;
    f32 w;
    f32 s2;
    f32 w2;
    f32 r;
    f32 sum;

    hi = count - 1;
    lo = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (x[mid] < value) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }

    x0 = x[lo];
    y0 = y[lo];
    y1 = y[lo + 1];
    x1 = x[lo + 1];
    z0 = z[lo];
    z1 = z[lo + 1];

    t = value - x0;
    two = 2.0f * y0;
    dy = y1 - y0;
    dx = x1 - x0;
    tdy = t * dy;
    thr = 3.0f * y0;
    dz = z1 - z0;
    u = tdy / dx;
    s = two + y1;
    v = dz / dx;
    w = thr + u;
    s2 = dx * s;
    w2 = t * w;
    r = v - s2;
    sum = w2 + r;
    sum = t * sum;
    return z0 + sum;
}
#undef g_flags
#undef g_ctrl
#undef g_end
/* fzgx:end fn_1_F4E3C */

/* fzgx:begin fn_1_F4F08 */
#include "rel/main_rel/replay.h"

extern u32 lbl_801A6410[];
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);

void fn_1_F4F08(u32 count, f32 *x, f32 *z, f32 *y) {
    u32 tmp_cse1;
    f32 *diff;
    f32 *slope;
    s32 i;
#ifndef __MWERKS__
    /* count < 3: `y[count - 1]` with count 0 is y[0xFFFFFFFF] (retail wraps to y[-1], LP64 writes 16 GiB past y) and x[2] / slope[2] are read past the arrays.
       A natural spline through fewer than three points is a line: zero second derivatives. */
    if (count < 3) {
        for (i = 0; i < count; i++) {
            y[i] = 0.0f;
        }
        return;
    }
#endif
tmp_cse1 = count * 4;

    diff = (f32 *)fn_1_4630(lbl_801A6410[0], tmp_cse1, "spline.c", 0x37);
    slope = (f32 *)fn_1_4630(lbl_801A6410[0], tmp_cse1, "spline.c", 0x38);

    y[count - 1] = 0.0f;
    y[0] = 0.0f;

    for (i = 0; i < count - 1; i++) {
        diff[i] = x[(i + 1)] - x[i];
        slope[(i + 1)] = (z[(i + 1)] - z[i]) / diff[i];
    }

    y[1] = (slope[2] - slope[1]) - (f32)(diff[0] * y[0]);
    slope[1] = 2.0f * (x[2] - x[0]);

    for (i = 1; i < count - 2; i++) {
        f32 q = diff[i] / slope[i];
        y[(i + 1)] = (slope[i + 2] - slope[(i + 1)]) - (f32)(q * y[i]);
        slope[(i + 1)] = (f32)(2.0f * (x[i + 2] - x[i])) - (f32)(q * diff[i]);
    }

    y[count - 2] -= (f32)(diff[count - 2] * y[count - 1]);

    for (i = count - 2; i > 0; i--) {
        y[i] = (y[i] - (f32)(diff[i] * y[(i + 1)])) / slope[i];
    }

    fn_1_46B4(lbl_801A6410[0], diff, "spline.c", 0x4c);
    fn_1_46B4(lbl_801A6410[0], slope, "spline.c", 0x4d);
}
/* fzgx:end fn_1_F4F08 */

/* fzgx:begin fn_1_F5458 */

extern void fn_8006EB4C(void *arg0, void *arg1, void *arg2, f32 arg3);
extern void fn_1_F55C4(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3);
extern void fn_1_F588C(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3);

void fn_1_F5458(void *arg0, u32 count, f32 value, f32 *samples, void *table) {
    u32 index;
    s32 offset;
    f32 lower;
    f32 upper;
    f32 ratio;
    u8 work3[16];
    u8 work2[16];
    u8 work1[16];
    u8 work0[16];
    /* WARNING: compiler-diff device, not original code: f64 argument carrier; the expression as the argument swaps an mr/li pair (4 lines) */
    f64 lab_t3;

#ifndef __MWERKS__
    /* count < 2: `index = count - 2` below wraps (retail: table - 16, LP64: table + 4 GiB). Retail's result for one key is that key (ratio 1.0), for none it reads
       low memory: the identity here. */
    if (count < 2) {
        f32 *out = (f32 *)arg0;
        const f32 *key = (const f32 *)table;

        out[0] = count != 0 ? key[0] : 0.0f;
        out[1] = count != 0 ? key[1] : 0.0f;
        out[2] = count != 0 ? key[2] : 0.0f;
        out[3] = count != 0 ? key[3] : 1.0f;
        return;
    }
#endif
    index = 0;
    while (index < count) {
        if (samples[index] > value) {
            index -= 1;
            break;
        }
        index++;
    }

    offset = index << 2;
#ifndef __MWERKS__
    /* host only: before the first key index is -1; the original reads samples[-1] and drops it (ratio 1.0 below), a u32 index reads 16 GiB past on LP64 */
    lower = index != 0xFFFFFFFF ? samples[index] : 0.0f;
#else
    lower = samples[index];
#endif
    upper = samples[index + 1];
    ratio = (value - lower) / (upper - lower);

    if (index >= count - 1) {
        ratio = 1.0f;
        index = count - 2;
    }

    if (index < 1 || count - 3 < index) {
        fn_8006EB4C(arg0, (u8 *)table + (index << 4), ((16) + ((u8 *)table + (index << 4))), ratio);
    } else {
        fn_1_F55C4((f32 *)work2, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16),
                   (f32 *)((u8 *)table + (index << 4) + 32));
        fn_1_F55C4((f32 *)work3, (f32 *)((u8 *)table + (index << 4) - 16), (f32 *)((u8 *)table + (index << 4)),
                   (f32 *)((u8 *)table + (index << 4) + 16));
        fn_1_F588C((f32 *)work1, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16), ratio);
        fn_1_F588C((f32 *)work0, (f32 *)work3, (f32 *)work2, ratio);
        lab_t3 = (((2.0f) * ratio) * ((1.0f - ratio)));
        fn_1_F588C(arg0, (f32 *)work1, (f32 *)work0, lab_t3);
    }
}
/* fzgx:end fn_1_F5458 */

/* fzgx:begin fn_1_F55C4 */
void fn_1_F55C4(f32 *out, f32 *arg1, f32 *in, f32 *arg3) {
    f32 temp[4];

    temp[0] = -in[0];
    temp[1] = -in[1];
    temp[2] = -in[2];
    temp[3] = in[3];
    mathutil_quat_mult(out, temp, arg1);
    mathutil_quat_mult(temp, temp, arg3);
    fn_1_F56F8(out, out);
    fn_1_F56F8(temp, temp);
    out[0] += temp[0];
    out[1] += temp[1];
    out[2] += temp[2];
    out[3] += temp[3];
    out[0] /= -4.0f;
    out[1] /= -4.0f;
    out[2] /= -4.0f;
    out[3] /= -4.0f;
    fn_1_F57A8(out, out);
    mathutil_quat_mult(out, in, out);
}
/* fzgx:end fn_1_F55C4 */

/* fzgx:begin fn_1_F56F8 */
void fn_1_F56F8(f32 *out, f32 *in) {
    f32 value;
    f32 scale;
    f32 zero;

    value = fn_80088538(in[3]);
    scale = fn_800883E8(value);
    zero = 0.0f;
    out[3] = zero;
    if (scale > zero) {
        out[0] = value * in[0] / scale;
        out[1] = value * in[1] / scale;
        out[2] = value * in[2] / scale;
    } else {
        out[2] = zero;
        out[1] = zero;
        out[0] = zero;
    }
}
/* fzgx:end fn_1_F56F8 */

/* fzgx:begin fn_1_F57A8 */
void fn_1_F57A8(f32 *out, f32 *in) {
    f32 length;
    f32 scale;
    f32 angle;

    length = lbl_8006D0B4(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    scale = fn_800883E8(length);
    angle = fn_80087E80(length);
    out[3] = angle;
    if (length > 0.0f) {
        out[0] = scale * in[0] / length;
        out[1] = scale * in[1] / length;
        out[2] = scale * in[2] / length;
    } else {
        out[2] = 0.0f;
        out[1] = 0.0f;
        out[0] = 0.0f;
    }
}
/* fzgx:end fn_1_F57A8 */

/* fzgx:begin fn_1_F588C */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 333 disassembly lines (spline/fn_1_F4F08.c) */
#pragma fp_contract off

extern void fn_1_F5A2C(void *, const void *, const void *, f32);

void fn_1_F588C(f32 *out, f32 *a, f32 *b, f32 t) {
    f32 dot;
    f32 angle;
    f32 sin_angle;
    f32 sin_t_angle;
    f32 sin_rem_angle;

    dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    if (dot > -0.95f && dot < 0.95f) {
        angle = fn_80088538(dot);
        sin_angle = fn_800883E8(angle);
        sin_t_angle = fn_800883E8(angle * t);
        sin_rem_angle = fn_800883E8(angle * (1.0f - t));
        out[0] = (a[0] * sin_rem_angle + b[0] * sin_t_angle) / sin_angle;
        out[1] = (a[1] * sin_rem_angle + b[1] * sin_t_angle) / sin_angle;
        out[2] = (a[2] * sin_rem_angle + b[2] * sin_t_angle) / sin_angle;
        out[3] = (a[3] * sin_rem_angle + b[3] * sin_t_angle) / sin_angle;
    } else {
        fn_1_F5A2C(out, a, b, t);
    }
}
#pragma fp_contract reset
/* fzgx:end fn_1_F588C */

/* fzgx:begin fn_1_F5A2C */
typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

void fn_1_F5A2C(void *dst_p, const void *a_p, const void *b_p, f32 t) {
    Vec4 *dst = (Vec4 *)dst_p; const Vec4 *a = (const Vec4 *)a_p; const Vec4 *b = (const Vec4 *)b_p;
    f32 delta;
    f32 product;
    f32 start;

    start = a->x;
    delta = b->x - start;
    product = t * delta;
    dst->x = start + product;
    start = a->y;
    delta = b->y - start;
    product = t * delta;
    dst->y = start + product;
    start = a->z;
    delta = b->z - start;
    product = t * delta;
    dst->z = start + product;
    start = a->w;
    delta = b->w - start;
    product = t * delta;
    dst->w = start + product;
    fn_8006E8DC(dst);
}
/* fzgx:end fn_1_F5A2C */

/* fzgx:begin fn_1_F5AAC */
// fn_1_F5AAC: empty in retail (single blr).
void fn_1_F5AAC(void) {
}
/* fzgx:end fn_1_F5AAC */

/* fzgx:begin fn_1_F5AB0 */
void fn_1_F5AB0(void) {
    struct fn_1_F65A0_Arg0 *arg0 = lbl_1_data_2A7E0.unk_3C;
    fn_1_9A508();
    fn_1_F5B88(arg0);
}
/* fzgx:end fn_1_F5AB0 */

/* fzgx:begin fn_1_F5AEC */
// fn_1_F5AEC: empty in retail (single blr).
void fn_1_F5AEC(void) {
}
/* fzgx:end fn_1_F5AEC */

/* fzgx:begin fn_1_F5AF0 */
// Update the spline state after refreshing the shared data.
void fn_1_F5AF0(void) {
    struct fn_1_F65A0_Arg0 *state;

    state = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    if ((s32)state->unk_10 != 0) {
        fn_1_F5D94(state);
    }
}
/* fzgx:end fn_1_F5AF0 */

/* fzgx:begin fn_1_F5B38 */
// fn_1_F5B38: empty in retail (single blr).
void fn_1_F5B38(void) {
}
/* fzgx:end fn_1_F5B38 */

/* fzgx:begin fn_1_F5B3C */
void fn_1_F5B3C(void) {
    struct fn_1_F65A0_Arg0 *obj = lbl_1_data_2A7E0.unk_3C;

    fn_1_9AD88();
    if ((s32)obj->unk_10 != 0) {
        fn_1_F65A0(obj);
    }
}
/* fzgx:end fn_1_F5B3C */

/* fzgx:begin fn_1_F5B84 */
// fn_1_F5B84: empty in retail (single blr).
void fn_1_F5B84(void) {
}
/* fzgx:end fn_1_F5B84 */
