#include "types.h"
#include "dolphin/thp/thp_dec.h"

/* byte and double views come first and are initialised in retail byte order (M-081); the u32 member keeps the alignment */
static const union { u8 v[0x50]; u32 w[20]; } fzgx_pool_rodata_lbl_8008FF50 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x00, 0x01, 0x08, 0x10, 0x09, 0x02, 0x03, 0x0A, 0x11, 0x18, 0x20, 0x19, 0x12, 0x0B, 0x04, 0x05,
    0x0C, 0x13, 0x1A, 0x21, 0x28, 0x30, 0x29, 0x22, 0x1B, 0x14, 0x0D, 0x06, 0x07, 0x0E, 0x15, 0x1C,
    0x23, 0x2A, 0x31, 0x38, 0x39, 0x32, 0x2B, 0x24, 0x1D, 0x16, 0x0F, 0x17, 0x1E, 0x25, 0x2C, 0x33,
    0x3A, 0x3B, 0x34, 0x2D, 0x26, 0x1F, 0x27, 0x2E, 0x35, 0x3C, 0x3D, 0x36, 0x2F, 0x37, 0x3E, 0x3F,
    0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F
}};
/* WARNING: compiler-diff device, not original code: the host table must hold real doubles (a u32 pair reads swapped on little-endian); MWCC keeps the 4-aligned u32 words (an f64 member raises the symbol's alignment in .comment) */
#ifdef __MWERKS__
static const u32 fzgx_pool_rodata_lbl_8008FF50_50[16] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FF00000, 0x0, 0x3FF63150, 0xC0000000, 0x3FF4E7AE, 0xA0000000, 0x3FF2D062, 0xE0000000,  /* fzgx-allow: A1 retail data bytes */
    0x3FF00000, 0x0, 0x3FE92469, 0xC0000000, 0x3FE1517A, 0x80000000, 0x3FD1A855, 0xE0000000  /* fzgx-allow: A1 retail data bytes */
};
#else
static const f64 fzgx_pool_rodata_lbl_8008FF50_50[8] = {
    1.0, 1.3870398998260498, 1.3065630197525024, 1.1758755445480347,  /* fzgx-allow: A1 retail data bytes */
    1.0, 0.78569495677948, 0.5411961078643799, 0.27589938044548035  /* fzgx-allow: A1 retail data bytes */
};
#endif

u8 fn_8003A4E8(JpegDec *d, u8 idx, u8 *counts);
u8 fn_8003A680(JpegDec *arg0, u8 arg1);
s32 fn_8003A760(JpegDec *arg0, u8 arg1);
s32 fn_8003A91C(JpegDec *d);

static inline s32 divUp(s32 a, s32 b) {
    a = b + a;
    return (a - 1) / b;
}

s32 fn_80039C40(JpegDec *d) {
    u8 i;
    u32 b;
    ThpComp *c;
    /* WARNING: compiler-diff device, not original code: lab_t0/lab_t1 carriers for divUp arguments; d->height and d->maxV * 8 written directly 16 diff lines, lab_t1 alone dropped 8 (divUp operand order a+b vs (a-1)+b) */
    u32 lab_t0;
    u32 lab_t1;
    /* WARNING: compiler-diff device, not original code: lab_t1_ divisor carrier; d->maxH / d->maxV passed directly 34 diff lines */
    u32 lab_t1_;
    u8 bb;

    d->ptr += 2;
    if (*d->ptr++ != 8) {
        return 4;
    }
    d->height = (d->ptr[0] << 8) | d->ptr[1];
    d->ptr += 2;
    d->width = (d->ptr[0] << 8) | d->ptr[1];
    d->ptr += 2;
    d->numComp = *d->ptr++;
    if (((3) != d->numComp) && (((d->numComp) != ((1))))) {
        return 6;
    }
    for (i = 0; i < d->numComp; i++) {
        (d->comps)[i].id = *d->ptr++;
        bb = *d->ptr++;
        (d->comps)[i].h = bb >> 4;
        (d->comps)[i].v = bb & 0xf;
        (d->comps)[i].tq = *d->ptr++;
    }
    d->maxH = 1;
    d->maxV = 1;
    for (i = 0; i < d->numComp; i++) {
        c = &d->comps[i];
        d->maxH = (d->maxH > c->h) ? d->maxH : c->h;
        d->maxV = (d->maxV > c->v) ? d->maxV : c->v;
    }
    lab_t0 = d->height;
    lab_t1 = d->maxV * 8;
    b = divUp(lab_t0, lab_t1);
    d->unk_7A8 = divUp(lab_t0, b);
    {
        u8 k;
        for (k = 0; k < d->numComp; k++) {
            lab_t1_ = d->maxH;
            (d->comps)[k].w8 = divUp(d->width * (d->comps)[k].h, lab_t1_);
            lab_t1_ = d->maxV;
            (d->comps)[k].hC = divUp(d->height * (d->comps)[k].v, lab_t1_);
        }
    }
    return 0;
}

s32 fn_80039E48(JpegDec *arg0) {
    u16 v2;
    u8 v4;
    u32 v5;
    u16 v20;
    u16 v19;
    u16 v22;
    union { f64 alignment; f32 values[64]; } quantBuffer;
    f64 *scale;
    v2 = (arg0->ptr[0] << 8) | arg0->ptr[1];
    arg0->ptr += 2;
    scale = (f64 *)(((const u8 *)&fzgx_pool_rodata_lbl_8008FF50_50));
    v2 -= 2;
    do {
        v4 = *arg0->ptr++;
        for (v5 = 0; (u16)v5 < 64; v5 += 8) {
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[v5]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 1)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 2)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 3)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 4)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 5)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 6)]] = (f32)(u32)*arg0->ptr++;
            quantBuffer.values[fzgx_pool_rodata_lbl_8008FF50.v[(u16)(v5 + 7)]] = (f32)(u32)*arg0->ptr++;
        }
        arg0->validQuantTabs |= 1 << v4;
        v20 = 0;
        for (v19 = 0; v19 < 8; v19++) {
            for (v22 = 0; v22 < 8; v22++) {
                arg0->quant[v4][v20] = ((f64 *)(((const u8 *)&fzgx_pool_rodata_lbl_8008FF50_50)))[v22] *
                    ((f64)quantBuffer.values[v20] * ((f64 *)(((const u8 *)&fzgx_pool_rodata_lbl_8008FF50_50)))[v19]);
                v20++;
            }
        }
        v2 -= 65;
    } while (v2);
    return 0;
}

u8 fn_8003A1CC(JpegDec *info) {
    u8 tabClass;
    u8 id;
    u8 i;
    u8 tabIndex;
    u8 err;
    u8 byte;
    u8 *bits;
    u16 length;
    u16 numVals;

    length = ((info->ptr[0] << 8) | info->ptr[1]);
    info->ptr += 2;
    length -= 2;

    do {
        byte = *info->ptr++;
        bits = info->ptr;
        tabClass = byte >> 4;
        id = byte & 0xF;
        if (tabClass > 1 || id >= 2) {
            return 7;
        }
        tabIndex = (id << 1) + tabClass;

        numVals = 0;
        for (i = 0; i < 16; i++) {
            numVals += *info->ptr++;
        }
        info->huff[tabIndex].bits = bits;
        info->huff[tabIndex].vals = info->ptr;
        info->huff[tabIndex].numVals = numVals;
        for (i = 0; i < numVals; i++) {
            info->ptr++;
        }

        if ((err = fn_8003A4E8(info, tabIndex, bits)) != 0) {
            return err;
        }
        if ((err = fn_8003A680(info, tabIndex)) != 0) {
            return err;
        }
        fn_8003A760(info, tabIndex);
        length -= numVals + 17;
        info->validHuffmanTabs |= 1 << tabIndex;
    } while (length);

    return 0;
}

s32 fn_8003A3D4(JpegDec *d) {
    u8 count;
    u8 i;

    d->ptr += 2;
    count = *d->ptr++;
    if (count != d->numComp) {
        return 6;
    }

    for (i = 0; i < count; i++) {
        s32 hi;
        u16 val;
        s32 lo;
        u16 unk8;
        s16 shift;
        s32 diff;

        d->ptr++;
        val = *d->ptr++;
        hi = val >> 4;
        d->comps[i].dc = hi;
        lo = val & 0xF;
        d->comps[i].ac = lo;
        if (!(d->validHuffmanTabs & (1 << hi))) {
            return 9;
        }
        if (!(d->validHuffmanTabs & (1 << (lo + 1)))) {
            return 9;
        }

        diff = d->maxV - d->comps[i].v;
        unk8 = d->comps[i].w8;
        shift = 16 >> diff;
        d->comps[i].buf = d->heap;
        d->heap += ((u16)unk8) * ((u16)shift);
    }

    d->ptr += 3;
    return fn_8003A91C(d);
}
/* WARNING: compiler-diff device, not original code: opt_propagation off + opt_lifetimes off around this function (THP SDK source has no pragmas); without both 715 object diff lines, keeping only opt_lifetimes off 14 */
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 fn_8003A4E8(JpegDec *d, u8 idx, u8 *counts) {
    /* WARNING: compiler-diff device, not original code: one-field carrier; plain s8 c 50 diff lines */
    struct { s8 value; } c;
    s32 j;
    u32 t;
    s32 k;
    s32 i;
    s32 n = 0;
    sptr base;

    for (j = 1; j <= 16; j++) {
        n += ((j - 1)[counts]);
    }
    ((idx & 0xFF)[d->huff]).huffsize = (s8 *)d->heap;
    base = n + (uptr)d->heap;
    d->heap = (u8 *)(base + 1);
    t = 0;
    for (i = 1; i <= 16; i++) {
        n = ((i - 1)[counts]);
        c.value = i;
        for (k = 0; k != n; k++) {
            ((idx & 0xFF)[d->huff]).huffsize[t] = c.value;
            t++;
        }
    }
    ((idx & 0xFF)[d->huff]).huffsize[t] = 0;
    ((idx & 0xFF)[d->huff]).size_len = t;
    return 0;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

u8 fn_8003A680(JpegDec *arg0, u8 arg1) {
    s32 length;
    s32 k;
    s32 code;

    k = 0;
    length = arg0->huff[arg1].huffsize[0];
    while (arg0->huff[arg1].huffsize[k] != 0) {
        while (arg0->huff[arg1].huffsize[k] == length) {
            k++;
        }
        length++;
    }
    arg0->huff[arg1].huffcode = (s32 *)arg0->heap;
    arg0->heap += k * 4;
    k = 0;
    code = 0;
    length = arg0->huff[arg1].huffsize[0];
    while (arg0->huff[arg1].huffsize[k] != 0) {
        while (arg0->huff[arg1].huffsize[k] == length) {
            arg0->huff[arg1].huffcode[k++] = code;
            code++;
        }
        code <<= 1;
        length++;
    }
    return 0;
}

s32 fn_8003A760(JpegDec *arg0, u8 arg1) {
    ThpHuff *p = &arg0->huff[arg1];
    s32 acc = 0;
    s32 i;

    for (i = 1; i <= 16; i++) {
        if (p->bits[i - 1] != 0) {
            p->valptr[i - 1] = acc - p->huffcode[acc];
            acc += p->bits[i - 1];
            p->maxcode[i - 1] = p->huffcode[acc - 1];
        } else {
            p->maxcode[i - 1] = -1;
            p->valptr[i - 1] = -1;
        }
    }
    p->sentinel = 0xFFFFF;
    return 0;
}

#define CEIL_DIV(a, b) (((b) - 1 + (a)) / (b))

s32 fn_8003A91C(JpegDec *d) {
    u32 i;
    s32 n;

    d->mcux = CEIL_DIV(d->width, d->maxH * 8);
    d->mcuy = CEIL_DIV(d->height, d->maxV * 8);
    d->nblocks = 0;
    for (i = 0; i < d->numComp; i++) {
        ThpComp *c = &d->comps[i];
        c->cols = CEIL_DIV(d->width * c->h, d->maxH * 8);
        c->rows = CEIL_DIV(d->height * c->v, d->maxV * 8);
        c->hs = c->h;
        c->vs = c->v;
        c->blocks = c->hs * c->vs;
        c->hpix = c->hs << 3;
        n = c->blocks;
        if (d->nblocks + n > 16) {
            return 11;
        }
        while (n-- > 0) {
            d->mcu[d->nblocks++] = i;
        }
        c->pred = 0;
    }
    return 0;
}
