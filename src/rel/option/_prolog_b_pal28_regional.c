/* PAL (GFZP01) code-only regional fragments of rel/option/_prolog_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/task_pool.h"
#include "rel/main_rel/memcard_card.h"
#include "dolphin/gx_wgpipe.h"
#include "font.h"
#include "game/pad.h"
#include "fzgx_ppcfp.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/game_mode.h"
/* fn_4_2D4 */
typedef struct fn_4_2D4_Color4 {
    u8 c[4];
} fn_4_2D4_Color4; /* _prolog */
struct _prolog_lbl_1_bss_71684 {
    uptr unk_0;
}; /* _prolog */
struct _prolog_lbl_1_bss_6EAD0 {
    uptr unk_0;
}; /* _epilog */
struct OptHandle {
    uptr unk_0;
}; /* _epilog */
struct OptSoundBank {
    struct ADXTHandle *unk_0;
    struct ADXTHandle *unk_4;
#if FZGX_RETAIL_LAYOUT
    u8 pad_8[8];
#endif
    u8 work_0[0x4A248];
    u8 work_1[0x25124];
}; /* fn_4_D7C */
struct fn_4_D7C_lbl_1_bss_970 {
    s32 unk_0;
    u8 unk_4;
}; /* fn_4_D7C */
struct fn_4_D7C_lbl_1_bss_6EAB4 {
    u32 unk_0;
}; /* fn_4_EF8 */
typedef struct { s8 x, y; } StickPoint; /* fn_4_EF8 */
typedef struct { u8 x, y; } CalPair; /* fn_4_EF8 */
typedef struct { u16 button; s8 stickX; s8 stickY; u8 rest[8]; } CalPad; /* fn_4_18B8 */
/* fn_4_18B8 */
/* fn_4_18B8 */
/* fn_4_18B8 */
typedef unsigned char u8; /* fn_4_18B8 */
typedef unsigned short u16; /* fn_4_18B8 */
/* fn_4_18B8 */
typedef float f32; /* fn_4_18B8 */
typedef struct {
u8 r, g, b, a;
} GXColor; /* fn_4_18B8 */
typedef struct {
    u8 x;
    u8 y;
} StickMax; /* fn_4_3568 */
typedef struct { u32 unk_0; u32 unk_4; } Sig_fn_1_B7F58_Result; /* fn_4_3568 */
struct fn_4_9C14_Save { u32 words[0x14D8]; }; /* fn_4_3568 */
/* fn_4_40C4 */
typedef signed short s16; /* fn_4_40C4 */
typedef double f64; /* fn_4_4B10 */
struct fn_4_4B10_state {
    u16 unk_0;
    u8 pad_2[0x2];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0xB4];
    u16 unk_C0;
}; /* fn_4_4B74 */
typedef struct OptionScene {
    char name[32];
    void (*func[3])(void);
} OptionScene; /* fn_4_4B74 */
typedef struct OptionMenuItem {
    s16 id;
    char *name[6];
} OptionMenuItem; /* fn_4_4B74 */
typedef struct OptionLabel {
    s16 x, y;
    char *text;
} OptionLabel; /* fn_4_4DF8 */
/* fn_4_6720 */
/* One controller kind's button bindings: four buttons, then five stick/trigger masks. */
typedef struct {
    u16 button[4];
    u32 stick[5];
} PadCfg; /* fn_4_6720 */
#ifndef FZGX_TYPEDEF_PadInput
#define FZGX_TYPEDEF_PadInput
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 trig;    /* 0x08: buttons newly pressed */
    u8 pad_A[0x6];
    u16 rep;     /* 0x10: buttons with auto-repeat */
    u16 unk_12;  /* 0x12: stick directions with auto-repeat */
} PadInput;
#endif
extern void ADXT_Stop(struct ADXTHandle *);
extern int __cntlzw(unsigned int value);
extern void fn_1_1280(u32);
extern void fn_1_133DBC(s32);
extern void fn_1_134AD4(void);
extern void fn_1_1380F0(const char *);
extern void fn_1_13ABA8(u32);
extern void fn_1_156884(s32);
extern void fn_1_159440(int, int);
extern void fn_1_1596DC(u32);
extern void fn_1_17C8(s8 *, s8 *, StickPoint *, u8 *);
extern s8 fn_1_1ACC(s8, u8 *, u8 *);
extern u8 fn_1_3BB0(u32);
extern void fn_1_3C78(void);
extern void fn_1_3CF0(void *, u32);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_411A4(u32);
extern void fn_1_412A0(u32);
extern void fn_1_41A8(void);
extern u32 fn_1_426C(u32);
extern uptr fn_1_435C(uptr);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_479F0(s16);
extern void fn_1_47A60(u32);
extern void fn_1_48418(int);
extern void fn_1_484CC(u32);
extern void fn_1_49410(void);
extern void fn_1_49514(GXColor);
extern void fn_1_49528(GXColor);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_4AEB4(f32);
extern u32 fn_1_4AEC0(u32);
extern f32 fn_1_4B040(char *);
extern f32 fn_1_4B068(const char *);
extern f32 fn_1_4B090(const char *);
extern int fn_1_4C10(void);
extern void fn_1_4D0A0(void);
extern void fn_1_4D494(void);
extern void fn_1_4D4C8(GXColor, f32, f32);
extern void fn_1_4DC20(void);
extern void fn_1_4DC6C(void);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_4FD64(void);
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
void fn_1_A176C(void *, s32);
extern s32 fn_4_0(u32 out0, u32 a, u32 b, s32 index, u32 select);
extern void fn_1_A2D84(u32);
extern s8 fn_1_A5DC4(void);
extern void fn_1_A6840(u32);
extern void fn_1_AA6D8(u32, u32, void *);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7C5C(void);
extern int fn_1_B7CD4(void);
extern void fn_1_B7CE4(u32, void *);
extern void fn_1_B7E14(void *);
extern s32 fn_1_B7E98(u32);
extern int fn_1_B7F58(Sig_fn_1_B7F58_Result *);
extern s32 fn_1_B800C(u32);
extern u32 fn_1_B80F0(u32);
extern u32 fn_1_B8170(u32);
extern void fn_1_B9904(u32, u32, u32, u32);
extern u32 fn_1_B9C0C(void);
extern s8 fn_1_BA144(u32 *);
extern u32 fn_1_BC310(void *);
extern u32 fn_1_C0510(void *);
extern u32 fn_1_C1394(void *);
extern void fn_1_C34F0(void);
extern u32 fn_1_C3688(void);
extern void fn_1_F70D0(void);
extern void fn_1_F7128(void);
extern u32 fn_1_F7308(void);
extern void fn_1_F73A8(s32, u32, u32);
extern void fn_1_F755C(u8);
extern u32 fn_1_F7568(void);
extern s32 fn_1_F7954(void);
extern void fn_1_F7A20(void);
extern GXColor fn_800081C8(GXColor, GXColor, f32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_8003462C(u32, u32, u32);
extern void fn_800371F8(s32, GXColor);
extern void fn_8004BF0C(void *, s32);
extern struct ADXTHandle *fn_8004CD70(s32, void *, s32);
extern void fn_8006CD20(f32, f32);
extern void fn_8006CD2C(f32 *, f32 *);
extern void fn_8006CD50(void);
extern void fn_8006CE1C(f32);
extern void fn_80072344(void);
extern void fn_80072378(void);
extern void fn_8007245C(u32);
extern void fn_80072558(void);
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
extern void fn_800746A8(u8, s32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_80074918(u8, s32, u8);
extern s32 memcmp(void *, void *, u32);
extern char *strcpy(char *, const char *);
extern struct fn_4_D7C_lbl_1_bss_6EAB4 lbl_1_bss_6EAB4;
extern struct _prolog_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern uptr lbl_1_bss_7167C;
extern uptr lbl_1_bss_71680;
extern struct _prolog_lbl_1_bss_71684 lbl_1_bss_71684;
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern u32 *lbl_1_bss_718C0; /* main.rel's save block (0x59E8 bytes): the option settings it keeps. */
typedef struct {
    u16 unk_0;
    u8 unk_2;
    u8 unk_3;
    u8 pad_4[4];
    StickPoint cal_gate[4][8];
    CalPair cal_center[4];
    PadCfg pad_cfg[4][3];
    u8 pad_1A0[0x5382];
    char unk_5522[0x20];
    StickMax cal_max[4];
    StickMax cal_dead[4];
    u8 pad_5552[4];
    u8 rumble[4];
    u8 pad_555A[0x48E];
} OptionSave;
/* the card image of this block is SaveOptionImage (rel/main_rel/save_image.h): 0x59E0 bytes are saved,
 * the last 8 of the 0x59E8 belong to lbl_1_bss_772C0 */
CHECK_SIZE_FIXED(OptionSave, 0x59E8);
CHECK_OFFSET_FIXED(OptionSave, cal_gate, 0x8);
CHECK_OFFSET_FIXED(OptionSave, cal_center, 0x48);
CHECK_OFFSET_FIXED(OptionSave, pad_cfg, 0x50);
CHECK_OFFSET_FIXED(OptionSave, unk_5522, 0x5522);
CHECK_OFFSET_FIXED(OptionSave, cal_max, 0x5542);
CHECK_OFFSET_FIXED(OptionSave, cal_dead, 0x554A);
CHECK_OFFSET_FIXED(OptionSave, rumble, 0x5556);
extern OptionSave lbl_1_bss_718E0;
extern u32 lbl_1_bss_7F0C0[0x14D8];
extern u8 lbl_1_bss_8B3A0[];
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_962;
extern u16 lbl_1_bss_968;
extern u16 lbl_1_bss_96A;
#endif
extern struct fn_4_D7C_lbl_1_bss_970 lbl_1_bss_970;
extern u32 lbl_1_bss_980[4];
extern CalPad lbl_1_bss_9C8[4];
extern PadInput lbl_1_bss_9F8[4];
extern PadCfg lbl_1_bss_AA0[4][3];
extern PadInput lbl_1_bss_D58;
extern StickPoint lbl_1_data_2AC0[4][8];
extern CalPair lbl_1_data_2B40[4];
extern StickMax lbl_1_data_2B50[4];
extern StickMax lbl_1_data_2B58[4];
extern u8 lbl_1_data_2B60[4];
extern PadCfg lbl_1_rodata_108[3];
extern FontDrawPacket lbl_1_rodata_26F8;
extern f32 lbl_8006D188(s16);
extern s32 lbl_8006D24C(f32, f32);
extern void lbl_8006D758(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern void *memcpy(void *, const void *, u32);
extern int sprintf(char *, const char *, ...);
extern char *strcat(char *, const char *);
void fn_4_250(void);
void fn_4_2D4(u32 arg0, char *arg1);
void _prolog(void);
void fn_4_800(void);
void fn_4_894(void);
void _epilog(void);
void fn_4_9B0(void);
void fn_4_A0C(void);
void fn_4_D10(void);
void fn_4_D7C(void);
void fn_4_EA0(void);
void fn_4_EF8(s32 port);
void fn_4_1444(u16 depth, s32 left, GXColor border, GXColor fill, const char *text);
void fn_4_18B8(void);
void fn_4_2394(char *label, s32 right, u16 depth, GXColor outline, GXColor fill, s32 value);
void fn_4_2700(u16 depth, GXColor outline, GXColor fill, f32 width, f32 height);
void fn_4_28FC(void);
void fn_4_3128(void);
void fn_4_347C(void);
void fn_4_3568(void);
void fn_4_406C(void);
void fn_4_40C4(u32 arg0, char *arg1);
void fn_4_467C(void);
void fn_4_4784(void);
void fn_4_4834(void);
void fn_4_4B10(void);
s32 fn_4_4B74(u32 arg0, u32 arg1);
void fn_4_4CB8(s32 arg0, u32 arg1, u32 arg2);
void fn_4_4DF8(void);
void fn_4_63D4(void);
void fn_4_6678(void);
void fn_4_6720(void);
void fn_4_78E0(void);
void fn_4_7938(void);
void fn_4_7C38(void);
void fn_4_7CA4(void);
void fn_4_7D94(void);
void fn_4_7DEC(void);
void fn_4_80EC(void);
void fn_4_8158(void);
void fn_4_8248(void);
void fn_4_82A0(void);
void fn_4_869C(void);
void fn_4_8720(void);
void fn_4_898C(void);
void fn_4_89E4(void);
void fn_4_8A54(void);
void fn_4_8AE0(void);
void fn_4_8B3C(void);
void fn_4_8DC0(void);
void fn_4_8E38(void);
void fn_4_9A78(void);
void fn_4_9AD0(void);
void fn_4_9B20(void);
void fn_4_9C14(void);
void fn_4_A734(void);
void fn_4_A78C(u8 *arg0);
u8 *fn_4_A82C(u8 *s); /* name_entry.c (the next translation unit of the module) */
void fn_4_AB30(void);
void fn_4_AB90(void);
u32 fn_4_ABB0(void);
void fn_4_AC58(void);
void fn_4_D1A8(uptr arg0, uptr arg1, u8 arg2);
s32 fn_4_D420(void);
void fn_4_D760(void);
void fn_4_D848(u8 *arg0);
void fn_4_D878(void); /* .bss, in address order. Zero-initialized definitions keep their source order. */
extern u16 lbl_4_bss_0;
extern u8 lbl_4_bss_2;
extern uptr lbl_4_bss_4;
extern uptr lbl_4_bss_8;
extern u8 lbl_4_bss_C;
extern u8 lbl_4_bss_D;
extern u8 lbl_4_bss_E;
extern u16 lbl_4_bss_10;
extern u8 lbl_4_bss_12;
extern u8 lbl_4_bss_13;
extern CalPair lbl_4_bss_14;
extern StickMax lbl_4_bss_18;
extern StickMax lbl_4_bss_1C;
extern u8 lbl_4_bss_1E;
extern StickPoint lbl_4_bss_20[8];
extern StickPoint lbl_4_bss_30[8];
extern StickPoint lbl_4_bss_40[8];
extern f32 lbl_4_bss_50;
extern f32 lbl_4_bss_54;
extern s8 lbl_4_bss_58;
extern s8 lbl_4_bss_59;
extern u8 lbl_4_bss_5A;
extern u8 lbl_4_bss_5B;
extern u8 lbl_4_bss_5C;
extern u8 lbl_4_bss_5D;
extern StickPoint lbl_4_bss_60[4][8];
extern CalPair lbl_4_bss_A0[4];
extern StickMax lbl_4_bss_A8[4];
extern StickMax lbl_4_bss_B0[4];
extern u16 lbl_4_bss_B8;
extern u8 lbl_4_bss_BA;
extern u8 lbl_4_bss_BB;
extern u8 lbl_4_bss_BC;
extern u8 lbl_4_bss_BD;
extern u8 lbl_4_bss_BE;
extern u16 lbl_4_bss_C0;
extern PadCfg lbl_4_bss_C4[3];
extern u8 lbl_4_bss_118;
extern u8 lbl_4_bss_119;
extern u8 lbl_4_bss_11A;
extern u8 lbl_4_bss_11B;
extern u8 lbl_4_bss_11C;
extern u8 lbl_4_bss_11D;
extern u8 lbl_4_bss_11E;
extern PadCfg lbl_4_bss_120[4][3];
extern u8 lbl_4_bss_270[4];
extern u8 lbl_4_bss_274;
extern s32 lbl_4_bss_278;
extern u32 lbl_4_bss_27C;
extern u8 lbl_4_bss_280;
extern u8 lbl_4_bss_281;
extern u8 lbl_4_bss_282;
extern u8 lbl_4_bss_283;
extern u8 lbl_4_bss_284;
extern u8 lbl_4_bss_285;
extern u8 lbl_4_bss_286;
extern s32 lbl_4_bss_288;
extern s32 lbl_4_bss_28C;
extern u8 lbl_4_bss_290;
extern u8 lbl_4_bss_291;
extern u8 lbl_4_bss_294[0x21];
extern u32 lbl_4_bss_2B8[0x14D8];
extern u8 lbl_4_bss_5618;
extern u8 lbl_4_bss_5619;
extern u8 lbl_4_bss_561A;
extern u8 lbl_4_bss_561B;
extern u32 lbl_4_bss_561C;
extern u8 lbl_4_bss_5620;
extern u8 lbl_4_bss_5621;
extern u8 lbl_4_bss_5622;
extern u32 lbl_4_bss_5624;
/* option .data 0x0-0x2974: the message tables (English, four empty languages,
   Japanese), the scene table and the strings and statics of the functions
   before this one. The retail TU defines them above these functions. */
/* Where a binding row's prompt is printed, and its text. */
extern char *lbl_4_data_20[6];
extern char *lbl_4_data_60[6];
extern char *lbl_4_data_80[2][6];
extern char *lbl_4_data_E8[6];
extern char *lbl_4_data_158[6];
extern char *lbl_4_data_1A4[6];
extern char *lbl_4_data_23C[6];
extern char *lbl_4_data_2B4[6];
extern char *lbl_4_data_314[6];
extern char *lbl_4_data_364[6];
extern char *lbl_4_data_3E8[6];
extern char *lbl_4_data_468[6];
extern char *lbl_4_data_560[6];
extern char *lbl_4_data_584[6];
extern char *lbl_4_data_5A8[6];
extern char *lbl_4_data_5F8[6];
extern char *lbl_4_data_6BC[6];
extern char *lbl_4_data_778[6];
extern char *lbl_4_data_82C[6];
extern char *lbl_4_data_844[6];
extern char *lbl_4_data_884[6];
extern char *lbl_4_data_8C0[6];
extern char *lbl_4_data_8E0[6];
extern char *lbl_4_data_900[6];
extern char *lbl_4_data_958[6];
extern char *lbl_4_data_9A8[6];
extern char *lbl_4_data_9F8[6];
extern char *lbl_4_data_A58[6];
extern char *lbl_4_data_A88[6];
extern char *lbl_4_data_ABC[6];
extern char *lbl_4_data_C00[6];
extern char *lbl_4_data_D38[6];
extern char *lbl_4_data_D6C[6];
extern char *lbl_4_data_DA0[6];
extern char *lbl_4_data_E30[6];
extern char *lbl_4_data_E70[6];
extern char *lbl_4_data_EB0[6];
extern char *lbl_4_data_F4C[6];
extern char *lbl_4_data_1064[6];
extern char *lbl_4_data_10D0[6];
extern char *lbl_4_data_1154[6];
extern char *lbl_4_data_11F4[6];
extern u8 lbl_4_data_120C;
extern s16 lbl_4_data_120E;
extern char lbl_4_data_1210[3];
extern u8 lbl_4_data_1213;
extern s16 lbl_4_data_1214;

void fn_4_250(void);
inline f64 fn_4_2D4_operand(f64 right, f64 left);
void option_draw_cursor(f32 x, f32 y, f32 z, f32 w, f32 h, f32 scale);
void option_draw_cursor_dim(f32 x, f32 y, f32 z, f32 w, f32 h, f32 scale);
void option_draw_mark(f32 x, f32 y, f32 z, f32 w);
void option_draw_menu(OptionMenuItem *rows, u32 count, u8 *index);
void fn_4_2D4(u32 arg0, char *arg1);
void _prolog(void);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern OptionScene lbl_4_data_1260[11];
#else
extern OptionScene lbl_4_data_1260[10];
#endif
void fn_4_800(void);

void _epilog(void);
void fn_4_9B0(void);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern OptionMenuItem lbl_4_data_144C[4];
#else
extern OptionMenuItem lbl_4_data_144C[3];
#endif
f32 option_draw_caption(char *text);
void fn_4_A0C(void);
void fn_4_D10(void);
void fn_4_D7C(void);
void fn_4_EA0(void);
void option_cal_kind(s32 port);
void option_cal_set_center(s32 port); /* sound_play (owner's notes) at most once per 3 frames */
void fn_4_EF8_sound(void);
void option_cal_set_gate(s32 port);
inline void fn_4_EF8_set_gate(s32 k, s32 x, s32 y); /* fn_1_17C8 maps the stick position at p through the measured gate (0x20) and dead zone (0x14) */
inline void fn_4_EF8_remap(s8 *p);
void fn_4_EF8(s32 port);
#define POS3(px, py, pz) \
    GX_FIFO_LITERAL_F32((px));  \
    GX_FIFO_LITERAL_F32((py));  \
    GX_FIFO_LITERAL_F32((pz))
void option_begin_2d(void);
void option_end_2d(void); /* Screen origin of the left or right pad panel, and the depth of layer `depth`. */
void option_panel_origin(s32 left, u16 depth, f32 *x, f32 *y, f32 *z);
void option_stick_scale(f32 *x, f32 *y);
void fn_4_1444(u16 depth, s32 left, GXColor border, GXColor fill, const char *text);
void option_print_stick(s32 left, s32 vx, s32 vy);
#include "dolphin/gx_wgpipe.h"
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
inline void set_color(GXColor c);
inline void draw_fan(GXColor c, f32 *xs, f32 *ys, f32 z);
inline void draw_marker(f32 ox, f32 x, f32 y);
void fn_4_18B8(void);
#include "dolphin/gx_wgpipe.h"
inline void fn_4_2394_shadow(void);
void fn_4_2394(char *label, s32 right, u16 depth, GXColor outline, GXColor fill, s32 value);
void option_pool_bar_panel(void);
void fn_4_2700(u16 depth, GXColor outline, GXColor fill, f32 width, f32 height);
void option_marker_pos(f32 pos, s32 below, f32 *x, f32 *y, f32 *d);
inline void bar_marker(f32 pos, s32 below, GXColor fill, GXColor line);
inline void bar_marker2(f32 pos, s32 below, GXColor fill, GXColor line);
inline void bar_panel(f32 x0, f32 y0, f32 x1, f32 y1, GXColor fill, GXColor line);
void fn_4_28FC(void);

void fn_4_347C(void);
#define CAL_PADS lbl_1_bss_9F8
void fn_4_3568(void);
void fn_4_406C(void);
extern u8 lbl_4_data_14E2;
extern s16 lbl_4_data_14E4;
extern char lbl_4_data_14E8[10];
extern char lbl_4_data_14F4[9];
void fn_4_40C4(u32 arg0, char *arg1);
void fn_4_467C(void);
void fn_4_4784(void);
void fn_4_4834(void);
#ifdef __MWERKS__
#define OPTION_BSS(view, object) (view)
#else
#define OPTION_BSS(view, object) (object)
#endif
void fn_4_4B10(void);
extern u16 lbl_4_data_1520[4];
extern u32 lbl_4_data_1528[3];
extern char *lbl_4_data_15E8[5][6];
extern OptionLabel lbl_4_data_16B4[9];
extern char *lbl_4_data_182C[9][6];
extern char *lbl_4_data_1AF8[16][6];
extern char *lbl_4_data_1CE0[16][6];
extern char *lbl_4_data_2180[32][6];
extern char *lbl_4_data_2504[32][6];
extern char *lbl_4_data_281C[6];
extern char *lbl_4_data_2858[6];
extern char *lbl_4_data_295C[6]; /* Which of the three binding sets a controller kind uses. */
inline s32 option_pad_slot(s32 kind);
s32 fn_4_4B74(u32 arg0, u32 arg1);
void fn_4_4CB8(s32 arg0, u32 arg1, u32 arg2);
inline u32 fn_4_4DF8_get(s32 kind, s32 field); /* Icon placement on the controller picture: the GameCube pad is drawn at 1.40625x from (140, 144). */
#define FN_4_4DF8_PLACE_GC(p)                                 \
    (p).x = 140.0 + 1.40625 * (p).x;                          \
    (p).y = 144.0 + 1.40625 * (p).y;                          \
    (p).scale_x = (p).scale_y = 1.40625 * (p).scale_x
#define FN_4_4DF8_PLACE(p, kind)                              \
    if (kind == 2) {                                        \
        (p).x = 192.0 + (p).x;                                \
        (p).y = 142.0 + (p).y;                                \
        (p).scale_y = (p).scale_x;                            \
    } else {                                                  \
        (p).x = 87.125 + 0.85 * (p).x;                        \
        (p).y = 173.0 + 0.85 * (p).y;                         \
        (p).scale_x = (p).scale_y = 0.85 * (p).scale_x;       \
    }
void fn_4_63D4(void);
void fn_4_6678(void);
inline u32 opt_type_index(s32 type);
inline u32 opt_cfg_get_bit(PadCfg *cfg, s32 type, u8 item);
inline void opt_cfg_set_bit(PadCfg *cfg, s32 type, u8 item, u32 bit);
void fn_4_6720(void);
void fn_4_78E0(void);
extern OptionMenuItem lbl_4_data_2C58[3];
void fn_4_7938(void);
void fn_4_7C38(void);
void fn_4_7CA4(void);
void fn_4_7D94(void);
extern OptionMenuItem lbl_4_data_2D24[2];
void fn_4_7DEC(void);
void fn_4_80EC(void);
void fn_4_8158(void);
void fn_4_8248(void);
extern u8 lbl_4_data_2D72;
extern s16 lbl_4_data_2D74;
void fn_4_82A0(void);
void fn_4_869C(void);
void fn_4_8720(void);
void fn_4_898C(void);
void fn_4_89E4(void);
void fn_4_8A54(void);
void fn_4_8AE0(void);
void option_draw_card_heading(char *text, f32 y); /* Draws the yes / no choice of a memory-card prompt. *no selects "no". */
void option_draw_yes_no(u8 *no); /* Restarts the cursor blink when the card-screen selection changes. */
void option_card_select(u8 *index); /* Draws the controller-setup option screen: title, instructions, the selection cursor. */
void fn_4_8DC0(void);
void option_card_yes_no_input(u8 *no); /* Runs the controller-setup save screen: checks the memory card and saves the option data. */
void fn_4_9A78(void);
void fn_4_9AD0(void);
void fn_4_9B20(void);

void fn_4_A734(void);
void fn_4_A78C(u8 *arg0);
u8 *fn_4_A82C(u8 *s);
#undef POS3
#undef DOLPHIN_GX_H
#undef GX_WRITE_U8
#undef GX_WRITE_U16
#undef GX_WRITE_U32
#undef GX_WRITE_F32
#undef GX_WRITE_RAS_REG
#undef GX_WRITE_XF_REG_HDR
#undef CLAMP
#undef CAL_PADS
#undef FN_4_4DF8_PLACE_GC
#undef FN_4_4DF8_PLACE

/* fzgx:begin fn_4_250 */
void fn_4_250(void) {
    f32 v0;
    f32 v1;
    FontDrawPacket loc_8;
    /* frame */
    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v0 = (167.0f);
    v1 = (38.0f);
    loc_8.image = (0x10000 - 28668);
    loc_8.x = v0;
    loc_8.y = v1;
    loc_8.z = (0.5f);
    loc_8.flags = 10;
    fn_1_4F734((FontDrawPacket *)&loc_8);
}
/* fzgx:end fn_4_250 */

/* fzgx:begin fn_4_800 */
void fn_4_800(void) {
    u8 value;

    value = lbl_4_bss_2;
    lbl_4_bss_2 = value + 1;

    switch (lbl_1_bss_970.unk_0) {
    case 0:
        break;
    case 1:
        fn_1_4A00(0, 15, (void *)(uptr)lbl_4_bss_8);
        lbl_1_bss_970.unk_0 = 2;
        break;
    case 2:
        if (fn_1_4C10() == 0) {
            lbl_1_bss_968 = 1;
        }
        break;
    default:
        break;
    }
}
/* fzgx:end fn_4_800 */

/* fzgx:begin fn_4_9B0 */
void fn_4_9B0(void) {
    OptionScene *p;
    s16 idx;

    p = lbl_4_data_1260;
    idx = lbl_1_bss_962;
    p += idx - 75;
    lbl_1_bss_71688 = (uptr)p->func[1];
    lbl_1_bss_7168C = (uptr)p->func[2];
    p->func[0]();
}
/* fzgx:end fn_4_9B0 */

/* fzgx:begin fn_4_406C */
void fn_4_406C(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_406C */

/* fzgx:begin fn_4_4B10 */
#ifdef __MWERKS__
#define OPTION_BSS(view, object) (view)
#else
#define OPTION_BSS(view, object) (object)
#endif
void fn_4_4B10(void) {
    struct fn_4_4B10_state *state;

    state = (struct fn_4_4B10_state *)&lbl_4_bss_0;
    fn_1_F7308();
    fn_1_435C(OPTION_BSS(state->unk_4, lbl_4_bss_4));
    fn_1_426C(OPTION_BSS(state->unk_C0, lbl_4_bss_C0));
    if (OPTION_BSS(state->unk_0, lbl_4_bss_0) != 0) {
        fn_1_435C(OPTION_BSS(state->unk_8, lbl_4_bss_8));
        fn_1_426C(OPTION_BSS(state->unk_0, lbl_4_bss_0));
        OPTION_BSS(state->unk_0, lbl_4_bss_0) = 0;
    }
}
/* fzgx:end fn_4_4B10 */

/* fzgx:begin fn_4_4B74 */
static inline s32 option_pad_slot(s32 kind) {
    s32 slot;
    switch (kind) {
    default:
    case 0:
    case 4:
        slot = 0;
        break;
    case 1:
        slot = 0;
        break;
    case 2:
        slot = 1;
        break;
    case 3:
        slot = 2;
        break;
    }
    return slot;
}
s32 fn_4_4B74(u32 arg0, u32 arg1) {
    u32 idx;
    u32 v;

    idx = option_pad_slot(arg0);

    switch (arg1) {
    case 0:
        v = lbl_4_bss_C4[idx].button[0];
        break;
    case 1:
        v = lbl_4_bss_C4[idx].button[1];
        break;
    case 2:
        v = lbl_4_bss_C4[idx].button[2];
        break;
    case 3:
        v = lbl_4_bss_C4[idx].button[3];
        break;
    case 4:
        v = lbl_4_bss_C4[idx].stick[0];
        break;
    case 5:
        v = lbl_4_bss_C4[idx].stick[1];
        break;
    case 6:
        v = lbl_4_bss_C4[idx].stick[2];
        break;
    case 7:
        v = lbl_4_bss_C4[idx].stick[3];
        break;
    case 8:
        v = lbl_4_bss_C4[idx].stick[4];
        break;
    }

    return 31 - __cntlzw(v);
}
/* fzgx:end fn_4_4B74 */

/* fzgx:begin fn_4_4CB8 */
void fn_4_4CB8(s32 arg0, u32 arg1, u32 arg2) {
    u32 mask;
    s32 slot;

    mask = 1 << arg2;
    slot = option_pad_slot(arg0);

    switch (arg1) {
    case 0:
        lbl_4_bss_C4[slot].button[0] = mask;
        break;
    case 1:
        lbl_4_bss_C4[slot].button[1] = mask;
        break;
    case 2:
        lbl_4_bss_C4[slot].button[2] = mask;
        break;
    case 3:
        lbl_4_bss_C4[slot].button[3] = mask;
        break;
    case 4:
        lbl_4_bss_C4[slot].stick[0] = mask;
        break;
    case 5:
        lbl_4_bss_C4[slot].stick[1] = mask;
        break;
    case 6:
        lbl_4_bss_C4[slot].stick[2] = mask;
        break;
    case 7:
        lbl_4_bss_C4[slot].stick[3] = mask;
        break;
    case 8:
        lbl_4_bss_C4[slot].stick[4] = mask;
        break;
    }
}
/* fzgx:end fn_4_4CB8 */

/* fzgx:begin fn_4_78E0 */
void fn_4_78E0(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_78E0 */

/* fzgx:begin fn_4_7D94 */
void fn_4_7D94(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_7D94 */

/* fzgx:begin fn_4_8248 */
void fn_4_8248(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_8248 */

/* fzgx:begin fn_4_898C */
void fn_4_898C(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_898C */

/* fzgx:begin fn_4_8A54 */
void fn_4_8A54(void) {
    u16 value;

    if (lbl_4_bss_10 != 0) {
        if (fn_1_4C10() == 0) {
            fn_1_1280(1);
            value = lbl_4_bss_10;
            lbl_1_bss_96A = value;
            lbl_4_bss_10 = 0;
        }
    } else {
        value = fn_4_ABB0();
        lbl_4_bss_10 = value;
        if (value != 0) {
            fn_1_4A00(0, 15, (void *)(uptr)lbl_4_bss_8);
        }
    }
}
/* fzgx:end fn_4_8A54 */

/* fzgx:begin fn_4_8AE0 */
void fn_4_8AE0(void) {
    fn_4_AB90();

    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_8AE0 */

/* fzgx:begin fn_4_9A78 */
void fn_4_9A78(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_9A78 */

/* fzgx:begin fn_4_9AD0 */
void fn_4_9AD0(void) {
    if (lbl_4_bss_5618 != 0) {
        fn_1_1380F0(lbl_4_data_1A4[lbl_801A66B4]);
        fn_1_13ABA8(0);
    }
}
/* fzgx:end fn_4_9AD0 */

/* fzgx:begin fn_4_A734 */
void fn_4_A734(void) {
    if (lbl_4_bss_0 != 0) {
        fn_1_435C(lbl_4_bss_8);
        fn_1_426C(lbl_4_bss_0);
        lbl_4_bss_0 = 0;
    }
}
/* fzgx:end fn_4_A734 */
