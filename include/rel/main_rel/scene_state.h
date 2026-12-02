#ifndef REL_MAIN_REL_SCENE_STATE_H
#define REL_MAIN_REL_SCENE_STATE_H

#include "types.h"
#include "rel/main_rel/cloth_entry.h"

/* Hand-owned: the tail of the stage object lbl_1_data_2A7E0.unk_3C that mdlload.c, bg_lig.c and
 * phys.c reach by raw offset (the stage object is a different type per scene; this is the view of
 * the one that holds the light/cloth table). Retail offsets hold on every target: nothing before the
 * table is a pointer, and LightClothEntry keeps its 0xAC stride. */
typedef struct SceneLightState {
    u8 pad_0[0xE7E0];
    s32 light_count;                  /* 0xE7E0 */
    LightClothEntry lights[32];       /* 0xE7E4 */
    u32 unk_FD64;                     /* 0xFD64: -1 after fn_1_D3C04 */
    u8 pad_FD68[0x18];                /* no code reads 0xFD68..0xFD80 (checked bg_lig*.c, mdlload.c, phys.c); the object is 0xFD80 bytes (stages 6 and 7, fn_1_9AABC) */
} SceneLightState;

CHECK_OFFSET_FIXED(SceneLightState, light_count, 0xE7E0);
CHECK_OFFSET_FIXED(SceneLightState, lights, 0xE7E4);
CHECK_OFFSET_FIXED(SceneLightState, unk_FD64, 0xFD64);
CHECK_SIZE_FIXED(SceneLightState, 0xFD80);

#endif
