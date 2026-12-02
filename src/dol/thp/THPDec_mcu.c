#include "types.h"
#include "psvec_quant.h"
#include "layout_check.h"
#include "dolphin/thp/thp_dec.h"

extern u8 lbl_8008FF50[];
extern f32 lbl_801A7194;
extern f32 lbl_801A7198;
extern f32 lbl_801A719C;
extern f32 lbl_801A71A0;
extern u32 fn_8003D42C(JpegDec *arg0);

u32 fn_8003B798(JpegDec *arg0, u32 arg1);
s32 fn_8003B8A8(JpegDec *self, u8 index);
s32 fn_8003B930(JpegDec *value, ThpHuff *data);

#define THP_COMP_OFS(field) ((s32)LAYOUT_OFFSETOF(JpegDec, comps[0].field))

void fn_8003B63C(JpegDec *self, u8 idx, s16 *out) {
    u8 *tab;
    ThpHuff *d;
    s32 off;
    u8 *state;
    s32 n;
    s16 v;
    s32 i;
    s32 r;
    s32 m;
    s32 w;
    s32 t;
    u8 selector;

    __dcbz(out, 0);
    off = idx * (s32)sizeof(ThpComp);
    tab = (u8 *)self + off;
    selector = (tab[THP_COMP_OFS(dc)] & 0x7F) << 1;
    __dcbz(out, 0x20);
    n = fn_8003B8A8(self, selector);
    __dcbz(out, 0x40);
    v = 0;
    __dcbz(out, 0x60);
    d = &self->huff[(u8)((tab[THP_COMP_OFS(ac)] << 1) + 1)];
    if (n != 0) {
        v = fn_8003B798(self, n & 0xFF);
        if (__cntlzw(v) > (32 - n)) {
            v = (-1 << n) + v;
            v++;
        }
    }
    {
        state = (u8 *)self + off;
        v = *(s16 *)(state + THP_COMP_OFS(pred)) + v;
        *(s16 *)(state + THP_COMP_OFS(pred)) = v;
        out[0] = v;
    }
    i = 1;
    while (i < 64) {
        r = fn_8003B930(self, d);
        m = r & 0xF;
        t = r >> 4;
        if (m != 0) {
            i += t;
            w = fn_8003B798(self, m);
            if (__cntlzw(w) > (32 - m)) {
                w = (-1 << m) + w;
                w++;
            }
            out[(lbl_8008FF50)[i]] = w;
        } else {
            if (t == 15) {
                i += 15;
            } else {
                break;
            }
        }
        i++;
    }
}

u32 fn_8003B798(JpegDec *arg0, u32 arg1) {
    u32 v;
    u32 n;
    s32 i;

    v = fn_8003D42C((JpegDec *)arg0);
    n = arg1 & 0xFF;
    if (n == 1) {
        return v;
    }
    if (n == 2) {
        return (v << 1) + fn_8003D42C((JpegDec *)arg0);
    }
    if (n == 3) {
        v = (v << 1) + fn_8003D42C((JpegDec *)arg0);
        return (v << 1) + fn_8003D42C((JpegDec *)arg0);
    }
    v = (v << 1) + fn_8003D42C((JpegDec *)arg0);
    v = (v << 1) + fn_8003D42C((JpegDec *)arg0);
    v = (v << 1) + fn_8003D42C((JpegDec *)arg0);
    if (n == 4) {
        return v;
    }
    for (i = 4; i < (s32)n; i++) {
        v = (v << 1) + fn_8003D42C((JpegDec *)arg0);
    }
    return v;
}

s32 fn_8003B8A8(JpegDec *self, u8 index) {
    ThpHuff *table;
    s32 value;
    u32 i;

    table = &self->huff[index];
    i = 1;
    value = fn_8003D42C((JpegDec *)self);
    while (value > table->maxcode[i - 1]) {
        value <<= 1;
        value |= fn_8003D42C((JpegDec *)self);
        i++;
    }
    return *(u8 *)((uptr)(value + table->valptr[i - 1]) + (uptr)table->vals);
}

s32 fn_8003B930(JpegDec *value, ThpHuff *data) {
    int result;
    int index;
    index = 1;
    result = fn_8003D42C((JpegDec *)value);

    while (result > data->maxcode[index - 1]) {
        result <<= 1;
        result |= fn_8003D42C((JpegDec *)value);
        index += 1;
    }
    return *(u8 *)((uptr)(result + data->valptr[index - 1]) + (uptr)data->vals);
}

void fn_8003B9AC(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 k0 = lbl_801A7194;
    register f32 k1 = lbl_801A7198;
    register f32 k2 = lbl_801A719C;
    register f32 k3 = lbl_801A71A0;
    u32 i;

    for (i = 0; i < n; i += 4) {
        psq2_merge4(d, a, b, c, k0, k1, k2, k3)
    }
}

void fn_8003BB30(register void *d, register void *a, register void *b, register void *c, u32 n) {
    register f32 k0 = lbl_801A7194;
    register f32 k1 = lbl_801A7198;
    register f32 k2 = lbl_801A719C;
    register f32 k3 = lbl_801A71A0;
    register f32 t1, t2, t3;
    u32 i;

    psq27_merge2_setup(k1, k2, k3)
    for (i = 0; i < n; i += 2) {
        psq27_merge2(d, a, b, c, k0, t1, t2, t3)
    }
}
