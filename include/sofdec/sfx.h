#ifndef SOFDEC_SFX_H
#define SOFDEC_SFX_H

#include "types.h"

typedef struct SFXZObject SFXZObject;

struct SFXZObject {
    s32 active;
    s32 z_bit;
    s32 tag_info_set;
    u8 *tag_data;
    s32 tag_size;
    u8 reserved_14[4];
    s32 header_info_set;
    u8 *header_data;
    s32 header_size;
    u8 reserved_24[4];
    s32 frame_info_set;
    u8 *frame_data;
    s32 frame_size;
    u8 reserved_34[8];
    f32 near_clip;
    f32 far_clip;
};

/* The pool of z-clip objects (`lbl_12_bss_568`, retail 0x230 bytes: three header words, eight 0x44-byte
 * objects). fn_12_4938 sets it up, fn_12_48C4 hands out a free object, fn_12_48A0 releases it. The layout
 * checks are in data/lbl_12_bss_568.c. */
typedef struct SFXZPool {
    s32 count;       /* objects in use */
    s32 zmode;       /* 1: the converters take the plain z table */
    s32 max_objects; /* 8 */
    SFXZObject objects[8];
    u32 unk_22C;
} SFXZPool;

#endif
