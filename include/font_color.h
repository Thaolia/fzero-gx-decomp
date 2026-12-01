#ifndef FONT_COLOR_H
#define FONT_COLOR_H

#include "types.h"

/* fn_1_49514/fn_1_49528/fn_1_4D274/fn_1_4D4C8 (font.c) take the text colour by value. MWCC passes
   a structure by value as a pointer to a copy, and many callers were written passing the address
   of their own colour (an RGBA word or four RGBA bytes); a by-value call adds MWCC's copy. Under
   MWCC these callers keep the address and declare a pointer parameter (a compiler-diff device in
   each of them). Elsewhere the colour is passed by value: FONT_COLOR_WORD_AT(p) reads the RGBA
   word 0xRRGGBBAA at p (whatever the host byte order), FONT_COLOR_BYTES_AT(p) the bytes r, g, b, a
   at p. */
typedef struct FontColorRGBA {
    u8 r, g, b, a;
} FontColorRGBA;

#ifdef __MWERKS__
#define FONT_COLOR_WORD_AT(p) (p)
#define FONT_COLOR_BYTES_AT(p) (p)
#else
void fn_1_49514(FontColorRGBA color);
void fn_1_49528(FontColorRGBA color);
void fn_1_4D274(FontColorRGBA color, f32 value);
void fn_1_4D4C8(FontColorRGBA color, f32 z, f32 ofs);

static inline FontColorRGBA font_color_word(u32 rgba) {
    FontColorRGBA c;
    c.r = rgba >> 24;
    c.g = rgba >> 16;
    c.b = rgba >> 8;
    c.a = rgba;
    return c;
}

static inline FontColorRGBA font_color_bytes(const void *p) {
    const u8 *b = p;
    FontColorRGBA c;
    c.r = b[0];
    c.g = b[1];
    c.b = b[2];
    c.a = b[3];
    return c;
}

#define FONT_COLOR_WORD_AT(p) font_color_word(*(const u32 *)(p))
#define FONT_COLOR_BYTES_AT(p) font_color_bytes(p)
#endif

#endif
