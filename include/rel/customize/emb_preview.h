#ifndef REL_CUSTOMIZE_EMB_PREVIEW_H
#define REL_CUSTOMIZE_EMB_PREVIEW_H

#include "types.h"
#include "fzgx_interior.h"

/* Hand-owned: lbl_3_bss_7EDCC, the emblem editor's preview car (0xC bytes in retail). The data unit
 * (data/lbl_3_bss_7EDC0.c) defines it as this type outside MWCC, where the two pointers widen.
 * emb_memcard.c and emb_paste_editor.c keep per-function copies of it for MWCC; elsewhere they
 * name the members through EMB_PREVIEW_CAR. The layout checks are in the data unit. */
typedef struct EmbPreviewCar {
    void *unk_0;  /* car record (0x440 bytes): fn_3_11FF0 allocates it, fn_3_12910 frees it */
    void *unk_4;  /* fn_1_7F254's result, also kept in the car record at 0x3A4 */
    u8 unk_8;     /* fn_3_113AC: the card slot was saved to lbl_3_bss_87040 */
    u8 unk_9;     /* fn_3_113AC: restore the saved slot */
    u8 unk_A;     /* editor step (fn_3_FD30, fn_3_113AC, fn_3_11FF0) */
    u8 pad_B;
} EmbPreviewCar;

#ifndef __MWERKS__
FZGX_OWNER(lbl_3_bss_7EDCC);
#define EMB_PREVIEW_CAR (*(EmbPreviewCar *)lbl_3_bss_7EDCC__fzgx_owner)
#endif

#endif  // REL_CUSTOMIZE_EMB_PREVIEW_H
