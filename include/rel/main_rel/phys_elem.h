#ifndef REL_MAIN_REL_PHYS_ELEM_H
#define REL_MAIN_REL_PHYS_ELEM_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* One 0x1A8-byte element of the six physics object tables at lbl_1_bss_7AE88 (phys.c allocates and walks
 * them; bg_for.c collides cars with them). Each translation unit names the fields it uses in its own view,
 * all of them at the offsets below; the pointer to the car hit last sits at retail +0x144. A pointer is
 * 8 bytes aligned to 8 on the host, so there it starts at +0x140 and swallows the 4 padding bytes in front
 * of it: every other offset, and the element size, are retail's on both layouts. */
#if FZGX_RETAIL_LAYOUT
#define PHYS_HIT_CAR_FIELDS(T) u8 pad_140[0x4]; T *hit_car;
#else
#define PHYS_HIT_CAR_FIELDS(T) T *hit_car;
#endif

typedef struct {
    u8 pad_0[0x140];
    PHYS_HIT_CAR_FIELDS(void)
    u32 hit_mask;
    u8 pad_14C[0x1A8 - 0x14C];
} PhysElem;

CHECK_SIZE_FIXED(PhysElem, 0x1A8);
CHECK_OFFSET_FIXED(PhysElem, hit_mask, 0x148);

#endif
