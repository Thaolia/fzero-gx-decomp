#ifndef REL_TITLE_NAME_ENTRY_OPTION_H
#define REL_TITLE_NAME_ENTRY_OPTION_H

#include "types.h"

/* Hand-owned: one entry of the name-entry option tables, lbl_8_data_A1E8 (two tables of four,
 * selected by fn_8_F9E4; clear_name_entry_flag resets `cleared`). Outside MWCC lbl_8_data_A1E8 is
 * defined as NameEntryOption[8] (data/lbl_8_data_8420.c), since `text` holds pointers. */
typedef struct NameEntryOption {
    u16 cleared;
    u16 code;
    const u8 *text[4];
} NameEntryOption;

#endif
