#include "types.h"
#include "psvec_quant.h"
#include "layout_check.h"

/* The decoder context (JpegDec in THPDec_draw.c): Huffman tables at 0x420, components at 0x6C0.
 * ThpTable is THPDec_draw.c's ThpHuff: its first three words are pointers (bits, huffsize, huffcode). */
struct ThpTable {
    void *pad_0[3];
    u16 pad_C;
    u8 pad_E[0x2];
    uptr unk_10;
    s32 unk_14[0x12];
    u32 unk_5c[0x13];
};

struct ThpMcuComp {
    u8 pad_0[4];
    u8 dc_table;
    u8 ac_table;
    s16 predictor;
    s32 pad_8[2];
    u8 *pad_10[2];
    s32 pad_18[6];
};

struct ThpRoot {
    f32 quant[0x100];
    u8 *ptr;
    u8 *scan;
    u8 pad_408[0x18];
    struct ThpTable table[4];
    struct ThpMcuComp comps[3];
};

#define THP_DC_OFS ((s32)LAYOUT_OFFSETOF(struct ThpRoot, comps[0].dc_table))

struct BlockState {
    u8 dc_table;
    u8 ac_table;
    s16 predictor;
    u8 pad_4[sizeof(struct ThpMcuComp) - 4];
};

struct BlockStates {
    u8 pad_0[LAYOUT_OFFSETOF(struct ThpRoot, comps[0].dc_table)];
    struct BlockState block[0x100];
};

#ifdef __MWERKS__
typedef char thp_mcu_layout_check[(sizeof(struct ThpTable) == 0xA8 && sizeof(struct ThpMcuComp) == 0x30 &&
                                   LAYOUT_OFFSETOF(struct ThpRoot, table) == 0x420 && THP_DC_OFS == 0x6C4) ? 1 : -1];
#endif

extern u8 lbl_8008FF50[];
extern f32 lbl_801A7194;
extern f32 lbl_801A7198;
extern f32 lbl_801A719C;
extern f32 lbl_801A71A0;
struct fn_8003D42C_Arg0;
extern u32 fn_8003D42C(struct fn_8003D42C_Arg0 *arg0);

u32 fn_8003B798(uptr arg0, u32 arg1);
s32 fn_8003B8A8(struct ThpRoot *self, u8 index);
s32 fn_8003B930(sptr value, struct ThpTable *data);

void fn_8003B63C(u8 *self, u8 idx, s16 *out) {
    u8 *tab;
    struct ThpTable *d;
    s32 off;
    s32 n;
    struct BlockStates *state;
    s16 v;
    s32 i;
    s32 r;
    s32 m;
    s32 w;
    s32 t;
    u8 selector;

    __dcbz(out, 0);
    off = idx * (s32)sizeof(struct ThpMcuComp);
    tab = self + off;
    selector = (tab[THP_DC_OFS] & 0x7F) << 1;
    __dcbz(out, 0x20);
    n = fn_8003B8A8((struct ThpRoot *)self, selector);
    __dcbz(out, 0x40);
    v = 0;
    __dcbz(out, 0x60);
    d = (struct ThpTable *)(self + (u8)((tab[THP_DC_OFS + 1] << 1) + 1) * (s32)sizeof(struct ThpTable) +
                             (s32)LAYOUT_OFFSETOF(struct ThpRoot, table));
    if (n != 0) {
        v = fn_8003B798((uptr)self, n & 0xFF);
        if (__cntlzw(v) > (32 - n)) {
            v = (-1 << n) + v;
            v++;
        }
    }
    {
        state = (struct BlockStates *)(self + off);
        v = state->block[0].predictor + v;
        state->block[0].predictor = v;
        out[0] = v;
    }
    i = 1;
    while (i < 64) {
        r = fn_8003B930((sptr)self, d);
        m = r & 0xF;
        t = r >> 4;
        if (m != 0) {
            i += t;
            w = fn_8003B798((uptr)self, m);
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

u32 fn_8003B798(uptr arg0, u32 arg1) {
    u32 v;
    u32 n;
    s32 i;

    v = fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    n = arg1 & 0xFF;
    if (n == 1) {
        return v;
    }
    if (n == 2) {
        return (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    }
    if (n == 3) {
        v = (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
        return (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    }
    v = (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    v = (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    v = (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    if (n == 4) {
        return v;
    }
    for (i = 4; i < (s32)n; i++) {
        v = (v << 1) + fn_8003D42C((struct fn_8003D42C_Arg0 *)arg0);
    }
    return v;
}

s32 fn_8003B8A8(struct ThpRoot *self, u8 index) {
    struct ThpTable *table;
    sptr value;
    u32 i;

    table = &self->table[index];
    i = 1;
    value = fn_8003D42C((struct fn_8003D42C_Arg0 *)self);
    while (value > table->unk_14[i]) {
        value <<= 1;
        value |= fn_8003D42C((struct fn_8003D42C_Arg0 *)self);
        i++;
    }
    return ((u8 *)(value + table->unk_5c[i]))[table->unk_10];
}

s32 fn_8003B930(sptr value, struct ThpTable *data) {
    u8 *cursor;
    int result;
    int index;
    index = 1;
    result = fn_8003D42C((struct fn_8003D42C_Arg0 *)value);
    cursor = (u8 *)data + 4;

    while (result > *(int *)(cursor + LAYOUT_OFFSETOF(struct ThpTable, unk_14))) {
        result <<= 1;
        result |= fn_8003D42C((struct fn_8003D42C_Arg0 *)value);
        cursor += 4;
        index += 1;
    }
    return *(u8 *)((((result) + (data->unk_5c[index])) + data->unk_10));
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
