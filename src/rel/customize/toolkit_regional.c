/* Previously matched Japan/PAL units of toolkit.c, retained until that TU matches those releases as one unit. */
#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its own caller-side prototypes; the whole file does not */
#define TOOLKIT_C_PROLOGUE
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "rel/customize/editor.h"
#include "font.h"
#include "fzgx_interior.h"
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
extern u8 lbl_3_bss_A2458;
extern u32 lbl_3_bss_A1798;
extern s32 lbl_801A66B4[1];
extern uptr fn_3_1402C(u8 index);
extern u32 fn_3_14064(void);
extern void fn_3_146BC(u32 unused);
#ifdef __MWERKS__
extern u8 fn_3_19D14__fzgx_offset_0[];
extern u8 fn_3_19D88__fzgx_offset_0[];
extern u8 fn_3_19DC8__fzgx_offset_0[];
extern u8 fn_3_19E40__fzgx_offset_0[];
extern u8 fn_3_19EB8__fzgx_offset_0[];
extern u8 fn_3_19EFC__fzgx_offset_0[];
extern u8 fn_3_19F40__fzgx_offset_0[];
extern u8 fn_3_19F9C__fzgx_offset_0[];
extern u8 fn_3_19FE0__fzgx_offset_0[];
extern u8 fn_3_1A024__fzgx_offset_0[];
extern u8 fn_3_1A068__fzgx_offset_0[];
extern u8 fn_3_1A0F4__fzgx_offset_0[];
extern u8 fn_3_1A1B8__fzgx_offset_0[];
extern u8 fn_3_1A1D8__fzgx_offset_0[];
extern u8 fn_3_1A264__fzgx_offset_0[];
extern u8 fn_3_1A2EC__fzgx_offset_0[];
extern u8 fn_3_1A488__fzgx_offset_0[];
extern u8 fn_3_1A648__fzgx_offset_0[];
extern u8 lbl_3_data_3780__fzgx_offset_0[];
extern u8 lbl_3_data_3788__fzgx_offset_0[];
extern u8 lbl_3_data_378C__fzgx_offset_0[];
extern u8 lbl_3_data_379C__fzgx_offset_0[];
extern u8 lbl_3_data_37A4__fzgx_offset_0[];
extern u8 lbl_3_data_37B4__fzgx_offset_0[];
extern u8 lbl_3_data_37BC__fzgx_offset_0[];
extern u8 lbl_3_data_37CC__fzgx_offset_0[];
extern u8 lbl_3_data_37D8__fzgx_offset_0[];
extern u8 lbl_3_data_37E8__fzgx_offset_0[];
extern u8 lbl_3_data_37F8__fzgx_offset_0[];
extern u8 lbl_3_data_3808__fzgx_offset_0[];
extern u8 lbl_3_data_381C__fzgx_offset_0[];
extern u8 lbl_3_data_3830__fzgx_offset_0[];
extern u8 lbl_3_data_3848__fzgx_offset_0[];
extern u8 lbl_3_data_3864__fzgx_offset_0[];
extern u8 lbl_3_data_387C__fzgx_offset_0[];
extern u8 lbl_3_data_3898__fzgx_offset_0[];
extern u8 lbl_3_data_38B4__fzgx_offset_0[];
extern u8 lbl_3_data_38D4__fzgx_offset_0[];
extern u8 lbl_3_data_38E4__fzgx_offset_0[];
extern u8 lbl_3_data_38FC__fzgx_offset_0[];
extern u8 lbl_3_data_390C__fzgx_offset_0[];
extern u8 lbl_3_data_3924__fzgx_offset_0[];
extern u8 lbl_3_data_3934__fzgx_offset_0[];
extern u8 lbl_3_data_394C__fzgx_offset_0[];
extern u8 lbl_3_data_395C__fzgx_offset_0[];
extern u8 lbl_3_data_3974__fzgx_offset_0[];
extern u8 lbl_3_data_3984__fzgx_offset_0[];
extern u8 lbl_3_data_3998__fzgx_offset_0[];
extern u8 lbl_3_data_39A8__fzgx_offset_0[];
extern u8 lbl_3_data_39C0__fzgx_offset_0[];
extern u8 lbl_3_data_39CC__fzgx_offset_0[];
extern u8 lbl_3_data_39E8__fzgx_offset_0[];
extern u8 lbl_3_data_39F4__fzgx_offset_0[];
extern u8 lbl_3_data_3A10__fzgx_offset_0[];
extern u8 lbl_3_data_3A24__fzgx_offset_0[];
extern u8 lbl_3_data_3BEC__fzgx_offset_0[];
extern u8 lbl_3_data_3C00__fzgx_offset_0[];
extern u8 lbl_3_data_3C1C__fzgx_offset_0[];
extern u8 lbl_3_data_3C34__fzgx_offset_0[];
extern u8 lbl_3_data_3C58__fzgx_offset_0[];
extern u8 lbl_3_data_3C68__fzgx_offset_0[];
extern u8 lbl_3_data_3C84__fzgx_offset_0[];
extern u8 lbl_3_data_3C88__fzgx_offset_0[];
extern u8 lbl_3_data_3C90__fzgx_offset_0[];
extern u8 lbl_3_data_3C94__fzgx_offset_0[];
#else
extern u8 fn_3_19D14__fzgx_offset_0[] __asm__("fn_3_19D14");
extern u8 fn_3_19D88__fzgx_offset_0[] __asm__("fn_3_19D88");
extern u8 fn_3_19DC8__fzgx_offset_0[] __asm__("fn_3_19DC8");
extern u8 fn_3_19E40__fzgx_offset_0[] __asm__("fn_3_19E40");
extern u8 fn_3_19EB8__fzgx_offset_0[] __asm__("fn_3_19EB8");
extern u8 fn_3_19EFC__fzgx_offset_0[] __asm__("fn_3_19EFC");
extern u8 fn_3_19F40__fzgx_offset_0[] __asm__("fn_3_19F40");
extern u8 fn_3_19F9C__fzgx_offset_0[] __asm__("fn_3_19F9C");
extern u8 fn_3_19FE0__fzgx_offset_0[] __asm__("fn_3_19FE0");
extern u8 fn_3_1A024__fzgx_offset_0[] __asm__("fn_3_1A024");
extern u8 fn_3_1A068__fzgx_offset_0[] __asm__("fn_3_1A068");
extern u8 fn_3_1A0F4__fzgx_offset_0[] __asm__("fn_3_1A0F4");
extern u8 fn_3_1A1B8__fzgx_offset_0[] __asm__("fn_3_1A1B8");
extern u8 fn_3_1A1D8__fzgx_offset_0[] __asm__("fn_3_1A1D8");
extern u8 fn_3_1A264__fzgx_offset_0[] __asm__("fn_3_1A264");
extern u8 fn_3_1A2EC__fzgx_offset_0[] __asm__("fn_3_1A2EC");
extern u8 fn_3_1A488__fzgx_offset_0[] __asm__("fn_3_1A488");
extern u8 fn_3_1A648__fzgx_offset_0[] __asm__("fn_3_1A648");
extern u8 lbl_3_data_3780__fzgx_offset_0[] __asm__("lbl_3_data_3780");
extern u8 lbl_3_data_3788__fzgx_offset_0[] __asm__("lbl_3_data_3788");
extern u8 lbl_3_data_378C__fzgx_offset_0[] __asm__("lbl_3_data_378C");
extern u8 lbl_3_data_379C__fzgx_offset_0[] __asm__("lbl_3_data_379C");
extern u8 lbl_3_data_37A4__fzgx_offset_0[] __asm__("lbl_3_data_37A4");
extern u8 lbl_3_data_37B4__fzgx_offset_0[] __asm__("lbl_3_data_37B4");
extern u8 lbl_3_data_37BC__fzgx_offset_0[] __asm__("lbl_3_data_37BC");
extern u8 lbl_3_data_37CC__fzgx_offset_0[] __asm__("lbl_3_data_37CC");
extern u8 lbl_3_data_37D8__fzgx_offset_0[] __asm__("lbl_3_data_37D8");
extern u8 lbl_3_data_37E8__fzgx_offset_0[] __asm__("lbl_3_data_37E8");
extern u8 lbl_3_data_37F8__fzgx_offset_0[] __asm__("lbl_3_data_37F8");
extern u8 lbl_3_data_3808__fzgx_offset_0[] __asm__("lbl_3_data_3808");
extern u8 lbl_3_data_381C__fzgx_offset_0[] __asm__("lbl_3_data_381C");
extern u8 lbl_3_data_3830__fzgx_offset_0[] __asm__("lbl_3_data_3830");
extern u8 lbl_3_data_3848__fzgx_offset_0[] __asm__("lbl_3_data_3848");
extern u8 lbl_3_data_3864__fzgx_offset_0[] __asm__("lbl_3_data_3864");
extern u8 lbl_3_data_387C__fzgx_offset_0[] __asm__("lbl_3_data_387C");
extern u8 lbl_3_data_3898__fzgx_offset_0[] __asm__("lbl_3_data_3898");
extern u8 lbl_3_data_38B4__fzgx_offset_0[] __asm__("lbl_3_data_38B4");
extern u8 lbl_3_data_38D4__fzgx_offset_0[] __asm__("lbl_3_data_38D4");
extern u8 lbl_3_data_38E4__fzgx_offset_0[] __asm__("lbl_3_data_38E4");
extern u8 lbl_3_data_38FC__fzgx_offset_0[] __asm__("lbl_3_data_38FC");
extern u8 lbl_3_data_390C__fzgx_offset_0[] __asm__("lbl_3_data_390C");
extern u8 lbl_3_data_3924__fzgx_offset_0[] __asm__("lbl_3_data_3924");
extern u8 lbl_3_data_3934__fzgx_offset_0[] __asm__("lbl_3_data_3934");
extern u8 lbl_3_data_394C__fzgx_offset_0[] __asm__("lbl_3_data_394C");
extern u8 lbl_3_data_395C__fzgx_offset_0[] __asm__("lbl_3_data_395C");
extern u8 lbl_3_data_3974__fzgx_offset_0[] __asm__("lbl_3_data_3974");
extern u8 lbl_3_data_3984__fzgx_offset_0[] __asm__("lbl_3_data_3984");
extern u8 lbl_3_data_3998__fzgx_offset_0[] __asm__("lbl_3_data_3998");
extern u8 lbl_3_data_39A8__fzgx_offset_0[] __asm__("lbl_3_data_39A8");
extern u8 lbl_3_data_39C0__fzgx_offset_0[] __asm__("lbl_3_data_39C0");
extern u8 lbl_3_data_39CC__fzgx_offset_0[] __asm__("lbl_3_data_39CC");
extern u8 lbl_3_data_39E8__fzgx_offset_0[] __asm__("lbl_3_data_39E8");
extern u8 lbl_3_data_39F4__fzgx_offset_0[] __asm__("lbl_3_data_39F4");
extern u8 lbl_3_data_3A10__fzgx_offset_0[] __asm__("lbl_3_data_3A10");
extern u8 lbl_3_data_3A24__fzgx_offset_0[] __asm__("lbl_3_data_3A24");
extern u8 lbl_3_data_3BEC__fzgx_offset_0[] __asm__("lbl_3_data_3BEC");
extern u8 lbl_3_data_3C00__fzgx_offset_0[] __asm__("lbl_3_data_3C00");
extern u8 lbl_3_data_3C1C__fzgx_offset_0[] __asm__("lbl_3_data_3C1C");
extern u8 lbl_3_data_3C34__fzgx_offset_0[] __asm__("lbl_3_data_3C34");
extern u8 lbl_3_data_3C58__fzgx_offset_0[] __asm__("lbl_3_data_3C58");
extern u8 lbl_3_data_3C68__fzgx_offset_0[] __asm__("lbl_3_data_3C68");
extern u8 lbl_3_data_3C84__fzgx_offset_0[] __asm__("lbl_3_data_3C84");
extern u8 lbl_3_data_3C88__fzgx_offset_0[] __asm__("lbl_3_data_3C88");
extern u8 lbl_3_data_3C90__fzgx_offset_0[] __asm__("lbl_3_data_3C90");
extern u8 lbl_3_data_3C94__fzgx_offset_0[] __asm__("lbl_3_data_3C94");
#endif
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern const f32 lbl_3_rodata_740;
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
extern u32 lbl_3_rodata_744[9];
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
#ifdef __MWERKS__
extern void fzgx_usef(f32);
#endif
#ifdef __MWERKS__
extern void fzgx_used(f64);
#endif
#ifdef __MWERKS__
extern void fzgx_usep(void *);
#endif
#ifdef __MWERKS__
extern s32 fzgx_sink_s;
#endif
#ifdef __MWERKS__
extern u32 fzgx_sink_u;
#endif
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);

/* fzgx:begin fn_3_1857C */
#ifdef __MWERKS__
Obj_3_bss_A2438 fn_3_1857C__lbl_3_bss_A2438;
#else
FZGX_OWNER(lbl_3_bss_A2438);
#define fn_3_1857C__lbl_3_bss_A2438 (*(Obj_3_bss_A2438 *)(lbl_3_bss_A2438__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_1857C__lbl_3_bss_A2454;
#else
FZGX_OWNER(lbl_3_bss_A2454);
#define fn_3_1857C__lbl_3_bss_A2454 (*(uptr *)(lbl_3_bss_A2454__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_1857C__lbl_3_bss_A2458;
#else
FZGX_OWNER(lbl_3_bss_A2458);
#define fn_3_1857C__lbl_3_bss_A2458 (*(u8 *)(lbl_3_bss_A2458__fzgx_owner + 0x0))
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

void fn_3_1857C(void) {
    InitCustomizeState(&fn_3_1857C__lbl_3_bss_A2438);
    fn_3_1857C__lbl_3_bss_A2438.unk_0 = 0;
    fn_3_1857C__lbl_3_bss_A2454 = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, (const char *)lbl_3_data_3D14, 0x8C);
    fn_3_1857C__lbl_3_bss_A2458 = 1;
}
/* fzgx:end fn_3_1857C */

/* fzgx:begin fn_3_18614 */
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

typedef void (*EditorHandler)(EditorObj *);


/* pressed / repeat button words of the current pad slot (0x14-byte rows) */
#define PAD_PRESS() ((&lbl_1_bss_9F8[0].unk_10)[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10])
#define PAD_REPEAT() (lbl_1_bss_9F8[(*((EditorState *)&lbl_3_bss_A2438)).unk_0].unk_12)
#define BIT(word, n) (((word) >> (n)) & 1)

/* entry is within [lo, hi] (unsigned byte range test) */
#define ENTRY_IN(e, lo, hi) ((u8)((e) - (lo)) <= (hi) - (lo))

#pragma opt_propagation off

void fn_3_18614(void) {
    EditorObj *obj;
    EditorState *st;
    s32 mode;
    u8 entry;
    u16 buttons;
    u16 *trig;

    obj = (EditorObj *)fn_3_14074();
    mode = fn_3_19C94();
    obj->unk_1C = mode;
    if ((*((EditorState *)&lbl_3_bss_A2438)).unk_4 & 0x20000000) {
        return;
    }
    switch (mode) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        (((EditorHandler *)&lbl_3_data_3738))[mode](obj);
        return;
    default:
        break;
    }

    trig = &lbl_1_bss_9F8[0].unk_8;
    buttons = trig[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10];
    if (BIT(buttons, 8)) {
        fn_1_A2D84(0xA9150400);
        entry = (((MenuEntry *)&lbl_3_data_3618))[(*((EditorState *)&lbl_3_bss_A2438)).unk_F].unk_0;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_E = entry;
        if (entry == 6) {
            (((EditorHandler *)&lbl_3_data_3738))[(*((EditorState *)&lbl_3_bss_A2438)).unk_F](obj);
            return;
        }
        if (ENTRY_IN(entry, 11, 12) || ENTRY_IN(entry, 14, 17) || entry == 13) {
            return;
        }
        if (entry == 0 || entry == 1) {
            fn_3_19CB8();
            fn_3_15620();
        } else {
            fn_3_19CB8();
            fn_3_1560C();
        }
    } else if (BIT(buttons, 9)) {
        fn_1_A2D84(0xA9150500);
        fn_3_19CCC();
        (*((EditorState *)&lbl_3_bss_A2438)).unk_8 |= 0x40000000;
        obj->flags |= 0x10000000;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_10 = 0;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_E = 0x11;
        return;
    }

    if ((PAD_PRESS() & 1) || (PAD_REPEAT() & 1)) {
        if ((*((EditorState *)&lbl_3_bss_A2438)).unk_F % 3 != 0) {
            (*((EditorState *)&lbl_3_bss_A2438)).unk_F--;
            fn_1_A2D84(0xA9150600);
        }
    }
    if (BIT(PAD_PRESS(), 1) || BIT(PAD_REPEAT(), 1)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F % 3 < 2) {
            fn_1_A2D84(0xA9150600);
            st->unk_F++;
        }
    }
    if (BIT(PAD_PRESS(), 3) || BIT(PAD_REPEAT(), 3)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F - 3 >= 0) {
            fn_1_A2D84(0xA9150600);
            st->unk_F -= 3;
        }
    }
    if (BIT(PAD_PRESS(), 2) || BIT(PAD_REPEAT(), 2)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F + 3 < 18) {
            fn_1_A2D84(0xA9150600);
            st->unk_F += 3;
        }
    }
}

#pragma opt_propagation reset
#undef PAD_PRESS
#undef PAD_REPEAT
#undef BIT
#undef ENTRY_IN
/* fzgx:end fn_3_18614 */

/* fzgx:begin fn_3_19C50 */
void fn_3_19C50(void) {
    fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A2454, (const char *)lbl_3_data_3D14, 0x294);
}
/* fzgx:end fn_3_19C50 */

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
typedef struct fn_3_19D14_CustomizeData {
    u8 _pad08[0x08];
    u32 value_08;
    u8 _pad0c[0x04];
    s16 value_10;
    s16 value_12;
    u8 _pad14[0x0c];
    void *value_20;
} fn_3_19D14_CustomizeData;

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
typedef struct Fn319D88Object {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    u8 pad_14[0x0c];
    void *value_20;
} Fn319D88Object;

void fn_3_19D88(Fn319D88Object *object) {
    u32 value = *(const u32 *)&lbl_3_rodata_740;
    fn_3_1AB34(object->value_20, object->value_10, object->value_12,
               &value);
}
/* fzgx:end fn_3_19D88 */

/* fzgx:begin fn_3_19DC8 */
typedef struct Fn319DC8Object {
    u8 pad_00[0x04];
    u32 flags_04;
    u32 value_08;
    u8 pad_0c[0x14];
    void *value_20;
} Fn319DC8Object;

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
typedef struct fn_3_19E40_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} fn_3_19E40_CustomizeData;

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

void fn_3_19EB8(fn_3_19EB8_CustomizeData *self) {
    u32 local = self->unk_08;
    fn_3_1ABD8(self->unk_20, self->unk_0c, self->unk_0e, self->unk_10, self->unk_12, &local);
}
/* fzgx:end fn_3_19EB8 */

/* fzgx:begin fn_3_19EFC */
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

void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self) {
    u32 value = self->unk08;
    fn_3_1ACE4(self->unk20, self->unk0c, self->unk0e, self->unk10, self->unk12, &value);
}
/* fzgx:end fn_3_19EFC */

/* fzgx:begin fn_3_19F40 */
typedef struct fn_3_19F40_CustomizeObject {
    u8 pad08[8];
    u32 value08;
    u8 pad0c[4];
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F40_CustomizeObject;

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

void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool) {
    u32 value;

    value = tool->value08;
    fn_3_1B4BC(tool->value20, tool->value0c, tool->value0e,
               tool->value10, tool->value12, (LineColor *)&value);
}
/* fzgx:end fn_3_19F9C */

/* fzgx:begin fn_3_19FE0 */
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

void fn_3_19FE0(Fn319FE0Data *data) {
    s32 value = data->value;
    fn_3_1BA20(data->target, data->x, data->y, data->z, data->w, &value);
}
/* fzgx:end fn_3_19FE0 */

/* fzgx:begin fn_3_1A024 */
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

/* fzgx:begin fn_3_1A0F4 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
Obj_3_bss_A2438 fn_3_19C50__fzgx_obj_lbl_3_bss_A2438;
#else
FZGX_OWNER(lbl_3_bss_A2438);
#define fn_3_19C50__fzgx_obj_lbl_3_bss_A2438 (*(Obj_3_bss_A2438 *)(lbl_3_bss_A2438__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_19C50__fzgx_obj_lbl_3_bss_A2454;
#else
FZGX_OWNER(lbl_3_bss_A2454);
#define fn_3_19C50__fzgx_obj_lbl_3_bss_A2454 (*(uptr *)(lbl_3_bss_A2454__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_19C50__fzgx_obj_lbl_3_bss_A2458;
#else
FZGX_OWNER(lbl_3_bss_A2458);
#define fn_3_19C50__fzgx_obj_lbl_3_bss_A2458 (*(u8 *)(lbl_3_bss_A2458__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_3_19C50__fzgx_obj_lbl_3_bss_A2438.unk_0;
    s = fn_3_19C50__fzgx_obj_lbl_3_bss_A2454;
    s = fn_3_19C50__fzgx_obj_lbl_3_bss_A2458;
}
#pragma section code_type ".text"
#endif

void fn_3_1A0F4(u8 *arg0) {
    if (fn_3_19C50__fzgx_obj_lbl_3_bss_A2458 != 0) {
        fn_80008BA8((void *)fn_3_19C50__fzgx_obj_lbl_3_bss_A2454, *(void **)(arg0 + 0x20), 0x2000);
        fn_3_BE10();
        fn_3_19C50__fzgx_obj_lbl_3_bss_A2458 = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        fn_3_19C50__fzgx_obj_lbl_3_bss_A2458 = 1;
        fn_3_19C50__fzgx_obj_lbl_3_bss_A2438.unk_4 = 0x40000000;
        fn_3_19C50__fzgx_obj_lbl_3_bss_A2438.unk_E = 0;
        lbl_3_bss_A179C = 0;
        if (memcmp(fn_3_19C50__fzgx_obj_lbl_3_bss_A2454, *(uptr *)(arg0 + 0x20), 0x2000) != 0) {
            fn_3_1445C();
        }
    } else {
        fn_3_BE88();
    }
}
/* fzgx:end fn_3_1A0F4 */

/* fzgx:begin fn_3_1A1B8 */
void fn_3_1A1B8(void) {
    fn_3_156A8();
}
/* fzgx:end fn_3_1A1B8 */

/* fzgx:begin fn_3_1A1D8 */
struct fn_3_1A1D8_lbl_3_bss_A2438 {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u8 pad_8[0x6];
    u8 unk_E;
};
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

/* fzgx:begin fn_3_1A264 */
void fn_3_1A264(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 t0;
    if (((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 8) & 0x1) != 0) {
    t0 = fn_3_1443C();
    v0 = t0;
    if ((t0 & 0xFF) == 0) {
    v0 = 0x40000000;
    fn_3_141A8(v0);
    }
    }
    v1 = arg0;
    if (((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 9) & 0x1) != 0) {
    v1 = 0x40000000;
    lbl_3_bss_A2438.unk_4 = v1;
    lbl_3_bss_A2438.unk_E = 0;
    }
}
/* fzgx:end fn_3_1A264 */

/* fzgx:begin fn_3_1A2EC */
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





void fn_3_1A2EC(void) {
    fn_3_1A2EC_CustomizeEntry *entries;
    fn_3_1A2EC_CustomizeEntry *entries_alt;
    u8 index;
    u32 flags;
    struct fn_3_1A2EC_QView *st;

    entries = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    if ((entries[index].flags & 1) == 0) {
        if ((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) & 1) == 0) {
            goto after_enable; /* Keep the verified branch to after_enable. */
        }
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] == 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 1;

after_enable:
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries[index].flags);
    if (((flags >> 1) & 1) == 0 &&
        (((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) >> 1) & 1) == 0)) {
        goto after_disable; /* Keep the verified branch to after_disable. */
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;

after_disable:
    entries_alt = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries_alt[index].flags);
    if (((flags >> 8) & 1) != 0 && (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9150400);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        fn_3_14008();
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;
    }

    st = (struct fn_3_1A2EC_QView *)(*(u8 (*)[28])&lbl_3_bss_A2438);
    flags = (u16)(entries_alt[st->unk_0].flags);
    if (((flags >> 9) & 1) != 0 ||
        (st->unk_10 == 0 && ((flags >> 8) & 1) != 0)) {
        fn_1_A2D84(0xA9150500);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[8] &= 0xBFFFFFFF;
    }
}
/* fzgx:end fn_3_1A2EC */

/* fzgx:begin fn_3_1A488 */
struct fn_3_1A488_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A488_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 unk_8[1];
};





void fn_3_1A488(void) {
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *entries;
    s32 v1;
    u16 v0;
    u32 v2;
    struct { u32 a[4]; } loc_8;
    uptr t3;
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 16);
    v0 = lbl_3_bss_A2438.unk_0;
    if ((entries[v0].unk_0 & 1) != 0 ||
        (((1) & (*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v0 * 20 + 18)))) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 == 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 1;
    }
    v1 = lbl_3_bss_A2438.unk_0;
    if (((entries[v1].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v1 * 20 + 18) >> 1) & 1) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 != 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 0;
    }
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (((st->unk_0[entries].unk_0 >> 8) & 1) != 0 &&
            st->unk_10 != 0) {
            loc_8.a[1] = lbl_3_rodata_744[0];
            fn_1_A2D84(0xA9150400);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            loc_8.a[0] = loc_8.a[1];
            t3 = fn_3_1401C();
            fn_3_152BC((u8 *)t3, 0, 0, 64, 64, &loc_8);
            st->unk_10 = 0;
            fn_3_1445C();
        }
    }
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        v2 = (u16)((st->unk_0)[entries]).unk_0;
        if (((v2 >> 9) & 1) != 0 ||
            (st->unk_10 == 0 && ((v2 >> 8) & 1) != 0)) {
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}
/* fzgx:end fn_3_1A488 */

/* fzgx:begin fn_3_1A648 */
struct fn_3_1A648_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A648_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 unk_8[1];
};



void fn_3_1A648(void) {
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries;
    u32 t3;
    uptr t4;
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries_2;
    uptr t5;

    entries = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);

    if ((entries[lbl_3_bss_A2438.unk_0].unk_0 & 1) != 0 ||
        (*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 == 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 1;
        } else if (lbl_3_bss_A2438.unk_14 != 0) {
            fn_1_A2D84(0xA9150600);
            lbl_3_bss_A2438.unk_14--;
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 1) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 != 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 0;
        } else if (lbl_3_bss_A2438.unk_14 < 4) {
            t3 = ((u8)fn_3_14064());
            if (((1) + (((lbl_3_bss_A2438.unk_14) + ((lbl_3_bss_A2438.unk_15 * 5) + lbl_3_bss_A2438.unk_12)))) < (s32)(t3 & 0xFF)) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_14++;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 3) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 3) & 1) != 0) {
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_15 != 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_15--;
            } else if (lbl_3_bss_A2438.unk_12 - 5 >= 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_1A = 10;
                lbl_3_bss_A2438.unk_18 = 0;
                lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 - 5;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 2) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 2) & 1) != 0) {
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            t3 = ((u8)fn_3_14064());
            if (lbl_3_bss_A2438.unk_12 + 20 < (s32)(t3 & 0xFF)) {
                if (lbl_3_bss_A2438.unk_15 < 3) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                } else {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_18 = 10;
                    lbl_3_bss_A2438.unk_1A = 0;
                    lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 + 5;
                    t3 = ((u8)fn_3_14064());
                    if ((((lbl_3_bss_A2438.unk_14) + (lbl_3_bss_A2438.unk_15 * 5)) +
                            lbl_3_bss_A2438.unk_12) >= (s32)(t3 & 0xFF)) {
                        lbl_3_bss_A2438.unk_15--;
                    }
                }
            } else if (lbl_3_bss_A2438.unk_15 < 3) {
                t3 = ((u8)fn_3_14064());
                if (((lbl_3_bss_A2438.unk_12) + (((lbl_3_bss_A2438.unk_15 + 1) * 5) +
                        lbl_3_bss_A2438.unk_14)) < (s32)(t3 & 0xFF)) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                }
            }
        }
    }

    entries_2 = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 8) & 1) != 0) {
        t4 = fn_3_1401C();
        t5 = fn_3_1402C(((((lbl_3_bss_A2438.unk_12) + lbl_3_bss_A2438.unk_14) +
                              (lbl_3_bss_A2438.unk_15 * 5))));
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 | 0x40000000;
        } else if (lbl_3_bss_A2438.unk_10 != 0) {
            if (t5 != 0) {
                fn_80008BA8( (void *)(uptr)(t4), (void *)(uptr)(t5), 0x2000);
            } else {
                fn_80008BEC((void *)t4, 0, 1);
            }
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            lbl_3_bss_A2438.unk_10 = 0;
            fn_3_1445C();
            fn_1_A2D84(0xA9150400);
        } else {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        }
    }

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 9) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        } else {
            lbl_3_bss_A2438.unk_10 = 0;
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}
/* fzgx:end fn_3_1A648 */

/* fzgx:begin fn_3_1AB34 */
void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items) {
    s32 x;
    s16 width;
    s32 y;
    s32 half;
    s16 i;
    u16 size;
    u32 item;

    size = (*(u8 (*)[28])&lbl_3_bss_A2438)[0xc] * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;

    while (i <= half) {
        item = *items;
        fn_3_146C0(obj, y, x, width, (EmbColor *)&item);
        x++;
        i++;
    }
}
/* fzgx:end fn_3_1AB34 */

/* fzgx:begin fn_3_1ABD8 */
void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value) {
    u32 result1;
    u32 result2;
    u32 result3;
    u32 result4;

    if (x1 > x2) {
        s16 temp = x1;
        x1 = x2;
        x2 = temp;
    }

    if (y1 > y2) {
        s16 temp = y1;
        y1 = y2;
        y2 = temp;
    }

    result1 = *value;
    fn_3_1B4BC(arg0, x1, y1, x2, y1, (LineColor *)(u32 *)(&result1));
    result2 = *value;
    fn_3_1B4BC(arg0, x1, y2, x2, y2, (LineColor *)(u32 *)(&result2));
    result3 = *value;
    fn_3_1B4BC(arg0, x1, y1, x1, y2, (LineColor *)(u32 *)(&result3));
    result4 = *value;
    fn_3_1B4BC(arg0, x2, y1, x2, y2, (LineColor *)(u32 *)(&result4));
}
/* fzgx:end fn_3_1ABD8 */

/* fzgx:begin fn_3_1ACE4 noprologue */
#include "types.h"

/* Retail passes s32 arguments to fn_3_1B4BC (defined later in this file with s16 parameters) and
   to fn_3_15240's first and fourth coordinates without narrowing them to s16: no s16 prototype was
   in scope.  fn_3_1B4BC is therefore called undeclared, as the original was; fn_3_15240 keeps a
   caller-side prototype because fn_3_1ADA4 still narrows its other coordinates. */
#if defined(__MWERKS__) && !defined(TOOLKIT_C_PROLOGUE)
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif
/* The host takes the prologue's prototypes of toolkit.c: this fragment is compiled alone. */
#if !defined(__MWERKS__) && !defined(TOOLKIT_C_PROLOGUE)
extern void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, void *color);
extern void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
#endif

void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b,
                u32 *values) {
    /* The collapsed TU declares fn_3_1B4BC with s16 parameters; this call is undeclared, as in the block compiled alone
       (block scope: the prologue's prototype stays for the others). */
#if defined(__MWERKS__) && defined(TOOLKIT_C_PROLOGUE)
    extern void fn_3_1B4BC();
#endif
    s16 current;
    s16 limit;
    s16 count;
    u32 value;

    if ((s16)first_a > (s16)first_b) {
        s32 temp = first_a;
        first_a = first_b;
        first_b = temp;
    }
    if ((s16)second_a > (s16)second_b) {
        s32 temp = second_a;
        second_a = second_b;
        second_b = temp;
    }

    current = second_a;
    count = 0;
    limit = (second_b - current);
    while (count <= limit) {
        value = *values;
        fn_3_1B4BC(data, first_a, current, first_b, current, (void *)&value);
        current++;
        count++;
    }
}
/* fzgx:end fn_3_1ACE4 */

/* fzgx:begin fn_3_1ADA4 noprologue */
/* Flips the rectangle vertically by swapping row pairs from the outside in. */
void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom) {
    /* The caller-side prototype fn_3_1ACE4's block declares when compiled alone (block scope in the collapsed TU). */
#if defined(__MWERKS__) && defined(TOOLKIT_C_PROLOGUE)
    extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif
    s32 i;
    s16 half;

    half = (bottom - top) / 2;
    for (i = 0; (s16)i < half; i++) {
        fn_3_15240(canvas, left, top + i, right - (s16)left, left, bottom - i - 1);
    }
}
/* fzgx:end fn_3_1ADA4 */

/* fzgx:begin fn_3_1AE40 noprologue */
void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototype stays for the others). */
#ifdef __MWERKS__
    extern void fn_3_14E18(void *, u32, u32, s16, u32);
#endif
    s16 v1;
    u32 v0;
    u32 v3;
    u32 v4;
    s16 v2;

    v0 = (s16)arg3 - (s16)arg1;
    v1 = arg4;
    v2 = ((s32)(((u32)v0 >> 31) + v0) >> 1);
    v3 = arg2;
    while ((s16)v3 < v1) {
        v4 = arg1;
        while ((s16)v4 < v2) {
            fn_3_14E18(arg0, v4, v3, ((v0 - v4) - 1), v3);
            v4++;
        }
        v3++;
    }
}
/* fzgx:end fn_3_1AE40 */

/* fzgx:begin fn_3_1AEE4 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

#include "fzgx_emb_texel.h"

#ifndef __MWERKS__
extern EmbTexel fn_3_149AC(u8 *data, s16 x, s16 y);
extern void fn_3_14794(void *, u32, u32, u32 *);
#endif

void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototypes stay for the others). */
#ifdef __MWERKS__
    extern EmbColor fn_3_149AC(void *, u32, u32);
    extern void fn_3_14794(void *, u32, s16, u32 *);
#endif
    s16 width;
    s16 height;
    u32 copy_x;
    u32 copy_y;
    void *temp;
    s32 last;
    s16 end = y2;
    u32 y = y1;
    u32 x;
    EmbColor value1;
    EmbColor value2;

    last = end - 1;

    for (; (s16)y < end; y++) {
        for (x = x1; (s16)x < (s16)x2; x++) {
            value1 = EMB_TEXEL(fn_3_149AC(data, x, y));
            fn_3_14794((void *)lbl_3_bss_A2454, y, (last - x), (u32 *)&value1);
        }
    }
    temp = (void *)lbl_3_bss_A2454;
    height = end - y1;
    width = x2 - x1;
    if (data != 0) {
        for (copy_y = 0; (s16)copy_y < height; copy_y++) {
            for (copy_x = 0; (s16)copy_x < width; copy_x++) {
                value2 = EMB_TEXEL(fn_3_149AC(temp, copy_x, copy_y));
                {
                    extern void fn_3_14794(void *, u32, u32, u32 *);
                    fn_3_14794(data, copy_x, copy_y, (u32 *)&value2);
                }
            }
        }
    }
}
/* fzgx:end fn_3_1AEE4 */

/* fzgx:begin fn_3_1B008 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

#include "fzgx_emb_texel.h"

#ifndef __MWERKS__
extern EmbTexel fn_3_149AC(u8 *data, s16 x, s16 y);
extern void fn_3_14794(void *, u32, u32, u32 *);
#endif

void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototypes stay for the others). */
#ifdef __MWERKS__
    extern EmbColor fn_3_149AC(void *, u32, u32);
    extern void fn_3_14794(void *, s16, u32, u32 *);
#endif
    u32 copy_y;
    s16 width;
    s16 height;
    u32 copy_x;
    uptr buffer;
    EmbColor value;
    EmbColor copy_value;
    s32 destination_x;
    s16 right = x2;
    u32 y;
    u32 x;
    void *target = data;
    u32 first_x = x1;

    for (y = y1; (s16)y < (s16)y2; y++) {
        destination_x = right - 1 - (s16)y;
        for (x = first_x; (s16)x < right; x++) {
            value = EMB_TEXEL(fn_3_149AC(data, x, y));
            fn_3_14794((void *)lbl_3_bss_A2454, destination_x, x, (u32 *)&value);
        }
    }
    buffer = lbl_3_bss_A2454;
    height = y2 - y1;
    width = right - x1;
    if (data != 0) {
        for (copy_y = 0; (s16)copy_y < height; copy_y++) {
            for (copy_x = 0; (s16)copy_x < width; copy_x++) {
                copy_value = EMB_TEXEL(fn_3_149AC((void *)buffer, copy_x, copy_y));
                {
                    extern void fn_3_14794(void *, u32, u32, u32 *);
                    fn_3_14794(target, copy_x, copy_y, (u32 *)&copy_value);
                }
            }
        }
    }
}
/* fzgx:end fn_3_1B008 */

/* fzgx:begin fn_3_1B130 */
/* Scanline flood fill of the region whose colour equals the pixel at (x, y). */
void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color) {
    s16 queue_x[0x1000];
    s16 queue_y[0x1000];
    EmbColor pixel;
    EmbColor target;
    EmbColor fill;
    s16 left;
    s16 right;
    s16 head = 0;
    s16 tail = 1;

    target = EMB_TEXEL(fn_3_149AC(data, x, y));
    fn_80008BEC(queue_x, 0xff, 0x2000);
    fn_80008BEC(queue_y, 0xff, 0x2000);
    queue_x[0] = x;
    queue_y[0] = y;
    if ((target.r >> 3) == (color.r >> 3) && (target.g >> 3) == (color.g >> 3) &&
        (target.b >> 3) == (color.b >> 3) && target.a == color.a) {
        return;
    }

    while (head != tail) {
        for (x = queue_x[head]; x >= 0; x--) {
            pixel = EMB_TEXEL(fn_3_149AC(data, x, queue_y[head]));
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                left = x + 1;
                break;
            }
        }
        if (x == -1) {
            left = 1;
        }
        for (x = queue_x[head] + 1; x < 0x3f; x++) {
            pixel = EMB_TEXEL(fn_3_149AC(data, x, queue_y[head]));
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                right = x;
                break;
            }
        }
        if (x == 0x3f) {
            right = 0x3f;
        }
        fill = color;
        fn_3_146C0(data, left, queue_y[head], right - left, &fill);

        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] - 1;
            if (ny < 1) {
                break;
            }
            pixel = EMB_TEXEL(fn_3_149AC(data, x, ny));
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] - 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] + 1;
            if (ny >= 0x3f) {
                break;
            }
            pixel = EMB_TEXEL(fn_3_149AC(data, x, ny));
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] + 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        head = (head + 1) % 0x1000;
    }
}
/* fzgx:end fn_3_1B130 */
