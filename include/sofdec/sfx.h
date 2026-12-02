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

/* The pool of alpha-table objects (`lbl_12_bss_4C0`, retail 0xA8 bytes: two header words, eight 0x14-byte
 * objects; no pointers, so retail's layout holds everywhere). fn_12_35F0 sets it up, fn_12_3570 hands out
 * a free object, fn_12_354C releases it. The layout checks are in data/lbl_12_bss_4C0.c. */
typedef struct SFXAlphaObject {
    s32 active;
    s32 changed; /* 1: the table must be rebuilt (fn_12_3508 clears it) */
    s32 mode;
    s32 low;
    s32 high;
} SFXAlphaObject;

typedef struct SFXAlphaPool {
    s32 count;       /* objects in use */
    s32 max_objects; /* 8 */
    SFXAlphaObject objects[8];
} SFXAlphaPool;

/* One plane of a decoded frame / output buffer. */
typedef struct SFXPlaneBuffer {
    void *pixels;
    s32 width;
    s32 height;
    s32 pitch;
} SFXPlaneBuffer;

/* The nine words at 0x50 of the frame block, filled by mwsfdsfx.c fn_12_35B08: the tag source
 * (pointer and size, from fn_12_7E8) and the player's picture parameters. */
typedef struct SFXFrameTail {
    u8 *tag_src;
    s32 tag_src_size;
    s32 word_2;
    s32 word_3;
    s32 picture_structure;
    s32 chroma_format;
    s32 word_6;
    s32 word_7;
    s32 word_8;
} SFXFrameTail;

/* The frame block the converters read (retail 0x78 bytes; `mode` 3 is the planar YCbCr frame). The
 * plane addresses are pointers, so on LP64 the block is wider and no raw offset reaches its fields. */
typedef struct SFXFrameInfo {
    s32 format;
    SFXPlaneBuffer y;
    SFXPlaneBuffer cb;
    SFXPlaneBuffer cr;
    u8 reserved_34[0x10];
    s32 field_44;
    s32 field_48;
    s32 color_adjustment;
    SFXFrameTail tail;
    s32 field_74;
} SFXFrameInfo;

#endif
