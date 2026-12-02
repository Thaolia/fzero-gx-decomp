#ifndef REL_MAIN_REL_FONT_INFO_H
#define REL_MAIN_REL_FONT_INFO_H

#include "types.h"
#include "layout_check.h"

/* font table entry, .data 1AEA8[44]; hand-owned: font.c defines the table, driver.c indexes it. */
typedef struct FontInfo {
    s32 image;
    u8 width;
    u8 height;
    s32 first;
    s32 last;
    s8 columns;
    s8 rows;
    f32 cell_w;
    f32 cell_h;
    f32 unk_1C;
    f32 unk_20;
    char *name;
    u16 tex_size;
    u16 *kana;
    s16 *kana_image;
    f32 scale;
} FontInfo;

CHECK_SIZE(FontInfo, 0x38);
CHECK_OFFSET(FontInfo, name, 0x24);
CHECK_OFFSET(FontInfo, kana, 0x2C);
CHECK_OFFSET(FontInfo, scale, 0x34);

#endif
