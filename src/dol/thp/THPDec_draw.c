#include "types.h"
#include "gqr.h"
#include "layout_check.h"

extern void *memset(void *, int, u32);

typedef struct JpegInfo {
    u16 height;
    u16 width;
    u32 format;
} JpegInfo;

typedef struct JpegInfoWH {
    u16 width;
    u16 height;
    u32 format;
} JpegInfoWH;

typedef struct ImgComponent {
    u32 width;
    u32 height;
    u8 *base;
    u8 *dest;
    u32 unk_10;
    u32 unk_14;
    u8 pad_18[0x11];
    u8 hshift;
    u8 vshift;
    u8 pad_2B[0x5];
} ImgComponent;

/* One Huffman table (0xA8 bytes on PowerPC), as THPDec_hdr.c builds it. */
typedef struct ThpHuff {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u16 numVals;
    u8 pad_E[0x2];
    u8 *vals;
    u8 pad_14[0x4];
    s32 maxcode[16];
    s32 sentinel;
    s32 pad_5C;
    s32 valptr[16];
    u8 pad_A0[0x4];
    u32 size_len;
} ThpHuff;

/* One image component (0x30 bytes on PowerPC); ImgComponent views it from w8 on. */
typedef struct ThpComp {
    u8 id;
    u8 h;
    u8 v;
    u8 tq;
    u8 dc;
    u8 ac;
    u16 pred;
    s32 w8;
    s32 hC;
    u8 *buf;
    u8 *dest;
    s32 hs;
    s32 vs;
    s32 blocks;
    s32 hpix;
    s32 rows;
    s32 cols;
} ThpComp;

/* ImgComponent starts at w8 and its hshift/vshift are the next component's h/v, on every ABI. */
typedef char thp_comp_view_check[(sizeof(ImgComponent) == sizeof(ThpComp) &&
                                  LAYOUT_OFFSETOF(ImgComponent, hshift) + LAYOUT_OFFSETOF(ThpComp, w8) ==
                                      sizeof(ThpComp) + LAYOUT_OFFSETOF(ThpComp, h)) ? 1 : -1];
CHECK_SIZE(ThpHuff, 0xA8);
CHECK_SIZE(ThpComp, 0x30);

typedef struct JpegDec {
    u8 pad_0[0x400];
    u8 *ptr;
    u8 *scan;
    u16 unk_408;
    u16 unk_40A;
    u16 unk_40C;
    u16 unk_40E;
    u8 pad_410[0x4];
    u32 unk_414;
    u8 unk_418;
    u8 unk_419;
    u8 unk_41A;
    u8 unk_41B;
    u8 unk_41C;
    u8 unk_41D;
    u8 unk_41E;
    u8 format;
    ThpHuff huff[4];
    ThpComp comps[3];
    u8 *blocks[16];
    u8 pad_790[0x10];
    u16 unk_7A0;
    u8 pad_7A2[0x4];
    u16 unk_7A6;
    u16 unk_7A8;
    u16 unk_7AA;
    u16 unk_7AC;
    u16 restart;
    u16 restartLeft;
    u8 pad_7B2[0x2];
    u8 *heap;
    u32 gqr2;
    u32 gqr5;
    u32 gqr6;
    u32 gqr7;
} JpegDec;
CHECK_OFFSET(JpegDec, comps, 0x6C0);
CHECK_OFFSET(JpegDec, blocks, 0x750);
CHECK_SIZE(JpegDec, 0x7C8);

typedef struct JpegCtx {
    u8 *data;
    JpegDec *dec;
} JpegCtx;

typedef struct ProfRec {
    u32 t0_start;
    u32 t0_end;
    u32 t2_start;
    u32 t2_end;
    u32 t1_start;
    u32 t1_end;
    u32 t3_start;
    u32 t3_end;
    u32 t0_total;
    u32 t2_total;
    u32 t1_total;
    u32 t3_total;
    u32 t0_max;
    u32 count;
} ProfRec;

extern ProfRec lbl_801789C0[];
extern void PPCMtmmcr0(u32 value);
extern void PPCMtmmcr1(u32 value);
extern u32 PPCMfpmc1(void);
extern u32 PPCMfpmc2(void);
extern u32 PPCMfpmc3(void);
extern u32 PPCMfpmc4(void);
extern void DCStoreRange(void *, u32);
extern u8 fn_8003A1CC(JpegDec *);
extern u8 fn_80039C40(JpegDec *);
extern u8 fn_80039E48(JpegDec *);
extern u8 fn_8003A3D4(JpegDec *);
extern void fn_8003AB08(JpegDec *dec);
extern void fn_8003B010(JpegDec *dec);
extern void fn_8003BB30(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void fn_8003B9AC(u8 *out, u8 *y, u8 *u, u8 *v, u32 width);
extern void fn_8003BD78(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern void fn_8003BCE4(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

#define DEC_COMP(dec) ((ImgComponent *)((u8 *)(dec)->comps + 8))

int fn_8003BE1C(u8 *data, JpegInfo *info) {
    u8 hsamp[4];
    u8 vsamp[4];
    u8 quant[8];
    u8 count;
    u8 i;
    u8 c;
    u8 marker;
    u8 soi0;
    u8 soi1;
    u16 len;
    u32 j;

    memset(info, 0, 8);
    soi0 = *data++;
    soi1 = *data++;
    if (soi0 != 0xFF || soi1 != 0xD8) {
        return 0;
    }
    while (1) {
        if (*data++ != 0xFF) {
            return 0;
        }
        while (*data == 0xFF) {
            data++;
        }
        marker = *data++;
        if (marker == 0xC0) {
            info->width = data[4] | (data[3] << 8);
            info->height = data[6] | (data[5] << 8);
            count = data[7];
            data += 8;
            if (count != 3) {
                return 0;
            }
            for (i = 0; i < count; i++) {
                data++;
                c = *data++;
                data++;
                hsamp[i] = c >> 4;
                vsamp[i] = c & 0xF;
            }
            if (hsamp[0] / hsamp[1] == 2 && hsamp[0] / hsamp[2] == 2) {
                if (vsamp[0] / vsamp[1] == 2 && vsamp[0] / vsamp[2] == 2) {
                    info->format = 4;
                } else if (vsamp[0] == vsamp[1] && vsamp[0] == vsamp[2]) {
                    info->format = 2;
                }
            } else if (hsamp[0] == hsamp[1] && hsamp[0] == hsamp[2]) {
                if (vsamp[0] == vsamp[1] && vsamp[0] == vsamp[2]) {
                    info->format = 1;
                }
            } else {
                return 0;
            }
            break;
        } else if (marker >= 0xC0 && marker <= 0xFE) {
            len = data[1] | (data[0] << 8);
            data += 2;
            for (j = 0; j < (len - 2); j++) {
                data++;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

static inline void JpegDecInit(JpegDec *dec) {
    u8 i;
    u8 *buf;

    memset(dec, 0, sizeof(JpegDec));
    dec->heap = (u8 *)dec;
    dec->heap += sizeof(JpegDec) + 0x18;
    dec->ptr = dec->scan;
    dec->unk_414 = 0x21;
    dec->unk_7AA = 0;
    dec->unk_7AC = 0;
    dec->unk_7A6 = 0;
    dec->unk_41D = 0;
    dec->unk_40C = 0;
    dec->unk_40E = 0;
    dec->unk_418 = 0;
    dec->unk_419 = 0;
    buf = (u8 *)(((uptr)dec->heap + 0x1F) & ~0x1F);
    dec->heap = buf + 0x800;
    for (i = 0; i < 16; i++) {
        dec->blocks[i] = buf + i * 0x80;
    }
}

int fn_8003C1A4(JpegCtx *ctx, u8 *status, JpegDec *work, u8 *data, JpegInfoWH *info) {
    struct { u16 value; } len;
    u8 found;
    u8 marker;
    u8 r;

    u32 bad;
    u32 seglen;
    u32 k;
    JpegDec *dec = work;
    struct { u32 value; } j;

    bad = 0;
    switch (info->format) {
    case 1:
        bad = info->width % 8u;
        bad |= info->height % 8u;
        break;
    case 2:
        bad = info->width % 16u;
        bad |= info->height % 8u;
        break;
    case 4:
        bad = info->width % 16u;
        bad |= info->height % 16u;
        break;
    }
    if (bad != 0 || info->width > 0x400 || info->height > 0x400) {
        goto bad_size; /* shared error tail */
    }
    ctx->data = data;
    ctx->dec = dec;
    if (dec == NULL) {
        goto no_buffer; /* shared error tail */
    }
    JpegDecInit(dec);
    dec->ptr = ctx->data;
    found = 0;
    do {
        if (*dec->ptr++ != 0xFF) {
            goto bad_marker; /* shared error tail */
        }
        while (*dec->ptr == 0xFF) {
            dec->ptr++;
        }
        marker = *dec->ptr++;
        if (marker <= 0xD7) {
            if (marker == 0xC4) {
                r = fn_8003A1CC(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else if (marker == 0xC0) {
                r = fn_80039C40(dec);
                dec->format = info->format;
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else {
                *status = 5;
                return 0;
            }
        } else if (marker >= 0xD8 && marker <= 0xDF) {
            if (marker == 0xDD) {
                dec->unk_41E = 1;
                dec->ptr += 2;
                dec->restart = (dec->ptr[0] << 8) | dec->ptr[1];
                dec->ptr += 2;
                dec->restartLeft = dec->restart;
            } else if (marker == 0xDB) {
                r = fn_80039E48(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
            } else if (marker == 0xDA) {
                r = fn_8003A3D4(dec);
                if (r != 0) {
                    goto failed; /* shared error tail */
                }
                found = 1;
                dec->scan = dec->ptr;
            } else if (marker != 0xD8) {
                *status = 5;
                return 0;
            }
        } else if (marker < 0xE0) {
        } else if (marker >= 0xE0 && marker <= 0xEF) {
            len.value = (dec->ptr[0] << 8) | dec->ptr[1];
            for (j.value = 0; j.value < len.value; j.value++) {
                dec->ptr++;
            }
        } else if (marker == 0xFE) {
            seglen = (dec->ptr[0] << 8) | dec->ptr[1];
            dec->ptr += 2;
            for (k = 0; k < seglen - 2; k++) {
                dec->ptr++;
            }
        } else {
            *status = 5;
            return 0;
        }
    } while (!found);
    *status = 0;
    return 1;

no_buffer:
    *status = 2;
    goto fail; /* Keep the verified branch to fail. */
bad_marker:
    *status = 1;
    goto fail; /* Keep the verified branch to fail. */
failed:
    *status = r;
    goto fail; /* Keep the verified branch to fail. */
bad_size:
    *status = 13;
fail:
    return 0;
}

void fn_8003C6D0(JpegCtx *handle, u8 *dst, u32 width, u32 height) {
    u32 stride;
    u8 vsub;
    u8 hsub;
    u32 h;
    s32 hraw;
    s32 vraw;
    u32 i;
    u32 ystride;
    u32 cstride;
    u32 w;
    u8 *out;
    u8 *y;
    u8 *u;
    u8 *v;
    JpegDec *dec;

    out = dst - 2;
    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->unk_414 = 0x21;
    dec->unk_7AA = 0;
    dec->unk_7AC = 0;
    dec->unk_7A6 = 0;
    dec->unk_41D = 0;
    dec->unk_40C = 0;
    dec->unk_40E = 0;
    w = (dec->unk_408 > width) ? width : dec->unk_408;
    h = dec->unk_40A;
    if (h > height) {
        h = height;
    }
    hraw = dec->unk_41A - DEC_COMP(dec)[0].hshift;
    vraw = dec->unk_41B - DEC_COMP(dec)[0].vshift;
    ystride = DEC_COMP(dec)[0].width;
    cstride = DEC_COMP(dec)[1].width;
    {
        u32 j;
        for (j = 0; j < dec->unk_41C; j++) {
            DEC_COMP(dec)[j].dest = DEC_COMP(dec)[j].base;
        }
    }
    dec->unk_7AC = 0;
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[5].t0_start = PPCMfpmc4();
    lbl_801789C0[5].t1_start = PPCMfpmc3();
    lbl_801789C0[5].t2_start = PPCMfpmc2();
    lbl_801789C0[5].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    stride = width * 2;
    vsub = vraw;
    hsub = hraw;
    while (dec->unk_7AC < h) {
        dec->unk_7AA = 0;
        fn_8003AB08(dec);
        dec->unk_7AC += dec->unk_7A8;
        y = DEC_COMP(dec)[0].dest - 2;
        u = DEC_COMP(dec)[1].dest - 2;
        v = DEC_COMP(dec)[2].dest - 2;
        if (hsub == 0) {
            for (i = 0; i < dec->unk_7A8; i++) {
                fn_8003BB30(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        } else if (vsub == 0) {
            for (i = 0; i < dec->unk_7A8; i++) {
                fn_8003B9AC(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        } else {
            for (i = 0; i < dec->unk_7A8; i += 2) {
                fn_8003B9AC(out, y, u, v, w);
                out += stride;
                y += ystride;
                fn_8003B9AC(out, y, u, v, w);
                out += stride;
                y += ystride;
                u += cstride;
                v += cstride;
            }
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[5].count++;
    lbl_801789C0[5].t0_end = PPCMfpmc4();
    lbl_801789C0[5].t1_end = PPCMfpmc3();
    lbl_801789C0[5].t2_end = PPCMfpmc2();
    lbl_801789C0[5].t3_end = PPCMfpmc1();
    {
        u32 d = lbl_801789C0[5].t0_end - lbl_801789C0[5].t0_start;
        u32 max = lbl_801789C0[5].t0_max;
        if (d > max) {
            max = d;
        }
        lbl_801789C0[5].t0_max = max;
    }
    lbl_801789C0[5].t0_total += lbl_801789C0[5].t0_end - lbl_801789C0[5].t0_start;
    lbl_801789C0[5].t1_total += lbl_801789C0[5].t1_end - lbl_801789C0[5].t1_start;
    lbl_801789C0[5].t2_total += lbl_801789C0[5].t2_end - lbl_801789C0[5].t2_start;
    lbl_801789C0[5].t3_total += lbl_801789C0[5].t3_end - lbl_801789C0[5].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[9].t0_start = PPCMfpmc4();
    lbl_801789C0[9].t1_start = PPCMfpmc3();
    lbl_801789C0[9].t2_start = PPCMfpmc2();
    lbl_801789C0[9].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    DCStoreRange(dst, width * height * 2);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[9].count++;
    lbl_801789C0[9].t0_end = PPCMfpmc4();
    lbl_801789C0[9].t1_end = PPCMfpmc3();
    lbl_801789C0[9].t2_end = PPCMfpmc2();
    lbl_801789C0[9].t3_end = PPCMfpmc1();
    {
        u32 d = lbl_801789C0[9].t0_end - lbl_801789C0[9].t0_start;
        u32 max = lbl_801789C0[9].t0_max;
        if (d > max) {
            max = d;
        }
        lbl_801789C0[9].t0_max = max;
    }
    lbl_801789C0[9].t0_total += lbl_801789C0[9].t0_end - lbl_801789C0[9].t0_start;
    lbl_801789C0[9].t1_total += lbl_801789C0[9].t1_end - lbl_801789C0[9].t1_start;
    lbl_801789C0[9].t2_total += lbl_801789C0[9].t2_end - lbl_801789C0[9].t2_start;
    lbl_801789C0[9].t3_total += lbl_801789C0[9].t3_end - lbl_801789C0[9].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

void fn_8003CBB0(JpegCtx *handle, u8 *tileY, u8 *tileU, u8 *tileV) {
    JpegDec *dec;
    u32 i;
    u32 csize;
    u32 ysize;

    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->unk_414 = 0x21;
    dec->unk_7AA = 0;
    dec->unk_7AC = 0;
    dec->unk_7A6 = 0;
    dec->unk_41D = 0;
    dec->unk_40C = 0;
    dec->unk_40E = 0;
    dec->unk_7AC = 0;
    DEC_COMP(dec)[0].dest = tileY;
    if (dec->unk_41C >= 2) {
        DEC_COMP(dec)[1].dest = tileU;
    }
    if (dec->unk_41C >= 3) {
        DEC_COMP(dec)[2].dest = tileV;
    }
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    while (dec->unk_7AC < dec->unk_40A) {
        dec->unk_7AA = 0;
        fn_8003B010(dec);
        dec->unk_7AC += dec->unk_7A8;
        for (i = 0; i < dec->unk_41C; i++) {
            DEC_COMP(dec)[i].dest += (DEC_COMP(dec)[i].unk_10 * (dec->unk_7A0 * DEC_COMP(dec)[i].unk_14)) << 6;
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[2].t0_start = PPCMfpmc4();
    lbl_801789C0[2].t1_start = PPCMfpmc3();
    lbl_801789C0[2].t2_start = PPCMfpmc2();
    lbl_801789C0[2].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    ysize = DEC_COMP(dec)[0].width * DEC_COMP(dec)[0].height;
    csize = DEC_COMP(dec)[1].width * DEC_COMP(dec)[1].height;
    DCStoreRange(tileY, ysize);
    DCStoreRange(tileU, csize);
    DCStoreRange(tileV, csize);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[2].count++;
    lbl_801789C0[2].t0_end = PPCMfpmc4();
    lbl_801789C0[2].t1_end = PPCMfpmc3();
    lbl_801789C0[2].t2_end = PPCMfpmc2();
    lbl_801789C0[2].t3_end = PPCMfpmc1();
    {
        u32 d = lbl_801789C0[2].t0_end - lbl_801789C0[2].t0_start;
        u32 max = lbl_801789C0[2].t0_max;
        if (d > max) {
            max = d;
        }
        lbl_801789C0[2].t0_max = max;
    }
    lbl_801789C0[2].t0_total += lbl_801789C0[2].t0_end - lbl_801789C0[2].t0_start;
    lbl_801789C0[2].t1_total += lbl_801789C0[2].t1_end - lbl_801789C0[2].t1_start;
    lbl_801789C0[2].t2_total += lbl_801789C0[2].t2_end - lbl_801789C0[2].t2_start;
    lbl_801789C0[2].t3_total += lbl_801789C0[2].t3_end - lbl_801789C0[2].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

void fn_8003CE74(JpegCtx *handle, u8 *dst, u8 alpha) {
    JpegDec *dec;
    u8 *out;
    u8 *y;
    u8 *u;
    u8 *v;
    u8 *yy;
    u8 *uu;
    u8 *vv;
    u32 row;
    u32 tile;
    u32 k;
    u32 tiles;
    u32 ystride;
    u32 cstride;
    u32 ystride3;
    u32 cstride3;
    u8 hsub;
    u8 vsub;

    out = dst;
    dec = handle->dec;
    dec->ptr = dec->scan;
    dec->unk_414 = 0x21;
    dec->unk_7AA = 0;
    dec->unk_7AC = 0;
    dec->unk_7A6 = 0;
    dec->unk_41D = 0;
    dec->unk_40C = 0;
    dec->unk_40E = 0;
    hsub = dec->unk_41A - DEC_COMP(dec)[0].hshift;
    vsub = dec->unk_41B - DEC_COMP(dec)[0].vshift;
    ystride = DEC_COMP(dec)[0].width;
    cstride = DEC_COMP(dec)[1].width;
    for (k = 0; k < dec->unk_41C; k++) {
        DEC_COMP(dec)[k].dest = DEC_COMP(dec)[k].base;
    }
    dec->unk_7AC = 0;
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[5].t0_start = PPCMfpmc4();
    lbl_801789C0[5].t1_start = PPCMfpmc3();
    lbl_801789C0[5].t2_start = PPCMfpmc2();
    lbl_801789C0[5].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    dec->gqr2 = gqr_get2();
    gqr_set2_decode();
    dec->gqr5 = gqr_get5();
    gqr_set5_decode();
    dec->gqr6 = gqr_get6();
    gqr_set6_decode();
    dec->gqr7 = gqr_get7();
    gqr_set7_decode();
    ystride3 = ystride * 3;
    cstride3 = cstride * 3;
    tiles = ystride >> 2;
    while (dec->unk_7AC < dec->unk_40A) {
        dec->unk_7AA = 0;
        fn_8003AB08(dec);
        dec->unk_7AC += dec->unk_7A8;
        y = DEC_COMP(dec)[0].dest;
        u = DEC_COMP(dec)[1].dest;
        v = DEC_COMP(dec)[2].dest;
        if (hsub == 0) {
            for (row = 0; row < (dec->unk_7A8 >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        fn_8003BD78(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 4;
                    v += 4;
                }
                y += ystride3;
                u += cstride3;
                v += cstride3;
            }
        } else if (vsub == 0) {
            for (row = 0; row < (dec->unk_7A8 >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        fn_8003BCE4(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride3;
                u += cstride3;
                v += cstride3;
            }
        } else {
            for (row = 0; row < (dec->unk_7A8 >> 2); row++) {
                for (tile = 0; tile < tiles; tile++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 2; k++) {
                        fn_8003BCE4(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        out += 8;
                        fn_8003BCE4(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += cstride;
                        vv += cstride;
                        out += 8;
                    }
                    out += 0x20;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride3;
                u += cstride;
                v += cstride;
            }
        }
    }
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[5].count++;
    lbl_801789C0[5].t0_end = PPCMfpmc4();
    lbl_801789C0[5].t1_end = PPCMfpmc3();
    lbl_801789C0[5].t2_end = PPCMfpmc2();
    lbl_801789C0[5].t3_end = PPCMfpmc1();
    {
        u32 d = lbl_801789C0[5].t0_end - lbl_801789C0[5].t0_start;
        u32 max = lbl_801789C0[5].t0_max;
        if (d > max) {
            max = d;
        }
        lbl_801789C0[5].t0_max = max;
    }
    lbl_801789C0[5].t0_total += lbl_801789C0[5].t0_end - lbl_801789C0[5].t0_start;
    lbl_801789C0[5].t1_total += lbl_801789C0[5].t1_end - lbl_801789C0[5].t1_start;
    lbl_801789C0[5].t2_total += lbl_801789C0[5].t2_end - lbl_801789C0[5].t2_start;
    lbl_801789C0[5].t3_total += lbl_801789C0[5].t3_end - lbl_801789C0[5].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[2].t0_start = PPCMfpmc4();
    lbl_801789C0[2].t1_start = PPCMfpmc3();
    lbl_801789C0[2].t2_start = PPCMfpmc2();
    lbl_801789C0[2].t3_start = PPCMfpmc1();
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    DCStoreRange(dst, GXGetTexBufferSize(dec->unk_408, dec->unk_40A, 6, 0, 0));
    PPCMtmmcr1(0);
    PPCMtmmcr0(0);
    lbl_801789C0[2].count++;
    lbl_801789C0[2].t0_end = PPCMfpmc4();
    lbl_801789C0[2].t1_end = PPCMfpmc3();
    lbl_801789C0[2].t2_end = PPCMfpmc2();
    lbl_801789C0[2].t3_end = PPCMfpmc1();
    {
        u32 d = lbl_801789C0[2].t0_end - lbl_801789C0[2].t0_start;
        u32 max = lbl_801789C0[2].t0_max;
        if (d > max) {
            max = d;
        }
        lbl_801789C0[2].t0_max = max;
    }
    lbl_801789C0[2].t0_total += lbl_801789C0[2].t0_end - lbl_801789C0[2].t0_start;
    lbl_801789C0[2].t1_total += lbl_801789C0[2].t1_end - lbl_801789C0[2].t1_start;
    lbl_801789C0[2].t2_total += lbl_801789C0[2].t2_end - lbl_801789C0[2].t2_start;
    lbl_801789C0[2].t3_total += lbl_801789C0[2].t3_end - lbl_801789C0[2].t3_start;
    PPCMtmmcr0(0x8B);
    PPCMtmmcr1(0x78400000);
    gqr_put2(dec->gqr2);
    gqr_put5(dec->gqr5);
    gqr_put6(dec->gqr6);
    gqr_put7(dec->gqr7);
}

#ifndef __MWERKS__
/* Portable C for the decoder's assembly units (src/dol/fn_8003AB08.s, fn_8003B010.s,
   fn_8003BCE4.s, fn_8003BD78.s, fn_8003D4C0.s), which MWCC builds from the .s files.
   Paired-single values are modelled as lane pairs; psq_l/psq_st go through the GQR model of
   gqr.h with the GQR the assembly names, and qr0 is the OS default plain f32 format. */
typedef struct ThpPs {
    f32 p0;
    f32 p1;
} ThpPs;

static inline ThpPs thp_ps(f32 a, f32 b) {
    ThpPs r;
    r.p0 = a;
    r.p1 = b;
    return r;
}
static inline ThpPs thp_add(ThpPs a, ThpPs b) { return thp_ps(a.p0 + b.p0, a.p1 + b.p1); }
static inline ThpPs thp_sub(ThpPs a, ThpPs b) { return thp_ps(a.p0 - b.p0, a.p1 - b.p1); }
static inline ThpPs thp_mul(ThpPs a, ThpPs c) { return thp_ps(a.p0 * c.p0, a.p1 * c.p1); }
static inline ThpPs thp_muls(ThpPs a, f32 k) { return thp_ps(a.p0 * k, a.p1 * k); }
/* ps_madd/ps_msub/ps_nmsub frD, frA, frC, frB */
static inline ThpPs thp_madd(ThpPs a, ThpPs c, ThpPs b) { return thp_ps(a.p0 * c.p0 + b.p0, a.p1 * c.p1 + b.p1); }
static inline ThpPs thp_msub(ThpPs a, ThpPs c, ThpPs b) { return thp_ps(a.p0 * c.p0 - b.p0, a.p1 * c.p1 - b.p1); }
static inline ThpPs thp_nmsub(ThpPs a, ThpPs c, ThpPs b) { return thp_ps(-(a.p0 * c.p0 - b.p0), -(a.p1 * c.p1 - b.p1)); }
static inline ThpPs thp_merge00(ThpPs a, ThpPs b) { return thp_ps(a.p0, b.p0); }
static inline ThpPs thp_merge01(ThpPs a, ThpPs b) { return thp_ps(a.p0, b.p1); }
static inline ThpPs thp_merge10(ThpPs a, ThpPs b) { return thp_ps(a.p1, b.p0); }
static inline ThpPs thp_merge11(ThpPs a, ThpPs b) { return thp_ps(a.p1, b.p1); }

static inline ThpPs thp_psq_l(u32 gqr, const void *src) {
    return thp_ps(gqr_load(gqr, src, 0), gqr_load(gqr, src, 1));
}
static inline void thp_psq_st(u32 gqr, void *dst, ThpPs v) {
    gqr_store(gqr, dst, 0, v.p0);
    gqr_store(gqr, dst, 1, v.p1);
}
static inline ThpPs thp_f32x2(const f32 *src) { return thp_ps(src[0], src[1]); }

/* Inverse DCT constants lbl_801A7180..lbl_801A7190 (f27..f31 in the assembly). */
#define THP_K27 1.4142135f
#define THP_K28 1.847759f
#define THP_K29 1.0823922f
#define THP_K30 (-2.613126f)
#define THP_BIAS 1024.0f

/* Component fields the assembly reads at retail offsets 0x6C0 + 0x30 * c. */
#define THP_COMP_V(dec, c) ((dec)->comps[c].v)
#define THP_COMP_TQ(dec, c) ((dec)->comps[c].tq)
#define THP_COMP_PRED(dec, c) ((dec)->comps[c].pred)
#define THP_COMP_HPIX(dec, c) ((dec)->comps[c].hpix)
#define THP_NBLOCKS(dec) (*(u16 *)&(dec)->pad_7A2[0])
#define THP_MCUY(dec) (*(u16 *)&(dec)->pad_7A2[2])

extern void fn_8003B63C(u8 *self, u8 idx, s16 *out);

/* Row pass of one 8x8 block: dequantize (s16 coefficients through GQR5, f32 table) and
   transform each row into ws, with the retail shortcuts for rows whose tail is zero. */
static void thp_idct_rows(const u8 *coef, const f32 *quant, ThpPs ws[8][4], u32 gqr5) {
    s32 r;

    for (r = 0; r < 8; r++, coef += 0x10, quant += 8) {
        const s16 *c = (const s16 *)coef;
        ThpPs f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;

        if (*(const u32 *)(coef + 0xC) != 0 || *(const u32 *)(coef + 0x8) != 0) {
            f1 = thp_mul(thp_psq_l(gqr5, coef), thp_f32x2(quant));
            f0 = thp_mul(thp_psq_l(gqr5, coef + 0x4), thp_f32x2(quant + 2));
            f7 = thp_psq_l(gqr5, coef + 0x8);
            f3 = thp_f32x2(quant + 4);
            f9 = thp_merge01(f1, f0);
            f6 = thp_psq_l(gqr5, coef + 0xC);
            f8 = thp_merge01(f0, f1);
            f2 = thp_f32x2(quant + 6);
            f5 = thp_madd(f7, f3, f9);
            f4 = thp_nmsub(f7, f3, f9);
            f3 = thp_madd(f6, f2, f8);
            f2 = thp_nmsub(f6, f2, f8);
            f9 = thp_add(f5, f3);
            f6 = thp_sub(f5, f3);
            f7 = thp_msub(f2, thp_ps(THP_K27, THP_K27), f3);
            f1 = thp_sub(f2, f4);
            f8 = thp_add(f4, f7);
            f7 = thp_sub(f4, f7);
            f1 = thp_muls(f1, THP_K28);
            f8 = thp_merge00(f9, f8);
            f3 = thp_nmsub(f4, thp_ps(THP_K30, THP_K30), f1);
            f5 = thp_msub(f2, thp_ps(THP_K29, THP_K29), f1);
            f7 = thp_merge00(f7, f6);
            f3 = thp_sub(f3, f9);
            f4 = thp_madd(f6, thp_ps(THP_K27, THP_K27), f3);
            f2 = thp_merge11(f9, f3);
            f5 = thp_sub(f5, f4);
            f6 = thp_add(f8, f2);
            f5 = thp_merge11(f4, f5);
            f9 = thp_sub(f8, f2);
            ws[r][0] = f6;
            f4 = thp_add(f7, f5);
            f3 = thp_sub(f7, f5);
            f4 = thp_merge10(f4, f4);
            ws[r][1] = f3;
            f9 = thp_merge10(f9, f9);
            ws[r][2] = f4;
            ws[r][3] = f9;
        } else if (*(const u32 *)(coef + 0x4) != 0) {
            f9 = thp_mul(thp_psq_l(gqr5, coef), thp_f32x2(quant));
            f8 = thp_mul(thp_psq_l(gqr5, coef + 0x4), thp_f32x2(quant + 2));
            f6 = thp_sub(f9, f8);
            f7 = thp_add(f9, f8);
            f5 = thp_madd(f8, thp_ps(THP_K27, THP_K27), f6);
            f4 = thp_nmsub(f8, thp_ps(THP_K27, THP_K27), f7);
            f1 = thp_muls(f6, THP_K28);
            f5 = thp_merge00(f7, f5);
            f3 = thp_nmsub(f8, thp_ps(THP_K30, THP_K30), f1);
            f4 = thp_merge00(f4, f6);
            f3 = thp_sub(f3, f7);
            f2 = thp_nmsub(f9, thp_ps(THP_K29, THP_K29), f1);
            f7 = thp_merge11(f7, f3);
            f1 = thp_msub(f6, thp_ps(THP_K27, THP_K27), f3);
            f0 = thp_add(f5, f7);
            f2 = thp_sub(f2, f1);
            ws[r][0] = f0;
            f6 = thp_merge11(f1, f2);
            f5 = thp_sub(f5, f7);
            f9 = thp_add(f4, f6);
            f8 = thp_sub(f4, f6);
            ws[r][1] = f9;
            f8 = thp_merge10(f8, f8);
            f5 = thp_merge10(f5, f5);
            ws[r][2] = f8;
            ws[r][3] = f5;
        } else if (c[1] != 0) {
            f9 = thp_mul(thp_psq_l(gqr5, coef), thp_f32x2(quant));
            f8 = thp_ps(THP_K28 - THP_K29, THP_K28 - THP_K29);
            f7 = thp_msub(f9, thp_ps(THP_K28, THP_K28), f9);
            f0 = thp_merge00(f9, f9);
            f6 = thp_msub(f9, thp_ps(THP_K27, THP_K27), f7);
            f4 = thp_merge11(f9, f7);
            f5 = thp_nmsub(f9, f8, f6);
            f2 = thp_add(f0, f4);
            f4 = thp_sub(f0, f4);
            f3 = thp_merge11(f6, f5);
            ws[r][0] = f2;
            f1 = thp_add(f0, f3);
            f3 = thp_sub(f0, f3);
            ws[r][1] = f1;
            f3 = thp_merge10(f3, f3);
            f4 = thp_merge10(f4, f4);
            ws[r][2] = f3;
            ws[r][3] = f4;
        } else {
            f32 dc = quant[0] * gqr_load(gqr5, coef, 0);

            f9 = thp_ps(dc, dc);
            ws[r][0] = f9;
            ws[r][1] = f9;
            ws[r][2] = f9;
            ws[r][3] = f9;
        }
    }
}

/* Column pass for column pair i: out[j] is output row j (level shift included, before the
   1/8 scale of the GQR6 store). */
static void thp_idct_cols(ThpPs ws[8][4], s32 i, ThpPs out[8]) {
    ThpPs f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
    ThpPs bias = thp_ps(THP_BIAS, THP_BIAS);

    f9 = ws[0][i];
    f8 = ws[4][i];
    f3 = thp_add(f9, f8);
    f7 = ws[2][i];
    f1 = thp_sub(f9, f8);
    f3 = thp_add(f3, bias);
    f6 = ws[6][i];
    f2 = thp_add(f7, f6);
    f0 = thp_sub(f7, f6);
    f5 = ws[1][i];
    f9 = thp_add(f3, f2);
    f1 = thp_add(f1, bias);
    f4 = ws[3][i];
    f0 = thp_msub(f0, thp_ps(THP_K27, THP_K27), f2);
    f6 = thp_sub(f3, f2);
    f3 = ws[5][i];
    f8 = thp_add(f1, f0);
    f2 = ws[7][i];
    f7 = thp_sub(f1, f0);
    f1 = thp_add(f3, f4);
    f3 = thp_sub(f3, f4);
    f0 = thp_add(f5, f2);
    f5 = thp_sub(f5, f2);
    f2 = thp_add(f0, f1);
    f4 = thp_sub(f0, f1);
    f1 = thp_add(f3, f5);
    out[0] = thp_add(f9, f2);
    f1 = thp_muls(f1, THP_K28);
    out[7] = thp_sub(f9, f2);
    f3 = thp_madd(f3, thp_ps(THP_K30, THP_K30), f1);
    f3 = thp_sub(f3, f2);
    f5 = thp_msub(f5, thp_ps(THP_K29, THP_K29), f1);
    out[1] = thp_add(f8, f3);
    f4 = thp_msub(f4, thp_ps(THP_K27, THP_K27), f3);
    out[6] = thp_sub(f8, f3);
    out[2] = thp_add(f7, f4);
    f5 = thp_add(f5, f4);
    out[3] = thp_sub(f6, f5);
    out[4] = thp_add(f6, f5);
    out[5] = thp_sub(f7, f4);
}

/* After an MCU row: restart-interval countdown, then advance the row counters. */
static void thp_end_mcu(JpegDec *dec) {
    u8 c;

    if (dec->unk_41E != 0) {
        dec->restartLeft--;
        if (dec->restartLeft == 0) {
            dec->restartLeft = dec->restart;
            dec->unk_414 = 0x21;
            for (c = 0; c < dec->unk_41C; c++) {
                THP_COMP_PRED(dec, c) = 0;
            }
        }
    }
}

/* Decode one MCU row and inverse-transform every block into the planar component buffers
   (8 bytes per block row, the component width apart). */
void fn_8003AB08(JpegDec *dec) {
    ThpPs ws[8][4];
    ThpPs out[8];
    u32 gqr5 = fzgx_platform_get_gqr(5);
    u32 gqr6 = fzgx_platform_get_gqr(6);
    u8 mcu;
    u8 b;
    u8 c;

    for (mcu = 0; mcu < dec->unk_7A0; mcu++) {
        u8 blk = 0;

        for (b = 0; b < THP_NBLOCKS(dec); b++) {
            fn_8003B63C((u8 *)dec, dec->pad_790[b], (s16 *)dec->blocks[b]);
        }
        for (c = 0; c < dec->unk_41C; c++) {
            u32 stride = DEC_COMP(dec)[c].width;
            u8 *dest = DEC_COMP(dec)[c].dest;
            s32 row = (s32)dec->unk_7AA >> (dec->unk_41B - THP_COMP_V(dec, c));
            u8 v;

            for (v = 0; v < (s32)DEC_COMP(dec)[c].unk_14; v++, row += 8) {
                s32 col = mcu * THP_COMP_HPIX(dec, c);
                u8 h;

                for (h = 0; h < (s32)DEC_COMP(dec)[c].unk_10; h++, col += 8) {
                    s32 i;
                    s32 j;

                    thp_idct_rows(dec->blocks[blk + h],
                                  (const f32 *)&dec->pad_0[THP_COMP_TQ(dec, c) << 8], ws, gqr5);
                    for (i = 0; i < 4; i++) {
                        u8 *p = dest + col + row * stride + i * 2;

                        thp_idct_cols(ws, i, out);
                        for (j = 0; j < 8; j++, p += stride) {
                            thp_psq_st(gqr6, p, out[j]);
                        }
                    }
                }
                blk += (u8)DEC_COMP(dec)[c].unk_10;
            }
        }
        thp_end_mcu(dec);
    }
    /* Retail also returns unk_7A6 >= the MCU row count; the callers declare void. */
    dec->unk_7A6++;
    dec->unk_7AA += dec->unk_7A8;
}

/* Same as fn_8003AB08, but writes each block as two 8x4 tiles of a GX I8 texture: rows 0-3
   at the block's tile, 8 bytes apart, and rows 4-7 four tile rows (4 * width) below. */
void fn_8003B010(JpegDec *dec) {
    ThpPs ws[8][4];
    ThpPs out[8];
    u32 gqr5 = fzgx_platform_get_gqr(5);
    u32 gqr6 = fzgx_platform_get_gqr(6);
    u8 mcu;
    u8 b;
    u8 c;

    for (mcu = 0; mcu < dec->unk_7A0; mcu++) {
        u8 blk = 0;

        for (b = 0; b < THP_NBLOCKS(dec); b++) {
            fn_8003B63C((u8 *)dec, dec->pad_790[b], (s16 *)dec->blocks[b]);
        }
        for (c = 0; c < dec->unk_41C; c++) {
            u32 stride = DEC_COMP(dec)[c].width;
            u8 *dest = DEC_COMP(dec)[c].dest;
            s32 row = (s32)dec->unk_7AA >> (dec->unk_41B - THP_COMP_V(dec, c));
            u8 v;

            for (v = 0; v < (s32)DEC_COMP(dec)[c].unk_14; v++, row += 8) {
                s32 col = (mcu * THP_COMP_HPIX(dec, c)) << 2;
                u8 h;

                for (h = 0; h < (s32)DEC_COMP(dec)[c].unk_10; h++, col += 0x20) {
                    s32 i;
                    s32 j;

                    thp_idct_rows(dec->blocks[blk + h],
                                  (const f32 *)&dec->pad_0[THP_COMP_TQ(dec, c) << 8], ws, gqr5);
                    for (i = 0; i < 4; i++) {
                        u8 *top = dest + stride * row + col + i * 2;
                        u8 *bottom = top + stride * 4;

                        thp_idct_cols(ws, i, out);
                        for (j = 0; j < 4; j++) {
                            thp_psq_st(gqr6, top + j * 8, out[j]);
                            thp_psq_st(gqr6, bottom + j * 8, out[j + 4]);
                        }
                    }
                }
                blk += (u8)DEC_COMP(dec)[c].unk_10;
            }
        }
        thp_end_mcu(dec);
    }
    /* Retail also returns unk_7A6 >= the MCU row count; the callers declare void. */
    dec->unk_7A6++;
    dec->unk_7AA += dec->unk_7A8;
}

#define THP_CR_R 1.4026f
#define THP_CR_G (-0.71414f)
#define THP_CB_G (-0.34414f)
#define THP_CB_B 1.772f

/* YCbCr -> RGB for four pixels of one row into an RGBA8 texture tile: A,R pairs at out,
   G,B pairs at out + 0x20. Each Cb/Cr sample serves two horizontally adjacent pixels. */
void fn_8003BCE4(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha) {
    u32 gqr2 = fzgx_platform_get_gqr(2);
    ThpPs cb = thp_sub(thp_psq_l(gqr2, u), thp_ps(128.0f, 128.0f));
    ThpPs cr = thp_sub(thp_psq_l(gqr2, v), thp_ps(128.0f, 128.0f));
    f32 a = gqr_load(gqr2, alpha, 0);
    s32 k;

    for (k = 0; k < 2; k++) {
        ThpPs lum = thp_psq_l(gqr2, y + k * 2);
        f32 b = k == 0 ? cb.p0 : cb.p1;
        f32 r = k == 0 ? cr.p0 : cr.p1;
        ThpPs blue = thp_ps(THP_CB_B * b + lum.p0, THP_CB_B * b + lum.p1);
        ThpPs green = thp_ps(THP_CR_G * r + lum.p0, THP_CR_G * r + lum.p1);
        ThpPs red = thp_ps(THP_CR_R * r + lum.p0, THP_CR_R * r + lum.p1);

        green = thp_ps(THP_CB_G * b + green.p0, THP_CB_G * b + green.p1);
        thp_psq_st(gqr2, out + k * 4, thp_ps(a, red.p0));
        thp_psq_st(gqr2, out + k * 4 + 0x20, thp_ps(green.p0, blue.p0));
        thp_psq_st(gqr2, out + k * 4 + 2, thp_ps(a, red.p1));
        thp_psq_st(gqr2, out + k * 4 + 0x22, thp_ps(green.p1, blue.p1));
    }
}

/* fn_8003BCE4 without horizontal chroma subsampling: one Cb/Cr sample per pixel. */
void fn_8003BD78(u8 *out, u8 *y, u8 *u, u8 *v, u8 *alpha) {
    u32 gqr2 = fzgx_platform_get_gqr(2);
    f32 a = gqr_load(gqr2, alpha, 0);
    s32 k;

    for (k = 0; k < 2; k++) {
        ThpPs cb = thp_sub(thp_psq_l(gqr2, u + k * 2), thp_ps(128.0f, 128.0f));
        ThpPs cr = thp_sub(thp_psq_l(gqr2, v + k * 2), thp_ps(128.0f, 128.0f));
        ThpPs lum = thp_psq_l(gqr2, y + k * 2);
        ThpPs blue = thp_madd(cb, thp_ps(THP_CB_B, THP_CB_B), lum);
        ThpPs green = thp_madd(cr, thp_ps(THP_CR_G, THP_CR_G), lum);
        ThpPs red = thp_madd(cr, thp_ps(THP_CR_R, THP_CR_R), lum);

        green = thp_madd(cb, thp_ps(THP_CB_G, THP_CB_G), green);
        thp_psq_st(gqr2, out + k * 4, thp_ps(a, red.p0));
        thp_psq_st(gqr2, out + k * 4 + 0x20, thp_ps(green.p0, blue.p0));
        thp_psq_st(gqr2, out + k * 4 + 2, thp_ps(a, red.p1));
        thp_psq_st(gqr2, out + k * 4 + 0x22, thp_ps(green.p1, blue.p1));
    }
}

/* XOR of GQR4..GQR7 (ranking_d.c folds it into a seed). */
u32 fn_8003D4C0(void) {
    return fzgx_platform_get_gqr(4) ^ fzgx_platform_get_gqr(5) ^ fzgx_platform_get_gqr(6) ^
           fzgx_platform_get_gqr(7);
}
#endif
