#include "types.h"
#include "rel/main_rel/loadfile.h"
#include "font.h"
#include "rel/main_rel/game_mode.h"

typedef struct EmbColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} EmbColor;

/* the edit state of the emblem editor (lbl_3_bss_A17A0) */
typedef struct EmblemEditor {
    u32 flags;
    u32 unk_4;
    EmbColor color;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    u8 unk_1C;
    u8 pad_1D[3];
    uptr unk_20;
    u8 pad_24[4];
    u8 unk_28;
    u8 pad_29[3];
} EmblemEditor;

/* one saved canvas of the undo ring (lbl_3_bss_A17D4) */
typedef struct EmblemEntry {
    u32 flags;
    u8 unk_4;
    u8 pad_5;
    u8 unk_6;
    u8 unk_7;
    union {
        EmbColor color;
        u32 rgba;
    };
    u32 unk_C;
    u32 unk_10;
    uptr unk_14;
} EmblemEntry;

/* controller records of 0x14 bytes */
typedef struct PadStatus {
    u16 unk_0;
    u8 pad_2[6];
    u16 unk_8;
    u8 pad_A[6];
    u16 unk_10;
    u16 unk_12;
} PadStatus;

extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern u16 lbl_1_bss_96A;
#endif
/* lbl_1_bss_9F8: table of 0x14-byte entries with a u16 flag word at +8 */
extern PadStatus lbl_1_bss_9F8[];
extern FontDrawPacket lbl_1_rodata_26F8;
extern void **lbl_1_bss_6EAD0[];

extern void *fn_1_45D0(u32, u32, const char *, s32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_47F74(s32);
extern void fn_1_48140(int);
extern void fn_1_A176C(void *, s32);
extern void fn_1_A2D84(u32);
extern void fn_1_4CC0(void);
extern int fn_1_B7E98(int);
extern u8 fn_1_B8338(int);
extern s32 fn_1_B8EDC(u32);
extern void fn_1_1317C4(void);
extern s32 fn_1_1318B8(void);
extern s32 fn_1_1318D4(void);
extern void fn_1_133DBC(s32 arg0);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern s32 fn_1_F7BE4(u32);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49410(void);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49738(void (*)(void));
extern void fn_1_49748(f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_494DC(s16);
extern void fn_1_5233C(void *, void *);
extern void fn_8006CE1C(f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);

extern void fn_3_1857C(void);
extern void fn_3_18614(void);
extern void fn_3_18960(s16);
extern void fn_3_19C50(void);
extern u8 fn_3_19C94(void);
extern u32 fn_3_19CE0(void);
extern void fn_3_19D50(void);
extern void fn_3_1552C(void);
extern void fn_3_1563C(void);
extern void fn_3_156D0(void);
extern void fn_3_17098(void);
extern void fn_3_170E0(void);
extern void fn_3_177AC(EmbColor);
extern u32 fn_3_17820(void);
extern void fn_3_17830(void);
extern u32 fn_3_BF1C(void);
extern void fn_3_14778(u16, u16, u8, u32);

void fn_3_13508(void);
void fn_3_137AC(void);
void fn_3_139F0(void);
u32 fn_3_13D98(const char *path, uptr *out);
u32 fn_3_13EA4(const char *path, uptr *out);
void fn_3_14080(void);
void fn_3_142C4(void);
u8 fn_3_14600(void);

/* fzgx:begin fn_3_146C0 */
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);

void fn_3_14BBC(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color);
u32 fn_3_149AC(u8 *data, s16 x, s16 y);
void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);

/* canvas state: file-scope objects of this TU (width, height, a flag byte, texture format) */
u16 lbl_3_bss_A23D8;
u16 lbl_3_bss_A23DA;
u8 lbl_3_bss_A23DC;
u32 lbl_3_bss_A23E0;

void fn_3_146C0(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color) {
    s32 offset;
    EmbColor c;
    s16 m;

    if (x <= 0) {
        m = n;
        if (x + m <= 0) {
            return;
        }
        offset = x - 1;
        offset = ((offset >> 31) ^ offset) - (offset >> 31);
        n = m - offset;
        x = 1;
    } else {
        if (x + n >= lbl_3_bss_A23D8 - 1) {
            n = lbl_3_bss_A23D8 - 1 - x;
        }
    }

    if (y <= 0 || y >= lbl_3_bss_A23DA - 1) {
        return;
    }
    c = *color;
    fn_3_14BBC(canvas, x, y, n, &c);
}
/* fzgx:end fn_3_146C0 */

/* fzgx:begin fn_3_14778 */
void fn_3_14778(u16 width, u16 height, u8 arg2, u32 format) {
    lbl_3_bss_A23D8 = width;
    lbl_3_bss_A23DA = height;
    lbl_3_bss_A23DC = arg2;
    lbl_3_bss_A23E0 = format;
}
/* fzgx:end fn_3_14778 */

/* fzgx:begin fn_3_14794 */
/* colour (r, g, b, a) as a texel: RGB565, or RGB5A3 (opaque with 5 bits per colour from alpha 0xE0 up, otherwise
 * 3 bits of alpha and 4 bits per colour) */
#define RGB565(r, g, b) ((u16)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))
#define RGB5A3(r, g, b, a)                                                                 \
    (a >= 0xE0 ? (((r) & 0xF8) << 7) | (((g) & 0xF8) << 2) | (((b) & 0xF8) >> 3) | 0x8000 \
                 : (((r) & 0xF0) << 4) | ((g) & 0xF0) | (((b) & 0xF0) >> 4) | (((a) & 0xE0) << 7))

/* WARNING: compiler-diff device, not original code (__restrict canvas: the alpha byte is read again before the
 * first texel store) */
/* writes colour (r, g, b, a bytes) into the canvas pixel at (x, y); lbl_3_bss_A23D8 holds the canvas width and
 * lbl_3_bss_A23E0 its texture format (4 RGB565, 5 RGB5A3), pixels in 4 x 4 tiles of 16-bit texels.
 * canvas is __restrict: retail reads the alpha byte again before it stores the texel's high byte */
void fn_3_14794(u8 *__restrict canvas, s16 x, s16 y, const u8 *color) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;
    u8 hi;
    u8 lo;

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        hi = RGB565(color[0], color[1], color[2]) >> 8;
        lo = RGB565(color[0], color[1], color[2]) & 0xFF;
        memset(&canvas[offset], hi, 1);
        memset(&canvas[offset + 1], lo, 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        blk = bx + by * bw;
        offset = blk * 32 + ((x & 3) + (y & 3) * 4) * 2;
        canvas[offset] = (u16)RGB5A3(color[0], color[1], color[2], color[3]) >> 8;
        canvas[offset + 1] = RGB5A3(color[0], color[1], color[2], color[3]);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}
/* fzgx:end fn_3_14794 */

/* fzgx:begin fn_3_149AC */
/* reads one texel of the canvas (4 x 4 tiles) as an RGBA8 colour */
/* Reads one texel of the emblem texture (4x4 tiles) as an RGBA8 color. */
u32 fn_3_149AC(u8 *data, s16 x, s16 y) {
    u16 pix;
    EmbColor color;
    s16 tileX;
    s16 tileY;
    s16 tilesW;
    s16 tile;
    s16 px;
    s16 py;
    s16 offset;
    u8 hi;
    u8 lo;

    switch (lbl_3_bss_A23E0) {
    default:
    case 6:
        /* All unsupported formats share the common return. */
        goto done;
    case 4:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (lbl_3_bss_A23D8 + 1) / 4;
        tile = tileX + tileY * tilesW;
        px = x % 4;
        py = y % 4;
        hi = data[(offset = (tile << 5) + ((px + (py << 2)) << 1))];
        lo = data[offset + 1];
        pix = hi << 8;
        pix |= lo;
        color.r = ((((pix & 0xF800) >> 8)) | ((pix & 7)));
        color.g = ((pix & 0x7E0) >> 3) | (pix & 3);
        color.b = (pix & 7) | ((pix & 0x1F) << 3);
        break;
    case 5:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (lbl_3_bss_A23D8 + 1) / 4;
        tile = tileX + tileY * tilesW;
        px = x % 4;
        py = y % 4;
        offset = (tile << 5) + ((px + (py << 2)) << 1);
        memcpy(&pix, data + offset, 2);
#ifndef __MWERKS__
        /* the texel bytes are big-endian: the console copy reads a native halfword */
        pix = (u16)((pix << 8) | (pix >> 8));
#endif
        if (pix & 0x8000) {
            color.a = 0xFF;
            color.r = (pix >> 7) & 0xF8;
            color.g = (pix >> 2) & 0xF8;
            color.b = (pix & 0x1F) << 3;
        } else {
            color.a = (pix >> 8) & 0x70;
            color.r = (pix >> 4) & 0xF0;
            color.g = pix & 0xF0;
            color.b = (pix & 0xF) << 4;
        }
        break;
    }
done:
    return *(u32 *)&color;
}
/* fzgx:end fn_3_149AC */

/* fzgx:begin fn_3_14BBC */
/* writes colour c into the canvas pixel at (x, y); lbl_3_bss_A23D8 holds the canvas width and lbl_3_bss_A23E0 its
 * texture format (4 RGB565, 5 RGB5A3), pixels in 4 x 4 tiles of 16-bit texels */
static inline void put_pixel(u8 *canvas, s16 x, s16 y, EmbColor c) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        memset(&canvas[offset], (u8)(RGB565(c.r, c.g, c.b) >> 8), 1);
        memset(&canvas[offset + 1], (u8)RGB565(c.r, c.g, c.b), 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        px = x & 3;
        py = y & 3;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        canvas[offset] = (u16)RGB5A3(c.r, c.g, c.b, c.a) >> 8;
        canvas[offset + 1] = RGB5A3(c.r, c.g, c.b, c.a);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}

/* writes *color into n canvas pixels from (x, y) along the row */
void fn_3_14BBC(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color) {
    s16 i;

    for (i = 0; i < n; i++) {
        put_pixel(canvas, x + i, y, *color);
    }
}
/* fzgx:end fn_3_14BBC */

/* fzgx:begin fn_3_14E18 */
/* put_pixel with the RGB565 texel held in a variable */
static inline void put_texel(u8 *canvas, s16 x, s16 y, EmbColor c) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;
    u32 texel; /* u32: as u16 the second call keeps it in another register than retail */

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        texel = RGB565(c.r, c.g, c.b);
        memset(&canvas[offset], (u8)(texel >> 8), 1);
        memset(&canvas[offset + 1], (u8)texel, 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        px = x & 3;
        py = y & 3;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        canvas[offset] = (u16)RGB5A3(c.r, c.g, c.b, c.a) >> 8;
        canvas[offset + 1] = RGB5A3(c.r, c.g, c.b, c.a);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}

/* swaps the canvas pixels at (x0, y0) and (x1, y1) */
void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1) {
    EmbColor c1;
    EmbColor c0;

    *(u32 *)&c0 = fn_3_149AC(canvas, x0, y0);
    *(u32 *)&c1 = fn_3_149AC(canvas, x1, y1);
    put_texel(canvas, x0, y0, c1);
    put_texel(canvas, x1, y1, c0);
}
/* fzgx:end fn_3_14E18 */

/* fzgx:begin fn_3_15240 */
void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1) {
    s32 i;
    s32 j;
    s32 count;
    s16 k;

    i = x1;
    j = x0;
    count = n;
    k = 0;
    while (k < count) {
        fn_3_14E18(canvas, j, y0, i, y1);
        i++;
        j++;
        k++;
    }
}
/* fzgx:end fn_3_15240 */

/* fzgx:begin fn_3_152BC */
/* fills the canvas pixels x0 <= x < x1, y0 <= y < y1 with *color, column by column */
void fn_3_152BC(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, EmbColor *color) {
    s16 x;
    s16 y;

    for (x = x0; x < x1; x++) {
        for (y = y0; y < y1; y++) {
            put_pixel(canvas, x, y, *color);
        }
    }
}
#undef RGB565
#undef RGB5A3
/* fzgx:end fn_3_152BC */
