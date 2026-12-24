#include "types.h"
#include "fzgx_endian.h"
#include "rel/main_rel/memcard_card.h"
#include "dolphin/gx_wgpipe.h"
#include "types.h"
#include "rel/sel/globals.h"
#include "rel/sel/name_entry.h"
#include "font.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#endif

extern char lbl_10_data_6BD0[9];
extern char lbl_10_data_6BDC[19];

#ifdef VERSION_GFZJ01
/* Retail JP keeps the erase dialog in this TU, its strings ahead of the assert ones: six
 * languages per table, of which only the Japanese one has text. */
static char *record_erase_question[6] = {"", "", "", "", "",
    "\202\261\202\314\203R\201[\203X\202\314\203\214\203R\201[\203h\202\360\n\203N\203\212\203A\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"};
static char *record_erase_yes[6] = {"", "", "", "", "", "\202\315\202\242"};
static char *record_erase_no[6] = {"", "", "", "", "", "\202\242\202\242\202\246"};
static char record_erase_format[] = "%s";
#endif


#pragma explicit_zero_data on
#ifdef VERSION_GFZJ01
__declspec(section ".data") char lbl_10_data_6BD0[9] __attribute__((aligned(4))) = "record.c";
#else
__declspec(section ".data") char lbl_10_data_6BD0[9] __attribute__((aligned(8))) = "record.c";
#endif
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_10_data_6BDC[19] __attribute__((aligned(4))) = "OKASII by tokieda\n";
#pragma explicit_zero_data reset

/* fzgx:begin fn_10_26554 */
extern void *memset(void *dest, int value, size_t size);
extern u8 lbl_10_bss_55CE0;
extern char lbl_10_data_6BD0[9];
extern char lbl_10_data_6BDC[19];

extern void fn_1_12EF80(s16, s16 *, s16 *);
extern void fn_1_FA1D8(s16, s16, void *);
extern int fn_1_B7E98(int);
extern void fn_1_F7954(void);
extern void fn_80008BA8(void *, const void *, u32);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_1_B7CE4(int, void *);
extern void fn_1_AA6D8(int, int, void *);

extern u8 lbl_1_bss_7F0C0[];
extern uptr lbl_1_bss_718C0;
extern u8 lbl_1_bss_8B3A0[];
extern u8 lbl_1_bss_718E0;

void fn_10_26554(void) {
    s16 b;
    u8 work[0x100];
    s16 a;
    u8 *p;

    fn_1_12EF80(lbl_10_bss_55CE0, &b, &a);
    fn_1_FA1D8(b, a, lbl_1_bss_7F0C0 + (b * 6 + a) * 0x180 + 0xf8);
    if (fn_1_B7E98(0) != 0) {
        fn_1_F7954();
        p = (u8 *)lbl_1_bss_718C0 + 4;
        fn_80008BA8(p, lbl_1_bss_8B3A0 + 0x9f, 4);
        fn_80008BA8(p + 4, lbl_1_bss_8B3A0 + 0x8c, 6);
        fn_80008BA8(p + 0xa, lbl_1_bss_8B3A0 + 0xc, 0x80);
        if ((uptr)((p + 0x8a) - (lbl_1_bss_718C0 + 4)) != 0x8a) {
#ifdef VERSION_GFZJ01
            OSPanic(lbl_10_data_6BD0, 0x180, lbl_10_data_6BDC);
#else
            OSPanic(lbl_10_data_6BD0, 0x184, lbl_10_data_6BDC);
#endif
        }
        fn_1_B7CE4(1, work);
{
    MemcardRequest data;
        memset(&data, 0, sizeof(data));
        data.unk_0 = 1;
        data.unk_4 = 4;
        data.unk_C = &lbl_1_bss_718E0;
        data.unk_8 = work;
        fn_1_AA6D8(0, 0, &data);
}
    }
}
/* fzgx:end fn_10_26554 */

/* fzgx:begin fn_10_266AC noprologue */


#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern u8 fn_1_B7C00(void);
extern void fn_10_26554(void);
extern u8 lbl_1_bss_8B3A0[0x9f];
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif


/* The TU's literal pool from lbl_10_rodata_1D70. Every literal read here lies in
   lbl_10_rodata_1D8C, 0x1C bytes in: outside MWCC the view starts at that object, so it does not
   rely on the link keeping 1D8C after 1D70. */
#ifdef __MWERKS__
#define FN_10_266AC_POOL_SKIP 0
#else
#define FN_10_266AC_POOL_SKIP 0x1C
#endif
struct fn_10_266AC_pool {
    u8 pad_0[0x38 - FN_10_266AC_POOL_SKIP];
    f32 unk_38, unk_3C, unk_40, unk_44, unk_48, unk_4C, unk_50;
#ifdef VERSION_GFZJ01
    /* no text alpha in JP (unk_60); the dialog's colours and floats sit before unk_A8 */
    f32 unk_54, unk_58, unk_5C, unk_64, unk_68, unk_6C;
    u8 pad_6C[0xC];
    u32 colorFrom, colorTo, colorOn, colorOff, colorOffShadow, colorNo, colorNoShadow, colorOnNo;
    f32 colorT, yesX, shadow, noX;
#else
    f32 unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    u8 pad_70[0x38];
#endif
    u32 unk_A8;
    f32 unk_AC, unk_B0, unk_B4;
#ifdef VERSION_GFZJ01
    f32 dialogY;
#endif
};
#ifdef __MWERKS__
extern struct fn_10_266AC_pool lbl_10_rodata_1D70;
#elif defined(VERSION_GFZJ01)
/* The host links the USA data unit, whose pool has one float more and is shorter than this
   layout: the values retail JP reads, spelled out. */
static struct fn_10_266AC_pool record_pool_jp = {
    {0}, 320.0f, 240.0f, 0.1f, 400.0f, 200.0f, 13.0f, 26.0f, 1.5f, 0.75f, 0.09f, -1.0f, 8.0f, 0.0f,
    {0}, 0, 0, 0, 0, 0, 0, 0, 0, 1.0f, 288.0f, 10.0f, 352.0f, FZGX_BE32_WORD(0xA0U), 640.0f, 480.0f, 220.0f,
    280.0f
};
#define lbl_10_rodata_1D70 record_pool_jp
#else
extern const u32 lbl_10_rodata_1D8C[39];
#define lbl_10_rodata_1D70 (*(struct fn_10_266AC_pool *)lbl_10_rodata_1D8C)
#endif
extern FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A66B4;
extern void fn_10_261E4(s32, u8);
extern u32 fn_1_4AEC0(u32);
extern u8 fn_1_B7C00(void);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4AEB4(f32);
extern void fn_1_4FD64(void);
extern void fn_1_50164(void *, f32, f32, f32, f32);
extern void fn_8003462C(u32, u32, u32);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
extern void fn_800371F8(s32, void *);
#else
typedef struct { u8 r, g, b, a; } RecordColor;
extern void fn_800371F8(s32, RecordColor);
#endif
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_80074918(u8, s32, u8);

#ifdef VERSION_GFZJ01
typedef struct { u8 r, g, b, a; } RecordDialogColor;
extern RecordDialogColor fn_800081C8(RecordDialogColor, RecordDialogColor, f32);
extern void fn_1_49514(RecordDialogColor);
extern void fn_1_49528(RecordDialogColor);
extern void fn_1_4D4C8(RecordDialogColor, f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_4AE0C(const char *, ...);
#ifdef __MWERKS__
#define RECORD_COLOR(field, r, g, b) (*(const RecordDialogColor *)&p->field)
#else
/* the host reads the pool word by word, so the colours are written out */
#define RECORD_COLOR(field, r, g, b) ((RecordDialogColor){r, g, b, 0x00})
#endif

/* the USA build's fn_10_261E4, which retail JP has inline here */
static inline void record_erase_dialog(const struct fn_10_266AC_pool *p, u8 no) {
    RecordDialogColor col = fn_800081C8(RECORD_COLOR(colorFrom, 0xA0, 0x50, 0x50),
                                             RECORD_COLOR(colorTo, 0xA0, 0xA0, 0xA0), p->colorT);

    fn_1_49410();
    fn_1_4955C(p->unk_58, p->unk_58);
    fn_1_4954C(p->unk_5C);
    fn_1_495C8(9);
    fn_1_496FC(p->yesX, p->dialogY);
    fn_1_495C8(10);
    if (!no) {
        fn_1_4D494();
        fn_1_49514(RECORD_COLOR(colorOn, 0xFF, 0xFF, 0xFF));
        fn_1_4AE0C(record_erase_format, record_erase_yes[lbl_801A66B4]);
        fn_1_4D4C8(col, p->unk_5C, p->shadow);
    } else {
        fn_1_49514(RECORD_COLOR(colorOff, 0x70, 0x70, 0x70));
        fn_1_49528(RECORD_COLOR(colorOffShadow, 0x00, 0x00, 0x00));
        fn_1_4AE0C(record_erase_format, record_erase_yes[lbl_801A66B4]);
    }
    fn_1_496FC(p->noX, p->dialogY);
    fn_1_495C8(8);
    if (!no) {
        fn_1_49514(RECORD_COLOR(colorNo, 0x70, 0x70, 0x70));
        fn_1_49528(RECORD_COLOR(colorNoShadow, 0x00, 0x00, 0x00));
        fn_1_4AE0C(record_erase_format, record_erase_no[lbl_801A66B4]);
    } else {
        fn_1_4D494();
        fn_1_49514(RECORD_COLOR(colorOnNo, 0xFF, 0xFF, 0xFF));
        fn_1_4AE0C(record_erase_format, record_erase_no[lbl_801A66B4]);
        fn_1_4D4C8(col, p->unk_5C, p->shadow);
    }
}
#endif

void fn_10_266AC(void) {
    FontDrawPacket packet;
    u32 color;
    struct fn_10_266AC_pool *p = &lbl_10_rodata_1D70;
    uptr str;
    if (fn_1_B7C00() != 0 || lbl_10_bss_55CE1 != 0) {
    fn_1_4FD64();
    fn_80074918(0, 7, 0);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 255, 255, 4);
    fn_80072C24(0, 15, 15, 15, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(512);
    color = p->unk_A8;
#ifdef __MWERKS__
    fn_800371F8(1, &color);
#else
    fn_800371F8(1, *(RecordColor *)&color);
#endif
    fn_8003462C(128, 7, 4);
    GX_FIFO_LITERAL_F32(p->unk_6C);
    GX_FIFO_LITERAL_F32(p->unk_6C);
    GX_FIFO_LITERAL_F32(p->unk_64);
    GX_FIFO_LITERAL_F32(p->unk_AC);
    GX_FIFO_LITERAL_F32(p->unk_6C);
    GX_FIFO_LITERAL_F32(p->unk_64);
    GX_FIFO_LITERAL_F32(p->unk_AC);
    GX_FIFO_LITERAL_F32(p->unk_B0);
    GX_FIFO_LITERAL_F32(p->unk_64);
    GX_FIFO_LITERAL_F32(p->unk_6C);
    GX_FIFO_LITERAL_F32(p->unk_B0);
    GX_FIFO_LITERAL_F32(p->unk_64);
    }
    if (lbl_10_bss_55CE1 != 0) {
    packet = lbl_1_rodata_26F8;
    packet.image = 2;
    packet.x = p->unk_38;
    packet.y = p->unk_3C;
    packet.z = p->unk_40;
    packet.flags = 10;
    fn_1_50164(&packet, p->unk_44, p->unk_48, p->unk_4C, p->unk_50);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    {
        /* PAL retail's table (lbl_10_data_6B2C, PAL 0x6F0C) names these five questions and the Japanese text of the USA table (equal bytes). */
        const char *erase_question_pal[6] = {
            "OK to erase this course record?",
            "Streckenrekord l\366schen?",
            "Voulez-vous effacer le\ntemps de cette course?",
            "\277Quieres borrar el\nr\351cord de este circuito?",
            "Cancellare il record\ndella pista?",
            (const char *)((u8 **)lbl_10_data_6B2C)[5],
        };
        str = (uptr)erase_question_pal[lbl_801A66B4];
    }
#elif defined(VERSION_GFZJ01)
    str = (uptr)record_erase_question[lbl_801A66B4];
#else
    str = (uptr)((u8 **)lbl_10_data_6B2C)[lbl_801A66B4];
#endif
    fn_1_4AEC0(1);
    fn_1_4AEB4(p->unk_54);
    fn_1_49410();
    fn_1_4955C(p->unk_58, p->unk_58);
    fn_1_4954C(p->unk_5C);
#ifndef VERSION_GFZJ01
    fn_1_495B0(0x80000000);
    fn_1_49590(p->unk_60);
#endif
    fn_1_495C8(9);
    fn_1_496FC(p->unk_38, p->unk_B4);
    fn_1_4966C(p->unk_64, p->unk_68);
    fn_1_4A0D8((const char *)str);
    fn_1_4AEC0(0);
    fn_1_4AEB4(p->unk_6C);
#ifdef VERSION_GFZJ01
    record_erase_dialog(p, lbl_10_bss_55CE2);
#else
    fn_10_261E4(0x118, lbl_10_bss_55CE2);
#endif
    }
}
/* fzgx:end fn_10_266AC */
