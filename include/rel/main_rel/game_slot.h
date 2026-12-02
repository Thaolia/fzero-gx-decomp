#ifndef REL_MAIN_REL_GAME_SLOT_H
#define REL_MAIN_REL_GAME_SLOT_H

#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/game_player.h"

/* Hand-owned: lbl_1_bss_525C, the race slot table (0x198 bytes), defined in game.c.
 * Thirty slots led by a record pointer (the pointer widens on LP64, so the table is not 0x198
 * bytes there), then a copy of the local player's GamePlayer and the run flags. car.c, winning.c,
 * rob.c and live_camera.c name its members instead of viewing it by PowerPC offset; the retail
 * offsets are checked below (skipped where pointers are wider than 4 bytes).
 *
 * Include this header before rel/main_rel/car.h or live_camera.h: they declare the same object
 * as Obj_1_bss_525C, which is an alias of GameSlotTable here (FZGX_TYPEDEF_ guard). */

typedef struct GameSlotEntry {
    void *unk_0;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7[0x1];
} GameSlotEntry;

typedef struct GameSlotTable {
    GameSlotEntry entries[30];
    GamePlayer player;
    u8 unk_190;
    u8 unk_191;
    u8 unk_192;
    u8 pad_193[0x1];
    u8 unk_194[4];
} GameSlotTable;

CHECK_SIZE(GameSlotEntry, 0x8);
CHECK_SIZE(GameSlotTable, 0x198);
CHECK_OFFSET(GameSlotTable, player, 0xF0);
CHECK_OFFSET(GameSlotTable, unk_190, 0x190);
CHECK_OFFSET(GameSlotTable, unk_192, 0x192);
CHECK_OFFSET(GameSlotTable, unk_194, 0x194);

#ifndef FZGX_TYPEDEF_Obj_1_bss_525C
#define FZGX_TYPEDEF_Obj_1_bss_525C
typedef GameSlotTable Obj_1_bss_525C;
#endif

extern GameSlotTable lbl_1_bss_525C;

#endif
