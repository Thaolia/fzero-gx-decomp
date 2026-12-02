#ifndef REL_MAIN_REL_GAME_PLAYER_H
#define REL_MAIN_REL_GAME_PLAYER_H

#include "types.h"
#include "layout_check.h"

/* Hand-owned: the per-player record (0xA0 bytes on retail) shared by the game task object
 * (game_task.h) and the race slot table (game_slot.h). */

typedef struct GamePlayer {
    uptr unk_0;
    u16 unk_4;
    u16 unk_6;
    u8 unk_8;
    u8 unk_9[5];
    u8 unk_E[5];
    u8 unk_13[5];
    u16 unk_18[5];
    u16 unk_22;
    u32 unk_24[5];
    u32 unk_38[5];
    u16 unk_4C[5];
    u8 pad_56[0x2];
    u32 unk_58;
    u8 pad_5C[0x1C];
    u32 unk_78;
    u8 unk_7C;
    u8 unk_7D;
    u8 unk_7E;
    u8 pad_7F[0x1];
    u8 unk_80;
    u8 unk_81;
    u8 unk_82;
    u8 unk_83;
    u16 unk_84;
    s16 unk_86;
    u16 unk_88;
    u16 unk_8A;
    s16 unk_8C;
    s16 unk_8E;
    u32 unk_90;
    u32 unk_94;
    s16 unk_98;
    u16 unk_9A;
    s16 unk_9C;
    u16 unk_9E;
} GamePlayer;

CHECK_SIZE(GamePlayer, 0xA0);

#endif
