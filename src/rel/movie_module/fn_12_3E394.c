#include "types.h"
#include "fzgx_ppcfp_expr.h"
/* WARNING: compiler-diff device, not original code: file-level use_lmw_stmw on (stmw/lmw prologues; 21 of 296 movie_module files carry it, possibly the vendor build setting, circumstantial) */

/* --- rel/movie_module/fn_12_3DBDC.c --- */
/* --- rel/movie_module/fn_12_3DBDC.c --- */

/* --- rel/movie_module/fn_12_3DBE0.c --- */

/* WARNING: compiler-diff device, not original code: region helper whose locals get their own allocation; written inline at its one call site 56 diff lines */
static inline void fn_12_3DBE0_fzgx_rgn0(u32 * palette, u32 i2, u32 i3, sptr top) {
    u32 a;
    u32 b;

    a = *(u32 *)((u8 *)palette + i2);
                b = *(u32 *)((u8 *)palette + i3);
                *(u32 *)(top + 4) = (b & 0xFFFF0000) | (a >> 16);
}


/* --- rel/movie_module/fn_12_3DCEC.c --- */

/* --- rel/movie_module/fn_12_3DCF0.c --- */
/* --- rel/movie_module/fn_12_3DCF0.c --- */
/* fn_12_3DCF0, from the CC0 MK Deception decomp (cftfx.c) */

typedef float CFTMtx3D[3][3];
typedef unsigned char CFTConvTable[256];

/* --- rel/movie_module/fn_12_3DF08.c --- */
/* fn_12_3DF08, from the CC0 MK Deception decomp (cftfx.c) */


/* --- rel/movie_module/fn_12_3E09C.c --- */

static inline u32 cftPackEvenPixels(u32 luma, u16 chroma) {
    return (luma & 0xFF000000) | ((luma >> 8) & 0x0000FF00) | (((u32)chroma << 8) & 0x00FF0000) |
           ((u32)chroma >> 8);
}

static inline u32 cftPackOddPixels(u32 luma, u16 chroma) {
    return ((luma << 16) & 0xFF000000) | ((luma << 8) & 0x0000FF00) |
           (((u32)chroma << 16) & 0x00FF0000) | ((u32)chroma & 0xFF);
}

static inline void cftStorePixelQuad(u32 *first_output, u32 *second_output, u32 first_luma,
                                     u32 second_luma, u16 first_chroma, u16 second_chroma) {
    first_output[1] = cftPackOddPixels(first_luma, first_chroma);
    second_output[1] = cftPackOddPixels(second_luma, second_chroma);
    first_output[0] = cftPackEvenPixels(first_luma, first_chroma);
    second_output[0] = cftPackEvenPixels(second_luma, second_chroma);
}

/* --- rel/movie_module/fn_12_3E394.c --- */
/* p0 + p1 + p2 as retail evaluates it: p1 is a plain product (fmuls), p0 and p2 are fused (fmadds) */
#define MATRIX3_DOT(a0, b0, a1, b1, a2, b2) FZGX_ADD_MUL(FZGX_FMADDS(a0, b0, FZGX_FMULS(a1, b1)), a2, b2)

typedef struct Matrix3 {
    f32 m[9];
} Matrix3;

void fn_12_3E394(const Matrix3 *a, const Matrix3 *b, Matrix3 *out) {
    out->m[0] = MATRIX3_DOT(a->m[0], b->m[0], a->m[1], b->m[3], a->m[2], b->m[6]);
    out->m[1] = MATRIX3_DOT(a->m[0], b->m[1], a->m[1], b->m[4], a->m[2], b->m[7]);
    out->m[2] = MATRIX3_DOT(a->m[0], b->m[2], a->m[1], b->m[5], a->m[2], b->m[8]);
    out->m[3] = MATRIX3_DOT(a->m[3], b->m[0], a->m[4], b->m[3], a->m[5], b->m[6]);
    out->m[4] = MATRIX3_DOT(a->m[3], b->m[1], a->m[4], b->m[4], a->m[5], b->m[7]);
    out->m[5] = MATRIX3_DOT(a->m[3], b->m[2], a->m[4], b->m[5], a->m[5], b->m[8]);
    out->m[6] = MATRIX3_DOT(a->m[6], b->m[0], a->m[7], b->m[3], a->m[8], b->m[6]);
    out->m[7] = MATRIX3_DOT(a->m[6], b->m[1], a->m[7], b->m[4], a->m[8], b->m[7]);
    out->m[8] = MATRIX3_DOT(a->m[6], b->m[2], a->m[7], b->m[5], a->m[8], b->m[8]);
}

/* --- rel/movie_module/fn_12_3E500.c --- */
void fn_12_3E500(CFTMtx3D matrix, CFTMtx3D inverse);

void fn_12_3E500(CFTMtx3D matrix, CFTMtx3D inverse) {
    float determinant;
    float scale;
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    a = matrix[0][0];
    b = matrix[0][1];
    c = matrix[0][2];
    d = matrix[1][0];
    e = matrix[1][1];
    f = matrix[1][2];
    g = matrix[2][0];
    h = matrix[2][1];
    i = matrix[2][2];
    scale = 1.0f;
    determinant = FZGX_ADD_MUL(FZGX_FMADDS(FZGX_FMULS(a, e), i, FZGX_FMULS(FZGX_FMULS(b, f), g)), FZGX_FMULS(c, d), h) -
                  FZGX_ADD_MUL(FZGX_FMADDS(FZGX_FMULS(a, f), h, FZGX_FMULS(FZGX_FMULS(b, d), i)), FZGX_FMULS(c, e), g);
    inverse[0][0] = scale * (FZGX_FMSUBS(e, i, FZGX_FMULS(f, h)) / determinant);
    inverse[0][1] = scale * (-FZGX_FMSUBS(b, i, FZGX_FMULS(c, h)) / determinant);
    inverse[0][2] = scale * ((FZGX_FMULS(b, f) - FZGX_FMULS(c, e)) / determinant);
    inverse[1][0] = scale * (-FZGX_FMSUBS(d, i, FZGX_FMULS(f, g)) / determinant);
    inverse[1][1] = scale * (FZGX_FMSUBS(a, i, FZGX_FMULS(c, g)) / determinant);
    inverse[1][2] = scale * (-(FZGX_FMULS(a, f) - FZGX_FMULS(c, d)) / determinant);
    inverse[2][0] = scale * (FZGX_FMSUBS(d, h, FZGX_FMULS(e, g)) / determinant);
    inverse[2][1] = scale * (-FZGX_FMSUBS(a, h, FZGX_FMULS(b, g)) / determinant);
    inverse[2][2] = scale * ((FZGX_FMULS(a, e) - FZGX_FMULS(b, d)) / determinant);
}

/* --- rel/movie_module/fn_12_3E688.c --- */
void fn_12_3E688(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v);

void fn_12_3E688(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v) {
    int i;
    int j;
    int v;
    int t;
    j = 0;
    v = 0;
    while (j < 0x10) {
        luma[j++] = v++;
        luma[j++] = v;
        v += 2;
    }
    while (j < 0xB0) {
        luma[j] = v;
        luma[j + 1] = v;
        j += 2;
        v++;
    }
    while (j < 0xC0) {
        luma[j] = v;
        v++;
        j++;
    }
    while (j < 0x100) {
        t = 0xFF;
        if (v < 0xFF) {
            t = v;
        }
        luma[j] = t;
        v += 2;
        j++;
    }
    j = 0x80;
    v = j;
    while (j > 0x68) {
        chroma_u[j] = v;
        chroma_v[j] = v;
        chroma_u[j - 1] = v;
        chroma_v[j - 1] = v;
        chroma_u[j - 2] = v;
        chroma_v[j - 2] = v;
        j -= 3;
        v--;
    }
    for (i = j; i >= 0; i--) {
        chroma_u[i] = i * v / j;
        chroma_v[i] = i * v / j;
    }
    v = 0x80;
    t = v;
    while (v < 0x98) {
        chroma_u[v] = t;
        chroma_v[v] = t;
        chroma_u[v + 1] = t;
        chroma_v[v + 1] = t;
        chroma_u[v + 2] = t;
        chroma_v[v + 2] = t;
        v += 3;
        t++;
    }
    i = v;
    for (; v <= 0xFF; v++) {
        chroma_u[v] = t + (0xFF - t) * (v - i) / (0xFF - i);
        chroma_v[v] = t + (0xFF - t) * (v - i) / (0xFF - i);
    }
}
