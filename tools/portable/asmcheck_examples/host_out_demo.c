/* Host C of PAL main_rel functions that call a function which stores through pointer arguments, and one that the TU itself defines, written
 * for tools/portable/asmcheck_examples/*.json (round 14, H8). Names are the retail PAL ones; the callee DEFINITIONS are host code of the
 * example, not retail evidence: the harness replaces them with the spec's stubs. Not part of any build. */
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct OutRec {
    u32 w[8];
} OutRec;

extern OutRec lbl_1_bss_8F3FC;
s32 fn_1_156218(s32 arg, OutRec *rec, void *b40, void *b8);

/* PAL fn_1_156218 fills three caller buffers (the 0x20-byte record at the first, 0x38-byte scratch areas at the others); only the
 * record is read afterwards. The body here is a stand-in: the example's spec stubs it, which needs "host_defined". */
s32 fn_1_156218(s32 arg, OutRec *rec, void *b40, void *b8) {
    int i;
    for (i = 0; i < 8; i++) {
        rec->w[i] = (u32)(arg + i);
    }
    return arg != 0;
}

/* PAL main_rel fn_1_156198: fetch a record through fn_1_156218's out pointers and keep it in a bss object (returned). */
OutRec *fn_1_156198(s32 arg) {
    unsigned char b8[0x38];
    unsigned char b40[0x38];
    OutRec rec;

    if (fn_1_156218(arg, &rec, b40, b8) == 0) {
        return 0;
    }
    lbl_1_bss_8F3FC = rec;
    return &lbl_1_bss_8F3FC;
}

/* PAL main_rel fn_1_2A500 (collision query, 78 instructions): calls fn_1_8627C for a table entry, fn_1_15578 with TEN arguments (the last two
 * on the stack, at 8(r1) and 12(r1)) that stores through two of them (a 12-byte record, read and written, and a float), then the DOL
 * square root lbl_8006D0B4; stores its float result through the last argument. fn_1_8627C and fn_1_15578 are stand-ins defined in this TU
 * (the example's spec stubs them: "host_defined"). */
typedef struct CollObj {
    unsigned char pad0[4];
    s16 idx;
    unsigned char pad6[0x498 - 6];
    u32 w498;
} CollObj;

typedef struct CollBase {
    unsigned char pad[0x98];
    u32 w98;
    unsigned char area[0x20];
} CollBase;

extern f32 lbl_1_rodata_84C;
extern f32 lbl_1_rodata_854;
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern f32 lbl_8006D0B4(f32 x);
CollBase *fn_1_8627C(s16 idx);
s32 fn_1_15578(u32 *rec, const f32 *b, f32 *o, s32 a3, s32 a4, void *area, u32 w98, s32 z, u32 s0, CollObj *obj);

CollBase *fn_1_8627C(s16 idx) {
    static CollBase stand_in;
    return &stand_in;
}

s32 fn_1_15578(u32 *rec, const f32 *b, f32 *o, s32 a3, s32 a4, void *area, u32 w98, s32 z, u32 s0, CollObj *obj) {
    *o = 0.5f;
    return a3 + a4 + (s32)z + (s32)w98 + (s32)s0 + (obj != 0);
}

s32 fn_1_2A500(CollObj *obj, f32 *a, const f32 *b, s32 a3, s32 a4, f32 *out) {
    CollBase *base;
    u32 rec[3];
    f32 o10;
    f32 dx, dy, dz, len;
    f32 res;
    s32 hit;

    base = fn_1_8627C(obj->idx);
    lbl_8006DAEC();
    __builtin_memcpy(rec, a, 12);
    if (fn_1_15578(rec, b, &o10, a3, a4, base->area, base->w98, 0, obj->w498, obj) != 0) {
        dx = a[0] - b[0];
        dy = a[1] - b[1];
        dz = a[2] - b[2];
        len = lbl_8006D0B4(dx * dx + dy * dy + dz * dz);
        __builtin_memcpy(a, rec, 12);
        hit = 1;
        res = (lbl_1_rodata_854 - o10) * len;
    } else {
        hit = 0;
        res = lbl_1_rodata_84C;
    }
    lbl_8006DB30();
    *out = res;
    return hit;
}
