#ifndef REL_MAIN_REL_CAR_PANEL_H
#define REL_MAIN_REL_CAR_PANEL_H

#include "types.h"

/* Hand-owned: the per-player panel record fn_1_8CED0 sets up, fn_1_8D0A4 gives a texture buffer
 * (fn_1_8D168 frees it) and fn_1_8D3F8 draws from. Retail packs the panels 0x64 bytes apart, the
 * buffer pointer in the last word. Where pointers are 8 bytes the record is 0x68 bytes, so arrays
 * of panels and every step between them use sizeof(CarPanel), never the PowerPC stride; offsets
 * inside a panel (the fields before 0x60) are the same on both targets. */
typedef struct CarPanel {
    u8 pad_0[0x60];
    uptr result;  /* fn_1_8D0A4's buffer, 0 when the panel has no size */
} CarPanel;

#endif  // REL_MAIN_REL_CAR_PANEL_H
