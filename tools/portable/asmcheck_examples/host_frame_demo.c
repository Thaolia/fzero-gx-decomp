/* Host C of PAL main_rel fn_1_7C1E8 (initialises two 12-byte entries), written for tools/portable/asmcheck_examples/frame_fn_1_7C1E8.json.
 * The retail function is a test of the asmcheck interpreter more than a game function: it has an stfd + psq_st frame save of f31, a
 * `bl _savegpr_26` / `bl _restgpr_26` pair that keeps the argument in r27, a call of fn_1_4630 that is only a `bl` inside the module (no
 * relocation record) and a memset on the block it returned. Not part of any build. */
typedef struct FrameEnt {
    void *block;
    float f;
    short a;
    short b;
} FrameEnt;

typedef struct FrameDesc {
    unsigned w0;
    float f1;
    unsigned w2;
} FrameDesc;

extern int lbl_801A6410;
extern FrameDesc lbl_1_data_1EF5C;
extern void *fn_1_4630(int handle, int count, const void *desc, int size);
extern void *memset(void *p, int c, unsigned long n);

void fn_1_7C1E8(FrameEnt *p) {
    signed char i;
    for (i = 0; i < 2; i++, p++) {
        p->block = fn_1_4630(lbl_801A6410, 4, &lbl_1_data_1EF5C, 0x68);
        memset(p->block, 0xFF, 4);
        p->f = 17.320507f;
        p->a = -0x2000;
        p->b = 0x2000;
    }
}

/* PAL main_rel fn_1_72980: calls fn_80073778(element i, i) for i below a count the object's selector picks from a 6-byte-stride table.
 * No psq in it: only the `bl _savegpr_27` / `bl _restgpr_27` pair, with the argument kept in r27 across the call (the case the old
 * tool failed: its stub for the helper poisoned r3 before `mr r27, r3`). */
typedef struct FrameObj {
    unsigned char pad[0xDC];
    int sel;
} FrameObj;

extern unsigned char lbl_1_data_1D9B8[18];
extern void fn_80073778(void *element, int index);

void fn_1_72980(FrameObj *p) {
    int i;
    for (i = 0; i < lbl_1_data_1D9B8[p->sel * 6 + 5]; i++) {
        fn_80073778((char *)p + 0x20 * i, i);
    }
}

/* PAL main_rel fn_1_81808: one call of the DOL memcpy (fn_80008BA8) with a 4-byte table of .data as the source. */
extern unsigned char lbl_1_data_2065C[1024];   /* the table is 4 bytes; 1024 makes the harness snapshot / restore it with a block copy */
extern void *memcpy(void *dst, const void *src, unsigned long n);

void fn_1_81808(void *dst) {
    memcpy(dst, lbl_1_data_2065C, 4);
}
