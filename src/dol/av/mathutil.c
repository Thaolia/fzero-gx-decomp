#include "types.h"
#include "game/vec3.h"
#include "dolphin/hw_regs.h"
#include "fzgx_ppcfp.h"
#include "fzgx_ppcfp_f64.h"

/* Engine math library (mathutil.c, shared with the Monkey Ball engine). Most routines are
 * CodeWarrior asm functions in the original: they work on the locked-cache matrix stack with
 * psq_l/psq_st and paired-single arithmetic, return through shared entry labels and have no
 * compiler frames; the remaining routines are C. */

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    Vec3 pos;
    Vec3 dir;
} VecPair;

typedef struct {
    Vec3 dir;
    Vec3 up;
} DirUp;

typedef struct {
    s16 angle_y;
    s16 angle_x;
    s16 angle_z;
} EulerAngles;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
} Mat34;

extern const f32 lbl_801A73D0;
extern const f32 lbl_801A73D4;
extern const f32 lbl_801A73D8;
extern const f32 lbl_801A73DC;
extern const f32 lbl_801A73E0;
extern const f32 lbl_801A73E4;
extern const f64 lbl_801A73E8;
extern const f32 lbl_801A73F0;
extern const f32 lbl_801A73F4;
extern const f32 lbl_801A73F8;
extern f32 lbl_801A73FC;
extern const f64 lbl_801A7400;
extern const f32 lbl_801A7408;
extern const f32 lbl_801A740C;
extern u32 lbl_80094E10[4];
extern f32 (*lbl_801A6D00)[4];
extern f32 lbl_801A6618;
extern f32 lbl_801A661C;

extern f32 lbl_80132820[];
extern f32 lbl_80142840[];
extern f32 lbl_80152860[];
extern f64 fn_800883E8(f64);
extern f64 fn_80088538(f64);
#ifdef __MWERKS__
extern void lbl_8006E0C8(Vec3 *value);
extern void lbl_8006E1C0(void *, void *);
extern void fn_8006E2B0(void *, void *);
extern s16 lbl_8006D2AC(f32);
void _return_zero(void);
void _return_inf(void);
void _sqrt_return_special(void);
void _rsqrt_return_special(void);
void lbl_8006D1BC(void);
void lbl_8006D1C4(void);
void lbl_8006D7F4(void);
void lbl_8006D848(void);
void lbl_8006D860(void);
void lbl_8006D89C(void);
void lbl_8006D8E4(void);
void lbl_8006D9E8(void);
void lbl_8006DFD8(void);
void lbl_8006DFE8(void);
void lbl_8006DFFC(void);
void lbl_8006E0B4(void);
void lbl_8006E0D8(void);
void lbl_8006E14C(void);
void lbl_8006E15C(void);
void lbl_8006E1D8(void);
void lbl_8006E1F0(void);
void fn_8006E200(void);
void fn_8006E294(void);
void lbl_8006E2C0(void);
void lbl_8006E2D0(void);
void fn_8006E2D8(void);
void mathutil_mtxA_rotate_z_s_c(void);
#else
#include "mathutil_lc.h"
#include "mathutil_entry.h"

/* Portable C for the asm routines below, for compilers other than MWCC: scalar code performing
 * the same floating-point operations in the same order and with the same roundings as the asm
 * (fzgx_ppcfp.h: fmuls, fmadds, frsqrte and the Newton steps built on it), so that its results
 * are bit-identical to the console's whatever the compiler's contraction mode. The matrices are
 * matrix A and B of the locked cache (mathutil_lc.h). */

typedef f32 MathutilRow[4];

/* One row of a matrix A transform, as the asm builds it: the x and y products are rounded
 * (ps_mul), the z and w products fused onto them (ps_madd), and the two lanes added (ps_sum0):
 * (r2 * z + r0 * x) + (r3 * w + r1 * y). */
static f32 mathutil_row_dot4(const f32 *r, f32 x, f32 y, f32 z, f32 w) {
    f32 lo = fzgx_fmadds(r[2], z, fzgx_fmuls(r[0], x));
    f32 hi = fzgx_fmadds(r[3], w, fzgx_fmuls(r[1], y));

    return fzgx_fadds(lo, hi);
}

/* The locked-cache layout. Retail keeps the matrix stack pointer in the word at 0x94; this C keeps it
 * in mathutil_stack_top_ptr (mathutil_lc.h). Each push stores matrix A below it. */
typedef struct MathutilLockedCache {
    /* 0x00 */ MathutilData mtx;
    /* 0x60 */ u8 pad_60[0x34];
    /* 0x94 */ u32 stackTop;
} MathutilLockedCache;

#define mathutilLC ((MathutilLockedCache *)LC_BASE)
#define MATHUTIL_INF __builtin_inff()

extern void lbl_8006E0C8(void *vector);
extern void lbl_8006E1C0(const void *src, void *dst);
extern void fn_8006E2B0(const void *src, void *dst);
s32 lbl_8006D2AC(f32 x);
#endif

#ifdef __MWERKS__
asm void mathutil_init(void) {
    nofralloc
    li r3, 0x0
    mtspr GQR0, r3
    li r3, 0x4
    oris r3, r3, 0x4
    mtspr GQR2, r3
    li r3, 0x5
    oris r3, r3, 0x5
    mtspr GQR3, r3
    li r3, 0x6
    oris r3, r3, 0x6
    mtspr GQR4, r3
    li r3, 0x7
    oris r3, r3, 0x7
    mtspr GQR5, r3
    li r3, 0x0
    mtspr GQR6, r3
    li r3, 0x0
    mtspr GQR7, r3
    blr
}

asm void float_return_values(void) {
    nofralloc
    lis r0, 0x7fff
    b L_8006D060
entry _return_zero
    li r0, 0x0
    b L_8006D060
entry _return_inf
    lis r0, 0x7f80
    b L_8006D060
    lis r0, 0xff80
L_8006D060:
    stwu r0, -0x10(r1)
    lfs f1, 0x0(r1)
    addi r1, r1, 0x10
    blr
entry _sqrt_return_special
    bgt cr1, _return_inf
    blt cr1, _return_zero
    b float_return_values
entry _rsqrt_return_special
    bgt cr1, _return_zero
    blt cr1, _return_inf
    b float_return_values
}

asm void approx_rsqrt(void) {
    nofralloc
    fmuls f4, f2, f1
    fadds f3, f2, f2
    frsqrte f1, f1
    fadds f3, f3, f2
    fmuls f5, f1, f1
    fnmsubs f5, f5, f4, f3
    fmuls f1, f1, f5
    fmuls f5, f1, f1
    fnmsubs f5, f5, f4, f3
    fmuls f1, f1, f5
    blr
}

asm f32 lbl_8006D0B4(register f32 p0) {
    nofralloc
    frsp f0, f1
    lis r4, 0xe000
    mcrfs cr1, 4
    mcrfs cr0, 3
    lfs f2, 0x1a0(r4)
    bso cr1, _sqrt_return_special
    bso _return_zero
    ble cr1, _return_zero
    mflr r3
    bl approx_rsqrt
    mtlr r3
    fmuls f1, f1, f0
    blr
}

asm f32 lbl_8006D0E8(register f32 p0) {
    nofralloc
    frsp f1, f1
    lis r4, 0xe000
    mcrfs cr1, 4
    mcrfs cr0, 3
    lfs f2, 0x1a0(r4)
    bso cr1, _rsqrt_return_special
    bso _return_inf
    ble cr1, _return_inf
    mflr r3
    bl approx_rsqrt
    mtlr r3
    blr
}

asm void lbl_8006D118(void) {
    nofralloc
    frsp f0, f1
    lis r4, 0xe000
    mcrfs cr1, 4
    mcrfs cr0, 3
    lfs f2, 0x1a0(r4)
    bso cr1, L_8006D150
    bso L_8006D164
    ble cr1, L_8006D164
    mflr r5
    bl approx_rsqrt
    mtlr r5
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    blr
L_8006D150:
    bgt+ cr1, L_8006D164
    blt+ cr1, L_8006D170
    lis r5, 0x7fff
    lis r6, 0x7fff
    b L_8006D178
L_8006D164:
    li r5, 0x0
    lis r6, 0x7f80
    b L_8006D178
L_8006D170:
    lis r5, 0x7f80
    li r6, 0x0
L_8006D178:
    stw r5, 0x0(r3)
    stw r6, 0x98(r4)
    lfs f1, 0x98(r4)
    blr
}

asm f32 lbl_8006D188(register s16 p0) {
    nofralloc
    andi. r5, r3, 0x4000
    clrlwi r4, r3, 18
    beq L_8006D198
    subfic r4, r4, 0x4000
L_8006D198:
    lis r6, lbl_80132820@h
    slwi r4, r4, 2
    ori r6, r6, lbl_80132820@l
    andi. r5, r3, 0x8000
    lfsx f1, r6, r4
    beqlr
    fneg f1, f1
    blr
}

asm void lbl_8006D1B8(void) {
    nofralloc
    addi r5, r4, 0x4
entry lbl_8006D1BC
    crclr 6
    b L_8006D1C8
entry lbl_8006D1C4
    crset 6
L_8006D1C8:
    extlwi r8, r3, 2, 16
    clrlwi r6, r3, 18
    mtcrf 128, r8
    crxor eq, lt, gt
    ble L_8006D1E0
    subfic r6, r6, 0x4000
L_8006D1E0:
    subfic r7, r6, 0x4000
    lis r8, lbl_80132820@h
    slwi r6, r6, 2
    ori r8, r8, lbl_80132820@l
    slwi r7, r7, 2
    lfsx f1, r8, r6
    lfsx f2, r8, r7
    bge L_8006D204
    fnabs f1, f1
L_8006D204:
    bne L_8006D20C
    fnabs f2, f2
L_8006D20C:
    beqlr cr1
    stfs f1, 0x0(r4)
    stfs f2, 0x0(r5)
    blr
}

asm void lbl_8006D21C(void) {
    nofralloc
    lis r4, lbl_80142840@h
    andi. r6, r3, 0x4000
    clrlslwi r5, r3, 18, 2
    ori r4, r4, lbl_80142840@l
    beq L_8006D244
    addis r4, r4, 0x1
    neg r5, r5
    lfsx f1, r5, r4
    fnabs f1, f1
    blr
L_8006D244:
    lfsx f1, r5, r4
    blr
}

asm s32 lbl_8006D24C(register f32 p0, register f32 p1) {
    nofralloc
    mfcr r6
    frsp f2, f2
    mcrfs cr7, 4
    mcrfs cr6, 3
    frsp f1, f1
    bso cr7, L_8006D360
    mcrfs cr5, 4
    mcrfs cr4, 3
    bso cr5, L_8006D368
    bne+ cr7, L_8006D27C
    bne+ cr5, L_8006D27C
    b L_8006D3AC
L_8006D27C:
    crxor 12, 20, 28
    fabs f3, f2
    fabs f4, f1
    fcmpu cr0, f3, f4
    beq L_8006D3B4
    bgt L_8006D29C
    fabs f3, f1
    fabs f4, f2
L_8006D29C:
    crmove 15, lt
    lis r7, 0xe000
    fdivs f5, f4, f3
    b L_8006D2F0
entry lbl_8006D2AC
    frsp f1, f1
    lis r7, 0xe000
    mcrfs cr5, 4
    mcrfs cr4, 3
    bns+ cr5, L_8006D2CC
    crand 9, 19, 23
    bgt cr2, L_8006D3AC
    b L_8006D388
L_8006D2CC:
    beq cr5, L_8006D3AC
    lfs f3, 0x19c(r7)
    fabs f5, f1
    crmove 12, 20
    fcmpu cr0, f5, f3
    beq L_8006D3B4
    blt L_8006D2EC
    fdivs f5, f3, f5
L_8006D2EC:
    crmove 15, gt
L_8006D2F0:
    stfs f5, 0x98(r7)
    lwz r3, 0x98(r7)
    clrlwi r5, r3, 9
    oris r5, r5, 0x80
    extrwi r4, r3, 8, 1
    subfic r4, r4, 0x87
    clrrwi. r0, r4, 5
    beq L_8006D314
    ori r4, r4, 0x20
L_8006D314:
    srw r4, r5, r4
    rlwinm r4, r4, 0, 17, 28
    addis r4, r4, lbl_80152860@ha
    addi r4, r4, lbl_80152860@l
    lfs f3, 0x0(r4)
    lfs f4, 0x4(r4)
    fmadds f5, f5, f3, f4
    fctiw f5, f5
    stfd f5, 0x98(r7)
    lwz r3, 0x9c(r7)
    bns cr3, L_8006D344
    subfic r3, r3, 0x4000
L_8006D344:
    bge cr3, L_8006D354
    neg r3, r3
    addi r3, r3, -0x8000
    addis r3, r3, 0x1
L_8006D354:
    bge cr5, L_8006D3C4
    addi r3, r3, -0x8000
    b L_8006D3C4
L_8006D360:
    mcrfs cr5, 4
    mcrfs cr4, 3
L_8006D368:
    crand 8, 27, 31
    blt cr2, L_8006D3AC
    crand 9, 19, 23
    bgt cr2, L_8006D3AC
    bns cr7, L_8006D388
    bns cr5, L_8006D39C
    crxor 12, 20, 28
    b L_8006D3B4
L_8006D388:
    crxor 12, 20, 28
    mfcr r3
    rlwinm r3, r3, 28, 16, 16
    ori r3, r3, 0x4000
    b L_8006D3C4
L_8006D39C:
    crxor 12, 20, 28
    mfcr r3
    rlwinm r3, r3, 28, 16, 16
    b L_8006D3C4
L_8006D3AC:
    li r3, 0x0
    b L_8006D3C8
L_8006D3B4:
    crmove 21, 12
    mfcr r3
    rlwinm r3, r3, 4, 16, 17
    ori r3, r3, 0x2000
L_8006D3C4:
    extsh r3, r3
L_8006D3C8:
    mtcrf 255, r6
    blr
}
#else
/* GQR set-up for the paired-single quantised loads, which scalar C does not use. */
void mathutil_init(void) {
}

static int mathutil_is_inf(f32 x) {
    return x == MATHUTIL_INF || x == -MATHUTIL_INF;
}

/* The class retail's sqrt kernels branch on: FPSCR[FPRF] after frsp of the (single) argument. */
enum {
    MATHUTIL_FP_NAN,
    MATHUTIL_FP_PINF,
    MATHUTIL_FP_NINF,
    MATHUTIL_FP_NONPOS, /* zero, denormal or negative: FPRF C bit, FL or FE */
    MATHUTIL_FP_POS     /* positive normal: the only class that is computed */
};

static u32 mathutil_bits(f32 x) {
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    return v.u;
}

static f32 mathutil_from_bits(u32 bits) {
    union {
        f32 f;
        u32 u;
    } v;

    v.u = bits;
    return v.f;
}

static s32 mathutil_fp_class(f32 x) {
    u32 b = mathutil_bits(x);

    if (((b >> 23) & 0xFF) == 0xFF) {
        if (b & 0x7FFFFF) {
            return MATHUTIL_FP_NAN;
        }
        return (b >> 31) ? MATHUTIL_FP_NINF : MATHUTIL_FP_PINF;
    }
    if (((b >> 23) & 0xFF) == 0 || (b >> 31)) {
        return MATHUTIL_FP_NONPOS;
    }
    return MATHUTIL_FP_POS;
}

/* What float_return_values / _return_zero / _return_inf give: retail's NaN for a NaN, never the input. */
#define MATHUTIL_NAN_RESULT mathutil_from_bits(0x7FFF0000)

static f32 mathutil_sqrt_special(s32 cls) {
    if (cls == MATHUTIL_FP_NAN) {
        return MATHUTIL_NAN_RESULT;
    }
    return cls == MATHUTIL_FP_PINF ? MATHUTIL_INF : 0.0f;
}

static f32 mathutil_rsqrt_special(s32 cls) {
    if (cls == MATHUTIL_FP_NAN) {
        return MATHUTIL_NAN_RESULT;
    }
    return cls == MATHUTIL_FP_PINF ? 0.0f : MATHUTIL_INF;
}

/* sqrt as retail computes it: x * (frsqrte estimate refined by two Newton steps), fzgx_ppc_rsqrt.
 * NaN gives retail's NaN, +inf itself, zero, negative, denormal and -inf give 0. */
f32 lbl_8006D0B4(f32 x) {
    s32 cls = mathutil_fp_class(x);

    if (cls != MATHUTIL_FP_POS) {
        return mathutil_sqrt_special(cls);
    }
    return fzgx_fmuls(fzgx_ppc_rsqrt(x), x);
}

/* 1/sqrt: NaN gives retail's NaN, +inf gives 0, zero, negative, denormal and -inf give +inf. */
f32 lbl_8006D0E8(f32 x) {
    s32 cls = mathutil_fp_class(x);

    if (cls != MATHUTIL_FP_POS) {
        return mathutil_rsqrt_special(cls);
    }
    return fzgx_ppc_rsqrt(x);
}

/* 1/sqrt as the result and sqrt to *sqrt_out. Retail gives +inf the zero input's pair (0, +inf). */
f32 lbl_8006D118(f32 x, f32 *sqrt_out) {
    s32 cls = mathutil_fp_class(x);
    f32 rsqrt;

    if (cls == MATHUTIL_FP_NAN) {
        *sqrt_out = MATHUTIL_NAN_RESULT;
        return MATHUTIL_NAN_RESULT;
    }
    if (cls == MATHUTIL_FP_NINF) {
        *sqrt_out = MATHUTIL_INF;
        return 0.0f;
    }
    if (cls != MATHUTIL_FP_POS) {
        *sqrt_out = 0.0f;
        return MATHUTIL_INF;
    }
    rsqrt = fzgx_ppc_rsqrt(x);
    *sqrt_out = fzgx_fmuls(rsqrt, x);
    return rsqrt;
}

/* Angles are 0x10000 units per turn; lbl_80132820 holds sin over the first quadrant (0x4001
 * entries, 0..0x4000 inclusive). */
f32 lbl_8006D188(s16 angle) {
    u32 a = (u16)angle;
    u32 i = a & 0x3FFF;
    f32 sine;

    if (a & 0x4000) {
        i = 0x4000 - i;
    }
    sine = lbl_80132820[i];
    if (a & 0x8000) {
        sine = -sine;
    }
    return sine;
}

static void mathutil_sin_cos(s16 angle, f32 *sine, f32 *cosine) {
    u32 a = (u16)angle;
    u32 i = a & 0x3FFF;
    f32 s;
    f32 c;

    if (a & 0x4000) {
        i = 0x4000 - i;
    }
    s = lbl_80132820[i];
    c = lbl_80132820[0x4000 - i];
    if (a & 0x8000) {
        s = -s;
    }
    if (((a >> 15) ^ (a >> 14)) & 1) {
        c = -c;
    }
    *sine = s;
    *cosine = c;
}

/* sin and cos of angle to sin_cos[0] and sin_cos[1]. */
void lbl_8006D1B8(s16 angle, f32 *sin_cos) {
    mathutil_sin_cos(angle, &sin_cos[0], &sin_cos[1]);
}

void lbl_8006D1BC(s16 angle, f32 *sine, f32 *cosine) {
    mathutil_sin_cos(angle, sine, cosine);
}

/* tan: lbl_80142840 holds tan over 0..0x4000; the period is half a turn. */
f32 lbl_8006D21C(s16 angle) {
    u32 i = angle & 0x3FFF;

    if (angle & 0x4000) {
        return -__fabsf(lbl_80142840[0x4000 - i]);
    }
    return lbl_80142840[i];
}

/* atan of a ratio in [0, 1), in angle units: lbl_80152860 holds 4096 (slope, offset) pairs
 * indexed by the ratio's top 12 fraction bits, the result rounds to nearest. */
static s32 mathutil_atan_ratio(f32 ratio) {
    union {
        f32 f;
        u32 u;
    } bits;
    u32 shift;
    u32 fixed;
    const f32 *entry;
    f32 angle;

    bits.f = ratio;
    shift = 0x87 - ((bits.u >> 23) & 0xFF);
    fixed = shift >= 32 ? 0 : ((bits.u & 0x7FFFFF) | 0x800000) >> shift;
    entry = &lbl_80152860[(fixed & 0x7FF8) >> 2];
    angle = __fmadds(ratio, entry[0], entry[1]);
    return (s32)__builtin_rintf(angle);
}

/* Angle of (x, y) as in atan2(y, x), in angle units. NaN gives 0; (0, 0) gives 0. */
s32 lbl_8006D24C(f32 y, f32 x) {
    s32 angle;
    s32 signs_differ;
    f32 ax;
    f32 ay;

    if (x != x || y != y) {
        return 0;
    }
    signs_differ = (y < 0.0f) != (x < 0.0f);
    if (mathutil_is_inf(x) && !mathutil_is_inf(y)) {
        /* Retail: -0x8000 when the signs of y and x differ (a zero or denormal y counts as positive), else 0. */
        return signs_differ ? -0x8000 : 0;
    }
    if (mathutil_is_inf(y) && !mathutil_is_inf(x)) {
        /* Retail mirrors the quarter turn when x is negative. */
        return signs_differ ? -0x4000 : 0x4000;
    }
    if (x == 0.0f && y == 0.0f) {
        return 0;
    }
    ax = __fabsf(x);
    ay = __fabsf(y);
    if (ax == ay) {
        angle = 0x2000;
        if (signs_differ) {
            angle |= 0x4000;
        }
        if (y < 0.0f) {
            angle |= 0x8000;
        }
        return (s16)angle;
    }
    if (ax > ay) {
        angle = mathutil_atan_ratio(ay / ax);
    } else {
        angle = 0x4000 - mathutil_atan_ratio(ax / ay);
    }
    if (signs_differ) {
        angle = 0x8000 - angle;
    }
    if (y < 0.0f) {
        angle -= 0x8000;
    }
    return (s16)angle;
}

/* atan in angle units. NaN and 0 give 0. */
s32 lbl_8006D2AC(f32 x) {
    s32 angle;
    f32 ax;

    if (x != x || x == 0.0f) {
        return 0;
    }
    if (mathutil_is_inf(x)) {
        return x < 0.0f ? -0x4000 : 0x4000;
    }
    ax = __fabsf(x);
    if (ax == 1.0f) {
        return x < 0.0f ? -0x2000 : 0x2000;
    }
    if (ax < 1.0f) {
        angle = mathutil_atan_ratio(ax);
    } else {
        angle = 0x4000 - mathutil_atan_ratio(1.0f / ax);
    }
    if (x < 0.0f) {
        angle = -angle;
    }
    return (s16)angle;
}
#endif

/* WARNING: compiler-diff device, not original code: without fp_contract off lbl_8006D3D0 / lbl_8006D46C differ by 11 / 13 instructions (1.0f - x * x fuses to fnmsubs) */
#pragma fp_contract off
s16 lbl_8006D3D0(f32 x) {
    f32 c;

    if (__fabs(x) > 1.0) {
        if (x > 0.0f) {
            return 0x4000;
        }
        return -0x4000;
    }
    c = lbl_8006D0B4(1.0f - FZGX_FMULS(x, x));
    if (c > 1.1920929e-07f) {
        return lbl_8006D2AC(x / c);
    }
    if (x > 0.0f) {
        return 0x4000;
    }
    return -0x4000;
}

s16 lbl_8006D46C(f32 x) {
    s16 angle;
    f32 c;

    if (__fabs(x) > 1.0) {
        if (x > 0.0f) {
            return 0;
        }
        return -0x8000;
    }
    if (__fabs(x) > 1.0) {
        if (x > 0.0f) {
            angle = 0x4000;
        } else {
            angle = -0x4000;
        }
    } else {
        c = lbl_8006D0B4(1.0f - FZGX_FMULS(x, x));
        if (c > 1.1920929e-07f) {
            angle = lbl_8006D2AC(x / c);
        } else if (x > 0.0f) {
            angle = 0x4000;
        } else {
            angle = -0x4000;
        }
    }
    return (0x4000 - angle) & 0xFFFF;
}
#pragma fp_contract reset

#ifdef __MWERKS__
asm void lbl_8006D534(void) {
    nofralloc
    lfs f1, 0x0(r3)
    lfs f2, 0x4(r3)
    lfs f3, 0x8(r3)
    lfs f4, 0x0(r4)
    lfs f5, 0x4(r4)
    lfs f6, 0x8(r4)
    lis r6, 0xe000
    fmuls f8, f1, f1
    fmuls f9, f4, f4
    fmuls f7, f1, f4
    fmadds f8, f2, f2, f8
    fmadds f9, f5, f5, f9
    fmadds f7, f2, f5, f7
    fmadds f8, f3, f3, f8
    fmadds f9, f6, f6, f9
    fmadds f7, f3, f6, f7
    fmuls f1, f8, f9
    mcrfs cr1, 4
    mcrfs cr0, 3
    lfs f2, 0x1a0(r6)
    bso cr1, _sqrt_return_special
    bso _return_zero
    ble cr1, _return_zero
    mflr r5
    bl approx_rsqrt
    mtlr r5
    fmuls f1, f1, f7
    blr
}
#else
/* Cosine of the angle between a and b: dot(a, b) * rsqrt(|a|^2 |b|^2), with lbl_8006D0B4's special
 * cases for that product (0 when it is zero, +inf when it is +inf, NaN for NaN). The three sums of
 * products are fmuls then two fmadds, interleaved as the asm does. */
f32 lbl_8006D534(const void *a, const void *b) {
    const f32 *u = a;
    const f32 *v = b;
    f32 uu = fzgx_fmuls(u[0], u[0]);
    f32 vv = fzgx_fmuls(v[0], v[0]);
    f32 dot = fzgx_fmuls(u[0], v[0]);
    f32 product;
    s32 cls;

    uu = fzgx_fmadds(u[1], u[1], uu);
    vv = fzgx_fmadds(v[1], v[1], vv);
    dot = fzgx_fmadds(u[1], v[1], dot);
    uu = fzgx_fmadds(u[2], u[2], uu);
    vv = fzgx_fmadds(v[2], v[2], vv);
    dot = fzgx_fmadds(u[2], v[2], dot);
    product = fzgx_fmuls(uu, vv);
    cls = mathutil_fp_class(product);
    if (cls != MATHUTIL_FP_POS) {
        return mathutil_sqrt_special(cls);
    }
    return fzgx_fmuls(fzgx_ppc_rsqrt(product), dot);
}
#endif

/* WARNING: compiler-diff device, not original code: without fp_contract off lbl_8006D5A4 differs by 6 instructions (a + t * (b - a) fuses to fmadds) */
#pragma fp_contract off
void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t) {
    out->x = a->x + FZGX_FMULS(t, b->x - a->x);
    out->y = a->y + FZGX_FMULS(t, b->y - a->y);
    out->z = a->z + FZGX_FMULS(t, b->z - a->z);
}
#pragma fp_contract reset

#ifdef __MWERKS__
asm void lbl_8006D5F0(void) {
    nofralloc
    lis r6, 0xe000
    fmr f0, f1
    lfs f6, 0x0(r3)
    lfs f7, 0x4(r3)
    lfs f8, 0x8(r3)
    fmuls f1, f6, f6
    fmadds f1, f7, f7, f1
    fmadds f1, f8, f8, f1
    mcrfs cr1, 4
    mcrfs cr0, 3
    lfs f2, 0x1a0(r6)
    bso cr1, L_8006D654
    bso L_8006D654
    ble cr1, L_8006D654
    mflr r5
    bl approx_rsqrt
    mtlr r5
    fmuls f1, f1, f0
    fmuls f6, f6, f1
    stfs f6, 0x0(r4)
    fmuls f7, f7, f1
    stfs f7, 0x4(r4)
    fmuls f8, f8, f1
    stfs f8, 0x8(r4)
    blr
L_8006D654:
    lfs f6, 0x198(r6)
    stfs f6, 0x0(r4)
    stfs f6, 0x4(r4)
    stfs f6, 0x8(r4)
    blr
}

asm f32 lbl_8006D668(register void *p0) {
    nofralloc
    lis r5, 0xe000
    lfs f6, 0x0(r3)
    lfs f7, 0x4(r3)
    fmuls f1, f6, f6
    lfs f8, 0x8(r3)
    fmadds f1, f7, f7, f1
    fmadds f1, f8, f8, f1
    lfs f2, 0x1a0(r5)
    mcrfs cr1, 4
    mcrfs cr0, 3
    bso cr1, L_8006D6E8
    ble cr1, L_8006D6E8
    bso L_8006D6E8
    fmr f0, f1
    fmuls f4, f2, f1
    fadds f3, f2, f2
    frsqrte f1, f1
    fadds f3, f3, f2
    fmuls f5, f1, f1
    fnmsubs f5, f5, f4, f3
    fmuls f1, f1, f5
    fmuls f5, f1, f1
    fnmsubs f5, f5, f4, f3
    fmuls f1, f1, f5
    fmuls f6, f6, f1
    stfs f6, 0x0(r3)
    fmuls f7, f7, f1
    stfs f7, 0x4(r3)
    fmuls f8, f8, f1
    stfs f8, 0x8(r3)
    fmuls f1, f1, f0
    blr
L_8006D6E8:
    lfs f1, 0x198(r5)
    stfs f1, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f1, 0x8(r3)
    blr
}

asm void lbl_8006D6FC(void) {
    nofralloc
    lis r5, 0xe000
    lfs f6, 0x0(r3)
    lfs f9, 0x0(r4)
    fmuls f12, f6, f6
    lfs f7, 0x4(r3)
    fmuls f13, f9, f9
    lfs f10, 0x4(r4)
    fmuls f0, f6, f9
    lfs f8, 0x8(r3)
    fmadds f12, f7, f7, f12
    lfs f11, 0x8(r4)
    fmadds f13, f10, f10, f13
    fmadds f0, f7, f10, f0
    fmadds f12, f8, f8, f12
    fmadds f13, f11, f11, f13
    fmadds f0, f8, f11, f0
    lfs f2, 0x1a0(r5)
    fmuls f1, f12, f13
    mflr r6
    bl approx_rsqrt
    mtlr r6
    fmuls f1, f1, f0
    blr
}

asm void lbl_8006D758(void) {
    nofralloc
    lis r3, 0xe000
    psq_l f1, 0x1ac(r3), 0, 2
    psq_l f2, 0x1ae(r3), 0, 2
    ps_sub f0, f1, f1
    psq_st f2, 0x0(r3), 0, 0
    psq_st f0, 0x8(r3), 0, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f2, 0x28(r3), 0, 0
    blr
}

asm void lbl_8006D784(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f1, 0x1ac(r4), 0, 2
    psq_l f2, 0x1ae(r4), 0, 2
    ps_sub f0, f1, f1
    psq_st f2, 0x0(r3), 0, 0
    psq_st f0, 0x8(r3), 0, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f2, 0x28(r3), 0, 0
    blr
}

asm void lbl_8006D7B0(void) {
    nofralloc
    lis r3, 0xe000
    psq_l f1, 0x1ac(r3), 0, 2
    psq_l f2, 0x1ae(r3), 0, 2
    ps_sub f0, f1, f1
    psq_st f2, 0x0(r3), 0, 0
    psq_st f0, 0x8(r3), 1, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f0, 0x18(r3), 1, 0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f2, 0x28(r3), 1, 0
    blr
}

asm void lbl_8006D7DC(register void *p0) {
    nofralloc
    lis r4, 0xe000
    psq_l f1, 0x0(r3), 0, 0
    lfs f4, 0x198(r4)
    lfs f3, 0x8(r3)
    ps_merge01 f9, f4, f1
    b L_8006D800
entry lbl_8006D7F4
    lis r4, 0xe000
    lfs f4, 0x198(r4)
    ps_merge00 f9, f4, f2
L_8006D800:
    lfs f7, 0x19c(r4)
    ps_merge00 f8, f4, f1
    ps_merge00 f10, f7, f3
    psq_l f5, 0x1ac(r4), 0, 2
    psq_l f6, 0x1ae(r4), 0, 2
    psq_st f4, 0x20(r4), 0, 0
    psq_st f8, 0x8(r4), 0, 0
    psq_st f9, 0x18(r4), 0, 0
    psq_st f10, 0x28(r4), 0, 0
    psq_st f5, 0x10(r4), 0, 0
    psq_st f6, 0x0(r4), 0, 0
    blr
}

asm void fn_8006D830(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f1, 0x0(r3), 0, 0
    lfs f4, 0x198(r4)
    lfs f3, 0x8(r3)
    ps_merge01 f6, f4, f1
    b L_8006D86C
entry lbl_8006D848
    lis r4, 0xe000
    fmr f3, f1
    lfs f4, 0x198(r4)
    ps_merge00 f1, f1, f1
    ps_merge01 f6, f4, f1
    b L_8006D86C
entry lbl_8006D860
    lis r4, 0xe000
    lfs f4, 0x198(r4)
    ps_merge00 f6, f4, f2
L_8006D86C:
    ps_merge00 f5, f1, f4
    ps_merge00 f7, f3, f4
    psq_st f4, 0x8(r4), 0, 0
    psq_st f4, 0x18(r4), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_st f5, 0x0(r4), 0, 0
    psq_st f6, 0x10(r4), 0, 0
    psq_st f7, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006D890(register s16 angle) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
entry lbl_8006D89C
    lis r4, 0xe000
    fneg f3, f1
    psq_l f4, 0x1ae(r4), 0, 2
    ps_merge11 f6, f4, f4
    ps_merge10 f7, f4, f2
    ps_merge01 f8, f3, f4
    ps_merge10 f9, f4, f1
    ps_merge01 f10, f2, f4
    psq_st f4, 0x0(r4), 0, 0
    psq_st f6, 0x8(r4), 0, 0
    psq_st f8, 0x18(r4), 0, 0
    psq_st f7, 0x10(r4), 0, 0
    psq_st f9, 0x20(r4), 0, 0
    psq_st f10, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006D8D8() {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
entry lbl_8006D8E4
    lis r4, 0xe000
    fneg f3, f1
    psq_l f4, 0x1ac(r4), 0, 2
    ps_merge00 f5, f2, f4
    ps_merge00 f6, f1, f4
    ps_merge00 f8, f4, f4
    ps_merge00 f9, f3, f4
    psq_st f5, 0x0(r4), 0, 0
    psq_st f6, 0x8(r4), 0, 0
    psq_st f4, 0x10(r4), 0, 0
    psq_st f8, 0x18(r4), 0, 0
    psq_st f9, 0x20(r4), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006D91C(register s16 angle) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
    lis r4, 0xe000
    fneg f3, f1
    psq_l f4, 0x1ae(r4), 0, 2
    ps_merge00 f5, f2, f3
    ps_merge11 f6, f4, f4
    ps_merge00 f7, f1, f2
    psq_st f5, 0x0(r4), 0, 0
    psq_st f6, 0x8(r4), 0, 0
    psq_st f7, 0x10(r4), 0, 0
    psq_st f6, 0x18(r4), 0, 0
    psq_st f6, 0x20(r4), 0, 0
    psq_st f4, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006D95C(void) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
    lis r4, 0xe000
    fneg f3, f1
    psq_l f4, 0x1ac(r4), 0, 2
    ps_merge00 f5, f2, f4
    ps_merge00 f6, f3, f4
    psq_st f5, 0x0(r4), 0, 0
    stfs f1, 0x8(r4)
    psq_st f4, 0x10(r4), 0, 0
    psq_st f4, 0x18(r4), 1, 0
    psq_st f6, 0x20(r4), 0, 0
    stfs f2, 0x28(r4)
    blr
}

asm void lbl_8006D998(void) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
    lis r4, 0xe000
    psq_l f4, 0x1ae(r4), 0, 2
    fneg f3, f1
    ps_merge00 f6, f1, f2
    ps_merge00 f5, f2, f3
    ps_merge11 f7, f4, f4
    psq_st f6, 0x10(r4), 0, 0
    psq_st f5, 0x0(r4), 0, 0
    psq_st f7, 0x8(r4), 1, 0
    psq_st f7, 0x18(r4), 1, 0
    psq_st f7, 0x20(r4), 0, 0
    psq_st f4, 0x28(r4), 1, 0
    blr
}

asm void lbl_8006D9D8(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f1, 0x0(r3), 0, 0
    psq_l f3, 0x8(r3), 1, 0
    b L_8006D9F8
entry lbl_8006D9E8
    lis r4, 0xe000
    lfs f4, 0x19c(r4)
    ps_merge00 f1, f1, f2
    ps_merge00 f3, f3, f4
L_8006D9F8:
    psq_l f4, 0x30(r4), 0, 0
    psq_st f4, 0x0(r4), 0, 0
    ps_mul f4, f4, f1
    psq_l f6, 0x40(r4), 0, 0
    psq_st f6, 0x10(r4), 0, 0
    ps_mul f6, f6, f1
    psq_l f8, 0x50(r4), 0, 0
    psq_st f8, 0x20(r4), 0, 0
    ps_mul f8, f8, f1
    psq_l f5, 0x38(r4), 0, 0
    ps_madd f4, f5, f3, f4
    psq_l f7, 0x48(r4), 0, 0
    ps_madd f6, f7, f3, f6
    psq_l f9, 0x58(r4), 0, 0
    ps_madd f8, f9, f3, f8
    ps_sum1 f5, f4, f5, f4
    psq_st f5, 0x8(r4), 0, 0
    ps_sum1 f7, f6, f7, f6
    psq_st f7, 0x18(r4), 0, 0
    ps_sum1 f9, f8, f9, f8
    psq_st f9, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006DA50(void) {
    nofralloc
    lis r3, 0xe000
    mflr r4
    lfs f2, 0x1a0(r3)
    psq_l f6, 0x0(r3), 0, 0
    lfs f7, 0x8(r3)
    ps_mul f12, f6, f6
    psq_l f8, 0x10(r3), 0, 0
    fmuls f13, f7, f7
    lfs f9, 0x18(r3)
    ps_madd f12, f8, f8, f12
    psq_l f10, 0x20(r3), 0, 0
    fmadds f13, f9, f9, f13
    lfs f11, 0x28(r3)
    ps_madd f12, f10, f10, f12
    fmadds f13, f11, f11, f13
    fmr f1, f12
    bl approx_rsqrt
    frsp f1, f1
    ps_merge01 f12, f1, f12
    ps_merge11 f1, f12, f12
    bl approx_rsqrt
    frsp f1, f1
    ps_merge00 f1, f12, f1
    ps_mul f6, f6, f1
    psq_st f6, 0x0(r3), 0, 0
    ps_mul f8, f8, f1
    psq_st f8, 0x10(r3), 0, 0
    ps_mul f10, f10, f1
    psq_st f10, 0x20(r3), 0, 0
    fmr f1, f13
    bl approx_rsqrt
    mtlr r4
    fmuls f7, f7, f1
    stfs f7, 0x8(r3)
    fmuls f9, f9, f1
    stfs f9, 0x18(r3)
    fmuls f11, f11, f1
    stfs f11, 0x28(r3)
    blr
}

asm void lbl_8006DAEC() {
    nofralloc
    lis r3, 0xe000
    lwz r4, 0x94(r3)
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    subi r4, r4, 0x30
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_st f1, 0x8(r4), 0, 0
    psq_st f2, 0x10(r4), 0, 0
    psq_st f3, 0x18(r4), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    stw r4, 0x94(r3)
    blr
}

asm void lbl_8006DB30(void) {
    nofralloc
    lis r3, 0xe000
    lwz r4, 0x94(r3)
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r4), 0, 0
    addi r4, r4, 0x30
    psq_st f0, 0x0(r3), 0, 0
    psq_st f1, 0x8(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f3, 0x18(r3), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    psq_st f5, 0x28(r3), 0, 0
    stw r4, 0x94(r3)
    blr
}

asm void lbl_8006DB74(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r4), 0, 0
    psq_st f0, 0x0(r3), 0, 0
    psq_st f1, 0x8(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f3, 0x18(r3), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    psq_st f5, 0x28(r3), 0, 0
    blr
}

asm void lbl_8006DBAC(register void *p0) {
    nofralloc
    lis r4, 0xe000
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_st f1, 0x8(r4), 0, 0
    psq_st f2, 0x10(r4), 0, 0
    psq_st f3, 0x18(r4), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006DBE4(void) {
    nofralloc
    lis r3, 0xe000
    lwz r4, 0x94(r3)
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r4), 0, 0
    psq_st f0, 0x0(r3), 0, 0
    psq_st f1, 0x8(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f3, 0x18(r3), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    psq_st f5, 0x28(r3), 0, 0
    blr
}

asm void lbl_8006DC20(void) {
    nofralloc
    lis r3, 0xe000
    lwz r4, 0x94(r3)
    addi r4, r4, 0x30
    stw r4, 0x94(r3)
    blr
}

asm u32 lbl_8006DC34(register u32 p0) {
    nofralloc
    lis r4, 0xe000
    psq_l f0, 0x0(r4), 0, 0
    lfs f1, 0x8(r4)
    psq_l f2, 0x10(r4), 0, 0
    lfs f3, 0x18(r4)
    psq_l f4, 0x20(r4), 0, 0
    lfs f5, 0x28(r4)
    psq_st f0, 0x0(r3), 0, 0
    stfs f1, 0x8(r3)
    psq_st f2, 0x10(r3), 0, 0
    stfs f3, 0x18(r3)
    psq_st f4, 0x20(r3), 0, 0
    stfs f5, 0x28(r3)
    blr
}

asm void lbl_8006DC6C(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f0, 0x0(r3), 0, 0
    lfs f1, 0x8(r3)
    psq_l f2, 0x10(r3), 0, 0
    lfs f3, 0x18(r3)
    psq_l f4, 0x20(r3), 0, 0
    lfs f5, 0x28(r3)
    psq_st f0, 0x0(r4), 0, 0
    stfs f1, 0x8(r4)
    psq_st f2, 0x10(r4), 0, 0
    stfs f3, 0x18(r4)
    psq_st f4, 0x20(r4), 0, 0
    stfs f5, 0x28(r4)
    blr
}

asm void lbl_8006DCA4(void) {
    nofralloc
    lis r3, 0xe000
    psq_l f0, 0x30(r3), 0, 0
    psq_l f1, 0x38(r3), 0, 0
    psq_l f2, 0x40(r3), 0, 0
    psq_l f3, 0x48(r3), 0, 0
    psq_l f4, 0x50(r3), 0, 0
    psq_l f5, 0x58(r3), 0, 0
    psq_st f0, 0x0(r3), 0, 0
    psq_st f1, 0x8(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f3, 0x18(r3), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    psq_st f5, 0x28(r3), 0, 0
    blr
}

asm void lbl_8006DCDC(void) {
    nofralloc
    lis r3, 0xe000
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f0, 0x30(r3), 0, 0
    psq_st f1, 0x38(r3), 0, 0
    psq_st f2, 0x40(r3), 0, 0
    psq_st f3, 0x48(r3), 0, 0
    psq_st f4, 0x50(r3), 0, 0
    psq_st f5, 0x58(r3), 0, 0
    blr
}

asm void lbl_8006DD14(void) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_st f1, 0x8(r4), 0, 0
    psq_st f2, 0x10(r4), 0, 0
    psq_st f3, 0x18(r4), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    blr
}

asm void lbl_8006DD48(void) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    lfs f1, 0x8(r3)
    psq_l f2, 0x10(r3), 0, 0
    lfs f3, 0x18(r3)
    psq_l f4, 0x20(r3), 0, 0
    lfs f5, 0x28(r3)
    psq_st f0, 0x0(r4), 0, 0
    stfs f1, 0x8(r4)
    psq_st f2, 0x10(r4), 0, 0
    stfs f3, 0x18(r4)
    psq_st f4, 0x20(r4), 0, 0
    stfs f5, 0x28(r4)
    blr
}

asm void lbl_8006DD7C(void) {
    nofralloc
    lis r3, 0xe000
    stfd f14, 0x98(r3)
    stfd f15, 0xa0(r3)
    stfd f16, 0xa8(r3)
    stfd f17, 0xb0(r3)
    stfd f18, 0xb8(r3)
    stfd f19, 0xc0(r3)
    stfd f20, 0xc8(r3)
    stfd f21, 0xd0(r3)
    stfd f22, 0xd8(r3)
    stfd f23, 0xe0(r3)
    stfd f24, 0xe8(r3)
    psq_st f14, 0xf0(r3), 0, 0
    psq_st f15, 0xf8(r3), 0, 0
    psq_st f16, 0x100(r3), 0, 0
    psq_st f17, 0x108(r3), 0, 0
    psq_st f18, 0x110(r3), 0, 0
    psq_st f19, 0x118(r3), 0, 0
    psq_st f20, 0x120(r3), 0, 0
    psq_st f21, 0x128(r3), 0, 0
    psq_st f22, 0x130(r3), 0, 0
    psq_st f23, 0x138(r3), 0, 0
    psq_st f24, 0x140(r3), 0, 0
    lfs f10, 0x24(r3)
    lfs f7, 0x18(r3)
    fmuls f13, f10, f7
    lfs f2, 0x4(r3)
    lfs f11, 0x28(r3)
    fmuls f14, f2, f11
    lfs f6, 0x14(r3)
    lfs f3, 0x8(r3)
    fmuls f15, f6, f3
    lfs f5, 0x10(r3)
    fmuls f17, f11, f5
    fmuls f23, f5, f2
    lfs f9, 0x20(r3)
    fmuls f18, f3, f9
    fmuls f21, f9, f6
    lfs f1, 0x0(r3)
    fmuls f19, f7, f1
    fmuls f22, f1, f10
    lfs f4, 0xc(r3)
    fmsubs f13, f6, f11, f13
    lfs f8, 0x1c(r3)
    fmsubs f14, f10, f3, f14
    lfs f12, 0x2c(r3)
    fmsubs f15, f2, f7, f15
    fmsubs f17, f7, f9, f17
    fmsubs f18, f11, f1, f18
    fmsubs f19, f3, f5, f19
    fmsubs f21, f5, f10, f21
    fmsubs f22, f9, f2, f22
    fmsubs f23, f1, f6, f23
    fmuls f0, f1, f13
    lfs f1, 0x19c(r3)
    fmuls f16, f4, f13
    fmuls f20, f4, f17
    fmadds f0, f5, f14, f0
    fmuls f24, f4, f21
    fmadds f16, f8, f14, f16
    fmadds f0, f9, f15, f0
    fmadds f20, f8, f18, f20
    fmadds f24, f8, f22, f24
    fdivs f0, f1, f0
    fnmadds f16, f12, f15, f16
    fnmadds f20, f12, f19, f20
    fnmadds f24, f12, f23, f24
    fmuls f1, f13, f0
    stfs f1, 0x0(r3)
    fmuls f2, f14, f0
    stfs f2, 0x4(r3)
    fmuls f3, f15, f0
    stfs f3, 0x8(r3)
    fmuls f4, f16, f0
    stfs f4, 0xc(r3)
    fmuls f5, f17, f0
    stfs f5, 0x10(r3)
    fmuls f6, f18, f0
    stfs f6, 0x14(r3)
    fmuls f7, f19, f0
    stfs f7, 0x18(r3)
    fmuls f8, f20, f0
    stfs f8, 0x1c(r3)
    fmuls f9, f21, f0
    stfs f9, 0x20(r3)
    fmuls f10, f22, f0
    stfs f10, 0x24(r3)
    fmuls f11, f23, f0
    stfs f11, 0x28(r3)
    fmuls f12, f24, f0
    stfs f12, 0x2c(r3)
    psq_l f14, 0xf0(r3), 0, 0
    psq_l f15, 0xf8(r3), 0, 0
    psq_l f16, 0x100(r3), 0, 0
    psq_l f17, 0x108(r3), 0, 0
    psq_l f18, 0x110(r3), 0, 0
    psq_l f19, 0x118(r3), 0, 0
    psq_l f20, 0x120(r3), 0, 0
    psq_l f21, 0x128(r3), 0, 0
    psq_l f22, 0x130(r3), 0, 0
    psq_l f23, 0x138(r3), 0, 0
    psq_l f24, 0x140(r3), 0, 0
    lfd f14, 0x98(r3)
    lfd f15, 0xa0(r3)
    lfd f16, 0xa8(r3)
    lfd f17, 0xb0(r3)
    lfd f18, 0xb8(r3)
    lfd f19, 0xc0(r3)
    lfd f20, 0xc8(r3)
    lfd f21, 0xd0(r3)
    lfd f22, 0xd8(r3)
    lfd f23, 0xe0(r3)
    lfd f24, 0xe8(r3)
    blr
}

asm void lbl_8006DF44(void) {
    nofralloc
    lis r3, 0xe000
    lfs f3, 0xc(r3)
    lfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f2, 0x8(r3)
    fmuls f12, f3, f0
    lfs f7, 0x1c(r3)
    fmuls f13, f3, f1
    lfs f4, 0x10(r3)
    fmuls f0, f3, f2
    lfs f5, 0x14(r3)
    lfs f6, 0x18(r3)
    fmadds f12, f7, f4, f12
    lfs f11, 0x2c(r3)
    lfs f8, 0x20(r3)
    fmadds f13, f7, f5, f13
    lfs f9, 0x24(r3)
    lfs f10, 0x28(r3)
    fmadds f0, f7, f6, f0
    stfs f1, 0x10(r3)
    stfs f2, 0x20(r3)
    fnmadds f12, f11, f8, f12
    stfs f6, 0x24(r3)
    stfs f4, 0x4(r3)
    fnmadds f13, f11, f9, f13
    stfs f8, 0x8(r3)
    stfs f9, 0x18(r3)
    fnmadds f0, f11, f10, f0
    stfs f12, 0xc(r3)
    stfs f13, 0x1c(r3)
    stfs f0, 0x2c(r3)
    blr
}

asm void lbl_8006DFC4(void) {
    nofralloc
    lis r6, 0xe000
    mr r4, r3
    addi r3, r6, 0x0
    addi r5, r6, 0x0
    b L_8006E000
entry lbl_8006DFD8
    lis r6, 0xe000
    addi r4, r6, 0x0
    addi r5, r6, 0x0
    b L_8006E000
entry lbl_8006DFE8
    lis r6, 0xe000
    mr r4, r3
    addi r3, r6, 0x30
    addi r5, r6, 0x0
    b L_8006E000
entry lbl_8006DFFC
    lis r6, 0xe000
L_8006E000:
    psq_l f0, 0x0(r4), 0, 0
    psq_l f11, 0x0(r3), 0, 0
    psq_l f1, 0x8(r4), 0, 0
    psq_l f12, 0x10(r3), 0, 0
    psq_l f2, 0x10(r4), 0, 0
    ps_muls0 f5, f0, f11
    psq_l f13, 0x20(r3), 0, 0
    ps_muls0 f7, f0, f12
    psq_l f3, 0x18(r4), 0, 0
    ps_muls0 f9, f0, f13
    ps_muls0 f6, f1, f11
    psq_l f4, 0x20(r4), 0, 0
    ps_muls0 f8, f1, f12
    ps_muls0 f10, f1, f13
    psq_l f0, 0x28(r4), 0, 0
    ps_madds1 f5, f2, f11, f5
    ps_madds1 f7, f2, f12, f7
    psq_l f1, 0x8(r3), 0, 0
    ps_madds1 f9, f2, f13, f9
    ps_madds1 f6, f3, f11, f6
    psq_l f2, 0x18(r3), 0, 0
    ps_madds1 f8, f3, f12, f8
    ps_madds1 f10, f3, f13, f10
    psq_l f3, 0x28(r3), 0, 0
    ps_madds0 f5, f4, f1, f5
    ps_madds0 f7, f4, f2, f7
    psq_l f11, 0x1ac(r6), 0, 2
    ps_madds0 f9, f4, f3, f9
    ps_madds0 f6, f0, f1, f6
    psq_st f5, 0x0(r5), 0, 0
    ps_madds0 f8, f0, f2, f8
    psq_st f7, 0x10(r5), 0, 0
    ps_madds0 f10, f0, f3, f10
    psq_st f9, 0x20(r5), 0, 0
    ps_madd f6, f11, f1, f6
    ps_madd f8, f11, f2, f8
    psq_st f6, 0x8(r5), 0, 0
    ps_madd f10, f11, f3, f10
    psq_st f8, 0x18(r5), 0, 0
    psq_st f10, 0x28(r5), 0, 0
    blr
}

asm void lbl_8006E0A4(void) {
    nofralloc
    lis r4, 0xe000
    psq_l f1, 0x0(r3), 0, 0
    psq_l f3, 0x8(r3), 1, 0
    b L_8006E0F0
entry lbl_8006E0B4
    lis r4, 0xe000
    ps_merge00 f1, f1, f2
    lfs f0, 0x19c(r4)
    ps_merge00 f3, f3, f0
    b L_8006E0F0
entry lbl_8006E0C8
    lis r4, 0xe000
    lfs f3, 0x8(r3)
    psq_l f1, 0x0(r3), 0, 0
    b L_8006E0E0
entry lbl_8006E0D8
    lis r4, 0xe000
    ps_merge00 f1, f1, f2
L_8006E0E0:
    lfs f0, 0x19c(r4)
    fneg f3, f3
    ps_neg f1, f1
    ps_merge00 f3, f3, f0
L_8006E0F0:
    psq_l f4, 0x0(r4), 0, 0
    psq_l f6, 0x10(r4), 0, 0
    psq_l f8, 0x20(r4), 0, 0
    ps_mul f4, f4, f1
    psq_l f5, 0x8(r4), 0, 0
    ps_mul f6, f6, f1
    psq_l f7, 0x18(r4), 0, 0
    ps_mul f8, f8, f1
    psq_l f9, 0x28(r4), 0, 0
    ps_madd f4, f5, f3, f4
    ps_madd f6, f7, f3, f6
    ps_madd f8, f9, f3, f8
    ps_sum0 f4, f4, f4, f4
    stfs f4, 0xc(r4)
    ps_sum0 f6, f6, f6, f6
    stfs f6, 0x1c(r4)
    ps_sum0 f8, f8, f8, f8
    stfs f8, 0x2c(r4)
    blr
}

asm void lbl_8006E13C(void) {
    nofralloc
    psq_l f1, 0x0(r3), 0, 0
    lis r4, 0xe000
    lfs f3, 0x8(r3)
    b L_8006E164
entry lbl_8006E14C
    lis r4, 0xe000
    fmr f3, f1
    ps_merge00 f1, f1, f1
    b L_8006E164
entry lbl_8006E15C
    lis r4, 0xe000
    ps_merge00 f1, f1, f2
L_8006E164:
    psq_l f0, 0x0(r4), 0, 0
    lfs f4, 0x8(r4)
    psq_l f5, 0x10(r4), 0, 0
    ps_mul f0, f0, f1
    lfs f6, 0x18(r4)
    fmuls f4, f4, f3
    psq_l f7, 0x20(r4), 0, 0
    lfs f8, 0x28(r4)
    ps_mul f5, f5, f1
    psq_st f0, 0x0(r4), 0, 0
    fmuls f6, f6, f3
    stfs f4, 0x8(r4)
    psq_st f5, 0x10(r4), 0, 0
    ps_mul f7, f7, f1
    stfs f6, 0x18(r4)
    psq_st f7, 0x20(r4), 0, 0
    fmuls f8, f8, f3
    stfs f8, 0x28(r4)
    blr
}

asm void lbl_8006E1B0(register void *p0, register void *p1) {
    nofralloc
    lis r5, 0xe000
    psq_l f1, 0x0(r3), 0, 0
    psq_l f3, 0x8(r3), 1, 0
    b L_8006E204
entry lbl_8006E1C0
    lis r5, 0xe000
    lfs f3, 0x8(r3)
    lfs f0, 0x198(r5)
    psq_l f1, 0x0(r3), 0, 0
    ps_merge00 f3, f3, f0
    b L_8006E204
entry lbl_8006E1D8
    lis r5, 0xe000
    ps_merge00 f1, f1, f2
    lfs f0, 0x19c(r5)
    mr r4, r3
    ps_merge00 f3, f3, f0
    b L_8006E204
entry lbl_8006E1F0
    lis r5, 0xe000
    ps_merge00 f1, f1, f2
    lfs f0, 0x198(r5)
    mr r4, r3
entry fn_8006E200
    ps_merge00 f3, f3, f0
L_8006E204:
    psq_l f4, 0x0(r5), 0, 0
    psq_l f6, 0x10(r5), 0, 0
    ps_mul f4, f4, f1
    psq_l f8, 0x20(r5), 0, 0
    ps_mul f6, f6, f1
    psq_l f5, 0x8(r5), 0, 0
    ps_mul f8, f8, f1
    psq_l f7, 0x18(r5), 0, 0
    ps_madd f4, f5, f3, f4
    psq_l f9, 0x28(r5), 0, 0
    ps_madd f6, f7, f3, f6
    ps_madd f8, f9, f3, f8
    ps_sum0 f4, f4, f4, f4
    stfs f4, 0x0(r4)
    ps_sum0 f6, f6, f6, f6
    stfs f6, 0x4(r4)
    ps_sum0 f8, f8, f8, f8
    stfs f8, 0x8(r4)
    blr
}

asm void fn_8006E250(void) {
    nofralloc
    lfs f1, 0x0(r3)
    lfs f2, 0x4(r3)
    lfs f3, 0x8(r3)
    b L_8006E270
    ps_merge00 f1, f1, f1
    ps_merge00 f2, f2, f2
    ps_merge00 f3, f3, f3
    mr r4, r3
L_8006E270:
    lis r5, 0xe000
    crclr eq
    lfs f10, 0xc(r5)
    lfs f11, 0x1c(r5)
    lfs f12, 0x2c(r5)
    fsubs f1, f1, f10
    fsubs f2, f2, f11
    fsubs f3, f3, f12
    b fn_8006E2D8
entry fn_8006E294
    lis r5, 0xe000
    mr r4, r3
    crset eq
    lfs f1, 0xc(r5)
    lfs f2, 0x1c(r5)
    lfs f3, 0x2c(r5)
    b fn_8006E2D8
entry fn_8006E2B0
    lfs f1, 0x0(r3)
    lfs f2, 0x4(r3)
    lfs f3, 0x8(r3)
    b lbl_8006E2D0
entry lbl_8006E2C0
    ps_merge00 f1, f1, f1
    ps_merge00 f2, f2, f2
    ps_merge00 f3, f3, f3
    mr r4, r3
entry lbl_8006E2D0
    lis r5, 0xe000
    crclr eq
entry fn_8006E2D8
    psq_l f4, 0x0(r5), 0, 0
    lfs f5, 0x8(r5)
    ps_mul f4, f4, f1
    psq_l f6, 0x10(r5), 0, 0
    fmuls f5, f5, f1
    lfs f7, 0x18(r5)
    ps_madd f4, f6, f2, f4
    psq_l f8, 0x20(r5), 0, 0
    fmadds f5, f7, f2, f5
    lfs f9, 0x28(r5)
    beq L_8006E310
    ps_madd f4, f8, f3, f4
    fmadds f5, f9, f3, f5
    b L_8006E318
L_8006E310:
    ps_nmadd f4, f8, f3, f4
    fnmadds f5, f9, f3, f5
L_8006E318:
    psq_st f4, 0x0(r4), 0, 0
    stfs f5, 0x8(r4)
    blr
}

asm void mathutil_mtxA_rotate_x(register s16 p0) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
    lis r4, 0xe000
    ps_merge00 f0, f2, f1
    psq_l f3, 0x4(r4), 0, 0
    psq_l f4, 0x14(r4), 0, 0
    psq_l f5, 0x24(r4), 0, 0
    ps_mul f6, f3, f0
    ps_mul f7, f4, f0
    ps_mul f8, f5, f0
    fneg f1, f1
    ps_sum0 f6, f6, f6, f6
    ps_sum0 f7, f7, f7, f7
    ps_sum0 f8, f8, f8, f8
    ps_merge00 f0, f1, f2
    stfs f6, 0x4(r4)
    ps_mul f6, f3, f0
    stfs f7, 0x14(r4)
    ps_mul f7, f4, f0
    stfs f8, 0x24(r4)
    ps_mul f8, f5, f0
    ps_sum0 f6, f6, f6, f6
    stfs f6, 0x8(r4)
    ps_sum0 f7, f7, f7, f7
    stfs f7, 0x18(r4)
    ps_sum0 f8, f8, f8, f8
    stfs f8, 0x28(r4)
    blr
}

asm void mathutil_mtxA_rotate_y(register s16 angle) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
    lis r4, 0xe000
    ps_merge00 f0, f1, f2
    lfs f3, 0x0(r4)
    lfs f6, 0x8(r4)
    lfs f4, 0x10(r4)
    lfs f7, 0x18(r4)
    lfs f5, 0x20(r4)
    lfs f8, 0x28(r4)
    ps_merge00 f3, f3, f6
    ps_merge00 f4, f4, f7
    ps_merge00 f5, f5, f8
    ps_mul f6, f3, f0
    ps_mul f7, f4, f0
    ps_mul f8, f5, f0
    fneg f1, f1
    ps_sum0 f6, f6, f6, f6
    ps_sum0 f7, f7, f7, f7
    ps_sum0 f8, f8, f8, f8
    ps_merge00 f0, f2, f1
    stfs f6, 0x8(r4)
    ps_mul f6, f3, f0
    stfs f7, 0x18(r4)
    ps_mul f7, f4, f0
    stfs f8, 0x28(r4)
    ps_mul f8, f5, f0
    ps_sum0 f6, f6, f6, f6
    stfs f6, 0x0(r4)
    ps_sum0 f7, f7, f7, f7
    stfs f7, 0x10(r4)
    ps_sum0 f8, f8, f8, f8
    stfs f8, 0x20(r4)
    blr
}

asm void mathutil_mtxA_rotate_z(void) {
    nofralloc
    mflr r4
    bl lbl_8006D1C4
    mtlr r4
entry mathutil_mtxA_rotate_z_s_c
    lis r4, 0xe000
    ps_merge00 f0, f2, f1
    psq_l f3, 0x0(r4), 0, 0
    psq_l f4, 0x10(r4), 0, 0
    psq_l f5, 0x20(r4), 0, 0
    ps_mul f6, f3, f0
    ps_mul f7, f4, f0
    ps_mul f8, f5, f0
    fneg f1, f1
    ps_sum0 f6, f6, f6, f6
    ps_sum0 f7, f7, f7, f7
    ps_sum0 f8, f8, f8, f8
    ps_merge00 f0, f1, f2
    stfs f6, 0x0(r4)
    ps_mul f6, f3, f0
    stfs f7, 0x10(r4)
    ps_mul f7, f4, f0
    stfs f8, 0x20(r4)
    ps_mul f8, f5, f0
    ps_sum0 f6, f6, f6, f6
    stfs f6, 0x4(r4)
    ps_sum0 f7, f7, f7, f7
    stfs f7, 0x14(r4)
    ps_sum0 f8, f8, f8, f8
    stfs f8, 0x24(r4)
    blr
}

asm void mathutil_mtxA_from_quat(register void *p0) {
    nofralloc
    lis r4, 0xe000
    lfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f5, 0x19c(r4)
    lfs f2, 0x8(r3)
    fsubs f4, f5, f5
    lfs f3, 0xc(r3)
    fadds f6, f5, f5
    stfs f4, 0xc(r4)
    stfs f4, 0x1c(r4)
    stfs f4, 0x2c(r4)
    fmuls f9, f0, f0
    fmuls f7, f1, f1
    fmuls f8, f2, f2
    fmadds f9, f2, f2, f9
    fmadds f7, f0, f0, f7
    fmadds f8, f1, f1, f8
    fnmsubs f9, f9, f6, f5
    stfs f9, 0x14(r4)
    fnmsubs f7, f7, f6, f5
    stfs f7, 0x28(r4)
    fnmsubs f8, f8, f6, f5
    stfs f8, 0x0(r4)
    fadds f6, f0, f0
    fadds f4, f1, f1
    fadds f5, f2, f2
    fmuls f6, f3, f6
    fmuls f7, f3, f4
    fmuls f8, f3, f5
    fmsubs f9, f1, f5, f6
    stfs f9, 0x18(r4)
    fmadds f10, f1, f5, f6
    stfs f10, 0x24(r4)
    fmsubs f11, f0, f5, f7
    stfs f11, 0x20(r4)
    fmadds f12, f0, f5, f7
    stfs f12, 0x8(r4)
    fmsubs f13, f0, f4, f8
    stfs f13, 0x4(r4)
    fmadds f2, f0, f4, f8
    stfs f2, 0x10(r4)
    blr
}

asm void mathutil_quat_mult(void) {
    nofralloc
    lfs f4, 0x0(r4)
    lfs f5, 0x4(r4)
    lfs f6, 0x8(r4)
    lfs f7, 0xc(r4)
    lfs f8, 0x0(r5)
    lfs f9, 0x4(r5)
    lfs f10, 0x8(r5)
    lfs f11, 0xc(r5)
    fmul f0, f6, f9
    fmul f1, f4, f10
    fmul f2, f5, f8
    fmul f3, f6, f10
    fmsubs f0, f5, f10, f0
    fmsubs f1, f6, f8, f1
    fmsubs f2, f4, f9, f2
    fmadds f3, f5, f9, f3
    fmadds f0, f4, f11, f0
    fmadds f1, f5, f11, f1
    fmadds f2, f6, f11, f2
    fmadds f3, f4, f8, f3
    fmadds f0, f7, f8, f0
    fmadds f1, f7, f9, f1
    fmadds f2, f7, f10, f2
    fmsubs f3, f7, f11, f3
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
    stfs f3, 0xc(r3)
    blr
}

asm void func_80008378(void) {
    nofralloc
    ps_merge00 f0, f0, f1
    ps_merge00 f1, f2, f3
    b L_8006E5C8
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
L_8006E5C8:
    lis r5, 0xe000
    ps_mul f2, f0, f0
    ps_madd f2, f1, f1, f2
    ps_sum0 f2, f2, f2, f2
    lfs f4, 0x198(r5)
    fcmpu cr0, f2, f4
    blt L_8006E5F0
    ps_merge00 f2, f2, f2
    ps_mul f0, f0, f2
    ps_mul f1, f1, f2
L_8006E5F0:
    psq_st f0, 0x0(r3), 0, 0
    psq_st f1, 0x8(r3), 0, 0
    blr
}
#else
static void mathutil_row(f32 *row, f32 m0, f32 m1, f32 m2, f32 m3) {
    row[0] = m0;
    row[1] = m1;
    row[2] = m2;
    row[3] = m3;
}

static void mathutil_mtx_copy(MathutilRow *dst, MathutilRow *src) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

/* The 3x3 rotation part only; the translation column of dst is kept. */
static void mathutil_mtx_copy_rot(MathutilRow *dst, MathutilRow *src) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

static void mathutil_mtx_identity(MathutilRow *m) {
    mathutil_row(m[0], 1.0f, 0.0f, 0.0f, 0.0f);
    mathutil_row(m[1], 0.0f, 1.0f, 0.0f, 0.0f);
    mathutil_row(m[2], 0.0f, 0.0f, 1.0f, 0.0f);
}

/* dst = l * r (3x4 matrices with an implicit last row 0 0 0 1); dst may be l or r. Each element is
 * l[i][0] * r[0][j] (fmuls), then l[i][1] * r[1][j] and l[i][2] * r[2][j] fused in (ps_madds), and
 * for the translation column the last row's 1 times l[i][3] fused in (ps_madd with the (0, 1) pair);
 * the rotation columns get a multiply by 0 of l[i][2] there, which only matters for signed zeros
 * and non-finite values. */
static void mathutil_mtx_mult(MathutilRow *l, MathutilRow *r, MathutilRow *dst) {
    f32 out[3][4];
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            f32 t = fzgx_fmuls(r[0][j], l[i][0]);

            t = fzgx_fmadds(r[1][j], l[i][1], t);
            t = fzgx_fmadds(r[2][j], l[i][2], t);
            if (j == 3) {
                t = fzgx_fmadds(1.0f, l[i][3], t);
            } else if (j == 2) {
                t = fzgx_fmadds(0.0f, l[i][2], t);
            }
            out[i][j] = t;
        }
    }
    mathutil_mtx_copy(dst, out);
}

/* out = v * length / |v|, built as retail does: the squared length (fmuls, fmadds, fmadds), the
 * rsqrt of it times length, then each component times that. out = 0 when |v|^2 is not a positive
 * normal number (NaN, infinity, zero, denormal). */
void lbl_8006D5F0(const void *v, void *out, f32 length) {
    const f32 *src = v;
    f32 *dst = out;
    f32 x = src[0];
    f32 y = src[1];
    f32 z = src[2];
    f32 sq = fzgx_fmuls(x, x);
    f32 scale;

    sq = fzgx_fmadds(y, y, sq);
    sq = fzgx_fmadds(z, z, sq);
    if (mathutil_fp_class(sq) != MATHUTIL_FP_POS) {
        dst[0] = 0.0f;
        dst[1] = 0.0f;
        dst[2] = 0.0f;
        return;
    }
    scale = fzgx_fmuls(fzgx_ppc_rsqrt(sq), length);
    dst[0] = fzgx_fmuls(x, scale);
    dst[1] = fzgx_fmuls(y, scale);
    dst[2] = fzgx_fmuls(z, scale);
}

/* Normalises v in place and returns its former length (v = 0 and 0 when |v|^2 is not a
 * positive normal number); the length is rsqrt * |v|^2. */
f32 lbl_8006D668(void *v) {
    f32 *vec = v;
    f32 x = vec[0];
    f32 y = vec[1];
    f32 z = vec[2];
    f32 sq = fzgx_fmuls(x, x);
    f32 rsqrt;

    sq = fzgx_fmadds(y, y, sq);
    sq = fzgx_fmadds(z, z, sq);
    if (mathutil_fp_class(sq) != MATHUTIL_FP_POS) {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        return 0.0f;
    }
    rsqrt = fzgx_ppc_rsqrt(sq);
    vec[0] = fzgx_fmuls(x, rsqrt);
    vec[1] = fzgx_fmuls(y, rsqrt);
    vec[2] = fzgx_fmuls(z, rsqrt);
    return fzgx_fmuls(rsqrt, sq);
}

/* lbl_8006D534 without the special cases. */
f32 lbl_8006D6FC(const void *a, const void *b) {
    const f32 *u = a;
    const f32 *v = b;
    f32 uu = fzgx_fmuls(u[0], u[0]);
    f32 vv = fzgx_fmuls(v[0], v[0]);
    f32 dot = fzgx_fmuls(u[0], v[0]);

    uu = fzgx_fmadds(u[1], u[1], uu);
    vv = fzgx_fmadds(v[1], v[1], vv);
    dot = fzgx_fmadds(u[1], v[1], dot);
    uu = fzgx_fmadds(u[2], u[2], uu);
    vv = fzgx_fmadds(v[2], v[2], vv);
    dot = fzgx_fmadds(u[2], v[2], dot);
    return fzgx_fmuls(fzgx_ppc_rsqrt(fzgx_fmuls(uu, vv)), dot);
}

/* Matrix A = identity. */
void lbl_8006D758(void) {
    mathutil_mtx_identity(mathutilData->mtxA);
}

/* Returns mtx, as the asm leaves it in r3 (some callers read it). */
void *lbl_8006D784(void *mtx) {
    mathutil_mtx_identity(mtx);
    return mtx;
}

/* Rotation part of matrix A = identity, translation kept. */
void lbl_8006D7B0(void) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a[i][j] = i == j ? 1.0f : 0.0f;
        }
    }
}

/* Matrix A = translation by (x, y, z). */
void lbl_8006D7F4(f32 x, f32 y, f32 z) {
    MathutilRow *a = mathutilData->mtxA;

    mathutil_row(a[0], 1.0f, 0.0f, 0.0f, x);
    mathutil_row(a[1], 0.0f, 1.0f, 0.0f, y);
    mathutil_row(a[2], 0.0f, 0.0f, 1.0f, z);
}

void lbl_8006D7DC(const void *translation) {
    const f32 *t = translation;

    lbl_8006D7F4(t[0], t[1], t[2]);
}

/* Matrix A = scale by (x, y, z). */
void lbl_8006D860(f32 x, f32 y, f32 z) {
    MathutilRow *a = mathutilData->mtxA;

    mathutil_row(a[0], x, 0.0f, 0.0f, 0.0f);
    mathutil_row(a[1], 0.0f, y, 0.0f, 0.0f);
    mathutil_row(a[2], 0.0f, 0.0f, z, 0.0f);
}

void fn_8006D830(const void *scale) {
    const f32 *s = scale;

    lbl_8006D860(s[0], s[1], s[2]);
}

void lbl_8006D848(f32 scale) {
    lbl_8006D860(scale, scale, scale);
}

/* Matrix A = rotation about X, from a sine and cosine. */
void lbl_8006D89C(f32 sine, f32 cosine) {
    MathutilRow *a = mathutilData->mtxA;

    mathutil_row(a[0], 1.0f, 0.0f, 0.0f, 0.0f);
    mathutil_row(a[1], 0.0f, cosine, -sine, 0.0f);
    mathutil_row(a[2], 0.0f, sine, cosine, 0.0f);
}

void lbl_8006D890(s16 angle) {
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    lbl_8006D89C(sine, cosine);
}

/* Matrix A = rotation about Y, from a sine and cosine. */
void lbl_8006D8E4(f32 sine, f32 cosine) {
    MathutilRow *a = mathutilData->mtxA;

    mathutil_row(a[0], cosine, 0.0f, sine, 0.0f);
    mathutil_row(a[1], 0.0f, 1.0f, 0.0f, 0.0f);
    mathutil_row(a[2], -sine, 0.0f, cosine, 0.0f);
}

void lbl_8006D8D8(s16 angle) {
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    lbl_8006D8E4(sine, cosine);
}

/* Matrix A = rotation about Z. */
void lbl_8006D91C(s16 angle) {
    MathutilRow *a = mathutilData->mtxA;
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    mathutil_row(a[0], cosine, -sine, 0.0f, 0.0f);
    mathutil_row(a[1], sine, cosine, 0.0f, 0.0f);
    mathutil_row(a[2], 0.0f, 0.0f, 1.0f, 0.0f);
}

/* Rotation part of matrix A = rotation about Y, translation kept. */
void lbl_8006D95C(s16 angle) {
    MathutilRow *a = mathutilData->mtxA;
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    a[0][0] = cosine;
    a[0][1] = 0.0f;
    a[0][2] = sine;
    a[1][0] = 0.0f;
    a[1][1] = 1.0f;
    a[1][2] = 0.0f;
    a[2][0] = -sine;
    a[2][1] = 0.0f;
    a[2][2] = cosine;
}

/* Rotation part of matrix A = rotation about Z, translation kept. */
void lbl_8006D998(s16 angle) {
    MathutilRow *a = mathutilData->mtxA;
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    a[0][0] = cosine;
    a[0][1] = -sine;
    a[0][2] = 0.0f;
    a[1][0] = sine;
    a[1][1] = cosine;
    a[1][2] = 0.0f;
    a[2][0] = 0.0f;
    a[2][1] = 0.0f;
    a[2][2] = 1.0f;
}

/* Matrix A = matrix B * translation by (x, y, z). */
void lbl_8006D9E8(f32 x, f32 y, f32 z) {
    MathutilRow *a = mathutilData->mtxA;
    MathutilRow *b = mathutilData->mtxB;
    s32 i;

    for (i = 0; i < 3; i++) {
        a[i][0] = b[i][0];
        a[i][1] = b[i][1];
        a[i][2] = b[i][2];
        a[i][3] = mathutil_row_dot4(b[i], x, y, z, 1.0f);
    }
}

void lbl_8006D9D8(const void *translation) {
    const f32 *t = translation;

    lbl_8006D9E8(t[0], t[1], t[2]);
}

/* Normalises the three basis columns of matrix A: each column's squared length is a fmuls and two
 * fmadds, the factor is the Newton-refined rsqrt of it. */
void lbl_8006DA50(void) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;
    s32 j;

    for (j = 0; j < 3; j++) {
        f32 sq = fzgx_fmuls(a[0][j], a[0][j]);
        f32 rsqrt;

        sq = fzgx_fmadds(a[1][j], a[1][j], sq);
        sq = fzgx_fmadds(a[2][j], a[2][j], sq);
        rsqrt = fzgx_ppc_rsqrt(sq);
        for (i = 0; i < 3; i++) {
            a[i][j] = fzgx_fmuls(a[i][j], rsqrt);
        }
    }
}

uptr mathutil_stack_top_ptr;

static MathutilRow *mathutil_stack_top(void) {
    return (MathutilRow *)mathutil_stack_top_ptr;
}

static void mathutil_set_stack_top(MathutilRow *top) {
    mathutil_stack_top_ptr = (uptr)top;
}

/* Pushes matrix A on the matrix stack. */
void lbl_8006DAEC(void) {
    MathutilRow *top = mathutil_stack_top() - 3;

    mathutil_mtx_copy(top, mathutilData->mtxA);
    mathutil_set_stack_top(top);
}

/* Pops the matrix stack into matrix A. */
void lbl_8006DB30(void) {
    MathutilRow *top = mathutil_stack_top();

    mathutil_mtx_copy(mathutilData->mtxA, top);
    mathutil_set_stack_top(top + 3);
}

/* dst = matrix A. */
void *lbl_8006DB74(void *dst) {
    mathutil_mtx_copy(dst, mathutilData->mtxA);
    return dst;
}

/* Matrix A = src. */
void lbl_8006DBAC(void *src) {
    mathutil_mtx_copy(mathutilData->mtxA, src);
}

/* Matrix A = the top of the matrix stack, which stays. */
void lbl_8006DBE4(void) {
    mathutil_mtx_copy(mathutilData->mtxA, mathutil_stack_top());
}

/* Drops the top of the matrix stack. */
void lbl_8006DC20(void) {
    mathutil_set_stack_top(mathutil_stack_top() + 3);
}

/* Rotation part of dst = that of matrix A. */
void *lbl_8006DC34(void *dst) {
    mathutil_mtx_copy_rot(dst, mathutilData->mtxA);
    return dst;
}

/* Rotation part of matrix A = that of src. */
void *lbl_8006DC6C(void *src) {
    mathutil_mtx_copy_rot(mathutilData->mtxA, src);
    return src;
}

/* Matrix A = matrix B. */
void lbl_8006DCA4(void) {
    mathutil_mtx_copy(mathutilData->mtxA, mathutilData->mtxB);
}

/* Matrix B = matrix A. */
void lbl_8006DCDC(void) {
    mathutil_mtx_copy(mathutilData->mtxB, mathutilData->mtxA);
}

void *lbl_8006DD14(void *src, void *dst) {
    mathutil_mtx_copy(dst, src);
    return src;
}

/* Rotation part only. */
void *lbl_8006DD48(void *src, void *dst) {
    mathutil_mtx_copy_rot(dst, src);
    return src;
}

/* c = a * b - c * d with the second product rounded first (fmuls, then fmsubs), as the asm does. */
#define MATHUTIL_CROSS(a, b, c, d) fzgx_fmsubs((a), (b), fzgx_fmuls((c), (d)))

/* Matrix A = its inverse (general 3x4: adjugate over determinant). */
void lbl_8006DD7C(void) {
    MathutilRow *a = mathutilData->mtxA;
    f32 c00 = MATHUTIL_CROSS(a[1][1], a[2][2], a[2][1], a[1][2]);
    f32 c01 = MATHUTIL_CROSS(a[2][1], a[0][2], a[0][1], a[2][2]);
    f32 c02 = MATHUTIL_CROSS(a[0][1], a[1][2], a[1][1], a[0][2]);
    f32 c10 = MATHUTIL_CROSS(a[1][2], a[2][0], a[2][2], a[1][0]);
    f32 c11 = MATHUTIL_CROSS(a[2][2], a[0][0], a[0][2], a[2][0]);
    f32 c12 = MATHUTIL_CROSS(a[0][2], a[1][0], a[1][2], a[0][0]);
    f32 c20 = MATHUTIL_CROSS(a[1][0], a[2][1], a[2][0], a[1][1]);
    f32 c21 = MATHUTIL_CROSS(a[2][0], a[0][1], a[0][0], a[2][1]);
    f32 c22 = MATHUTIL_CROSS(a[0][0], a[1][1], a[1][0], a[0][1]);
    f32 det = fzgx_fmuls(a[0][0], c00);
    f32 t0 = fzgx_fmuls(a[0][3], c00);
    f32 t1 = fzgx_fmuls(a[0][3], c10);
    f32 t2 = fzgx_fmuls(a[0][3], c20);
    f32 inv_det;

    det = fzgx_fmadds(a[1][0], c01, det);
    t0 = fzgx_fmadds(a[1][3], c01, t0);
    det = fzgx_fmadds(a[2][0], c02, det);
    t1 = fzgx_fmadds(a[1][3], c11, t1);
    t2 = fzgx_fmadds(a[1][3], c21, t2);
    inv_det = 1.0f / det;
    t0 = fzgx_fnmadds(a[2][3], c02, t0);
    t1 = fzgx_fnmadds(a[2][3], c12, t1);
    t2 = fzgx_fnmadds(a[2][3], c22, t2);

    mathutil_row(a[0], fzgx_fmuls(c00, inv_det), fzgx_fmuls(c01, inv_det), fzgx_fmuls(c02, inv_det),
                 fzgx_fmuls(t0, inv_det));
    mathutil_row(a[1], fzgx_fmuls(c10, inv_det), fzgx_fmuls(c11, inv_det), fzgx_fmuls(c12, inv_det),
                 fzgx_fmuls(t1, inv_det));
    mathutil_row(a[2], fzgx_fmuls(c20, inv_det), fzgx_fmuls(c21, inv_det), fzgx_fmuls(c22, inv_det),
                 fzgx_fmuls(t2, inv_det));
}

/* Matrix A = its inverse as a rigid transform: transposed rotation, translation -R^T t, each
 * component fmuls, fmadds, then the fused negated add of the last term. */
void lbl_8006DF44(void) {
    MathutilRow *a = mathutilData->mtxA;
    f32 r[3][3];
    f32 t[3];
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        t[i] = a[i][3];
        for (j = 0; j < 3; j++) {
            r[i][j] = a[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        f32 tr;

        for (j = 0; j < 3; j++) {
            a[i][j] = r[j][i];
        }
        tr = fzgx_fmuls(t[0], r[0][i]);
        tr = fzgx_fmadds(t[1], r[1][i], tr);
        a[i][3] = fzgx_fnmadds(t[2], r[2][i], tr);
    }
}

/* Matrix A = matrix A * mtx; returns matrix A, as the asm leaves it in r3. */
void *lbl_8006DFC4(void *mtx) {
    mathutil_mtx_mult(mathutilData->mtxA, mtx, mathutilData->mtxA);
    return mathutilData->mtxA;
}

/* Matrix A = mtx * matrix A. */
void lbl_8006DFD8(void *mtx) {
    mathutil_mtx_mult(mtx, mathutilData->mtxA, mathutilData->mtxA);
}

/* Matrix A = matrix B * mtx. */
void lbl_8006DFE8(void *mtx) {
    mathutil_mtx_mult(mathutilData->mtxB, mtx, mathutilData->mtxA);
}

/* dst = l * r. */
void lbl_8006DFFC(void *l, void *r, void *dst) {
    mathutil_mtx_mult(l, r, dst);
}

/* Matrix A = matrix A * translation by (x, y, z). */
void lbl_8006E0B4(f32 x, f32 y, f32 z) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;

    for (i = 0; i < 3; i++) {
        a[i][3] = mathutil_row_dot4(a[i], x, y, z, 1.0f);
    }
}

void lbl_8006E0A4(const void *translation) {
    const f32 *t = translation;

#ifndef __MWERKS__
    if (t == NULL) {  /* host only: a part lookup that found no entry (fn_1_14DD68 / fn_1_14DDF4); retail reads low memory here, the neutral translation is none */
        return;
    }
#endif
    lbl_8006E0B4(t[0], t[1], t[2]);
}

/* Matrix A = matrix A * translation by -(x, y, z). */
void lbl_8006E0D8(f32 x, f32 y, f32 z) {
    lbl_8006E0B4(-x, -y, -z);
}

void lbl_8006E0C8(void *vector) {
    const f32 *t = vector;

    lbl_8006E0B4(-t[0], -t[1], -t[2]);
}

/* Matrix A = matrix A * scale by (x, y, z). */
void lbl_8006E15C(f32 x, f32 y, f32 z) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;

    for (i = 0; i < 3; i++) {
        a[i][0] *= x;
        a[i][1] *= y;
        a[i][2] *= z;
    }
}

void lbl_8006E13C(const void *scale) {
    const f32 *s = scale;

    lbl_8006E15C(s[0], s[1], s[2]);
}

void lbl_8006E14C(f32 scale) {
    lbl_8006E15C(scale, scale, scale);
}

/* dst = matrix A * (x, y, z, w): w 1 transforms a point, w 0 a direction. */
static void mathutil_mtxA_transform(f32 x, f32 y, f32 z, f32 w, f32 *dst) {
    MathutilRow *a = mathutilData->mtxA;
    f32 out[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i] = mathutil_row_dot4(a[i], x, y, z, w);
    }
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}

/* dst = matrix A * the point src. */
void lbl_8006E1B0(const void *src, void *dst) {
    const f32 *v = src;

    mathutil_mtxA_transform(v[0], v[1], v[2], 1.0f, dst);
}

/* dst = matrix A * the direction src (no translation). */
void lbl_8006E1C0(const void *src, void *dst) {
    const f32 *v = src;

    mathutil_mtxA_transform(v[0], v[1], v[2], 0.0f, dst);
}

void lbl_8006E1D8(void *dst, f32 x, f32 y, f32 z) {
    mathutil_mtxA_transform(x, y, z, 1.0f, dst);
}

/* Returns dst, as the asm leaves it in r3. */
void *lbl_8006E1F0(void *dst, f32 x, f32 y, f32 z) {
    mathutil_mtxA_transform(x, y, z, 0.0f, dst);
    return dst;
}

/* dst = transpose(rotation of matrix A) * (x, y, z), its inverse rotation when A is rigid: fmuls,
 * then the y and z products fused in. */
static void mathutil_mtxA_inverse_rotate(f32 x, f32 y, f32 z, f32 *dst) {
    MathutilRow *a = mathutilData->mtxA;
    f32 out[3];
    s32 j;

    for (j = 0; j < 3; j++) {
        out[j] = fzgx_fmuls(a[0][j], x);
        out[j] = fzgx_fmadds(a[1][j], y, out[j]);
        out[j] = fzgx_fmadds(a[2][j], z, out[j]);
    }
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}

/* dst = the point src brought back through rigid matrix A: R^T (src - t). */
void fn_8006E250(const void *src, void *dst) {
    MathutilRow *a = mathutilData->mtxA;
    const f32 *v = src;

    mathutil_mtxA_inverse_rotate(v[0] - a[0][3], v[1] - a[1][3], v[2] - a[2][3], dst);
}

/* dst = the translation of rigid matrix A's inverse: -R^T t. */
void fn_8006E294(void *dst) {
    MathutilRow *a = mathutilData->mtxA;
    f32 *out = dst;

    mathutil_mtxA_inverse_rotate(a[0][3], a[1][3], a[2][3], out);
    out[0] = -out[0];
    out[1] = -out[1];
    out[2] = -out[2];
}

/* dst = the direction src brought back through rigid matrix A: R^T src. */
void fn_8006E2B0(const void *src, void *dst) {
    const f32 *v = src;

    mathutil_mtxA_inverse_rotate(v[0], v[1], v[2], dst);
}

void lbl_8006E2C0(void *dst, f32 x, f32 y, f32 z) {
    mathutil_mtxA_inverse_rotate(x, y, z, dst);
}

/* Matrix A = matrix A * rotation about X by angle. Each element is the sum of two rounded products
 * (ps_mul, ps_sum0). */
void mathutil_mtxA_rotate_x_s_c(f32 sine, f32 cosine) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 y = a[i][1];
        f32 z = a[i][2];

        a[i][1] = fzgx_fadds(fzgx_fmuls(y, cosine), fzgx_fmuls(z, sine));
        a[i][2] = fzgx_fadds(fzgx_fmuls(y, -sine), fzgx_fmuls(z, cosine));
    }
}

void mathutil_mtxA_rotate_x(s16 angle) {
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    mathutil_mtxA_rotate_x_s_c(sine, cosine);
}

/* Matrix A = matrix A * rotation about Y by angle. */
void mathutil_mtxA_rotate_y(s16 angle) {
    MathutilRow *a = mathutilData->mtxA;
    f32 sine;
    f32 cosine;
    s32 i;

    mathutil_sin_cos(angle, &sine, &cosine);
    for (i = 0; i < 3; i++) {
        f32 x = a[i][0];
        f32 z = a[i][2];

        a[i][2] = fzgx_fadds(fzgx_fmuls(x, sine), fzgx_fmuls(z, cosine));
        a[i][0] = fzgx_fadds(fzgx_fmuls(x, cosine), fzgx_fmuls(z, -sine));
    }
}

/* Matrix A = matrix A * rotation about Z, from a sine and cosine. */
void mathutil_mtxA_rotate_z_s_c(f32 sine, f32 cosine) {
    MathutilRow *a = mathutilData->mtxA;
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 x = a[i][0];
        f32 y = a[i][1];

        a[i][0] = fzgx_fadds(fzgx_fmuls(x, cosine), fzgx_fmuls(y, sine));
        a[i][1] = fzgx_fadds(fzgx_fmuls(x, -sine), fzgx_fmuls(y, cosine));
    }
}

void mathutil_mtxA_rotate_z(s16 angle) {
    f32 sine;
    f32 cosine;

    mathutil_sin_cos(angle, &sine, &cosine);
    mathutil_mtxA_rotate_z_s_c(sine, cosine);
}

/* Matrix A = rotation of the unit quaternion (x, y, z, w), no translation. Diagonal: 1 - 2 * (sum of
 * two squares, the second fused in); off-diagonal: a product of w and the doubled axis rounded, then
 * the sum or difference of the other pair fused onto it. */
void mathutil_mtxA_from_quat(const void *quat) {
    MathutilRow *a = mathutilData->mtxA;
    const f32 *q = quat;
    f32 x = q[0];
    f32 y = q[1];
    f32 z = q[2];
    f32 w = q[3];
    f32 zx = fzgx_fmadds(z, z, fzgx_fmuls(x, x));
    f32 xy = fzgx_fmadds(x, x, fzgx_fmuls(y, y));
    f32 yz = fzgx_fmadds(y, y, fzgx_fmuls(z, z));
    f32 x2 = x + x;
    f32 y2 = y + y;
    f32 z2 = z + z;
    f32 wx = fzgx_fmuls(w, x2);
    f32 wy = fzgx_fmuls(w, y2);
    f32 wz = fzgx_fmuls(w, z2);

    a[0][3] = 0.0f;
    a[1][3] = 0.0f;
    a[2][3] = 0.0f;
    a[1][1] = fzgx_fnmsubs(zx, 2.0f, 1.0f);
    a[2][2] = fzgx_fnmsubs(xy, 2.0f, 1.0f);
    a[0][0] = fzgx_fnmsubs(yz, 2.0f, 1.0f);
    a[1][2] = fzgx_fmsubs(y, z2, wx);
    a[2][1] = fzgx_fmadds(y, z2, wx);
    a[2][0] = fzgx_fmsubs(x, z2, wy);
    a[0][2] = fzgx_fmadds(x, z2, wy);
    a[0][1] = fzgx_fmsubs(x, y2, wz);
    a[1][0] = fzgx_fmadds(x, y2, wz);
}

/* dst = a * b (Hamilton product, (x, y, z, w) order); dst may be a or b. Retail's first four products
 * are double-precision multiplies (exact for two singles) that the first fmsubs/fmadds of each
 * component fuses onto, so the first term of x, y, z and w rounds once from an exact difference
 * (fzgx_fmsubs_widep, whose products no contraction touches); the other terms follow as single-precision fused multiply-adds. */
void mathutil_quat_mult(void *dst, const void *a, const void *b) {
    const f32 *p = a;
    const f32 *q = b;
    f32 *out = dst;
    f32 x = fzgx_fmsubs_widep(p[1], q[2], FZGX_DMUL((f64)p[2], (f64)q[1]));
    f32 y = fzgx_fmsubs_widep(p[2], q[0], FZGX_DMUL((f64)p[0], (f64)q[2]));
    f32 z = fzgx_fmsubs_widep(p[0], q[1], FZGX_DMUL((f64)p[1], (f64)q[0]));
    f32 w = fzgx_fmadds_widep(p[1], q[1], FZGX_DMUL((f64)p[2], (f64)q[2]));

    x = fzgx_fmadds(p[0], q[3], x);
    y = fzgx_fmadds(p[1], q[3], y);
    z = fzgx_fmadds(p[2], q[3], z);
    w = fzgx_fmadds(p[0], q[0], w);
    x = fzgx_fmadds(p[3], q[0], x);
    y = fzgx_fmadds(p[3], q[1], y);
    z = fzgx_fmadds(p[3], q[2], z);
    w = fzgx_fmsubs(p[3], q[3], w);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

/* dst = (x, y, z, w) * (x^2 + y^2 + z^2 + w^2). Retail takes the four values in f0-f3, an entry no
 * C caller reaches (no caller exists); here they are ordinary arguments. The sum is
 * (z^2 + x^2) + (w^2 + y^2): a product rounded, the second fused onto it, the two pairs added. */
void func_80008378(void *dst, f32 x, f32 y, f32 z, f32 w) {
    f32 *out = dst;
    f32 sq = fzgx_fadds(fzgx_fmadds(z, z, fzgx_fmuls(x, x)), fzgx_fmadds(w, w, fzgx_fmuls(y, y)));

    if (!(sq < 0.0f)) {
        x = fzgx_fmuls(x, sq);
        y = fzgx_fmuls(y, sq);
        z = fzgx_fmuls(z, sq);
        w = fzgx_fmuls(w, sq);
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
#endif

void fn_8006E5FC(f32 *arg0) {
    f32 q[4];
    u32 order[3];
    f32 t;
    f32 s;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    order[0] = lbl_80094E10[0];
    order[1] = lbl_80094E10[1];
    order[2] = lbl_80094E10[2];
    t = lbl_801A6D00[0][0] + lbl_801A6D00[1][1] + lbl_801A6D00[2][2];

    if (t > lbl_801A73D4) {
        s = lbl_8006D0B4(lbl_801A73D8 + t);
        f = lbl_801A73DC / s;
        arg0[3] = lbl_801A73DC * s;
        arg0[0] = f * (lbl_801A6D00[2][1] - lbl_801A6D00[1][2]);
        arg0[1] = f * (lbl_801A6D00[0][2] - lbl_801A6D00[2][0]);
        arg0[2] = f * (lbl_801A6D00[1][0] - lbl_801A6D00[0][1]);
    } else {
        i = 0;
        if (lbl_801A6D00[1][1] > lbl_801A6D00[0][0]) {
            i = 1;
        }
        if (lbl_801A6D00[2][2] > lbl_801A6D00[i][i]) {
            i = 2;
        }
        j = order[i];
        k = order[j];
        s = lbl_8006D0B4(lbl_801A73D8 + (lbl_801A6D00[i][i] - (lbl_801A6D00[j][j] + lbl_801A6D00[k][k])));
        q[i] = lbl_801A73DC * s;
        if (lbl_801A73D4 != s) {
            s = lbl_801A73DC / s;
        }
        q[3] = s * (lbl_801A6D00[k][j] - lbl_801A6D00[j][k]);
        q[j] = s * (lbl_801A6D00[j][i] + lbl_801A6D00[i][j]);
        q[k] = s * (lbl_801A6D00[k][i] + lbl_801A6D00[i][k]);
        arg0[0] = q[0];
        arg0[1] = q[1];
        arg0[2] = q[2];
        arg0[3] = q[3];
    }
}

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006E7E4 differs by 14 instructions; x/y/z locals for the squared length give 8 */
#pragma opt_common_subs off
void fn_8006E7E4(Vec4 *arg0, Vec3 *arg1, s32 arg2) {
    f32 length_squared = arg1->x * arg1->x;
    f32 scale;

    FZGX_MADD_EQ(length_squared, arg1->y, arg1->y);
    FZGX_MADD_EQ(length_squared, arg1->z, arg1->z);

    if (length_squared < lbl_801A73D0) {
        arg0->x = lbl_801A73D4;
        arg0->y = lbl_801A73D4;
        arg0->z = lbl_801A73D4;
        arg0->w = lbl_801A73D8;
    } else {
        s16 a = arg2;
        f32 s = lbl_8006D188(a >> 1);
        scale = lbl_8006D0E8(length_squared);
        scale *= s;
        arg0->x = arg1->x * scale;
        arg0->y = arg1->y * scale;
        arg0->z = arg1->z * scale;
        arg0->w = lbl_8006D188((s16)(a >> 1) + 0x4000);
    }
}
#pragma opt_common_subs reset

/* WARNING: compiler-diff device, not original code: without fp_contract off fn_8006E978 / fn_8006EB4C differ by 48 / 39 instructions (products fuse to fmadds) */
#pragma fp_contract off
void fn_8006E8DC(Vec4 *arg0) {
    f32 scale = lbl_801A73D4;
    f32 length_squared = FZGX_FMULS(arg0->x, arg0->x) + FZGX_FMULS(arg0->y, arg0->y) + FZGX_FMULS(arg0->z, arg0->z) + FZGX_FMULS(arg0->w, arg0->w);

    if (length_squared > scale) {
        scale = lbl_8006D0E8(length_squared);
    } else {
        scale = lbl_801A73D8;
    }

    arg0->x = arg0->x * scale;
    arg0->y = arg0->y * scale;
    arg0->z = arg0->z * scale;
    arg0->w = arg0->w * scale;
}

void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2) {
    f32 cx;
    f32 cy;
    f32 cz;
    f32 dot;
    f32 ax;
    f32 ay;
    f32 az;
    f32 n;
    f32 s;

    dot = FZGX_FMULS(arg1->x, arg2->x) + FZGX_FMULS(arg1->y, arg2->y) + FZGX_FMULS(arg1->z, arg2->z);
    if (dot > lbl_801A73E0) {
        arg0[2] = lbl_801A73D4;
        arg0[1] = lbl_801A73D4;
        arg0[0] = lbl_801A73D4;
        arg0[3] = lbl_801A73D8;
    } else if (dot < lbl_801A73E4) {
        ay = arg1->x;
        az = -arg1->y;
        ax = lbl_801A73D4;
        if (lbl_8006D0B4(FZGX_FMULS(arg1->x, arg1->x) + FZGX_FMULS(az, az)) < lbl_801A73E8) {
            ax = -arg1->z;
            ay = lbl_801A73D4;
            az = arg1->x;
        }
        n = lbl_8006D0E8(FZGX_FMULS(ax, ax) + FZGX_FMULS(ay, ay) + FZGX_FMULS(az, az));
        ax = ax * n;
        ay = ay * n;
        az = az * n;
        arg0[0] = ax;
        arg0[1] = ay;
        arg0[2] = az;
        arg0[3] = lbl_801A73D4;
    } else {
        cx = FZGX_FMULS(arg1->y, arg2->z) - FZGX_FMULS(arg1->z, arg2->y);
        cy = FZGX_FMULS(arg1->z, arg2->x) - FZGX_FMULS(arg1->x, arg2->z);
        cz = FZGX_FMULS(arg1->x, arg2->y) - FZGX_FMULS(arg1->y, arg2->x);
        n = lbl_8006D0E8(FZGX_FMULS(cx, cx) + FZGX_FMULS(cy, cy) + FZGX_FMULS(cz, cz));
        cx = cx * n;
        cy = cy * n;
        cz = cz * n;
        s = lbl_8006D0B4(lbl_801A73DC * (lbl_801A73D8 - dot));
        cx = cx * s;
        cy = cy * s;
        cz = cz * s;
        arg0[0] = cx;
        arg0[1] = cy;
        arg0[2] = cz;
        arg0[3] = lbl_8006D0B4(lbl_801A73DC * (lbl_801A73D8 + dot));
    }
}

void fn_8006EB4C(Vec4 *arg0, const Vec4 *arg1, const Vec4 *arg2, f32 arg3) {
    f32 bx;
    f32 by;
    f32 bz;
    f32 bw;
    f32 dot;
    f32 w0;
    f32 w1;
    f32 ang;
    f32 s;

    bx = arg2->x;
    dot = FZGX_FMULS(arg1->w, (bw = arg2->w)) + (FZGX_FMULS(arg1->z, (bz = arg2->z)) + (FZGX_FMULS(arg1->x, bx) + FZGX_FMULS(arg1->y, (by = arg2->y))));
    if (dot < lbl_801A73D4) {
        dot = -dot;
        bx = -bx;
        by = -by;
        bz = -bz;
        bw = -bw;
    }
    if (lbl_801A73D8 - dot > lbl_801A73E8) {
        ang = fn_80088538(dot);
        s = fn_800883E8(ang);
        w0 = lbl_801A73D8 - arg3;
        w0 = fn_800883E8(w0 * ang) / s;
        w1 = fn_800883E8(arg3 * ang) / s;
    } else {
        w0 = lbl_801A73D8 - arg3;
        w1 = arg3;
    }
    arg0->x = FZGX_FMULS(w0, arg1->x) + FZGX_FMULS(w1, bx);
    arg0->y = FZGX_FMULS(w0, arg1->y) + FZGX_FMULS(w1, by);
    arg0->z = FZGX_FMULS(w0, arg1->z) + FZGX_FMULS(w1, bz);
    arg0->w = FZGX_FMULS(w0, arg1->w) + FZGX_FMULS(w1, bw);
}
#pragma fp_contract reset

void fn_8006ED0C(Vec3 *arg0, Vec3 *arg1, s16 *arg2) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sum;

    dx = arg0->x - arg1->x;
    dz = arg0->z - arg1->z;
    dy = arg1->y - arg0->y;
    sum = dx * dx;
    FZGX_MADD_EQ(sum, dz, dz);
    arg2[0] = lbl_8006D24C(dy, lbl_8006D0B4(sum));
    arg2[1] = lbl_8006D24C(dx, dz);
    arg2[2] = 0;
}

void fn_8006EDBC(Vec3 *arg0, Vec3 *arg1, s16 *arg2, s16 *arg3) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    dist = dx * dx;
    FZGX_MADD_EQ(dist, dz, dz);
    *arg2 = lbl_8006D24C(dy, lbl_8006D0B4(dist));
    *arg3 = lbl_8006D24C(dx, dz);
}

void fn_8006EE70(const Vec3 *input, s16 *output) {
    s16 *dst;
    f32 x;
    f32 y;
    f32 z;
    f32 sum;

    dst = output;
    x = -input->x;
    y = input->y;
    z = -input->z;
    sum = x * x;
    FZGX_MADD_EQ(sum, z, z);
    dst[0] = lbl_8006D24C(y, lbl_8006D0B4(sum));
    dst[1] = lbl_8006D24C(x, z);
    dst[2] = 0;
}

void fn_8006EF10(void *arg0, s16 *arg1, s16 *arg2) {
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_sum;

    temp_f31 = -(*(f32 *)((u8 *)(arg0)));
    temp_f30 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f29 = -(*(f32 *)((u8 *)(arg0) + 8));
    temp_sum = temp_f31 * temp_f31;
    FZGX_MADD_EQ(temp_sum, temp_f29, temp_f29);
    (*arg1) = lbl_8006D24C(temp_f30, (lbl_8006D0B4(temp_sum)));
    (*arg2) = lbl_8006D24C(temp_f31, temp_f29);
}

f32 fn_8006EFB4(s16 *arg0, f32 arg1, f32 *arg2) {
    f32 *pool;
    f32 z;
    f32 y;
    f32 x;
    f32 v;

    lbl_8006D8D8(arg0[1]);
    mathutil_mtxA_rotate_x(arg0[0]);
    pool = (f32 *)LC_BASE;
    v = -arg1;
    x = pool[2];
    x *= v;
    y = pool[6];
    y *= v;
    z = pool[10];
    z *= v;
    arg2[0] = x;
    arg2[1] = y;
    arg2[2] = z;
    return y;
}

void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    distance = dx * dx;
    FZGX_MADD_EQ(distance, dz, dz);
    distance = lbl_8006D0B4(distance);
    angle_x = lbl_8006D24C(dy, distance);
    angle_y = lbl_8006D24C(dx, dz);
    lbl_8006D91C(-arg2);
    mathutil_mtxA_rotate_x(-angle_x);
    mathutil_mtxA_rotate_y(-angle_y);
    lbl_8006E0C8(arg0);
}

void fn_8006F120(Vec3 *arg0, Vec3 *arg1) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    distance = dx * dx;
    FZGX_MADD_EQ(distance, dz, dz);
    distance = lbl_8006D0B4(distance);
    angle_x = lbl_8006D24C(dy, distance);
    angle_y = lbl_8006D24C(dx, dz);
    lbl_8006D890(-angle_x);
    mathutil_mtxA_rotate_y(-angle_y);
    lbl_8006E0C8(arg0);
}

static inline void mathutil_cross3(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 bz = b->z;
    f32 by = b->y;
    f32 x;
    f32 y;
    f32 z;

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

/* WARNING: compiler-diff device, not original code: without opt_propagation off fn_8006F1F0 differs by 20 instructions */
#pragma opt_propagation off
void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2) {
    Vec3 w;
    Vec3 u;
    Vec3 v;
    Mat34 *p;

    v.x = arg0->x - arg2->x;
    v.y = arg0->y - arg2->y;
    v.z = arg0->z - arg2->z;
    if (lbl_801A73F0 == lbl_8006D668(&v)) {
        lbl_8006D7DC(arg0);
        return;
    }
    mathutil_cross3(arg1, &v, &w);
    if (lbl_801A73F0 == lbl_8006D668(&w)) {
        lbl_8006D7DC(arg0);
        return;
    }
    mathutil_cross3(&v, &w, &u);
    if (lbl_801A73F0 == lbl_8006D668(&u)) {
        lbl_8006D7DC(arg0);
        return;
    }
    p = (Mat34 *)lbl_801A6D00;
    p->unk_0 = w.x;
    p->unk_4 = u.x;
    p->unk_8 = v.x;
    p->unk_C = arg0->x;
    p->unk_10 = w.y;
    p->unk_14 = u.y;
    p->unk_18 = v.y;
    p->unk_1C = arg0->y;
    p->unk_20 = w.z;
    p->unk_24 = u.z;
    p->unk_28 = v.z;
    p->unk_2C = arg0->z;
    lbl_8006DF44();
}
#pragma opt_propagation reset

u16 fn_8006F394(void) {
    /* Preserve the three stack stores observed in retail, including unused y. */
    /* WARNING: compiler-diff device, not original code: volatile keeps the three stack stores of v that retail performs (v is never read); plain Vec3 drops them (13 instructions differ), also when the call reads v.x / v.z (13, 14) */
    volatile Vec3 v;
    f32 a, b, c;
    f32 scale = lbl_801A73F4;
    a = *(f32 *)(LC_BASE + 8);
    c = *(f32 *)(LC_BASE + 0x28);
    b = *(f32 *)(LC_BASE + 0x18);
    a *= scale;
    c *= scale;
    b *= scale;
    v.x = a;
    v.y = b;
    v.z = c;
    return lbl_8006D24C(a, c);
}

/* WARNING: compiler-diff device, not original code: without opt_propagation off fn_8006F3E4 differs by 3 instructions (one stfs of vec scheduled later); reordering the pos/dir stores, folding the loads or a scale local give 16 / 8 / 6 */
#pragma opt_propagation off
void fn_8006F3E4(s16 *arg0, s16 *arg1, s16 *arg2) {
    f32 sum;
    f32 mz;
    f32 my;
    f32 mx;
    VecPair vec;
    f32 z;
    f32 x;

    lbl_8006DAEC();

    vec.pos.x = lbl_801A73F0;
    vec.pos.y = lbl_801A73F4;
    vec.pos.z = lbl_801A73F0;

    mx = *(f32 *)(LC_BASE + 0x08);
    my = *(f32 *)(LC_BASE + 0x18);
    mz = *(f32 *)(LC_BASE + 0x28);

    vec.dir.x = mx * lbl_801A73F8;
    vec.dir.y = my * lbl_801A73F8;
    vec.dir.z = mz * lbl_801A73F8;

    lbl_8006E1C0(&vec, &vec);

    x = vec.dir.x;
    z = vec.dir.z;
    sum = x * x;
    FZGX_MADD_EQ(sum, z, z);
    *arg1 = lbl_8006D24C(vec.dir.y, lbl_8006D0B4(sum));
    *arg0 = lbl_8006D24C(vec.dir.x, (vec.dir.z)) + -32768;

    lbl_8006D8D8(*arg0);
    mathutil_mtxA_rotate_x(*arg1);

    fn_8006E2B0(&vec, &vec);
    *arg2 = -lbl_8006D24C(vec.pos.x, vec.pos.y);

    lbl_8006DB30();
}
#pragma opt_propagation reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006F4E0 differs by 27 instructions */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: without opt_dead_assignments off fn_8006F4E0 differs by 10 instructions (the 0.0f/1.0f literal family, see MWCC_IDIOMS dead ends) */
#pragma opt_dead_assignments off
void fn_8006F4E0(s16 *arg0) {
    DirUp v;
    lbl_8006DAEC();
    v.up.x = lbl_801A73F0;
    v.up.y = lbl_801A73F4;
    v.up.z = lbl_801A73F0;
    {
        f32 a, b, c;
        f32 scale = lbl_801A73F8;
        a = *(f32 *)(LC_BASE + 0x08) * scale;
        b = *(f32 *)(LC_BASE + 0x18) * scale;
        c = *(f32 *)(LC_BASE + 0x28) * scale;
        v.dir.x = a;
        v.dir.y = b;
        v.dir.z = c;
    }
    lbl_8006E1C0(&v.up, &v.up);
    {
        f32 z;
        f32 x;
        f32 magnitude;
        x = v.dir.x;
        z = v.dir.z;
        magnitude = x * x;
        FZGX_MADD_EQ(magnitude, z, z);
        arg0[0] = lbl_8006D24C(v.dir.y, lbl_8006D0B4(magnitude));
    }
    arg0[1] = lbl_8006D24C(v.dir.x, v.dir.z) - 0x8000;
    lbl_8006D8D8(arg0[1]);
    mathutil_mtxA_rotate_x(arg0[0]);
    fn_8006E2B0(&v.up, &v.up);
    arg0[2] = -lbl_8006D24C(v.up.x, v.up.y);
    lbl_8006DB30();
}
#pragma opt_dead_assignments reset
#pragma opt_common_subs reset

/* WARNING: compiler-diff device, not original code: without opt_dead_assignments off fn_8006F5C4 differs by 9 instructions (0.0f/1.0f literal family) */
#pragma opt_dead_assignments off
void fn_8006F5C4(s16 *arg0, s16 *arg1, s16 *arg2) {
    Vec3 vec0;
    Vec3 vec1;

    lbl_8006DAEC();

    vec0.y = lbl_801A73F0;
    vec0.x = lbl_801A73F4;
    vec0.z = lbl_801A73F0;
    vec1.x = lbl_801A73F0;
    vec1.y = lbl_801A73F4;
    vec1.z = lbl_801A73F0;

    lbl_8006E1C0(&vec0, &vec0);
    lbl_8006E1C0(&vec1, &vec1);

    *arg0 = lbl_8006D24C(vec0.y, vec0.x);
    {
        f32 y;
        f32 x;
        f32 magnitude;

        y = vec0.y;
        x = vec0.x;
        magnitude = y * y;
        FZGX_MADD_EQ(magnitude, x, x);
        *arg1 = -lbl_8006D24C(vec0.z, lbl_8006D0B4(magnitude));
    }

    lbl_8006D91C(*arg0);
    mathutil_mtxA_rotate_y(*arg1);

    fn_8006E2B0(&vec1, &vec1);
    *arg2 = lbl_8006D24C(vec1.z, vec1.y);

    lbl_8006DB30();
}
#pragma opt_dead_assignments reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006F6A8 differs by 12 instructions; the x/y magnitude block of fn_8006F5C4 is codegen-neutral but does not remove it (9) */
#pragma opt_common_subs off
void fn_8006F6A8(EulerAngles *self) {
    Vec3 vec_b;
    Vec3 vec_a;
    f32 zero;
    f32 one;
    f32 sum;

    lbl_8006DAEC();

    zero = lbl_801A73F0;
    one = lbl_801A73F4;

    vec_a.y = zero;
    vec_a.x = one;
    vec_a.z = zero;
    vec_b.x = zero;
    vec_b.y = one;
    vec_b.z = zero;

    lbl_8006E1C0(&vec_a, &vec_a);
    lbl_8006E1C0(&vec_b, &vec_b);

    self->angle_z = lbl_8006D24C(vec_a.y, vec_a.x);
    sum = vec_a.y;
    sum = sum * vec_a.y;
    self->angle_x = -lbl_8006D24C(vec_a.z, lbl_8006D0B4(FZGX_ADD_MUL(sum, vec_a.x, vec_a.x)));

    lbl_8006D91C(self->angle_z);
    mathutil_mtxA_rotate_y(self->angle_x);
    fn_8006E2B0(&vec_b, &vec_b);
    self->angle_y = lbl_8006D24C(vec_b.z, vec_b.y);

    lbl_8006DB30();
}
#pragma opt_common_subs reset

f32 fn_8006F774(f32 arg0, f32 arg1) {
    lbl_801A6618 = (arg0 * lbl_801A73FC);
    lbl_801A661C = (arg1 * lbl_801A73FC);
    return (arg0 * lbl_801A73FC);
}

void fn_8006F78C(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value0;
    f32 value1;
    f32 value2;
    f32 factor;

    lbl_8006E1B0(arg0, arg1);
    value2 = arg1->z;
    if (__fabsf(value2) > lbl_801A7400) {
        factor = lbl_801A661C / (value2 * arg2);
        value0 = FZGX_FMULS(-arg1->x, factor);
        arg1->x = lbl_801A6618 + value0;
        value1 = FZGX_FMULS(arg1->y, factor);
        arg1->y = lbl_801A661C + value1;
    } else {
        arg1->x = lbl_801A7408;
        arg1->y = lbl_801A7408;
    }
}

void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value0;
    f32 value1;
    f32 value2;
    f32 factor;
    f32 cur0;
    f32 cur1;

    lbl_8006E1B0(arg0, arg1);
    value2 = arg1->z;
    if (__fabsf(value2) > lbl_801A7400) {
        factor = lbl_801A661C / (value2 * arg2);
        value0 = FZGX_FMULS(-arg1->x, factor);
        arg1->x = lbl_801A6618 + value0;
        value1 = FZGX_FMULS(arg1->y, factor);
        arg1->y = lbl_801A661C + value1;
        cur0 = arg1->x;
        if (cur0 < lbl_801A740C * lbl_801A6618 && cur0 > lbl_801A73F0) {
            cur1 = arg1->y;
            if (cur1 < lbl_801A740C * lbl_801A661C && cur1 > lbl_801A73F0) {
                return;
            }
        }
    }
    arg1->x = lbl_801A7408;
    arg1->y = lbl_801A7408;
}

void fn_8006F900(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value8;
    f32 factor;

    lbl_8006E1B0(arg0, arg1);
    value8 = arg1->z;
    if (__fabsf(value8) > lbl_801A7400) {
        factor = lbl_801A73F8 / (value8 * arg2);
        arg1->x = factor * (arg1->x * (lbl_801A740C * lbl_801A661C / (lbl_801A740C * lbl_801A6618)));
        arg1->y = arg1->y * factor;
    } else {
        arg1->x = lbl_801A7408;
        arg1->y = lbl_801A7408;
    }
}

void fn_8006F9A4(f32 arg0, uptr arg1, uptr arg2, uptr arg3) {
    Vec4 loc_28;
    Vec4 loc_18;
    Vec4 loc_8;

    lbl_8006DBAC((void *)arg1);
    fn_8006E5FC((f32 *)&loc_28);
    lbl_8006DBAC((void *)arg2);
    fn_8006E5FC((f32 *)&loc_18);
    fn_8006EB4C(&loc_8, &loc_28, &loc_18, arg0);
    mathutil_mtxA_from_quat(&loc_8);
#ifdef __MWERKS__
    lbl_8006DC34(arg3);
#else
    lbl_8006DC34((void *)arg3);
#endif
}

static inline void mathutil_cross4(Vec4 *a, Vec4 *b, Vec4 *out) {
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 bz = b->z;
    f32 by = b->y;
    f32 x;
    f32 y;
    f32 z;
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

void fn_8006FA24(f32 arg0, Vec4 *arg1, Vec4 *arg2, Vec4 *arg3) {
    lbl_8006D5A4((Vec3 *)&arg1[0], (Vec3 *)&arg2[0], (Vec3 *)&arg3[0], arg0);
    lbl_8006D5A4((Vec3 *)&arg1[1], (Vec3 *)&arg2[1], (Vec3 *)&arg3[1], arg0);
    mathutil_cross4(&arg3[0], &arg3[1], &arg3[2]);
    mathutil_cross4(&arg3[2], &arg3[0], &arg3[1]);
    lbl_8006D668(&arg3[0]);
    lbl_8006D668(&arg3[1]);
    lbl_8006D668(&arg3[2]);
}

void fn_8006FB20(f32 arg0, uptr arg1) {
    Vec4 *const p = (Vec4 *)lbl_801A6D00;

    lbl_8006D5A4((Vec3 *)&p[0], (Vec3 *)arg1, (Vec3 *)&p[0], arg0);
    lbl_8006D5A4((Vec3 *)&p[1], (Vec3 *)(arg1 + 16), (Vec3 *)&p[1], arg0);
    mathutil_cross4(&p[0], &p[1], &p[2]);
    mathutil_cross4(&p[2], &p[0], &p[1]);
    lbl_8006D668(&p[0]);
    lbl_8006D668(&p[1]);
    lbl_8006D668(&p[2]);
}

#ifdef __MWERKS__
asm void fn_8006FC1C(void) {
    nofralloc
    lbz r6, 0x0(r3)
    lbz r7, 0x0(r4)
    mr r5, r3
    cmpw r6, r7
    li r3, 0x0
    bnelr
L_8006FC34:
    lbzu r6, 0x1(r5)
    lbzu r7, 0x1(r4)
    cmpw r6, r7
    cmpwi cr1, r6, 0x0
    cmpwi cr5, r7, 0x0
    bnelr
    bne cr1, L_8006FC34
    bne cr5, L_8006FC34
    li r3, 0x1
    blr
}

asm void fn_8006FC5C(void) {
    nofralloc
    cmpwi r5, 0x0
    mr r6, r3
    li r3, 0x0
    beqlr
    lbz r7, 0x0(r6)
    lbz r8, 0x0(r4)
    cmpw cr1, r7, r8
    subic. r5, r5, 0x1
    bnelr cr1
    beq L_8006FCAC
L_8006FC84:
    lbzu r7, 0x1(r6)
    lbzu r8, 0x1(r4)
    subic. r5, r5, 0x1
    cmpw cr1, r7, r8
    cmpwi cr5, r7, 0x0
    cmpwi cr6, r8, 0x0
    bnelr cr1
    beq L_8006FCAC
    bne cr5, L_8006FC84
    bne cr6, L_8006FC84
L_8006FCAC:
    li r3, 0x1
    blr
}
#else
/* 1 when the strings a and b are equal, else 0. Retail compares the first characters before
 * looking for the terminator, so two empty strings compare on past it; kept as is. */
s32 fn_8006FC1C(const char *a, const char *b) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;

    if (*p != *q) {
        return 0;
    }
    do {
        p++;
        q++;
        if (*p != *q) {
            return 0;
        }
    } while (*p != 0 || *q != 0);
    return 1;
}

/* 1 when the first n characters of a and b are equal (up to a terminator), else 0; 0 for n 0. */
s32 fn_8006FC5C(const char *a, const char *b, s32 n) {
    const u8 *p = (const u8 *)a;
    const u8 *q = (const u8 *)b;

    if (n == 0) {
        return 0;
    }
    if (*p != *q) {
        return 0;
    }
    while (--n != 0) {
        p++;
        q++;
        if (*p != *q) {
            return 0;
        }
        if (*p == 0 && *q == 0) {
            break;
        }
    }
    return 1;
}
#endif
