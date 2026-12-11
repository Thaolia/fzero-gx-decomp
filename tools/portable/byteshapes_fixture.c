/* FIXTURE for blobword_audit.py / byteorder_audit.py (class 13, "byte tables read as words"). NOT part of any build:
 * it is not in config/GFZE01/units.json and lives outside src/ and include/, so neither the build nor an audit's
 * tree walk reads it. Run it explicitly:
 *
 *   python3 tools/portable/blobword_audit.py --files tools/portable/byteshapes_fixture.c --all
 *   python3 tools/portable/byteorder_audit.py --files tools/portable/byteshapes_fixture.c --list
 *   python3 tools/portable/byteshapes_check.py        (both, against tools/portable/byteshapes_expected.txt)
 *
 * Every table holds retail's big-endian bytes (object `fx_sN_*`). On the little-endian host a native read wider than
 * a byte gives another value than on the console (0x1234 5678 reads as 0x78563412). A function `fx_pNN_*` is a
 * POSITIVE shape (the read is wrong on the host and an audit must say so), `fx_nNN_*` a NEGATIVE one (the read is
 * correct or is no read: an audit must stay silent). Do not "fix" the positives: they are the test input. */
#include "types.h"
#include "fzgx_endian.h"

void *memcpy(void *, const void *, unsigned long);

/* ---- objects: disc-order bytes, every aligned group changes value when byte-swapped ---- */
const u8 fx_s1_direct[16] = {0x00, 0x00, 0x01, 0x2C, 0x12, 0x34, 0x56, 0x78, 0x00, 0x00, 0x00, 0x07, 0xAB, 0xCD, 0xEF, 0x01};
const u8 fx_s2_local[16] = {0x00, 0x00, 0x01, 0x2D, 0x12, 0x34, 0x56, 0x79, 0x00, 0x00, 0x00, 0x08, 0xAB, 0xCD, 0xEF, 0x02};
const u8 fx_s3_global[16] = {0x00, 0x00, 0x01, 0x2E, 0x12, 0x34, 0x56, 0x7A, 0x00, 0x00, 0x00, 0x09, 0xAB, 0xCD, 0xEF, 0x03};
const u8 fx_s4_param[16] = {0x00, 0x00, 0x01, 0x2F, 0x12, 0x34, 0x56, 0x7B, 0x00, 0x00, 0x00, 0x0A, 0xAB, 0xCD, 0xEF, 0x04};
const u8 fx_s5_tbl_a[16] = {0x00, 0x00, 0x01, 0x30, 0x12, 0x34, 0x56, 0x7C, 0x00, 0x00, 0x00, 0x0B, 0xAB, 0xCD, 0xEF, 0x05};
const u8 fx_s5_tbl_b[16] = {0x00, 0x00, 0x01, 0x31, 0x12, 0x34, 0x56, 0x7D, 0x00, 0x00, 0x00, 0x0C, 0xAB, 0xCD, 0xEF, 0x06};
const u8 fx_s6_uptr_a[16] = {0x00, 0x00, 0x01, 0x32, 0x12, 0x34, 0x56, 0x7E, 0x00, 0x00, 0x00, 0x0D, 0xAB, 0xCD, 0xEF, 0x07};
const u8 fx_s6_uptr_b[16] = {0x00, 0x00, 0x01, 0x33, 0x12, 0x34, 0x56, 0x7F, 0x00, 0x00, 0x00, 0x0E, 0xAB, 0xCD, 0xEF, 0x08};
/* two f32 (1.0, 2.5), a count and two halves: not a float table for the W-float heuristic (50% of the groups plausible) */
const u8 fx_s7_record[16] = {0x3F, 0x80, 0x00, 0x00, 0x40, 0x20, 0x00, 0x00, 0x00, 0x00, 0x01, 0x23, 0x00, 0x01, 0x00, 0x02};
/* six big-endian floats (1.0, 2.5, 100.0, 0.5, 30.0, 4.0): the enemy_ctrl.c lbl_1_rodata_579C shape */
const u8 fx_s8_floats[24] = {0x3F, 0x80, 0x00, 0x00, 0x40, 0x20, 0x00, 0x00, 0x42, 0xC8, 0x00, 0x00,
                             0x3F, 0x00, 0x00, 0x00, 0x41, 0xF0, 0x00, 0x00, 0x40, 0x80, 0x00, 0x00};
const u8 fx_s8b_floats[24] = {0x3F, 0x80, 0x00, 0x00, 0x40, 0x20, 0x00, 0x00, 0x42, 0xC8, 0x00, 0x00,
                              0x3F, 0x00, 0x00, 0x00, 0x41, 0xF0, 0x00, 0x00, 0x40, 0x80, 0x00, 0x01};
const u8 fx_s9_member[16] = {0x00, 0x00, 0x01, 0x34, 0x12, 0x34, 0x56, 0x80, 0x00, 0x00, 0x00, 0x0F, 0xAB, 0xCD, 0xEF, 0x09};
const u8 fx_s10_return[16] = {0x00, 0x00, 0x01, 0x35, 0x12, 0x34, 0x56, 0x81, 0x00, 0x00, 0x00, 0x10, 0xAB, 0xCD, 0xEF, 0x0A};
/* s16 pairs read as words through a pointer table (M-128) */
const u8 fx_s11_pairs_a[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
const u8 fx_s11_pairs_b[8] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18};

/* two 12-byte rows {s16 id, s16 pad, u32 color} in disc order */
const u8 fx_s12_rows[24] = {0x00, 0x01, 0x00, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                            0x00, 0x02, 0x00, 0x00, 0xAA, 0xBB, 0xCC, 0xDD, 0x01, 0x02, 0x03, 0x04};
/* only the empty list: `id` -1 and zeros, the retail car_colchg.c lbl_1_data_1F644 shape */
const u8 fx_n13_empty[12] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* negatives: same kind of bytes, correct or no wide read */
const u8 fx_n1_bytes[16] = {0x00, 0x00, 0x01, 0x40, 0x12, 0x34, 0x56, 0x90, 0x00, 0x00, 0x00, 0x11, 0xAB, 0xCD, 0xEF, 0x0B};
const u8 fx_n2_copy[16] = {0x00, 0x00, 0x01, 0x41, 0x12, 0x34, 0x56, 0x91, 0x00, 0x00, 0x00, 0x12, 0xAB, 0xCD, 0xEF, 0x0C};
const u8 fx_n3_helper[16] = {0x00, 0x00, 0x01, 0x42, 0x12, 0x34, 0x56, 0x92, 0x00, 0x00, 0x00, 0x13, 0xAB, 0xCD, 0xEF, 0x0D};
const u8 fx_n3_helper_tbl_a[16] = {0x00, 0x00, 0x01, 0x43, 0x12, 0x34, 0x56, 0x93, 0x00, 0x00, 0x00, 0x14, 0xAB, 0xCD, 0xEF, 0x0E};
const u8 fx_n3_helper_tbl_b[16] = {0x00, 0x00, 0x01, 0x44, 0x12, 0x34, 0x56, 0x94, 0x00, 0x00, 0x00, 0x15, 0xAB, 0xCD, 0xEF, 0x0F};
u8 fx_n4_converted[16] = {0x00, 0x00, 0x01, 0x45, 0x12, 0x34, 0x56, 0x95, 0x00, 0x00, 0x00, 0x16, 0xAB, 0xCD, 0xEF, 0x10};
const u8 fx_n5_bytecallee[16] = {0x00, 0x00, 0x01, 0x46, 0x12, 0x34, 0x56, 0x96, 0x00, 0x00, 0x00, 0x17, 0xAB, 0xCD, 0xEF, 0x11};
const u8 fx_n6_palindrome[16] = {0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F, 0x7F, 0x7F, 0x7F, 0x55, 0x55, 0x55, 0x55};
const u32 fx_n7_words[4] = {0x0000012C, 0x12345678, 0x00000007, 0xABCDEF01};      /* host numbers, not bytes */
const void *const fx_n7_words_tbl[2] = {fx_n7_words, fx_n7_words};
const s16 fx_n9_halves[4] = {0x0102, 0x0304, 0x0506, 0x0708};      /* host numbers read at their own width */
/* record view over a table written for the typed read: FZGX_U8_PAIR puts the s16 bytes in host order */
typedef struct FxMenu {
    u8 a;
    u8 b;
    s16 id;
} FxMenu;
const u8 fx_n10_menu[8] = {2, 3, FZGX_U8_PAIR(0x00U, 0x6CU), 4, 5, FZGX_U8_PAIR(0x00U, 0x6DU)};
/* a record view that reaches past the end of the table (the retail section is one object, the port's is several) */
const u8 fx_n11_short[8] = {0x00, 0x00, 0x01, 0x48, 0x12, 0x34, 0x56, 0x98};
typedef struct FxSection {
    u8 head[8];
    u32 later;
    s16 more;
} FxSection;
const u8 fx_n8_hostbuf[16] = {0x00, 0x00, 0x01, 0x47, 0x12, 0x34, 0x56, 0x97, 0x00, 0x00, 0x00, 0x18, 0xAB, 0xCD, 0xEF, 0x12};

/* ---- S1: the cast is in the expression (caught by blobword W-cast and byteorder B-bytes already) ---- */
u32 fx_p01_direct(int i) {
    return ((const u32 *)fx_s1_direct)[i];
}

/* ---- S2: kept in a plain local pointer variable ---- */
u32 fx_p02_local(int i) {
    const void *p = fx_s2_local;
    const u32 *w = (const u32 *)p;
    return w[i];
}

/* ---- S2b: the same through a byte pointer (HEAD's B-bytes follows this one: a `u8 *` variable keeps the element size) ---- */
const u8 fx_s2b_local[16] = {0x00, 0x00, 0x01, 0x2D, 0x12, 0x34, 0x56, 0x79, 0x00, 0x00, 0x00, 0x08, 0xAB, 0xCD, 0xEF, 0x02};
u32 fx_p02b_local_bytes(int i) {
    const u8 *q = fx_s2b_local;
    return *(const u32 *)(q + i * 4);
}

/* ---- S3: kept in a global pointer variable, read in another function ---- */
const u8 *fx_s3_ptr = fx_s3_global;
u32 fx_p03_global(int i) {
    return *(const u32 *)(fx_s3_ptr + i * 4);
}

/* ---- S4: passed as `const void *`, the callee reads it wider ---- */
static u32 fx_p04_sum(const void *p, int n) {
    const u32 *w = (const u32 *)p;
    u32 s = 0;
    int i;
    for (i = 0; i < n; i++) {
        s += w[i];
    }
    return s;
}
u32 fx_p04_param(void) {
    return fx_p04_sum(fx_s4_param, 4);
}

/* ---- S5: element of a pointer table ---- */
const void *const fx_s5_tbl[2] = {fx_s5_tbl_a, fx_s5_tbl_b};
u32 fx_p05_table(int i) {
    return *(const u32 *)fx_s5_tbl[i];
}

/* ---- S6: address kept as an integer, `(uptr)lbl_x` in a table ---- */
uptr fx_s6_tbl[2] = {(uptr)fx_s6_uptr_a, (uptr)fx_s6_uptr_b};
u32 fx_p06_uptr(int i) {
    return ((const u32 *)fx_s6_tbl[i])[1];
}

/* ---- S7: cast to a record that has f32 members ---- */
typedef struct FxRec {
    f32 x;
    f32 y;
    u32 count;
    u16 a;
    u16 b;
} FxRec;
f32 fx_p07_record(void) {
    const FxRec *r = (const FxRec *)fx_s7_record;
    return r->x + r->y;
}

/* ---- S8: a table of big-endian floats read through a pointer-table reader (W-float, r660) ---- */
const void *const fx_s8_tbl[2] = {fx_s8_floats, fx_s8b_floats};
f32 fx_p08_floats(int t, int i) {
    return ((const f32 *)fx_s8_tbl[t])[i];
}

/* ---- S9: pointer kept in a record member (initialised statically) ---- */
typedef struct FxBuf {
    const void *data;
    int n;
} FxBuf;
const FxBuf fx_s9_buf = {fx_s9_member, 4};
u32 fx_p09_member(const FxBuf *b, int i) {
    return ((const u32 *)b->data)[i];
}

/* ---- S10: pointer returned by a function ---- */
static const void *fx_s10_get(void) {
    return fx_s10_return;
}
u32 fx_p10_return(int i) {
    return ((const u32 *)fx_s10_get())[i];
}

/* ---- S11: s16 pairs read as words through a pointer table (M-128) ---- */
const u8 *const fx_s11_tbl[2] = {fx_s11_pairs_a, fx_s11_pairs_b};
s16 fx_p11_pairs(int t, int i) {
    const s16 *h = (const s16 *)fx_s11_tbl[t];
    return h[i];
}

/* ---- S12: rows of a record array, the member read through a variable index ---- */
typedef struct FxRow {
    s16 id;
    s16 pad;
    u32 color;
    u32 other;
} FxRow;
u32 fx_p12_rows(int i) {
    const FxRow *rows = (const FxRow *)fx_s12_rows;
    return rows[i].color;
}

/* ================= negatives: every one of these must stay silent ================= */

/* N1: byte reads only */
u32 fx_n01_bytes(int i) {
    const u8 *p = fx_n1_bytes;
    return ((u32)p[0] << 8) | p[i];
}

/* N2: a copy into a byte buffer that is only read as bytes */
u8 fx_n02_memcpy(void) {
    u8 buf[16];
    memcpy(buf, fx_n2_copy, 16);
    return buf[3];
}

/* N3: reads through the host-correct helpers, directly, through a pointer variable and through a pointer table */
const void *const fx_n3_tbl[2] = {fx_n3_helper_tbl_a, fx_n3_helper_tbl_b};
u32 fx_n03_helper(int i) {
    const u8 *p = fx_n3_helper;
    return FZGX_BE32_LOAD(p + 4) + FZGX_BE32_LOAD(fx_n3_helper + 8) + FZGX_BE32_LOAD(fx_n3_tbl[i]);
}
f32 fx_n03_helper_f32(int i) {
    return FZGX_BE_F32_LOAD(((const u8 *)fx_n3_tbl[i]) + 4);
}

/* N4: converted in place at start-up (the AHX_TABLE_TO_HOST shape), then read natively through a pointer */
#ifdef __MWERKS__
#define FX_TABLE_TO_HOST(p, n) ((void)0)
#else
static void fx_table_to_host(void *base, int n) {
    u32 *p = base;
    int i;
    for (i = 0; i < n; i++) {
        p[i] = FZGX_BE32_LOAD(&p[i]);
    }
}
#define FX_TABLE_TO_HOST(p, n) fx_table_to_host((p), (n))
#endif
void fx_n04_init(void) {
    FX_TABLE_TO_HOST(fx_n4_converted, 4);
}
u32 fx_n04_converted(int i) {
    const void *p = fx_n4_converted;
    const u32 *w = p;
    return w[i];
}

/* N5: handed to a callee that reads bytes */
static u32 fx_n05_sum(const void *p, int n) {
    const u8 *b = (const u8 *)p;
    u32 s = 0;
    int i;
    for (i = 0; i < n; i++) {
        s += b[i];
    }
    return s;
}
u32 fx_n05_bytecallee(void) {
    return fx_n05_sum(fx_n5_bytecallee, 16);
}

/* N6: every aligned group is a palindrome: the same value either way */
u32 fx_n06_palindrome(int i) {
    const void *p = fx_n6_palindrome;
    return ((const u32 *)p)[i];
}

/* N7: a table of host numbers (u32 initialiser), reached through a pointer table */
u32 fx_n07_words(int i) {
    return *(const u32 *)fx_n7_words_tbl[i];
}

/* N8: the bytes are copied into a host buffer, which the code then converts word by word through the helper */
u32 fx_n08_hostbuf(void) {
    u8 buf[16];
    u32 w;
    memcpy(buf, fx_n8_hostbuf, 16);
    w = FZGX_BE32_LOAD(buf + 4);
    return w;
}

/* N9: an s16 table read as s16 through a pointer variable and a pointer table: the element width, the host value is right */
const s16 *const fx_n9_tbl[1] = {fx_n9_halves};
s16 fx_n09_halves(int i) {
    const s16 *h = fx_n9_halves;
    return h[i] + fx_n9_tbl[0][i];
}

/* N10: the initialiser is already written in host order for the typed read (FZGX_U8_PAIR) */
s16 fx_n10_hostfix(int i) {
    const FxMenu *m = (const FxMenu *)fx_n10_menu;
    return m[i].id;
}

/* N11: members of a record view that start at or after the end of the table are other objects */
u32 fx_n11_past_end(void) {
    const FxSection *s = (const FxSection *)fx_n11_short;
    return s->later + (u32)s->more;
}

/* N12: a raw word copy (value read, then stored unchanged): the byte order is kept */
const u8 fx_n12_src[16] = {0x00, 0x00, 0x01, 0x49, 0x12, 0x34, 0x56, 0x99, 0x00, 0x00, 0x00, 0x19, 0xAB, 0xCD, 0xEF, 0x13};
static void fx_n12_copy(void *to, const void *from, int n) {
    u32 *dst = to;
    const u32 *src = from;
    u32 a;
    int i;
    for (i = 0; i < n; i++) {
        a = src[i];
        dst[i] = a;
    }
}
void fx_n12_user(u32 *out) {
    fx_n12_copy(out, fx_n12_src, 4);
}

/* N13: the same view over a table whose bytes at the member's offset are zero (a variable index reaches only that row) */
u32 fx_n13_empty_list(int i) {
    const FxRow *rows = (const FxRow *)fx_n13_empty;
    return rows[i].color;
}
