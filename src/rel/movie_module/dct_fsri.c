#include "types.h"
#ifdef __MWERKS__
#include "sofdec/mpvidct_ppc.h"
#else
#include "gqr.h"
/* C equivalents of the paired-single kernels in sofdec/mpvidct_ppc.h. Each constant pair holds one
   value twice, so the caller's scalar variables carry the constants; a pair is (ps0, ps1). */
typedef struct MPVIdctPair {
    f32 a;
    f32 b;
} MPVIdctPair;

static void mpvidct_pass1(f32 *p, f32 *q, s32 n, f32 k1, f32 k2, f32 k3, f32 k4) {
    MPVIdctPair t0, t7, t8, t9, t10, t11, t12, t13, t31;

    do {
        p += 2;
        t0.a = p[0]; t0.b = p[1];
        p += 2;
        t7.a = p[0]; t7.b = p[1];
        p += 2;
        t8.a = p[0]; t8.b = p[1];
        p += 2;
        t9.a = p[0]; t9.b = p[1];
        p += 2;
        t10.a = p[0]; t10.b = p[1];
        p += 2;
        t11.a = p[0]; t11.b = p[1];
        p += 2;
        t12.a = p[0]; t12.b = p[1];
        p += 2;
        t13.a = p[0]; t13.b = p[1];
        t31.a = t8.a - t12.a; t31.b = t8.b - t12.b;
        t12.a = t8.a + t12.a; t12.b = t8.b + t12.b;
        t8.a = t0.a - t10.a; t8.b = t0.b - t10.b;
        t31.a = t31.a * k1; t31.b = t31.b * k1;
        t10.a = t0.a + t10.a; t10.b = t0.b + t10.b;
        t31.a = t31.a - t12.a; t31.b = t31.b - t12.b;
        t0.a = t10.a - t12.a; t0.b = t10.b - t12.b;
        t12.a = t10.a + t12.a; t12.b = t10.b + t12.b;
        t10.a = t8.a - t31.a; t10.b = t8.b - t31.b;
        t31.a = t8.a + t31.a; t31.b = t8.b + t31.b;
        t8.a = t11.a - t9.a; t8.b = t11.b - t9.b;
        t9.a = t11.a + t9.a; t9.b = t11.b + t9.b;
        t11.a = t7.a - t13.a; t11.b = t7.b - t13.b;
        t13.a = t7.a + t13.a; t13.b = t7.b + t13.b;
        t7.a = t13.a - t9.a; t7.b = t13.b - t9.b;
        t9.a = t13.a + t9.a; t9.b = t13.b + t9.b;
        t13.a = t8.a - t11.a; t13.b = t8.b - t11.b;
        t11.a = t11.a * k3; t11.b = t11.b * k3;
        t8.a = t8.a * k2; t8.b = t8.b * k2;
        t13.a = t13.a * k4; t13.b = t13.b * k4;
        t7.a = t7.a * k1; t7.b = t7.b * k1;
        t11.a = t11.a - t13.a; t11.b = t11.b - t13.b;
        t8.a = t8.a - t13.a; t8.b = t8.b - t13.b;
        t13.a = t12.a - t9.a; t13.b = t12.b - t9.b;
        t11.a = t11.a - t9.a; t11.b = t11.b - t9.b;
        t9.a = t12.a + t9.a; t9.b = t12.b + t9.b;
        t7.a = t7.a - t11.a; t7.b = t7.b - t11.b;
        t12.a = t31.a - t11.a; t12.b = t31.b - t11.b;
        t11.a = t31.a + t11.a; t11.b = t31.b + t11.b;
        t8.a = t8.a - t7.a; t8.b = t8.b - t7.b;
        t31.a = t0.a - t8.a; t31.b = t0.b - t8.b;
        t8.a = t0.a + t8.a; t8.b = t0.b + t8.b;
        t0.a = t10.a - t7.a; t0.b = t10.b - t7.b;
        t7.a = t10.a + t7.a; t7.b = t10.b + t7.b;
        t10.a = t9.a; t10.b = t11.a;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t7.a; t10.b = t8.a;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t31.a; t10.b = t0.a;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t12.a; t10.b = t13.a;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t9.b; t10.b = t11.b;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t7.b; t10.b = t8.b;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t31.b; t10.b = t0.b;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
        t10.a = t12.b; t10.b = t13.b;
        q += 2;
        q[0] = t10.a; q[1] = t10.b;
    } while (--n > 0);
}

/* The results are stored quantised through GQR7 (s16 pairs), one output row per iteration. */
static void mpvidct_pass2(const f32 *p, u8 *q, s32 n, f32 k1, f32 k2, f32 k3, f32 k4, f32 k5, f32 k6) {
    MPVIdctPair t0, t7, t8, t9, t10, t11, t12, t13, t31;
    u32 gqr = gqr_get7();

    for (;;) {
        t0.a = p[0]; t0.b = p[1];
        p += 8;
        t11.a = p[0]; t11.b = p[1];
        p += 8;
        t12.a = p[0]; t12.b = p[1];
        p += 8;
        t9.a = p[0]; t9.b = p[1];
        p += 8;
        t31.a = p[0]; t31.b = p[1];
        p += 8;
        t8.a = p[0]; t8.b = p[1];
        p += 8;
        t13.a = p[0]; t13.b = p[1];
        p += 8;
        t7.a = p[0]; t7.b = p[1];
        t10.a = t12.a - t13.a; t10.b = t12.b - t13.b;
        t13.a = t12.a + t13.a; t13.b = t12.b + t13.b;
        t12.a = t0.a - t31.a; t12.b = t0.b - t31.b;
        t10.a = t10.a * k1; t10.b = t10.b * k1;
        t31.a = t0.a + t31.a; t31.b = t0.b + t31.b;
        t10.a = t10.a - t13.a; t10.b = t10.b - t13.b;
        t0.a = t31.a - t13.a; t0.b = t31.b - t13.b;
        t13.a = t31.a + t13.a; t13.b = t31.b + t13.b;
        t31.a = t12.a - t10.a; t31.b = t12.b - t10.b;
        t10.a = t12.a + t10.a; t10.b = t12.b + t10.b;
        t12.a = t8.a - t9.a; t12.b = t8.b - t9.b;
        t9.a = t8.a + t9.a; t9.b = t8.b + t9.b;
        t8.a = t11.a - t7.a; t8.b = t11.b - t7.b;
        t7.a = t11.a + t7.a; t7.b = t11.b + t7.b;
        t11.a = t7.a - t9.a; t11.b = t7.b - t9.b;
        t9.a = t7.a + t9.a; t9.b = t7.b + t9.b;
        t7.a = t12.a - t8.a; t7.b = t12.b - t8.b;
        t8.a = t8.a * k3; t8.b = t8.b * k3;
        t12.a = t12.a * k2; t12.b = t12.b * k2;
        t7.a = t7.a * k4; t7.b = t7.b * k4;
        t11.a = t11.a * k1; t11.b = t11.b * k1;
        t8.a = t8.a - t7.a; t8.b = t8.b - t7.b;
        t12.a = t12.a - t7.a; t12.b = t12.b - t7.b;
        t7.a = t13.a - t9.a; t7.b = t13.b - t9.b;
        t8.a = t8.a - t9.a; t8.b = t8.b - t9.b;
        t9.a = t13.a + t9.a; t9.b = t13.b + t9.b;
        t11.a = t11.a - t8.a; t11.b = t11.b - t8.b;
        t13.a = t10.a - t8.a; t13.b = t10.b - t8.b;
        t8.a = t10.a + t8.a; t8.b = t10.b + t8.b;
        t12.a = t12.a - t11.a; t12.b = t12.b - t11.b;
        t10.a = t0.a - t12.a; t10.b = t0.b - t12.b;
        t12.a = t0.a + t12.a; t12.b = t0.b + t12.b;
        t0.a = t31.a - t11.a; t0.b = t31.b - t11.b;
        t11.a = t31.a + t11.a; t11.b = t31.b + t11.b;
        t31.a = t9.a >= 0.0f ? k5 : k6; t31.b = t9.b >= 0.0f ? k5 : k6;
        t9.a = t9.a + t31.a; t9.b = t9.b + t31.b;
        t31.a = t8.a >= 0.0f ? k5 : k6; t31.b = t8.b >= 0.0f ? k5 : k6;
        t8.a = t8.a + t31.a; t8.b = t8.b + t31.b;
        t31.a = t11.a >= 0.0f ? k5 : k6; t31.b = t11.b >= 0.0f ? k5 : k6;
        t11.a = t11.a + t31.a; t11.b = t11.b + t31.b;
        gqr_store(gqr, q, 0, t9.a); gqr_store(gqr, q, 1, t9.b);
        t31.a = t12.a >= 0.0f ? k5 : k6; t31.b = t12.b >= 0.0f ? k5 : k6;
        t12.a = t12.a + t31.a; t12.b = t12.b + t31.b;
        q += 16;
        gqr_store(gqr, q, 0, t8.a); gqr_store(gqr, q, 1, t8.b);
        t31.a = t10.a >= 0.0f ? k5 : k6; t31.b = t10.b >= 0.0f ? k5 : k6;
        q += 16;
        gqr_store(gqr, q, 0, t11.a); gqr_store(gqr, q, 1, t11.b);
        t10.a = t10.a + t31.a; t10.b = t10.b + t31.b;
        q += 16;
        gqr_store(gqr, q, 0, t12.a); gqr_store(gqr, q, 1, t12.b);
        t31.a = t0.a >= 0.0f ? k5 : k6; t31.b = t0.b >= 0.0f ? k5 : k6;
        t0.a = t0.a + t31.a; t0.b = t0.b + t31.b;
        t31.a = t13.a >= 0.0f ? k5 : k6; t31.b = t13.b >= 0.0f ? k5 : k6;
        q += 16;
        gqr_store(gqr, q, 0, t10.a); gqr_store(gqr, q, 1, t10.b);
        t13.a = t13.a + t31.a; t13.b = t13.b + t31.b;
        q += 16;
        gqr_store(gqr, q, 0, t0.a); gqr_store(gqr, q, 1, t0.b);
        t31.a = t7.a >= 0.0f ? k5 : k6; t31.b = t7.b >= 0.0f ? k5 : k6;
        q += 16;
        gqr_store(gqr, q, 0, t13.a); gqr_store(gqr, q, 1, t13.b);
        t7.a = t7.a + t31.a; t7.b = t7.b + t31.b;
        q += 16;
        gqr_store(gqr, q, 0, t7.a); gqr_store(gqr, q, 1, t7.b);
        if (--n <= 0) {
        break;
        }
        p -= 54;
        q -= 108;
    }
}

#define MPVIDCT_LOAD_CONSTANTS(kp, k1, k2, k3, k4, k5, k6) \
    do { \
        (k1) = (kp)[0]; \
        (k2) = (kp)[2]; \
        (k3) = (kp)[4]; \
        (k4) = (kp)[6]; \
        (k5) = (kp)[8]; \
        (k6) = (kp)[10]; \
        (kp) += 10; \
    } while (0)
#define MPVIDCT_PASS1(p, q, n, k1, k2, k3, k4, t0, t7, t8, t9, t10, t11, t12, t13, t31) \
    mpvidct_pass1((p), (q), (n), (k1), (k2), (k3), (k4))
#define MPVIDCT_PASS2(p, q, n, k1, k2, k3, k4, k5, k6, t0, t7, t8, t9, t10, t11, t12, t13, t31) \
    mpvidct_pass2((p), (u8 *)(q), (n), (k1), (k2), (k3), (k4), (k5), (k6))

#endif

typedef struct MPVBlockCtx {
    s8 coded[0x2C];
    f32 *coefficients;
    u32 **outputs;
    u8 pad_34[0x14];
    f32 *work;
} MPVBlockCtx;
#include "fzgx_layout.h"
#if !FZGX_RETAIL_LAYOUT
#include "sofdec/mpv_context.h"
/* MPVBlockCtx is DctFsriParams (fn_12_4F18 casts the macroblock state): its pointers agree only if the pads
 * were sized for 4-byte pointers and the alignment lands them right, which this keeps honest. */
_Static_assert(LAYOUT_OFFSETOF(MPVBlockCtx, coefficients) == LAYOUT_OFFSETOF(DctFsriParams, coefficients), "coefficients");
_Static_assert(LAYOUT_OFFSETOF(MPVBlockCtx, outputs) == LAYOUT_OFFSETOF(DctFsriParams, output_blocks), "outputs");
_Static_assert(LAYOUT_OFFSETOF(MPVBlockCtx, work) == LAYOUT_OFFSETOF(DctFsriParams, workspace), "work");
_Static_assert(LAYOUT_OFFSETOF(MPVBlockCtx, coded) == LAYOUT_OFFSETOF(DctFsriParams, block_nonzero), "coded");
#endif
extern void fn_12_4F3C(MPVBlockCtx *ctx, s32 mask);
extern f32 lbl_12_data_0[12];
extern void *memset(void *dst, int value, u32 size);
extern void fn_12_4D14(void);
extern void fn_12_4CEC(void *arg0, void *arg1);
extern double lbl_12_bss_BB0[64];
extern void * fn_12_4E14(void);
extern const char *lbl_12_bss_BA8;
extern void DCT_FsriInitSparseTbl(void);


/* .rodata 0x610 size 0x40 */
static const f64 lbl_12_rodata_610[8] = {
    0.35355339059327379, 0.49039264020161522, 0.46193976625564337, 0.41573480615127262, 0.35355339059327379, 0.27778511650980109, 0.19134171618254489, 0.097545161008064138
};

/* fzgx:begin DCT_FsriInitScanTbl */
/* --- rel/movie_module/DCT_FsriInitScanTbl.c --- */
static inline int DCT_FsriInitScanTbl_dctFsriScanIndex(int index) {
    int row = index / 8;
    int offset = index % 8;
    int result;
    if ((row % 2) == 0) {
        offset *= 2;
    } else {
        row--;
        offset = offset * 2 + 1;
    }
    result = offset + row * 8;
    if ((result < 0) || (result >= 256)) {
        while (1) {
        }
    }
    return result;
}

void DCT_FsriInitScanTbl(const signed char source[64], signed char destination[64]) {
    int index;
    for (index = 0; index < 64; index++) {
        destination[index] = (signed char)DCT_FsriInitScanTbl_dctFsriScanIndex(source[index]);
    }
}
/* fzgx:end DCT_FsriInitScanTbl */

/* fzgx:begin fn_12_4F18 */
/* --- rel/movie_module/fn_12_4F18.c --- */
typedef struct MovieModule {
    u8 pad_28[0x28];
    s32 field_28; /* the coded-block mask */
} MovieModule;


void fn_12_4F18(MovieModule *module) {
    fn_12_4F3C( (MPVBlockCtx *)(MovieModule *)(module), module->field_28);
}
/* fzgx:end fn_12_4F18 */

/* fzgx:begin fn_12_4F3C */



#pragma explicit_zero_data on
__declspec(section ".data") f32 lbl_12_data_0[12] __attribute__((aligned(8))) = {
    1.41421354f, 1.41421354f, 2.61312604f, 2.61312604f, 1.08239222f, 1.08239222f, 0.765366852f, 0.765366852f, 0.5f, 0.5f, -0.5f, -0.5f
};
#pragma explicit_zero_data reset

/* --- rel/movie_module/fn_12_4F3C.c --- */


/* Inverse DCT of the six blocks of a macroblock. `mask` has one bit per block, top bit first; a block
 * whose `coded` flag is clear has only a DC coefficient and is filled with its rounded value. The
 * register variables are declared in the order that gives retail's registers. */
void fn_12_4F3C(MPVBlockCtx *ctx, s32 mask) {
    register s32 n;
    register s8 *flag;
    register f32 *tbl;
    register f32 *coef;
    register f32 *kp;
    register u32 **outp;
    register f32 *work;
    register f32 *p;
    register u32 *dst;
    register f32 *q;
    register f32 t0;
    register f32 k1;
    register f32 k2;
    register f32 k3;
    register f32 k4;
    register f32 k5;
    register f32 k6;
    register f32 t7;
    register f32 t8;
    register f32 t9;
    register f32 t10;
    register f32 t11;
    register f32 t12;
    register f32 t13;
    register f32 t31;
    s32 i;

    tbl = lbl_12_data_0;
    kp = tbl;
    work = ctx->work;
    MPVIDCT_LOAD_CONSTANTS(kp, k1, k2, k3, k4, k5, k6);
    coef = ctx->coefficients;
    outp = ctx->outputs;
    flag = ctx->coded;
    for (i = 0; i < 6; i++) {
        if (mask < 0) {
            if (*flag == 0) {
                f32 dc = *coef;
                s32 v;
                u32 w;
                u32 *out;
                out = *outp;
                if (dc < 0.0) {
                    v = (s16)(dc - 0.5f);
                } else {
                    v = (s16)(0.5f + dc);
                }
                w = ((u32)v << 16) | (v & 0xFFFF);
                out[31] = w;
                out[30] = w;
                out[29] = w;
                out[28] = w;
                out[27] = w;
                out[26] = w;
                out[25] = w;
                out[24] = w;
                out[23] = w;
                out[22] = w;
                out[21] = w;
                out[20] = w;
                out[19] = w;
                out[18] = w;
                out[17] = w;
                out[16] = w;
                out[15] = w;
                out[14] = w;
                out[13] = w;
                out[12] = w;
                out[11] = w;
                out[10] = w;
                out[9] = w;
                out[8] = w;
                out[7] = w;
                out[6] = w;
                out[5] = w;
                out[4] = w;
                out[3] = w;
                out[2] = w;
                out[1] = w;
                out[0] = w;
            } else {
                dst = *outp;
                p = coef - 2;
                q = work - 2;
                n = 4;
                MPVIDCT_PASS1(p, q, n, k1, k2, k3, k4, t0, t7, t8, t9, t10, t11, t12, t13, t31);
                q = (f32 *)dst;
                p = work;
                n = 4;
                MPVIDCT_PASS2(p, q, n, k1, k2, k3, k4, k5, k6, t0, t7, t8, t9, t10, t11, t12, t13, t31);
            }
        }
        mask <<= 1;
        coef += 0x40;
        outp++;
        flag++;
    }
}
/* fzgx:end fn_12_4F3C */

/* fzgx:begin fn_12_52C4 */
/* --- rel/movie_module/fn_12_52C4.c --- */
void fn_12_52C4(void *arg) {
    fn_12_4F3C(arg, -1);
}
/* fzgx:end fn_12_52C4 */

/* fzgx:begin fn_12_52E8 */
/* Original assembly (CodeWarrior asm function): programs GQR7 (s16 pairs, the format mpvidct_pass2 stores through) for the
 * paired-single kernels of this TU (mpvidct_ppc.h) and of the frame setup that calls it (mpv_frm.c). */
#ifdef __MWERKS__
asm void fn_12_52E8(void) {
    nofralloc
    li r0, 0x7
    oris r0, r0, 0x7
    mtspr GQR7, r0
    blr
}
#else
void fn_12_52E8(void) {
    gqr_put7(0x00070007);
}
#endif
/* fzgx:end fn_12_52E8 */

/* fzgx:begin DCT_FsriInitSparseTbl */
float lbl_12_bss_DB0[64][64] __attribute__((aligned(16)));

#pragma opt_loop_invariants off

/* --- rel/movie_module/DCT_FsriInitSparseTbl.c --- */




static inline int DCT_FsriInitSparseTbl_dctFsriScanIndex(int index) {
    int row = index / 8;
    int offset = index % 8;
    int result;
    if ((row % 2) == 0) {
        offset *= 2;
    } else {
        row--;
        offset = offset * 2 + 1;
    }
    result = offset + row * 8;
    if ((result < 0) || (result >= 256)) {
        while (1) {
        }
    }
    return result;
}

static inline void dctFsriStoreSparseCoefficient(int coefficient, int index, const double *value) {
    lbl_12_bss_DB0[DCT_FsriInitSparseTbl_dctFsriScanIndex(coefficient)][index] = (float)*value;
}

void DCT_FsriInitSparseTbl(void) {
    union DctCoefficientMatrix {
        double matrix[8][8];
        double coefficients[64];
    } source, destination;
    int coefficient;
    memset(lbl_12_bss_DB0, 0, sizeof(lbl_12_bss_DB0));
    fn_12_4D14();
    for (coefficient = 0; coefficient < 64; coefficient++) {
        int index;
        for (index = 0; index < 64; index++) {
            if (index == coefficient) {
                source.coefficients[index] = 1.0 / lbl_12_bss_BB0[index];
            } else {
                source.coefficients[index] = 0.0;
            }
        }
        fn_12_4CEC(source.matrix, destination.matrix);
        for (index = 0; index < 64; index++) {
            dctFsriStoreSparseCoefficient(coefficient, index, &destination.coefficients[index]);
        }
    }
}
/* fzgx:end DCT_FsriInitSparseTbl */

/* fzgx:begin fn_12_5548 */
/* --- rel/movie_module/fn_12_5548.c --- */
/* --- rel/movie_module/fn_12_5548.c --- */

void fn_12_5548(void *dst) {
    memset(dst, 0, 0x54);
}
/* fzgx:end fn_12_5548 */

/* fzgx:begin DCT_FsriInitScaleTbl */
/* --- rel/movie_module/DCT_FsriInitScaleTbl.c --- */

void DCT_FsriInitScaleTbl(float scale_table[64]) {
    int index;
    for (index = 0; index < 64; index++) {
        scale_table[DCT_FsriInitSparseTbl_dctFsriScanIndex(index)] = (float)lbl_12_bss_BB0[index];
    }
}
/* fzgx:end DCT_FsriInitScaleTbl */

/* fzgx:begin DCT_FsriInit */
/* --- rel/movie_module/DCT_FsriInit.c --- */




void DCT_FsriInit(void) {
    int row;
    int column;
    lbl_12_bss_BA8 = ((const char *)fn_12_4E14());
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 8; column++) {
            lbl_12_bss_BB0[row * 8 + column] = lbl_12_rodata_610[row] * lbl_12_rodata_610[column];
        }
    }
    DCT_FsriInitSparseTbl();
}

#define READ_BITS(n, dst) \
    if ((s32)v5 >= 32 - (n)) { \
        v5 -= 32 - (n); \
        if (v5 != 0) { \
            v10 |= v7 >> ((n) - v5); \
            (dst) = v10 >> (32 - (n)); \
            v10 = v7 << v5; \
        } else { \
            (dst) = v10 >> (32 - (n)); \
            v10 = v7; \
        } \
        v7 = *(u32 *)v8; \
        v8 += 4; \
    } else { \
        (dst) = v10 >> (32 - (n)); \
        v10 <<= (n); \
        v5 += (n); \
    }
#define SKIP_BITS(n) \
    v5 += (n); \
    if ((s32)v5 >= 32) { \
        v5 -= 32; \
        v10 = v7 << v5; \
        v7 = *(u32 *)v8; \
        v8 += 4; \
    } else { \
        v10 <<= (n); \
    }
#define PEEK_BITS(n, dst) \
    (dst) = v10 >> (32 - (n)); \
    if ((s32)v5 > 32 - (n)) { \
        (dst) |= v7 >> (64 - (n) - v5); \
    }
#undef READ_BITS
#undef SKIP_BITS
#undef PEEK_BITS
/* fzgx:end DCT_FsriInit */
