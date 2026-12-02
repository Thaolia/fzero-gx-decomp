#ifndef REL_MAIN_REL_PHYS_POOL_H
#define REL_MAIN_REL_PHYS_POOL_H

#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/data/lbl_1_rodata_6A98.h"

/* Hand-owned: main_rel's literal pool at lbl_1_rodata_6780. phys.c and bg_for.c read it through
 * views based at lbl_1_rodata_6780 that run on into the separately defined literals after it, and
 * phys.c reads past 0x6780 + 0x250 into lbl_1_rodata_69D0/6A98, tables that hold string pointers.
 * Under MWCC the literals are the retail objects (the data unit). Outside MWCC lbl_1_rodata_6780 is
 * one PhysLiteralPool covering the pointer-free run 0x6780..0x69CF (copies of the named literals,
 * which stay defined), and the views read lbl_1_rodata_6A98's words by name, never at a PowerPC
 * offset from the pool. */
typedef struct PhysLiteralPool {
    f32 v_6780[6];
    f64 v_6798;   /* bg_for.c reads it as a double: 0x3E800000 0x00000000 */
    f32 v_67A0[2];
    f32 v_67A8[3];
    f32 v_67B4[19];
    f64 v_6800;
    f32 v_6808[20];
    f64 v_68D8;   /* phys.c's debug page reads it as a double: 216.0 */
    f32 v_68E0[77];
    f32 v_6994;
    f32 v_6998[13];
    f32 v_69CC;
} PhysLiteralPool;

CHECK_OFFSET_FIXED(PhysLiteralPool, v_6798, 0x18);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_67A8, 0x28);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_6800, 0x80);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_6808, 0x88);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_68D8, 0xD8);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_68E0, 0xE0);
CHECK_OFFSET_FIXED(PhysLiteralPool, v_69CC, 0x24C);
CHECK_SIZE_FIXED(PhysLiteralPool, 0x250);

/* A literal word of lbl_1_rodata_6A98 (named by its retail offset in that table) read as f32. */
#define PHYS_6A98_F32(field) (*(const f32 *)&lbl_1_rodata_6A98.field)

#endif  // REL_MAIN_REL_PHYS_POOL_H
