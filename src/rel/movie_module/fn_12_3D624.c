#include "types.h"
#include "fzgx_interior.h"

#include "rel/movie_module/data/lbl_12_data_E98.h"

#ifdef __MWERKS__
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
f32 lbl_12_bss_1CC80[256];
f32 lbl_12_bss_1CC80__fzgx_offset_400[256];
f32 lbl_12_bss_1CC80__fzgx_offset_800[256];
f32 lbl_12_bss_1CC80__fzgx_offset_C00[256];
f32 lbl_12_bss_1CC80__fzgx_offset_1000[256];
u32 lbl_12_bss_1CC80__fzgx_offset_1400;

const char fzgx_pool_head[0x34] = "\nCRI CFT/GC Ver.1.29 Build:May  9 2003 15:17:25\n";
#else
/* the five tables and the word are one 0x1408-byte object (data/lbl_12_bss_1CC80.c) */
extern f32 lbl_12_bss_1CC80[];
FZGX_OWNER(lbl_12_bss_1CC80);
#define lbl_12_bss_1CC80__fzgx_offset_400 ((f32 *)(lbl_12_bss_1CC80__fzgx_owner + 0x400))
#define lbl_12_bss_1CC80__fzgx_offset_800 ((f32 *)(lbl_12_bss_1CC80__fzgx_owner + 0x800))
#define lbl_12_bss_1CC80__fzgx_offset_C00 ((f32 *)(lbl_12_bss_1CC80__fzgx_owner + 0xC00))
#define lbl_12_bss_1CC80__fzgx_offset_1000 ((f32 *)(lbl_12_bss_1CC80__fzgx_owner + 0x1000))
/* holds the CRI version string address: pointer-wide on the host (the object ends at 0x1408) */
#define lbl_12_bss_1CC80__fzgx_offset_1400 (*(uptr *)(lbl_12_bss_1CC80__fzgx_owner + 0x1400))
#endif

#ifdef __MWERKS__
/* Literal-pool primer: fixes retail's first-use order of the TU's pooled constants.
 * Volatile stores preserve every literal in the pool rather than eliminating overwritten values. */
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_primer(volatile f32 *p, s32 n) { /* volatile: retain literal-pool primer stores. */
    p[0] = 0.5f;
    p[0] = 2.017f;
    p[0] = -0.392f;
    p[0] = 0.0f;
    p[0] = -0.813f;
    p[0] = 1.596f;
    p[0] = 1.164f;
    p[0] = 127.0f;
    p[0] = 278.696f;
    p[0] = 255.0f;
    p[0] = (f32)n;
}

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s; /* fzgx-allow: S2 BSS primer ordering */
    s = *(u8 *)&lbl_12_bss_1CC80;
    s = *(u8 *)&lbl_12_bss_1CC80__fzgx_offset_400;
    s = *(u8 *)&lbl_12_bss_1CC80__fzgx_offset_800;
    s = *(u8 *)&lbl_12_bss_1CC80__fzgx_offset_C00;
    s = *(u8 *)&lbl_12_bss_1CC80__fzgx_offset_1000;
    s = *(u8 *)&lbl_12_bss_1CC80__fzgx_offset_1400;
}
#pragma section code_type ".text"
#endif

/* Fills five 256-entry float tables with scaled (i - 16) and (i - 128) values for i = 0..255,
 * after copying the word at lbl_12_data_E98 to the word after them. */
#pragma opt_propagation off
void fn_12_3D624(void) {
    s32 i;
    f32 y;
    f32 *p4;
    f32 *p3;
    f32 *p2;
    f32 *p0;
    f32 *p1;

    lbl_12_bss_1CC80__fzgx_offset_1400 = (uptr)lbl_12_data_E98.at_0;
    for (i = 0, p4 = lbl_12_bss_1CC80__fzgx_offset_1000, p3 = lbl_12_bss_1CC80__fzgx_offset_C00,
        p2 = lbl_12_bss_1CC80__fzgx_offset_800, p0 = lbl_12_bss_1CC80, p1 = lbl_12_bss_1CC80__fzgx_offset_400;
         i < 256; i++, p4++, p3++, p2++, p0++, p1++) {
        y = 1.164f * (f32)(i - 16);
        *p4 = y;
        *p3 = -0.392f * (f32)(i - 128);
        *p2 = 2.017f * (f32)(i - 128);
        *p0 = 1.596f * (f32)(i - 128);
        *p1 = -0.813f * (f32)(i - 128);
    }
}
#pragma opt_propagation reset

#ifndef __MWERKS__
/* Portable C for the cftyp422_ppc.c asm kernels fn_12_3CB74 and fn_12_3D144: YCbCr 4:2:0 planes to
 * GX RGBA8 tiles. Each 4x4 tile is 0x40 bytes, the (A, R) pairs of its four rows first, the (G, B)
 * pairs 0x20 bytes later; the kernels clear each half with dcbz and store every pair through GQR4
 * (u8 load and store, unscaled). A 4x4 tile takes four luma rows and two chroma rows. */
#include "gqr.h"

typedef struct CFTYcc420Planar {
    const u8 *y;
    const u8 *cb;
    const u8 *cr;
    s32 y_stride;
    s32 cb_stride;
    s32 cr_stride;
    u8 reserved_18[4];
} CFTYcc420Planar;

typedef struct CFTArgb8888Output {
    u8 *pixels;
    s32 width;
    s32 height;
    s32 pitch;
    u8 reserved_10[8];
} CFTArgb8888Output;

extern const f32 lbl_12_rodata_2E68[4];

typedef void (*CFTRowFn)(u8 *ar, u8 *gb, const u8 *y, const u8 *cb, const u8 *cr, const u8 *table, u32 gqr);

static void cftyp_dcbz(u8 *p) {
    u32 *line = (u32 *)((uptr)p & ~(uptr)31);
    int i;

    for (i = 0; i < 8; i++) {
        line[i] = 0;
    }
}

/* fn_12_3CB74's table (fn_12_3BEF0): 16-byte entries of four floats, luma at +0, Cb at +0x1000,
 * Cr at +0x2000. Luma entry: {alpha, luma}; R adds Cr[1], G adds Cr[2] + Cb[2], B adds Cb[3]. */
static void cftyp_row_table(u8 *ar, u8 *gb, const u8 *y, const u8 *cb, const u8 *cr, const u8 *table, u32 gqr) {
    int j;

    for (j = 0; j < 4; j++) {
        const f32 *ty = (const f32 *)(table + y[j] * 16);
        const f32 *tb = (const f32 *)(table + 0x1000 + cb[j >> 1] * 16);
        const f32 *tr = (const f32 *)(table + 0x2000 + cr[j >> 1] * 16);
        f32 l = ty[1];

        gqr_store(gqr, ar + j * 2, 0, ty[0]);
        gqr_store(gqr, ar + j * 2, 1, l + tr[1]);
        gqr_store(gqr, gb + j * 2, 0, l + (tr[2] + tb[2]));
        gqr_store(gqr, gb + j * 2, 1, l + tb[3]);
    }
}

/* fn_12_3D144's tables (fn_12_3D624), alpha lbl_12_rodata_2E68[0] (255.0). */
static void cftyp_row_bt601(u8 *ar, u8 *gb, const u8 *y, const u8 *cb, const u8 *cr, const u8 *table, u32 gqr) {
    f32 a = lbl_12_rodata_2E68[0];
    int j;

    (void)table;
    for (j = 0; j < 4; j++) {
        f32 l = lbl_12_bss_1CC80__fzgx_offset_1000[y[j]];
        u32 b = cb[j >> 1];
        u32 r = cr[j >> 1];

        gqr_store(gqr, ar + j * 2, 0, a);
        gqr_store(gqr, ar + j * 2, 1, l + lbl_12_bss_1CC80[r]);
        gqr_store(gqr, gb + j * 2, 0, l + (lbl_12_bss_1CC80__fzgx_offset_400[r] + lbl_12_bss_1CC80__fzgx_offset_C00[b]));
        gqr_store(gqr, gb + j * 2, 1, l + lbl_12_bss_1CC80__fzgx_offset_800[b]);
    }
}

/* The kernels' shared loop. The luma pointer is not reset per tile row: it advances 4 bytes per
 * tile and then three more luma rows. Strides and the destination skip use the kernels' own
 * rounding (unsigned shifts; counts are signed quotients). */
static void cftyp_convert(const CFTYcc420Planar *src, const CFTArgb8888Output *dst, const u8 *table, CFTRowFn row) {
    s32 cols = src->y_stride / 4;
    s32 rows = dst->height / 4;
    u32 yrow = ((u32)src->y_stride >> 2) * 4;
    u32 crow = ((u32)src->cb_stride >> 1) * 2;
    s32 skip = (s32)(((((u32)(dst->pitch - src->y_stride)) << 2) & ~0xFu) << 2);
    const u8 *y = src->y;
    const u8 *cb = src->cb;
    const u8 *cr = src->cr;
    u8 *ar = dst->pixels;
    u8 *gb = ar + 0x20;
    u32 gqr;
    s32 i;
    s32 j;

    fzgx_platform_set_gqr(4, 0x00040004);
    gqr = fzgx_platform_get_gqr(4);
    for (i = 0; i < rows; i++) {
        const u8 *b = cb;
        const u8 *r = cr;

        for (j = 0; j < cols; j++) {
            cftyp_dcbz(ar);
            cftyp_dcbz(gb);
            row(ar, gb, y, b, r, table, gqr);
            row(ar + 0x8, gb + 0x8, y + yrow, b, r, table, gqr);
            row(ar + 0x10, gb + 0x10, y + yrow * 2, b + crow, r + crow, table, gqr);
            row(ar + 0x18, gb + 0x18, y + yrow * 3, b + crow, r + crow, table, gqr);
            y += 4;
            b += 2;
            r += 2;
            ar += 0x40;
            gb += 0x40;
        }
        y += yrow * 3;
        cb += crow * 2;
        cr += crow * 2;
        ar += skip;
        gb += skip;
    }
}

void fn_12_3CB74(CFTYcc420Planar *source, CFTArgb8888Output *destination, void *table) {
    cftyp_convert(source, destination, (const u8 *)table, cftyp_row_table);
}

void fn_12_3D144(CFTYcc420Planar *source, CFTArgb8888Output *destination) {
    cftyp_convert(source, destination, 0, cftyp_row_bt601);
}
#endif
