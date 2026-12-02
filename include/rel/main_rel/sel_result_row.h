#ifndef REL_MAIN_REL_SEL_RESULT_ROW_H
#define REL_MAIN_REL_SEL_RESULT_ROW_H

#include "types.h"
#include "font.h"

/* Hand-owned: the results row fn_1_144F40 builds on its stack and hands to fn_1_145B58 .. fn_1_1498B8
 * (sel_static_disp_b.c and its regional variant). Every callee views the same type; the two name
 * pointers are real pointers, so offsets past 0x28 are the host's, retail's on a 32-bit target. */
#define SEL_RESULT_ROW_FIELDS \
    s32 x;          /* 0x00 */ \
    s32 y;          /* 0x04 */ \
    s32 unk_8;      /* 0x08 */ \
    s32 unk_C;      /* 0x0C */ \
    s32 unk_10;     /* 0x10 */ \
    s32 unk_14;     /* 0x14 */ \
    f32 unk_18;     /* 0x18 */ \
    f32 unk_1C;     /* 0x1C */ \
    s32 unk_20;     /* 0x20 */ \
    s32 unk_24;     /* 0x24 */ \
    char *unk_28;   /* 0x28: Entry.unk_8 text */ \
    const char *unk_2C; /* 0x2C: GamePlayer.unk_0 (player name) */ \
    u32 unk_30;     /* 0x30 */ \
    u8 unk_34;      /* 0x34 */ \
    u8 unk_35;      /* 0x35 */ \
    u8 unk_36; \
    u8 unk_37; \
    u8 unk_38; \
    u8 unk_39; \
    u8 pad_3A[2]; \
    u32 unk_3C;     /* 0x3C */ \
    u16 unk_40;     /* 0x40 */ \
    u16 unk_42[5];  /* 0x42 */ \
    s32 unk_4C;     /* 0x4C */ \
    u8 pad_50[4]; \
    u16 unk_54;     /* 0x54 */ \
    u8 unk_56[5];   /* 0x56 */ \
    u8 pad_5B; \
    s32 unk_5C;     /* 0x5C */ \
    u8 unk_60; \
    u8 unk_61; \
    u16 unk_62; \
    s32 unk_64; \
    s32 unk_68; \
    s32 unk_6C; \
    s32 unk_70; \
    s32 unk_74; \
    s32 unk_78; \
    FontDrawPacket packet[3]; /* 0x7C */

typedef struct SelResultRow {
    SEL_RESULT_ROW_FIELDS
} SelResultRow;

#endif  // REL_MAIN_REL_SEL_RESULT_ROW_H
