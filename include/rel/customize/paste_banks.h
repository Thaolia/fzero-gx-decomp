#ifndef REL_CUSTOMIZE_PASTE_BANKS_H
#define REL_CUSTOMIZE_PASTE_BANKS_H

#include "types.h"

/* lbl_3_bss_87000: the two memory card rows' emblem banks (emb_paste_editor.c's fn_3_F984 fills
   them, emb_memcard.c draws from them), then the loaded list. */
typedef struct PasteBank {
    u16 count;
    u8 pad_2[0x2];
    u8 *data;
    void **items;
} PasteBank;

/* The loaded list is the third bank (`banks[2]`: count, flags = data, items): the editor indexes with
   `unk_3C % 3`, so the array has three entries. With two, GCC takes `banks[2]` as out of bounds. */
typedef struct PasteBanks {
    PasteBank banks[3];
    u8 pad_24[0x1C];
} PasteBanks;

#endif
