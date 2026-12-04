#ifndef REL_MAIN_REL_PHYS_ELEM_H
#define REL_MAIN_REL_PHYS_ELEM_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* One 0x1A8-byte element of the six physics object tables at lbl_1_bss_7AE88 (phys.c allocates and walks
 * them; bg_for.c collides cars and elements with them). Each translation unit names the fields it uses in
 * its own view, all of them at the offsets below.
 *
 *   +0x140  u32 kind mask (1 << kind, or 1 / 2 on course 6): fn_1_E1408 ANDs the masks of two elements
 *   +0x144  pointer to the object hit last (a car from fn_1_DFBBC, an element from fn_1_E1408); read by
 *           fn_1_DCFA4. A 4-byte slot on retail.
 *   +0x148  u32 mask of the car indices hit (fn_1_DFBBC; fn_1_E57C4 returns it)
 *   +0x170  Vec velocity of the last car hit (fn_1_DFBBC)
 *   +0x17C..+0x19F  unused on retail: no access through an element pointer reaches it, neither in phys.c and
 *                   bg_for.c nor in the other users of fn_1_E54A8 (bg_cas: +0x154, effect_car: +0x138 and the
 *                   +0x170 Vec, archive/ghost: accessors only, story: +0x54, +0x138 and fn_1_E57C4)
 *
 * A pointer is 8 bytes aligned to 8 on the host and would swallow the kind mask and the padding after it, so
 * there the pointer lives in the unused +0x180 slot and +0x144 stays padding: every retail offset, and the
 * element size, are retail's on both layouts, and the one pointer slot is shared by every view. */
#if FZGX_RETAIL_LAYOUT
#define PHYS_KIND_HIT_FIELDS(T, kind, hit) u32 kind; T *hit;
#define PHYS_HIT_SLOT(T, hit) u8 pad_180[0x8];
#define PHYS_HIT_TAIL(T, hit, gap)
#define PHYS_HIT_CHECK(V, hit) CHECK_OFFSET(V, hit, 0x144)
#else
#define PHYS_KIND_HIT_FIELDS(T, kind, hit) u32 kind; u8 pad_144[0x4];
#define PHYS_HIT_SLOT(T, hit) T *hit;
#define PHYS_HIT_TAIL(T, hit, gap) u8 pad_host_gap[gap]; T *hit;
#define PHYS_HIT_CHECK(V, hit) CHECK_OFFSET_FIXED(V, hit, 0x180)
#endif

/* +0x140..+0x147 of a view: the kind mask and, on retail, the pointer. */
#define PHYS_HIT_CAR_FIELDS(T) PHYS_KIND_HIT_FIELDS(T, kind_mask, hit_car)
/* +0x180..+0x187 of a view that spans the whole element. */
#define PHYS_HIT_CAR_SLOT(T) PHYS_HIT_SLOT(T, hit_car)

typedef struct {
    u8 pad_0[0x140];
    PHYS_HIT_CAR_FIELDS(void)
    u32 hit_mask;
    u8 pad_14C[0x180 - 0x14C];
    PHYS_HIT_CAR_SLOT(void)
    u8 pad_188[0x1A8 - 0x188];
} PhysElem;

CHECK_SIZE_FIXED(PhysElem, 0x1A8);
CHECK_OFFSET_FIXED(PhysElem, kind_mask, 0x140);
CHECK_OFFSET_FIXED(PhysElem, hit_mask, 0x148);
PHYS_HIT_CHECK(PhysElem, hit_car);

#endif
