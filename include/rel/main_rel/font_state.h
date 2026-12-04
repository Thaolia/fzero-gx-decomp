#ifndef REL_MAIN_REL_FONT_STATE_H
#define REL_MAIN_REL_FONT_STATE_H

#include "types.h"

/* Hand-owned: the font state object lbl_1_bss_4B9CC (retail 0x5C bytes). font.c defines it as a
 * FontState; the PAL/JP copies (font_regional.c) reach it through the same type. The vertex callback
 * is a pointer, so on LP64 unk_54 and unk_58 sit past their retail offsets: a view with a u32 at 0x54
 * would write into the pointer's padding. */
typedef struct FontColor {
    u8 r, g, b, a;
} FontColor;

/* font.h's FontDrawPacket and FontVertex, named by tag so that this header needs no include path */
struct FontDrawPacket;
struct FontVertex;
typedef void (*FontVertexCallback)(const struct FontDrawPacket *packet, struct FontVertex *vertices);

typedef struct FontState {
    f32 home_x;
    f32 x;
    f32 y;
    s16 font;
    s16 rotation;
    FontColor color;
    FontColor color_add;
    f32 z;
    f32 scale_x;
    f32 scale_y;
    f32 space_scale;
    f32 alpha;
    u32 flags;
    s16 width;
    s16 shadow_x;
    s16 shadow_y;
    u8 align;
    s8 page;
    f32 shadow_alpha;
    f32 spacing;
    f32 line_spacing;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    u8 unk_47;
    s16 unk_48;
    s16 unk_4A;
    s16 unk_4C;
    s16 unk_4E;
    f32 unk_50;
    FontVertexCallback unk_54;
    u32 unk_58;
} FontState;

#endif  // REL_MAIN_REL_FONT_STATE_H
