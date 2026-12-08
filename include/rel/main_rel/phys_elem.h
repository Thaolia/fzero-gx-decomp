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
 *   +0x15C  s32 frame counter of a type-2 object (fn_1_E2DCC, fn_1_DE9C4)
 *   +0x160  four pointer slots of a type-2 object (fn_1_E2DCC writes them, fn_1_DE9C4 reads them): the ColiAnim
 *           curves and the three Vec3 of the course's Record38. 4 bytes each on retail, 8 on the host
 *   +0x170  Vec velocity of the last car hit (fn_1_DFBBC, read by effect_car.c fn_1_69BCC). A type-2 object is
 *           hit like any other (its flags have 0x200), so on retail the Vec sits right after its slots
 *   +0x17C..+0x19F  unused on retail: no access through an element pointer reaches it, neither in phys.c and
 *                   bg_for.c nor in the other users of fn_1_E54A8 (bg_cas: +0x154, effect_car: +0x138 and the
 *                   +0x170 Vec, archive/ghost: accessors only, story: +0x54, +0x138 and fn_1_E57C4)
 *   +0x1A0, +0x1A4  f32 of type 0 and 5 (fn_1_E252C, E5CC4Obj)
 *
 * On the host a pointer is 8 bytes aligned to 8, so the four slots end at +0x180 instead of +0x170 and a Vec
 * left at +0x170 would sit on slots 2 and 3 (fn_1_DFBBC wrote the car's velocity over the Vec3 pointers of a
 * type-2 object: M-144). The host layout is therefore
 *   +0x144  padding (the hit pointer does not fit before the mask at +0x148)
 *   +0x160..+0x17F  the four pointer slots
 *   +0x180  the hit pointer (shared by every view)
 *   +0x188  the last-hit Vec (PHYS_HIT_VEL_OFS)
 * with every other retail offset, and the element size, retail's on both layouts. A view that names a slot
 * checks it with PHYS_SLOT_CHECK, a view that names the Vec with PHYS_HIT_VEL_CHECK. */
#if FZGX_RETAIL_LAYOUT
#define PHYS_KIND_HIT_FIELDS(T, kind, hit) u32 kind; T *hit;
#define PHYS_HIT_SLOT(T, hit) u8 pad_180[0x8];
#define PHYS_HIT_TAIL(T, hit, gap)
#define PHYS_HIT_CHECK(V, hit) CHECK_OFFSET(V, hit, 0x144)
#define PHYS_HIT_VEL_OFS 0x170
/* The last-hit Vec of a view that goes on to name the hit pointer: PHYS_HIT_VEL_RETAIL where retail has it (+0x170),
 * PHYS_HIT_VEL_HOST after PHYS_HIT_TAIL (host +0x188). */
#define PHYS_HIT_VEL_RETAIL(V, name) V name;
#define PHYS_HIT_VEL_HOST(V, name)
/* The Vec of a view that ends with it. */
#define PHYS_HIT_VEL_ALONE(V, name) V name;
#else
#define PHYS_KIND_HIT_FIELDS(T, kind, hit) u32 kind; u8 pad_144[0x4];
#define PHYS_HIT_SLOT(T, hit) T *hit;
#define PHYS_HIT_TAIL(T, hit, gap) u8 pad_host_gap[gap]; T *hit;
#define PHYS_HIT_CHECK(V, hit) CHECK_OFFSET_FIXED(V, hit, 0x180)
#define PHYS_HIT_VEL_OFS 0x188
#define PHYS_HIT_VEL_RETAIL(V, name) u8 pad_hit_vel[0xC];
#define PHYS_HIT_VEL_HOST(V, name) V name;
#define PHYS_HIT_VEL_ALONE(V, name) u8 pad_hit_vel[PHYS_HIT_VEL_OFS - 0x170]; V name;
#endif
#define PHYS_HIT_VEL_CHECK(V, name) CHECK_OFFSET_FIXED(V, name, PHYS_HIT_VEL_OFS)

/* Slot `i` of a type-2 object: `i` pointers of this target after +0x160. */
#define PHYS_SLOT_OFS(i) (0x160 + (i) * sizeof(void *))
#define PHYS_SLOT_CHECK(V, field, i) CHECK_OFFSET_FIXED(V, field, PHYS_SLOT_OFS(i))

/* The last-hit Vec starts after the four slots, and the host's after the hit pointer (the element ends at +0x1A0
 * for them: +0x1A0 and +0x1A4 hold floats). Checked on every target, the retail ones included. */
typedef char phys_elem_vel_after_slots[(PHYS_SLOT_OFS(4) <= PHYS_HIT_VEL_OFS) ? 1 : -1];
typedef char phys_elem_vel_before_floats[(PHYS_HIT_VEL_OFS + 12 <= 0x1A0) ? 1 : -1];
#if !FZGX_RETAIL_LAYOUT
typedef char phys_elem_vel_after_hit[(0x180 + sizeof(void *) <= PHYS_HIT_VEL_OFS) ? 1 : -1];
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
