/* PAL (GFZP01) code-only regional fragments of rel/main_rel/font.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
/* Compile settings (units.json): GC/2.5 with -fp_contract off. The flag is this TU's measured setting, not
 * per-function steering: with contraction on, fn_1_492F0, fn_1_4A0D8, fn_1_4B6D4, fn_1_4B788 and
 * fn_1_4C16C fuse multiply-adds that retail does not have (57, 646, 36, 36 and 709 words off), and no
 * function of the TU needs it on. sprite.c shows the same (fn_1_530C8, fn_1_539CC). */
#include "types.h"
#include "rel/main_rel/font_info.h"
#include "fzgx_endian.h"
#include "dolphin/gx_wgpipe.h"
#include "dolphin/os/OSArena.h"
#include "dolphin/types.h"
#define lbl_1_bss_4B9CC globals_h_lbl_1_bss_4B9CC
#include "rel/main_rel/globals.h"
#undef lbl_1_bss_4B9CC
#include "runtime/va_list.h"
#include "font.h"
#include "dolphin/ar.h"
#include "dolphin/arq.h"
#include "dol/avfile.h"
#include "game/vec3.h"
#include "dolphin/hw_regs.h"
#include "mathutil_mtxA_translate_col.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/font_state.h"
/* flags holds the colour as the number 0xRRGGBBAA, which retail stores as its four bytes in that order. */
/* fn_1_487EC */
typedef struct { u32 dummy[8]; } GXTexObj; /* fn_1_48C28 */
typedef struct FontParams {
    u8 unk_00[0x30];
    u32 unk_30;
    f32 unk_34;
    u8 unk_38[0x58 - 0x38];
} FontParams; /* fn_1_48D80 */
typedef struct fn_1_48D80_Sprite {
    u32 id;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s16 rot;
    u8 pad_2A[2];
    f32 alpha;
    u32 flags;
    f32 offsetX;
    FontColor color;
    FontColor addColor;
#if FZGX_RETAIL_LAYOUT
    u8 pad_40[0x10];
#else
    u8 pad_40[0x8];
    void *pixels;     /* FontDrawPacket's pointers: draw is its vertex_callback */
    void *secondary;
#endif
    void (*draw)(struct fn_1_48D80_Sprite *, Vec3 *);
} fn_1_48D80_Sprite; /* fn_1_492F0 */
typedef struct ShapeParams {
    u32 flags;
    u8 pad[12];
    f32 width;
    f32 height;
} ShapeParams; /* character spacing table entry (.rodata 1100..2668) */
typedef struct FontKern {
    const char *glyph;
    s8 x;
    s8 width;
} FontKern; /* FontState: rel/main_rel/font_state.h */
/* fn_1_4A0D8 */
typedef struct FontPacket {
    s32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    FontColor color, color_add;
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    FontVertexCallback vertex_callback;
    f32 unk_54;
} FontPacket; /* fn_1_4A0D8 */
typedef struct FontToggle {
    s32 enabled;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
} FontToggle; /* fn_1_4C16C */
typedef struct FontViewer {
    s8 font;
    s8 prev_font;
    s8 bold;
    s8 style;
    s8 page;
    u8 pad_5[3];
    s32 cursor;
} FontViewer; /* fn_1_549F4 */
typedef struct {
    f32 zero;
    f32 deg;
    f32 half;
    f32 pad_c;
    f64 one;
    f64 degd;
    f64 halfd;
} K;
extern void DCFlushRange(void *, u32);
extern void DCInvalidateRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSReport(const char *, ...);
extern int __abs(int);
extern const FontPacket lbl_1_rodata_26F8;
extern void *fn_1_45D0(s32, s32, char *, int);
extern void fn_1_46B4(s32, void *, void *, int);
extern void fn_1_47F74(s32);
extern void fn_1_48140(u16);
void fn_1_4B6D4(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
void fn_1_4B788(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
extern u16 fn_1_A5D88(void);
extern u16 fn_1_A5DB0(void);
extern s32 fn_1_A6F1C(void);
extern void fn_1_A8DD4(const char *, ...);
extern void fn_1_A8E78(const char *);
extern void fn_1_A8EB0(int, int);
extern s32 fn_80006B70(void *, AvFile *);
extern u32 fn_80006D1C(AvFile *, void *, u32, u32);
extern u32 fn_80006DE8(AvFile *);
extern void *fn_80008BA8(void *, const void *, u32);
extern void fn_80008BEC(void *dst, int value, u32 size);
extern void fn_8003462C(u32, u32, u32);
extern void fn_800371F8(u32, FontColor);
extern void fn_80073778(void *, s32);
extern u32 fn_80074188(u32, u32, u32, u32);
extern int fn_8008077C(char *buf, const char *format, __va_list args);
#ifdef __MWERKS__
extern u16 lbl_1_bss_96A;
#endif
extern u16 lbl_1_bss_D58[12];
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E1B0(Vec3 *, Vec3 *);
extern u8 lbl_8015B100[];
extern s32 lbl_801A6410;
extern void mathutil_mtxA_rotate_z(s16);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *, const char *);
extern size_t strlen(const char *str);
extern int strncmp(const char *, const char *, size_t);
void fn_1_487EC(void);
int fn_1_48A0C(int ch, s32 idx, FontInfo *font, int noLoad);
void fn_1_48C28(int index);
void fn_1_48D80(fn_1_48D80_Sprite *sprite);
void fn_1_492F0(ShapeParams *arg, f32 out[4][3]);
void fn_1_49410(void);
void fn_1_494CC(u8 value);
void fn_1_494DC(s16 index);
void fn_1_4953C(s16 value);
void fn_1_4954C(f32 value);
void fn_1_4955C(f32 value1, f32 value2);
void fn_1_49590(f32 value);
void fn_1_495A0(f32 value);
void fn_1_495B0(u32 value);
void fn_1_495C8(u8 value);
void fn_1_495D8(u16 value1, u16 value2, f32 value3);
void fn_1_495FC(void);
void fn_1_49614(void);
void fn_1_4962C(void);
void fn_1_49644(void);
void fn_1_4965C(u8 value);
void fn_1_4966C(f32 value1, f32 value2);
void fn_1_49680(f32 value1, f32 value2);
void fn_1_496FC(f32 value1, f32 value2);
void fn_1_49714(f32 value1, f32 value2, f32 value3);
void fn_1_49728(u8 value);
void fn_1_49738(FontVertexCallback value);
void fn_1_49748(f32 value);
void fn_1_49758(u8 value);
void fn_1_49768(u8 value);
void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
u32 fn_1_49794(u32 c);
s32 fn_1_499BC(const u8 *value);
s32 fn_1_49B70(u8 *arg0, FontState *arg1);
u32 fn_1_49F08(u32 c, FontState *state, const FontInfo *font);
void fn_1_4AC20(FontPacket *value);
void fn_1_4AEB4(f32 value);
u32 fn_1_4AEC0(u32 value);
u32 fn_1_4AEE8(u32 value);
void fn_1_4AF10(const char *text);
void fn_1_4AF64(const char *format, ...);
f32 fn_1_4B040(const char *text);
f32 fn_1_4B068(const char *text);
f32 fn_1_4B090(const char *text);
s32 fn_1_4B16C(const char *text);
s32 fn_1_4B1A0(const char *text);
f32 fn_1_4B1D4(s32 mode, const char *str);
void fn_1_4B83C(void *arg0, void *arg1, uptr arg2, const char *arg3);
void fn_1_4B8BC(void);
void fn_1_4B8CC(void);
void fn_1_4B8DC(void);
void fn_1_4BA24(u8 arg0, s32 arg1, void *arg2);
void fn_1_4BB5C(void);
void fn_1_4BD48(void);
void fn_1_4BD4C(u32 unused0, u32 unused1, u32 unused2);
void fn_1_4C16C(void);
void fn_1_4CDE4(f32 *x, f32 *y);
void fn_1_4CE48(f32 limit, const char *text);
void fn_1_4CF3C(const char *format, f32 x, ...);
void fn_1_4D0A0(void);
void fn_1_4D0D4(FontColor *color, f32 value);
void fn_1_4D10C(FontColor *color, f32 p1, f32 p2);
void fn_1_4D2AC(FontColor arg0, f32 arg1, f32 arg2);
void fn_1_4D494(void);
u8 *fn_1_4D784(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
void fn_1_4DC20(void);
void fn_1_4DC6C(void);
u32 fn_1_4DCB8(u32 value);
void fn_1_4E0F4(void);
void fn_1_4E500(void);
void fn_1_4E638(s32 arg);
void fn_1_4E6F4(void);
s32 fn_1_4E724(FontParams *arg);
void fn_1_50164(FontPacket *packet, f32 width, f32 height, f32 a, f32 b);
f32 fn_1_519FC(f32 value);
f32 fn_1_51AC0(f32 value);
f32 fn_1_51B84(f32 value);
f32 fn_1_51BFC(f32 value);
void fn_1_53B14(FontColor *color, f32 a, f32 b, f32 c, f32 d, f32 e); /* TU A .bss (tentative definitions: MWCC places them in first-access order) */
extern s32 lbl_1_bss_3E058;
extern f32 lbl_1_bss_3E05C;
extern uptr lbl_1_bss_3E060[0x56B];
extern s32 lbl_1_bss_3F60C[0x56B];
extern s32 lbl_1_bss_40BB8;
extern s32 lbl_1_bss_40BBC[0x2C];
extern GXTexObj lbl_1_bss_40C6C[0x56B];
extern FontState lbl_1_bss_4B9CC;
extern s32 lbl_1_bss_4BA28[2];
extern FontToggle lbl_1_bss_4BA30;
extern FontToggle lbl_1_bss_4BA44;
extern volatile s32 lbl_1_bss_4BA58; /* AR DMA completion flag, set by the ARQ callback and polled */
extern volatile s32 lbl_1_bss_4BA5C; /* AR DMA completion flag, set by the ARQ callback and polled */
extern ARQRequest lbl_1_bss_4BA60;
extern u32 lbl_1_bss_4BA80[0x2C];
extern FontViewer lbl_1_bss_4BB30;
extern u8 lbl_1_bss_4BB3C;
extern FontState lbl_1_bss_4BB40; /* never accessed by code: MWCC emits these last, in reverse definition order */
extern s16 lbl_1_bss_4BBA0[0x56C];
extern s16 lbl_1_bss_4BB9C[2]; /* TU A .data, retail order (base 1A3B8) */
extern u16 lbl_1_data_1A3B8[0x56C];
extern u16 lbl_1_data_1AE90[2];
extern FontInfo lbl_1_data_1AEA8[44];
extern char *lbl_1_data_1BBC4[44];
extern char *lbl_1_data_1BCAC[6];
extern s32 lbl_1_data_1BCC4;

extern const f32 lbl_1_rodata_FD0[6][8];
void fn_1_487EC(void);
int fn_1_48A0C(int ch, s32 idx, FontInfo *font, int noLoad);
void fn_1_48C28(int index);
extern char lbl_1_data_1BCF4[];
void fn_1_48D80(fn_1_48D80_Sprite *sprite);
void fn_1_492F0(ShapeParams *arg, f32 out[4][3]);
extern const FontColor lbl_1_rodata_10E8;
extern const FontColor lbl_1_rodata_10EC;
void fn_1_49410(void);
void fn_1_494CC(u8 value);
void fn_1_494DC(s16 index);


void fn_1_4953C(s16 value);
void fn_1_4954C(f32 value);
void fn_1_4955C(f32 value1, f32 value2);
void fn_1_49590(f32 value);
void fn_1_495A0(f32 value);
void fn_1_495B0(u32 value);
void fn_1_495C8(u8 value);
void fn_1_495D8(u16 value1, u16 value2, f32 value3);
void fn_1_495FC(void);
void fn_1_49614(void);
void fn_1_4962C(void);
void fn_1_49644(void);
void fn_1_4965C(u8 value);
void fn_1_4966C(f32 value1, f32 value2);
void fn_1_49680(f32 value1, f32 value2);
void fn_1_496FC(f32 value1, f32 value2);
void fn_1_49714(f32 value1, f32 value2, f32 value3);
void fn_1_49728(u8 value);
void fn_1_49738(FontVertexCallback value);
void fn_1_49748(f32 value);
void fn_1_49758(u8 value);
void fn_1_49768(u8 value);
void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
u32 fn_1_49794(u32 c);
s32 fn_1_499BC(const u8 *value);

f32 font_int_to_float(s32 value);
u32 fn_1_49F08(u32 c, FontState *state, const FontInfo *font);
s32 get_tex_id(FontInfo *font, u16 ch);
void fn_1_4A0D8(const char *s);
void fn_1_4AC20(FontPacket *value);
void fn_1_4AE0C(const char* format, ...);
void fn_1_4AEB4(f32 value);
u32 fn_1_4AEC0(u32 value);
u32 fn_1_4AEE8(u32 value);
void fn_1_4AF10(const char *text);
void fn_1_4AF64(const char *format, ...);
f32 fn_1_4B040(const char *text);
f32 fn_1_4B068(const char *text);
f32 fn_1_4B090(const char *text);
s32 fn_1_4B16C(const char *text);
s32 fn_1_4B1A0(const char *text);
f32 fn_1_4B1D4(s32 mode, const char *str);
void fn_1_4B6D4(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
void fn_1_4B788(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance);
void fn_1_4B83C(void *arg0, void *arg1, uptr arg2, const char *arg3);
void fn_1_4B8BC(void);
void fn_1_4B8CC(void);
void fn_1_4B8DC(void);
void fn_1_4BA24(u8 arg0, s32 arg1, void *arg2);
inline void reset_font_slots(FontInfo *table); /* the s8 is read through a pointer, as retail loads it straight into the index register */
inline void load_font_chars(s8 *selected);
void fn_1_4BB5C(void);
void fn_1_4BD48(void);
void fn_1_4BD4C(u32 unused0, u32 unused1, u32 unused2);
void font_clip_reset(FontToggle *clip);
inline void font_draw_glyph(s32 code);
void fn_1_4CDE4(f32 *x, f32 *y);
void fn_1_4CE48(f32 limit, const char *text);
void fn_1_4CF3C(const char *format, f32 x, ...);
void fn_1_4D0A0(void);
extern f32 lbl_1_rodata_26B8;
void fn_1_4D0D4(FontColor *color, f32 value);
void fn_1_4D10C(FontColor *color, f32 p1, f32 p2);

void fn_1_4D2AC(FontColor arg0, f32 arg1, f32 arg2);
void fn_1_4D494(void);

inline s32 fn_1_4D784_isJoined(u8 a, u8 b);
inline s32 fn_1_4D784_isAlnumPair(s32 a, s32 b);
u8 *fn_1_4D784(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
void font_set_saved(u8 saved);
void fn_1_4DC20(void);
void fn_1_4DC6C(void);
u32 fn_1_4DCB8(u32 value); /* Original dead static: the link strips it, retail keeps only its traces; a bulk explicit-data replacement failed the retail hash. */

/* fzgx:begin fn_1_49794 */
u32 fn_1_49794(u32 c) {
    if ((u16)c >= 'A' && (u16)c <= 'Z') {
        return c + 0x821F;
    }
    if ((u16)c >= 'a' && (u16)c <= 'z') {
        return c + 0x8220;
    }
    if ((u16)c >= '0' && (u16)c <= '9') {
        return c + 0x821F;
    }

    switch ((u8)c) {
    case '!':
        return 0x8149;
    case '"':
        return 0x8168;
    case '#':
        return 0x8194;
    case '$':
        return 0x8190;
    case '%':
        return 0x8193;
    case '&':
        return 0x8195;
    case '\'':
        return 0x8166;
    case '(':
        return 0x8169;
    case ')':
        return 0x816A;
    case '*':
        return 0x8196;
    case '+':
        return 0x817B;
    case ',':
        return 0x8143;
    case '-':
        return 0x817C;
    case '.':
        return 0x8144;
    case '/':
        return 0x815E;
    case ':':
        return 0x8146;
    case ';':
        return 0x8147;
    case '<':
        return 0x8171;
    case '=':
        return 0x8181;
    case '>':
        return 0x8172;
    case '?':
        return 0x8148;
    case '@':
        return 0x8197;
    case '[':
        if (lbl_1_bss_3E058 == 0) {
            return 0x816D;
        }
        break;
    case '\\':
        return 0x815F;
    case ']':
        if (lbl_1_bss_3E058 == 0) {
            return 0x816E;
        }
        break;
    case '^':
        return 0x814F;
    case '_':
        return 0x8151;
    case '`':
        return 0x8165;
    case '{':
        return 0x816F;
    case '|':
        return 0x8162;
    case '}':
        return 0x8170;
    case '~':
        return 0x8160;
    }

    return c;
}
/* fzgx:end fn_1_49794 */

/* fzgx:begin fn_1_499BC */
s32 fn_1_499BC(const u8 *value) {
    s32 result;
    s32 i;
    s32 shift;
    const u8 *p;

    if (value[0] != 'c') {
        return value[0];
    }
    if (value[1] != '0') {
        return value[0];
    }
    p = value + 2;
    if (value[2] != 'x') {
        return value[0];
    }
    result = 0;
    shift = 12;
    for (i = 0; i < 4; i++) {
        switch (p[i + 1]) {
        case '0':
            break;
        case '1':
            result = (result | (1 << shift)) & 0xFFFF;
            break;
        case '2':
            result = (result | (2 << shift)) & 0xFFFF;
            break;
        case '3':
            result = (result | (3 << shift)) & 0xFFFF;
            break;
        case '4':
            result = (result | (4 << shift)) & 0xFFFF;
            break;
        case '5':
            result = (result | (5 << shift)) & 0xFFFF;
            break;
        case '6':
            result = (result | (6 << shift)) & 0xFFFF;
            break;
        case '7':
            result = (result | (7 << shift)) & 0xFFFF;
            break;
        case '8':
            result = (result | (8 << shift)) & 0xFFFF;
            break;
        case '9':
            result = (result | (9 << shift)) & 0xFFFF;
            break;
        case 'a':
            result = (result | (10 << shift)) & 0xFFFF;
            break;
        case 'b':
            result = (result | (11 << shift)) & 0xFFFF;
            break;
        case 'c':
            result = (result | (12 << shift)) & 0xFFFF;
            break;
        case 'd':
            result = (result | (13 << shift)) & 0xFFFF;
            break;
        case 'e':
            result = (result | (14 << shift)) & 0xFFFF;
            break;
        case 'f':
            result = (result | (15 << shift)) & 0xFFFF;
            break;
        default:
            break;
        }
        shift -= 4;
    }
    return result;
}
/* fzgx:end fn_1_499BC */

/* fzgx:begin fn_1_4AF10 */
void fn_1_4AF10(const char *text) {
    u32 v0;
    v0 = lbl_1_bss_3E058;
    lbl_1_bss_3E05C = 0.0f;
    lbl_1_bss_3E058 = 1;
    fn_1_4A0D8(text);
    lbl_1_bss_3E058 = v0;
}
/* fzgx:end fn_1_4AF10 */

/* fzgx:begin fn_1_4AF64 */
void fn_1_4AF64(const char *format, ...) {
    __va_list args;
    char buffer[512];
    u32 previous = lbl_1_bss_3E058;

    fzgx_va_start(args, format);
    fn_8008077C(buffer, format, args);

    lbl_1_bss_3E058 = 1;
    lbl_1_bss_3E05C = 0.0f;
    fn_1_4A0D8(buffer);
    lbl_1_bss_3E058 = previous;
}
/* fzgx:end fn_1_4AF64 */

/* fzgx:begin fn_1_4B040 */
f32 fn_1_4B040(const char *text) {
    return fn_1_4B1D4(0, text);
}
/* fzgx:end fn_1_4B040 */

/* fzgx:begin fn_1_4B068 */
f32 fn_1_4B068(const char *text) {
    return fn_1_4B1D4(1, text);
}
/* fzgx:end fn_1_4B068 */

/* fzgx:begin fn_1_4B090 */
f32 fn_1_4B090(const char *text) {
    s32 count;
    s32 index;
    FontInfo *entry;
    f32 a;
    f32 b;

    index = lbl_1_bss_4B9CC.font;
    entry = &lbl_1_data_1AEA8[index];
    count = fn_1_4B16C(text);
    if (count - 1 > 0) {
        count = fn_1_4B16C(text) - 1;
    } else {
        count = 0;
    }
    a = lbl_1_bss_4B9CC.scale_y *
        (entry->scale * (entry->height * fn_1_4B16C(text)));
    b = lbl_1_bss_4B9CC.line_spacing * count;
    return a + b;
}
/* fzgx:end fn_1_4B090 */

/* fzgx:begin fn_1_4B16C */
s32 fn_1_4B16C(const char *text) {
    return fn_1_4B1D4(2, text);
}
/* fzgx:end fn_1_4B16C */

/* fzgx:begin fn_1_4B1A0 */
s32 fn_1_4B1A0(const char *text) {
    return fn_1_4B1D4(3, text);
}
/* fzgx:end fn_1_4B1A0 */

/* fzgx:begin fn_1_4B6D4 */
void fn_1_4B6D4(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance) {
    if (pkt->x < lbl_1_bss_4BA30.unk_4) {
        lbl_1_bss_4BA30.unk_4 = pkt->x;
    }
    if (pkt->x + advance * state->scale_x > lbl_1_bss_4BA30.unk_8) {
        lbl_1_bss_4BA30.unk_8 = pkt->x + advance * state->scale_x;
    }
    if (pkt->y < lbl_1_bss_4BA30.unk_C) {
        lbl_1_bss_4BA30.unk_C = pkt->y;
    }
    if (pkt->y + font->height * state->scale_y > lbl_1_bss_4BA30.unk_10) {
        lbl_1_bss_4BA30.unk_10 = pkt->y + font->height * state->scale_y;
    }
}
/* fzgx:end fn_1_4B6D4 */

/* fzgx:begin fn_1_4B788 */
void fn_1_4B788(const FontPacket *pkt, const FontState *state, const FontInfo *font, f32 advance) {
    if (pkt->x < lbl_1_bss_4BA44.unk_4) {
        lbl_1_bss_4BA44.unk_4 = pkt->x;
    }
    if (pkt->x + advance * state->scale_x > lbl_1_bss_4BA44.unk_8) {
        lbl_1_bss_4BA44.unk_8 = pkt->x + advance * state->scale_x;
    }
    if (pkt->y < lbl_1_bss_4BA44.unk_C) {
        lbl_1_bss_4BA44.unk_C = pkt->y;
    }
    if (pkt->y + font->height * state->scale_y > lbl_1_bss_4BA44.unk_10) {
        lbl_1_bss_4BA44.unk_10 = pkt->y + font->height * state->scale_y;
    }
}
/* fzgx:end fn_1_4B788 */

/* fzgx:begin fn_1_4B83C */
void fn_1_4B83C(void *arg0, void *arg1, uptr arg2, const char *arg3) {
    u32 length;
    s32 converted;

    length = strlen(arg3);
    converted = fn_1_4B1D4(3, (void *)((u8 *)(arg2 + length)));
    sprintf(arg0, arg1, length + converted);
}
/* fzgx:end fn_1_4B83C */

/* fzgx:begin fn_1_4B8BC */
void fn_1_4B8BC(void) {
    lbl_1_bss_4BA58 = 0;
}
/* fzgx:end fn_1_4B8BC */

/* fzgx:begin fn_1_4B8CC */
void fn_1_4B8CC(void) {
    lbl_1_bss_4BA5C = 0;
}
/* fzgx:end fn_1_4B8CC */

/* fzgx:begin fn_1_4CDE4 */
void fn_1_4CDE4(f32 *x, f32 *y) {
    FontInfo *entry;
    s16 index;

    index = lbl_1_bss_4B9CC.font;
    entry = &lbl_1_data_1AEA8[index];
    *x = (f32)(u32)entry->width;
    *y = (f32)(u32)entry->height;
}
/* fzgx:end fn_1_4CDE4 */

/* fzgx:begin fn_1_4CE48 */
void fn_1_4CE48(f32 limit, const char *text) {
    f32 saved;
    f32 first;
    f32 adjusted;
    s32 count;

    saved = lbl_1_bss_4B9CC.scale_x;
    first = fn_1_4B1D4(1, text);
    count = fn_1_4B1D4(3, text);
    count = count - 1;
    adjusted = lbl_1_bss_4B9CC.spacing * count;
    adjusted = first + adjusted;
    if (adjusted > limit) {
        lbl_1_bss_4B9CC.scale_x =
            lbl_1_bss_4B9CC.scale_x * (limit / adjusted);
    }
    fn_1_4A0D8(text);
    lbl_1_bss_4B9CC.scale_x = saved;
}
/* fzgx:end fn_1_4CE48 */

/* fzgx:begin fn_1_4CF3C */
void fn_1_4CF3C(const char *format, f32 x, ...) {
    FontState *p_lbl_1_bss_4B9CC;
    char buffer[512];
    __va_list list;
    f32 saved;
    f32 first;
    f32 adjusted;
    s32 count;

    fzgx_va_start(list, x);

    fn_8008077C(buffer, format, list);

    p_lbl_1_bss_4B9CC = &lbl_1_bss_4B9CC;
    saved = p_lbl_1_bss_4B9CC->scale_x;
    first = fn_1_4B1D4(1, buffer);
    count = fn_1_4B1D4(3, buffer);
    count = count - 1;
    adjusted = p_lbl_1_bss_4B9CC->spacing * count;
    adjusted = first + adjusted;
    if (adjusted > x) {
        p_lbl_1_bss_4B9CC->scale_x = p_lbl_1_bss_4B9CC->scale_x * (x / adjusted);
    }
    fn_1_4A0D8(buffer);
    p_lbl_1_bss_4B9CC->scale_x = saved;
}
/* fzgx:end fn_1_4CF3C */
