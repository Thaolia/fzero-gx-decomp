#ifndef REL_MAIN_REL_RANKING_ENTRIES_H
#define REL_MAIN_REL_RANKING_ENTRIES_H

#include "types.h"

/* Hand-owned: lbl_1_bss_8F428 is four ranking entries (0x140 bytes on PowerPC). The generated
 * Obj_1_bss_8F428 flattens them into one 0x140-byte struct, which is wrong off MWCC where the lg handle at +4
 * widens each entry to 0x58 bytes. Under MWCC the retail definition (data/lbl_1_bss_8F428.c) stays and
 * RANKING_ENTRIES views it. Elsewhere the object is `ranking_entries`, and ranking.c reaches it only through
 * RANKING_ENTRIES (it must not use the generated lbl_1_bss_8F428 name). Checks are in the data unit. */
typedef struct RankingEntry {
    u32 unk_0;
    uptr unk_4;  /* lg handle, -1 when the slot is free */
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u8 unk_30;
    u8 pad_31[0x3];
    f32 unk_34;
    u8 pad_38[0x14];
    u8 unk_4C;
    u8 pad_4D[0x3];
} RankingEntry;

#define RANKING_ENTRY_COUNT 4

#ifdef __MWERKS__
#define RANKING_ENTRIES ((RankingEntry *)&lbl_1_bss_8F428)
#define RANKING_ENTRIES_SIZE sizeof(lbl_1_bss_8F428)
#else
extern RankingEntry ranking_entries[RANKING_ENTRY_COUNT];
#define RANKING_ENTRIES ranking_entries
#define RANKING_ENTRIES_SIZE sizeof(ranking_entries)
#endif

#endif  // REL_MAIN_REL_RANKING_ENTRIES_H
