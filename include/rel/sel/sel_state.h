#ifndef REL_SEL_SEL_STATE_H
#define REL_SEL_SEL_STATE_H

#include "types.h"

/* Hand-owned: the selection state the sel module shares with main_rel, 0x14C bytes at
 * lbl_1_bss_8B3A0 (defined by src/rel/main_rel/data/lbl_1_bss_8B3A0.c as Obj_1_bss_8B3A0).
 * sel.c and sel_b.c read it through several per-function views; the course table pointer at
 * 0xA4 widens on LP64, so every field after it moves and a view that treats 0xA4 as padding reads
 * the wrong bytes. Every sel view therefore names a member of this one type, whose layout agrees
 * with Obj_1_bss_8B3A0 on both ABIs. Members are named by their retail offset. */

typedef struct SelStatePlayer {
    u8 pad_0[0x2];
    s16 car;
    u8 pad_4[0x4];
    u8 unk_8;
    u8 pad_9[0x17];
} SelStatePlayer;

typedef struct SelStateRecord {
    s16 unk_0;
    u8 pad_2[0x1A];
} SelStateRecord;

/* One course entry of the table at SelState.unk_A4. */
typedef struct SelStateCourse {
    s16 unk_0;
    u8 pad_2[0x12];
    s16 unk_14;
    u8 unk_16;
    u8 unk_17;
    u8 pad_18;
    u8 unk_19;
    u8 unk_1A;
    u8 pad_1B[0x5];
    u16 unk_20;
    u8 unk_22;
    u8 pad_23;
    SelStateRecord unk_24[4];
} SelStateCourse;

typedef struct SelState {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    SelStatePlayer players[4];
    s16 unk_8C;
    s16 unk_8E;
    s16 unk_90;
    s16 unk_92;
    u32 unk_94;
    u32 unk_98;
    u8 pad_9C[0x2];
    u8 unk_9E;
    u8 unk_9F[4];
    u8 pad_A3[0x1];
    SelStateCourse *unk_A4;
    u8 pad_A8[0x38];
    u32 unk_E0[4];
    u32 unk_F0[4];
    u32 unk_100[4];
    u32 unk_110[4];
    u32 unk_120;
    u32 unk_124;
    u8 unk_128;
    u8 unk_129;
    u8 unk_12A;
    u8 unk_12B;
    s16 unk_12C;
    s16 unk_12E;
    s16 unk_130;
    s16 unk_132;
    s16 unk_134;
    s16 unk_136;
    s16 unk_138;
    s16 unk_13A;
    s16 unk_13C;
    u8 pad_13E[0x2];
    u32 unk_140;
    s16 unk_144;
    s16 unk_146;
    s16 unk_148;
    u8 pad_14A[0x2];
} SelState;

/* The object as this type: sel.c declares lbl_1_bss_8B3A0 as SelState itself, sel_b.c reaches it
 * through the generated Obj_1_bss_8B3A0 declaration of main_rel. */
#define SEL_STATE (*(SelState *)&lbl_1_bss_8B3A0)

#endif  // REL_SEL_SEL_STATE_H
