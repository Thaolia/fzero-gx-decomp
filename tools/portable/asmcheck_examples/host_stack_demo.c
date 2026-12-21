/* Host C of PAL functions that need stack-passed arguments or a variadic parameter list, written for
 * tools/portable/asmcheck_examples/*.json (round 14, H8). Names are the retail PAL ones. Not part of any build. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

/* PAL main_rel fn_1_128B60: ten byte pointers (the last two arrive on the stack, 8(r1) and 12(r1) of the caller): three digits from the
 * LCG at lbl_801A63C0 in each of three groups (a digit, then the next two digits mod 10), three coin flips that set a slot to 15, a last
 * value below 20. */
extern u32 lbl_801A63C0;

static u32 rng_next15(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

void fn_1_128B60(u8 *a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5, u8 *a6, u8 *a7, u8 *a8, u8 *a9) {
    *a0 = rng_next15() % 10;
    *a1 = (*a0 + 1) % 10;
    *a2 = (*a0 + 2) % 10;
    *a3 = rng_next15() % 10;
    *a4 = (*a3 + 1) % 10;
    *a5 = (*a3 + 2) % 10;
    *a6 = rng_next15() % 10;
    *a7 = (*a6 + 1) % 10;
    *a8 = (*a6 + 2) % 10;
    if (rng_next15() & 1) {
        *a2 = 15;
    }
    if (rng_next15() & 1) {
        *a5 = 15;
    }
    if (rng_next15() & 1) {
        *a8 = 15;
    }
    *a9 = rng_next15() % 20;
}

/* PAL DOL OSReport (30 instructions): a variadic function. Its prologue saves f1..f8 only when CR1.EQ is set (the caller passes a
 * floating-point argument), stores r3..r10 and builds the EABI va_list {gpr = 1, fpr = 0, overflow area = the caller's parameter area,
 * register save area} that it hands to vprintf. */
extern int vprintf(const char *fmt, __builtin_va_list ap);

void OSReport(const char *msg, ...) {
    __builtin_va_list ap;

    __builtin_va_start(ap, msg);
    vprintf(msg, ap);
    __builtin_va_end(ap);
}

/* PAL main_rel fn_1_27DE4 (20 instructions): paired singles used as DATA. With bit 0x8000 of the first word clear it adds (a - b) to the
 * accumulator, a Vec at +0x1D4, where a is the Vec at +0x7C and b the Vec at +0x88: x and y through psq_l / ps_sub / ps_add / psq_st, z
 * through scalar loads. */
typedef float f32;

typedef struct PsVec {
    f32 x, y, z;
} PsVec;

typedef struct PsObj {
    u32 flags;
    unsigned char pad0[0x7C - 4];
    PsVec a;
    PsVec b;
    unsigned char pad1[0x1D4 - 0x94];
    PsVec acc;
} PsObj;

void fn_1_27DE4(PsObj *p) {
    PsVec d;

    if (p->flags & 0x8000) {
        return;
    }
    d.x = p->a.x - p->b.x;
    d.y = p->a.y - p->b.y;
    d.z = p->a.z - p->b.z;
    p->acc.x += d.x;
    p->acc.y += d.y;
    p->acc.z += d.z;
}

/* PAL DOL PSMTXIdentity (11 instructions): the 3x4 identity. Two lfs of the SDA constants 0.0 / 1.0, five psq_st of pairs, ps_merge01 /
 * ps_merge10: the zero pairs at m[0][2], m[1][0] ... only come out right if lfs filled BOTH slots of the register. The host C is the
 * textbook loop (the SDK's C_MTXIdentity), not a transcription of the paired-single code. */
void PSMTXIdentity(f32 m[3][4]) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
}
