#ifndef REL_MAIN_REL_GAME_LINK_H
#define REL_MAIN_REL_GAME_LINK_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned (the retail layout checks are in game.c: sel_b.c defines its own CHECK_* macros, so
 * this header must not include layout_check.h): the race/selection "link" descriptor passed to fn_1_12B120/fn_1_12B3BC/fn_1_12B3F8
 * and, as the task argument of the "SEL_WAIT" display task (fn_1_132488), to the car panel setup
 * functions of sel_static_disp.c. game.c defines it as lbl_1_bss_26C70, sel.c as lbl_10_bss_51B14.
 * Retail is 0x68 bytes; the pointer members (unk_4..unk_10, unk_1C..unk_24) widen on LP64, so the
 * floats and the player index after them move: name the members, never view it at PowerPC
 * offsets. The retail offsets are checked below (skipped where pointers are wider than 4 bytes). */

struct GameLinkSlot;
typedef u8 (*GameLinkTest)(struct GameLinkSlot *slot, void *arg);
typedef s32 (*GameLinkDone)(struct GameLinkSlot *slot, void *arg);

/* One player's "ready" slot (0x1C bytes in retail, four per course record). fn_1_12ECA8 arms it:
 * test/test_arg are polled by fn_1_12C060 every frame, done/done_arg run when the test succeeds. */
typedef struct GameLinkSlot {
    s16 state;
    u8 pad_2[2];
    u32 ticks;
    u8 armed;
    u8 pad_9[3];
    GameLinkTest test;
    void *test_arg;
    GameLinkDone done;
    void *done_arg;
} GameLinkSlot;

/* One player's pair of cars (the car and its extra part set) fn_1_12ECA8 records in
 * lbl_1_bss_8B5CC[player]; fn_1_12E468 reads it back through GameLinkSlot.done_arg. */
typedef struct GameLinkCars {
    void *first;
    void *extra;
} GameLinkCars;

/* The 0x94-byte course records lbl_1_bss_8B3A0.unk_A4 points at (21 of them, 0xC24 bytes in
 * retail): a 0x24-byte head, then the four player slots. */
typedef struct GameLinkRec {
    u8 head[0x24];
    GameLinkSlot slots[4];
} GameLinkRec;

#define GAME_LINK_RECS 21

typedef struct GameLink {
    s16 unk_0;
    u8 pad_2[2];
    u8 *unk_4;
    u8 *unk_8;
    void *unk_C;
    void *unk_10;
    s16 unk_14;
    s16 unk_16;
    u32 unk_18;
    GameLinkSlot *unk_1C;
    u8 *unk_20;
    u8 *unk_24;
    s32 unk_28;
    s32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    u32 unk_50[4];
    u32 unk_60;
    s16 unk_64;
    u8 pad_66[2];
} GameLink;

/* Index of the 0x24-byte head's end in a course record, and the strides, as constants the
 * views of sel.c/sel_b.c add to the record base: the host slots follow the pointer alignment. */
#if FZGX_RETAIL_LAYOUT
#define GAME_LINK_REC_SIZE 0x94
#define GAME_LINK_SLOT_SIZE 0x1C
#define GAME_LINK_SLOT_OFF 0x24
#else
#define GAME_LINK_REC_SIZE ((s32)sizeof(GameLinkRec))
#define GAME_LINK_SLOT_SIZE ((s32)sizeof(GameLinkSlot))
#define GAME_LINK_SLOT_OFF ((s32)__builtin_offsetof(GameLinkRec, slots))
#endif

#endif  // REL_MAIN_REL_GAME_LINK_H
