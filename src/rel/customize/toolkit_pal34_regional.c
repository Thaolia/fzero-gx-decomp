/* PAL (GFZP01) code-only regional fragments of rel/customize/toolkit.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its own caller-side prototypes; the whole file does not */
#define TOOLKIT_C_PROLOGUE
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "rel/customize/editor.h"
#include "font.h"
#include "fzgx_endian.h"
struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};
struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};
typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;
#include "fzgx_emb_texel.h"
typedef struct { u32 rgba; } LineColor;
extern u32 lbl_801A6410;
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern f32 lbl_8006D188(u32);
extern u8 fn_3_19C94(void);
extern u8 *fn_3_14074(void);
extern u32 lbl_3_bss_A1798;
extern s32 lbl_801A66B4[1];
extern uptr fn_3_1402C(u8 index);
extern u32 fn_3_14064(void);
extern void fn_3_146BC(u32 unused);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color);
extern EmbTexel fn_3_149AC(u8 *data, s16 x, s16 y);
extern EmbTexel fn_3_19F7C(void *data, s16 x, s16 y);
extern void fn_3_1BA20(void *, s16, s16, s16, s16, s32 *);
extern void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern PadInput lbl_1_bss_9F8[];
extern void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820(void);
extern void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom);
extern void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_BE10(void);
extern void fn_3_1445C(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern s32 memcmp(uptr arg0, uptr arg1, u32 arg2);
extern void fn_3_141A8(u32 flags);
extern u8 fn_3_1441C(void);
extern u8 fn_3_1443C(void);
extern void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color);
extern void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_3_19CA4(void);
extern void fn_3_19CCC(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_3_19CB8(void);
extern void fn_3_15620(void);
extern void fn_3_1560C(void);
extern void fn_3_14008(void);
extern uptr fn_3_1401C(void);
extern void fn_3_152BC(u8 *, s16, s16, s16, s16, void *);
extern f32 lbl_8006D118(f32, f32 *);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);
/* The objects this TU defines, in retail order: MWCC places initialised objects in .data in definition order and a
 * string literal where it first appears, so these come before the code. */
struct Fn319D88Object;
struct Fn319DC8Object;
struct Fn319FE0Data;
struct Fn3_1A024Data;
struct fn_3_19D14_CustomizeData;
struct fn_3_19E40_CustomizeData;
struct fn_3_19EB8_CustomizeData;
struct fn_3_19EFC_CustomizeTool;
struct fn_3_19F40_CustomizeObject;
struct fn_3_19F9C_CustomizeTool;
extern void fn_3_19D14(struct fn_3_19D14_CustomizeData *data);
extern void fn_3_19D88(struct Fn319D88Object *object);
extern void fn_3_19F40(struct fn_3_19F40_CustomizeObject *self);
extern void fn_3_19F9C(struct fn_3_19F9C_CustomizeTool *tool);
extern void fn_3_19FE0(struct Fn319FE0Data *data);
extern void fn_3_19EB8(struct fn_3_19EB8_CustomizeData *self);
extern void fn_3_1A1B8(void);
extern void fn_3_1A024(struct Fn3_1A024Data *data);
extern void fn_3_19EFC(struct fn_3_19EFC_CustomizeTool *self);
extern void fn_3_19E40(struct fn_3_19E40_CustomizeData *self);
extern void fn_3_19DC8(struct Fn319DC8Object *object);
extern void fn_3_1A648(void);
extern void fn_3_1A488(void);
extern u32 fn_3_1A1D8(void);
extern void fn_3_1A264(u32 arg0);
extern void fn_3_1A0F4(u8 *arg0);
extern void fn_3_1A068(void);
extern void fn_3_1A2EC(void);
#ifdef __MWERKS__
#define FZGX_DATA_3618_ROWS 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x24U, 0x00U, 0x00U, 0x86U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x28U, 0x00U, 0x00U, 0x86U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x25U, 0x00U, 0x00U, 0x86U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x20U, 0x00U, 0x00U, 0x86U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x31U, 0x00U, 0x00U, 0x86U, 0x1DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x27U, 0x00U, 0x00U, 0x86U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x21U, 0x00U, 0x00U, 0x86U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x32U, 0x00U, 0x00U, 0x86U, 0x1EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2EU, 0x00U, 0x00U, 0x86U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2DU, 0x00U, 0x00U, 0x86U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2FU, 0x00U, 0x00U, 0x86U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x22U, 0x00U, 0x00U, 0x86U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x33U, 0x00U, 0x00U, 0x86U, 0x1FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2CU, 0x00U, 0x00U, 0x86U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x26U, 0x00U, 0x00U, 0x86U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x30U, 0x00U, 0x00U, 0x86U, 0x1CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x23U, 0x00U, 0x00U, 0x86U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U
#else
/* retail bytes are big-endian; the rows are read through u16/u32 views, so the port stores them natively */
#define FZGX_DATA_3618_ROWS 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x24U, 0x86U, 0x00U, 0x00U, 0x12U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x28U, 0x86U, 0x00U, 0x00U, 0x16U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x25U, 0x86U, 0x00U, 0x00U, 0x13U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x20U, 0x86U, 0x00U, 0x00U, 0x0EU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x31U, 0x86U, 0x00U, 0x00U, 0x1DU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x27U, 0x86U, 0x00U, 0x00U, 0x15U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x21U, 0x86U, 0x00U, 0x00U, 0x0FU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x32U, 0x86U, 0x00U, 0x00U, 0x1EU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x86U, 0x00U, 0x00U, 0x1AU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x2DU, 0x86U, 0x00U, 0x00U, 0x19U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x2FU, 0x86U, 0x00U, 0x00U, 0x1BU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x22U, 0x86U, 0x00U, 0x00U, 0x10U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x33U, 0x86U, 0x00U, 0x00U, 0x1FU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x2CU, 0x86U, 0x00U, 0x00U, 0x18U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x26U, 0x86U, 0x00U, 0x00U, 0x14U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x30U, 0x86U, 0x00U, 0x00U, 0x1CU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x23U, 0x86U, 0x00U, 0x00U, 0x11U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
#endif
extern Obj_3_data_3618 lbl_3_data_3618;
extern void (*lbl_3_data_3738[18])(void);
extern char *lbl_3_data_3A3C[18][6];
extern char *lbl_3_data_3C9C[5][6];
extern Obj_3_bss_A2438 lbl_3_bss_A2438;
extern uptr lbl_3_bss_A2454;
extern u8 lbl_3_bss_A2458;
#ifndef __MWERKS__
/* The PAL/JP fragments (toolkit_regional.c) still name retail objects that MWCC lays out inside this unit (a string
 * literal, two rodata images): the host keeps them as the data imports defined them. */
extern const f32 lbl_3_rodata_740;
extern const u32 lbl_3_rodata_744[9];
extern u8 lbl_3_data_3D14[0x3C];
#endif

static inline void InitCustomizeState(Obj_3_bss_A2438 *p) {
    p->unk_4 = 0x80000000;
    p->unk_C = 2;
    p->unk_12 = 0;
    p->unk_14 = 0;
    p->unk_15 = 0;
    p->unk_D = 0;
    p->unk_E = 0;
    p->unk_F = 0;
    p->unk_10 = 0;
    p->unk_18 = 0;
    p->unk_1A = 0;
}
void fn_3_1857C(void);
typedef struct {
    u32 flags;
    u8 pad_4[0x18];
    u8 unk_1C;
} EditorObj;
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
} EditorState;
typedef struct {
    u16 unk_0;
    u8 pad_2[0xE];
} MenuEntry;
typedef void (*EditorHandler)(EditorObj *); /* pressed / repeat button words of the current pad slot (0x14-byte rows) */
#define PAD_PRESS() ((&lbl_1_bss_9F8[0].unk_10)[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10])
#define PAD_REPEAT() (lbl_1_bss_9F8[(*((EditorState *)&lbl_3_bss_A2438)).unk_0].unk_12)
#define BIT(word, n) (((word) >> (n)) & 1)
#define ENTRY_IN(e, lo, hi) ((u8)((e) - (lo)) <= (hi) - (lo))
void fn_3_18614(void);
#undef PAD_PRESS
#undef PAD_REPEAT
#undef BIT
#undef ENTRY_IN
#define lbl_801A66B4 (*lbl_801A66B4)
typedef struct { u32 id; u32 image; u32 image2; u16 fade_values[1]; u16 pad; } Tool;
#define fade fade_values[0]
static inline int clamp(int v, int max) { return v < 0 ? 0 : v > max ? max : v; }
static inline void fade_set(u16 *value, int updated) { *value = clamp(updated, 40); }
#define fade_add(value, delta) fade_set(value, *(value) + (delta))
typedef struct { char *line[6]; } MessageRow;
void fn_3_18960(u32 arg0);
#undef lbl_801A66B4
#undef fade
#undef fade_add
void fn_3_19C50(void);
u8 fn_3_19C94(void);
void fn_3_19CA4(void);
void fn_3_19CB8(void);
void fn_3_19CCC(void);
u32 fn_3_19CE0(void);
typedef struct fn_3_19D14_CustomizeData {
    u8 _pad08[0x08];
    u32 value_08;
    u8 _pad0c[0x04];
    s16 value_10;
    s16 value_12;
    u8 _pad14[0x0c];
    void *value_20;
} fn_3_19D14_CustomizeData;
void fn_3_19D14(fn_3_19D14_CustomizeData *data);
void fn_3_19D50(void);
typedef struct Fn319D88Object {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    u8 pad_14[0x0c];
    void *value_20;
} Fn319D88Object;
void fn_3_19D88(Fn319D88Object *object);
typedef struct Fn319DC8Object {
    u8 pad_00[0x04];
    u32 flags_04;
    u32 value_08;
    u8 pad_0c[0x14];
    void *value_20;
} Fn319DC8Object;
void fn_3_19DC8(Fn319DC8Object *object);
typedef struct fn_3_19E40_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} fn_3_19E40_CustomizeData;
void fn_3_19E40(fn_3_19E40_CustomizeData *self);
typedef struct fn_3_19EB8_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    s16 unk_0c;
    s16 unk_0e;
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x0c];
    void *unk_20;
} fn_3_19EB8_CustomizeData;
void fn_3_19EB8(fn_3_19EB8_CustomizeData *self);
typedef struct fn_3_19EFC_CustomizeTool {
    u8 unk00[8];
    u32 unk08;
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[12];
    void *unk20;
} fn_3_19EFC_CustomizeTool;
void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self);
typedef struct fn_3_19F40_CustomizeObject {
    u8 pad08[8];
    u32 value08;
    u8 pad0c[4];
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F40_CustomizeObject;
void fn_3_19F40(fn_3_19F40_CustomizeObject *self);
EmbTexel fn_3_19F7C(void *data, s16 x, s16 y);
typedef struct fn_3_19F9C_CustomizeTool {
    u8 pad00[8];
    u32 value08;
    s16 value0c;
    s16 value0e;
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F9C_CustomizeTool;
void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool);
typedef struct Fn319FE0Data {
    u8 _pad0[0x8];
    s32 value;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    u8 _pad14[0xC];
    void *target;
} Fn319FE0Data;
void fn_3_19FE0(Fn319FE0Data *data);
typedef struct Fn3_1A024Data {
    u8 pad_00[8];
    u32 value_08;
    s16 value_0c;
    s16 value_0e;
    s16 value_10;
    s16 value_12;
    u8 pad_14[12];
    void *value_20;
} Fn3_1A024Data;
void fn_3_1A024(Fn3_1A024Data *data);
void fn_3_1A068(void);
void fn_3_1A0F4(u8 *arg0);
void fn_3_1A1B8(void);
struct fn_3_1A1D8_lbl_3_bss_A2438 {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u8 pad_8[0x6];
    u8 unk_E;
};
u32 fn_3_1A1D8(void);
void fn_3_1A264(u32 arg0);
typedef struct {
    u16 flags;
    u8 pad[18];
} fn_3_1A2EC_CustomizeEntry;
struct fn_3_1A2EC_QView {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x2];
    u8 unk_E;
    u8 pad_F[0x1];
    u8 unk_10;
};
void fn_3_1A2EC(void);
struct fn_3_1A488_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A488_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 unk_8[1];
};
void fn_3_1A488(void);
struct fn_3_1A648_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A648_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 unk_8[1];
};
void fn_3_1A648(void);
void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
#include "types.h"
#if defined(__MWERKS__) && !defined(TOOLKIT_C_PROLOGUE)
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif
void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b,
                u32 *values);
void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom);
void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "fzgx_emb_texel.h"
void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "fzgx_emb_texel.h"
void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color);
static inline void line_point(void *dst, s16 x, s16 y, LineColor color) {
    s16 i;
    s32 radius;
    u16 width;
    width = lbl_3_bss_A2438.unk_C * 2 + 1;
    radius = width;
    radius = radius >> 1;
    for (i = -radius; i <= radius; i++) {
        LineColor c = color;
        fn_3_146C0(dst, x - radius, y + i, width, (EmbColor *)&c.rgba);
    }
}
void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color);
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
#endif  // GAME_VEC3_H
typedef struct { u32 value; } DrawColor;
static inline void draw(void *obj, s16 start, s16 base, DrawColor *items) {
    s32 half;
    s32 y;
    s16 width;
    s32 x;
    s16 i;
    u16 size;
    u32 item;

    size = lbl_3_bss_A2438.unk_C * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;
    while (i <= half) {
        item = items->value;
        fn_3_146C0(obj, y, x, width, (EmbColor *)&item);
        x++;
        i++;
    }
}
void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5);
void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);

/* fzgx:begin fn_3_19C94 */
u8 fn_3_19C94(void) {
    return ((u8 *)&lbl_3_bss_A2438)[0xe];
}
/* fzgx:end fn_3_19C94 */

/* fzgx:begin fn_3_19CA4 */
void fn_3_19CA4(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = (u32)-2147483648;
}
/* fzgx:end fn_3_19CA4 */

/* fzgx:begin fn_3_19CB8 */
void fn_3_19CB8(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x20000000;
}
/* fzgx:end fn_3_19CB8 */

/* fzgx:begin fn_3_19CCC */
void fn_3_19CCC(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x40000000;
}
/* fzgx:end fn_3_19CCC */

/* fzgx:begin fn_3_19CE0 */
u32 fn_3_19CE0(void) {
    u32 v0;
    s32 v1;

    v1 = 0;
    v0 = *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4);
    if (v0 == 0x80000000 || v0 == 0x40000000) {
        v1 = 1;
    }
    return (v1 & 0xFF);
}
/* fzgx:end fn_3_19CE0 */

/* fzgx:begin fn_3_19D14 */
void fn_3_19D14(fn_3_19D14_CustomizeData *data) {
    u32 value = data->value_08;
    fn_3_1AB34(data->value_20, data->value_10, data->value_12, &value);
}
/* fzgx:end fn_3_19D14 */

/* fzgx:begin fn_3_19D50 */
void fn_3_19D50(void) {
    (*(u8 (*)[28])&lbl_3_bss_A2438)[12] = ((*(u8 (*)[28])&lbl_3_bss_A2438)[12] + 1) % 5;
}
/* fzgx:end fn_3_19D50 */

/* fzgx:begin fn_3_19D88 */
void fn_3_19D88(Fn319D88Object *object) {
    u32 value[1] = {0};
    fn_3_1AB34(object->value_20, object->value_10, object->value_12,
               value);
}
/* fzgx:end fn_3_19D88 */

/* fzgx:begin fn_3_19DC8 */
void fn_3_19DC8(Fn319DC8Object *object) {
    object->value_08 = fn_3_17820();
    if (object->flags_04 & 0xc0000000u) {
        fn_3_1ADA4(object->value_20, 0, 0, 64, 64);
    } else if (object->flags_04 & 0x30000000u) {
        fn_3_1AE40(object->value_20, 0, 0, 64, 64);
    }
}
/* fzgx:end fn_3_19DC8 */

/* fzgx:begin fn_3_19E40 */
void fn_3_19E40(fn_3_19E40_CustomizeData *self) {
    self->unk_08 = fn_3_17820();
    if (self->unk_00[1] & 0x20000000) {
        fn_3_1AEE4(self->unk_20, 0, 0, 0x40, 0x40);
    } else if (self->unk_00[1] & 0x10000000) {
        fn_3_1B008(self->unk_20, 0, 0, 0x40, 0x40);
    }
}
/* fzgx:end fn_3_19E40 */

/* fzgx:begin fn_3_19EB8 */
void fn_3_19EB8(fn_3_19EB8_CustomizeData *self) {
    u32 local = self->unk_08;
    fn_3_1ABD8(self->unk_20, self->unk_0c, self->unk_0e, self->unk_10, self->unk_12, &local);
}
/* fzgx:end fn_3_19EB8 */

/* fzgx:begin fn_3_19EFC */
void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self) {
    u32 value = self->unk08;
    fn_3_1ACE4(self->unk20, self->unk0c, self->unk0e, self->unk10, self->unk12, &value);
}
/* fzgx:end fn_3_19EFC */

/* fzgx:begin fn_3_19F40 */
void fn_3_19F40(fn_3_19F40_CustomizeObject *self) {
    fn_3_1B130(self->value20, self->value10, self->value12, *(EmbColor *)&self->value08);
}
/* fzgx:end fn_3_19F40 */

/* fzgx:begin fn_3_19F7C */
EmbTexel fn_3_19F7C(void *data, s16 x, s16 y) {
    return fn_3_149AC(data, x, y);
}
/* fzgx:end fn_3_19F7C */

/* fzgx:begin fn_3_19F9C */
void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool) {
    u32 value;

    value = tool->value08;
    fn_3_1B4BC(tool->value20, tool->value0c, tool->value0e,
               tool->value10, tool->value12, (LineColor *)&value);
}
/* fzgx:end fn_3_19F9C */

/* fzgx:begin fn_3_19FE0 */
void fn_3_19FE0(Fn319FE0Data *data) {
    s32 value = data->value;
    fn_3_1BA20(data->target, data->x, data->y, data->z, data->w, &value);
}
/* fzgx:end fn_3_19FE0 */

/* fzgx:begin fn_3_1A024 */
void fn_3_1A024(Fn3_1A024Data *data) {
    u32 value = data->value_08;
    fn_3_1BF08(data->value_20, data->value_0c, data->value_0e,
               data->value_10, data->value_12, &value);
}
/* fzgx:end fn_3_1A024 */

/* fzgx:begin fn_3_1A068 */
void fn_3_1A068(void) {
    if (lbl_3_bss_A2458 != 0) {
        fn_3_BD98();
        lbl_3_bss_A2458 = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        lbl_3_bss_A2458 = 1;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        lbl_3_bss_A179C = 0;
    } else {
        fn_3_BE88();
    }
}
/* fzgx:end fn_3_1A068 */

/* fzgx:begin fn_3_1A1B8 */
void fn_3_1A1B8(void) {
    fn_3_156A8();
}
/* fzgx:end fn_3_1A1B8 */

/* fzgx:begin fn_3_1A1D8 */
u32 fn_3_1A1D8(void) {
    uptr v0;
    u32 t0;
    if (((lbl_1_bss_9F8[(*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_0].unk_10 >> 8) & 0x1) != 0) {
    t0 = fn_3_1441C();
    v0 = t0;
    if ((t0 & 0xFF) == 0) {
    v0 = 0x80000000;
    fn_3_141A8(v0);
    }
    }
    v0 = (uptr)&lbl_1_bss_9F8;
    v0 = (uptr)(v0 + ((*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_0 * 20));
    if (((*(u16 *)(v0 + 8) >> 9) & 0x1) != 0) {
    v0 = 0x40000000;
    (*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_4 = v0;
    (*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_E = 0;
    }
    return v0;
}
/* fzgx:end fn_3_1A1D8 */
