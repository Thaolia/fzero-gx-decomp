#ifndef REL_MAIN_REL_CAMERA_PRESET_H
#define REL_MAIN_REL_CAMERA_PRESET_H

#include "types.h"

/* Hand-owned: the camera transition presets lbl_1_data_3A2C (5 entries) and lbl_1_data_3BD0 (14 entries, game mode
 * 14). Retail stores them as numbers (0x54 bytes each); fn_1_AEB8/fn_1_AFC8 read them through their own views, so
 * the data must hold native numbers on the host too (a disc-order byte list read as f32/s16 gives garbage). The
 * extern declarations in the generated camera.h name only the table structs; the definitions include this file. */
struct CamPresetKey {
    u32 flags;
    f32 pos[3];
    f32 at[3];
    f32 fov;
    s16 roll;
    s16 pad_2A;
};

struct CamPresetEntry {
    s32 duration;
    f32 rate;
    struct CamPresetKey key[2];
    s16 kind;
    s16 pad_52;
};

struct CamPresetTable5 {
    struct CamPresetEntry entry[5];
};

struct CamPresetTable14 {
    struct CamPresetEntry entry[14];
};

#endif
