#ifndef REL_MAIN_REL_PRINT_STATE_H
#define REL_MAIN_REL_PRINT_STATE_H

#include "types.h"

/* Entry of the print queue lbl_1_bss_70658 (0x100 entries, retail 0x10 bytes each): the print header of
 * lbl_1_bss_6F648 plus the string pointer. The pointer makes the entry 0x18 bytes on LP64, so the queue
 * is defined with this type, not as a byte array. driver.c, memcard.c and driver_regional.c keep their
 * own views of it with the same member order. */
typedef struct {
    u8 kind;
    u8 callback;
    u8 flags;
    u8 pad_3;
    s16 x;
    s16 y;
    s16 z;
    s16 pad_A;
    char *data;
} PrintEntry;

#endif
