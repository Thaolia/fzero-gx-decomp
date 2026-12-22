/* PAL (GFZP01) code-only regional fragments of rel/main_rel/sel_static_disp.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "gcmf_be.h"
#include "fzgx_rgba8.h"
#include "game/main_rel/car_types.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/car_panel.h"
#include "rel/main_rel/game_link.h"
#include "rel/customize/customize_slot.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/custom_memcard.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/data/lbl_1_data_28060.h"
#include "fpscr_trunc.h"
#include "layout_check.h"
#include "fzgx_layout.h"
#ifndef __MWERKS__
#include "rel/main_rel/data/lbl_1_rodata_8F40.h"
#endif
#include "font_color.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
typedef struct {
    u32 v[8];
} Word8;
typedef struct {
    u8 pad0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[0x24];
    FONT_PACKET_HOST_TAIL
} Sp8;
typedef struct {
    u32 value[22];
    FONT_PACKET_HOST_TAIL
} Fn139F18Data;
struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0xC];
    void *pad48[3];
    u32 pad54;
};
typedef struct {
    const char *p[9];
} PtrTab;
struct fn_1_13F8C4_lbl_801A6410 {
    u32 unk_0;
};
struct fn_1_13B548_lbl_1_rodata_85F0 { f32 unk_0; };
typedef struct {
    u8 r, g, b, a;
} StatColor;
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    StatColor color;
    u8 color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *vertex_callback;
    u32 unk_54;
} StatPacket;
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u32 color;
    u8 color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *vertex_callback;
    u32 unk_54;
} RecordPacket;
typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    u8 pad_18[0x18];
    u32 flags;
    u32 pad_34;
    u32 color;
    u8 pad_3C[0xC];
    void *pad_48[3];
    u32 pad_54;
} FontPkt;
typedef struct {
    u32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    u8  f18[0x18];
    u32 f30;
    u32 f34;
    u8  f38;
    u8  f39;
    u8  f3A;
    u8  f3B[0xD];
    void *f48;
    void *f4C;
    uptr f50;
    u32 f54;
} fn_1_141360_Pkt;
struct fn_1_1418EC_Pkt {
	u32 index;
	f32 x;
	f32 y;
	f32 z;
	u8 pad[32];
	u32 flags;
	u8 tail[0x14];
	void *ptrs[3];
	u32 last;
};
struct fn_1_13ABA8_packet {
    u32 flags;
    f32 x, y, z;
    u32 tail[14];
    void *ptrs[3];
    u32 last;
};
struct fn_1_13A460_Loc {
    u32 a0[1];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    f32 f_10;
    f32 f_14;
    u8 pad_18[0x18];
    u32 n_30;
    u8 pad_34[0x24];
    FONT_PACKET_HOST_TAIL
};
typedef struct Sig_fn_8006F038_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Sig_fn_8006F038_Vec3;
typedef struct fn_1_1358BC_Table { u32 image[41]; } fn_1_1358BC_Table;
typedef struct SelImageTable {
    u32 image[41];
} SelImageTable;
typedef struct Fn1_136174_Entry {
    u32 flags;
    u8 pad_4[0x819C];
    u8 glyph;
    u8 pad_81A1[0x3];
    u8 unk_81A4;
    u8 pad_81A5[0x7];
    u8 unk_81AC;
    u8 pad_81AD[0x7];
    u8 unk_81B4;
    u8 pad_81B5[0xB];
} Fn1_136174_Entry;
typedef struct {
    u32 flags;
    u8 pad_4[0x819C];
    u8 image_index;
    u8 pad_81A1[0x1F];
} MachineEntry;
typedef FontColorRGBA Fn1_136174_Color;
struct fn_1_1363F0_Color { u32 rgba; };
struct ColorWord { u32 value; };
struct fn_1_13B548_lbl_1_rodata_8B3C { f32 unk_0; };
typedef struct {
    u8 pad_0[0x54];
    f32 unk_54;
} Fn1392E0Arg0;
typedef struct {
    f32 unk_0;
    f32 unk_4;
    u8 pad_8[0x1C];
    f32 unk_24;
    f32 unk_28;
} Fn1392E0Arg1;
typedef struct {
    u8 r, g, b, a;
} fn_1_139440_Color;
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u16 unk_2E;
    u16 unk_30;
    u16 unk_32;
    u32 unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    u32 unk_3C;
    u8 unk_40;
    u8 unk_41[3];
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    u16 unk_54;
    u16 unk_56;
    u32 unk_58;
    u8 unk_5C[4];
} fn_1_13A460_Sig_fn_1_8CED0_Fn1_8CED0State;
struct fn_1_13ABA8_lbl_1_rodata_8C14 {
    u32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C; u32 unk_10; u32 unk_14;
};
struct fn_1_13ABA8_lbl_1_rodata_8C2C {
    u32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C; u32 unk_10; u32 unk_14;
};
struct fn_1_13B548_lbl_1_rodata_8C78 { u32 unk_0; };
struct fn_1_13B548_lbl_1_rodata_8C80 { u32 unk_0; };
struct fn_1_13B548_lbl_1_rodata_8C84 { u32 unk_0; };
struct fn_1_13B548_lbl_1_rodata_8C88 { u32 unk_0; };
typedef struct { u8 r, g, b, a; } fn_1_13C5EC_Color;
typedef struct {
    u32 words[18];
    void *ptrs[3];
    u32 tail;
} FnData;
typedef struct {
    u8 minutes;
    u8 seconds;
    u16 ms;
    u8 machine[4];  /* [0] machine id (41+ = custom, then three part ids) */
    u8 unk_8;       /* 0-100, the bar position */
    u8 unk_9;       /* cell of the 6x7 sheet at 0xA000 */
    u16 unk_A;
    u8 pad_C[0xC];
    u16 valid;
} RecordTime;
typedef struct {
    char s[17]; } fn_1_13EA9C_Str17;
typedef struct { char s[29]; } fn_1_13EA9C_Str29;
typedef struct { u8 a, b, c, d; } Ent;
typedef struct { Ent e[5]; } Tbl;
struct S16 {
	u32 a;
	u32 b;
	u32 c;
	u16 d;
};
struct fn_1_141A80_Copy { u8 a[111]; };
typedef struct {
    f32 x, y, z;
} StatVec;
typedef struct {
    u32 name;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x10];
    f32 unk_20;
    u8 pad_24[0x20];
    f32 unk_44;
    u8 pad_48[0xC];
    StatVec unk_54;
    u8 pad_60[0xC];
    StatVec unk_6C;
} StatRecord;
typedef GameLink StatDispCar;
extern Word8 lbl_1_rodata_86D8;
extern const f32 lbl_1_rodata_86F8;
extern const f32 lbl_1_rodata_86FC;
extern f32 lbl_1_rodata_26F8[sizeof(FontDrawPacket) / 4];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u16 lbl_1_rodata_8700[32];
extern const f32 lbl_1_rodata_8740;
extern u16 lbl_1_rodata_8754[10];
extern const f32 lbl_1_rodata_8768;
extern const f32 lbl_1_rodata_876C;
extern const f32 lbl_1_rodata_8770;
extern const f32 lbl_1_rodata_8774;
extern const f32 lbl_1_rodata_8778;
extern u16 fn_1_486C4(u32 value);
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_861C;
extern const f32 lbl_1_rodata_8890;
extern const f32 lbl_1_rodata_8894;
extern const f32 lbl_1_rodata_8898;
extern const f32 lbl_1_rodata_889C;
extern const f32 lbl_1_rodata_8674;
extern const f32 lbl_1_rodata_85F0;
extern const f32 lbl_1_rodata_88A0;
extern const f32 lbl_1_rodata_88A4;
extern const f32 lbl_1_rodata_88A8;
extern const f32 lbl_1_rodata_88AC;
extern const f32 lbl_1_rodata_88B0;
extern const f32 lbl_1_rodata_86C8;
extern const f32 lbl_1_rodata_88B4;
extern const f32 lbl_1_rodata_8844;
extern const f32 lbl_1_rodata_884C;
extern const f32 lbl_1_rodata_88B8;
extern s8 fn_1_A5DC4(void);
extern u16 fn_1_48690(u32 unused);
extern void fn_1_52070(u32 value);
extern void fn_1_135D7C(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y, s16 lang, s16 slot, int arg6, f32 z);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_495C8(s32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49738(void* arg0);
extern void fn_1_495A0(f32 value);
extern void fn_1_49590(f32 value);
extern char *fn_1_13F72C(f32 farg0, s16 arg0, char *arg1);
extern const f32 lbl_1_rodata_85FC;
extern const f32 lbl_1_rodata_8A30;
extern u32 lbl_801A66B4;
extern f32 lbl_1_rodata_85E8;
extern const f32 lbl_1_rodata_8638;
extern const f32 lbl_1_rodata_863C;
extern const f32 lbl_1_rodata_87DC;
extern const f32 lbl_1_rodata_8A28;
extern f32 lbl_1_rodata_8A38;
extern f32 lbl_1_rodata_8A3C;
extern f32 lbl_1_rodata_8A40;
extern f32 lbl_1_rodata_8A44;
extern s32 lbl_1_rodata_8A34;
extern void fn_1_137288(s16 index, u8* value0, u8* value1, u8* value2, s16 selector);
extern void fn_1_49748(f32 value);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern void fn_1_5233C(void *arg0, void *arg1);
extern uptr fn_1_12F118(void);
extern u8 *fn_1_36AD0(void);
extern void fn_1_1373B0(s16 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4);
extern void fn_1_14E9E4(int arg0, void *arg1);
extern const f32 lbl_1_rodata_8840;
extern const f32 lbl_1_rodata_85F4;
extern int fn_1_D6698(void);
extern void fn_1_D66F8(u8 arg0, u8 *arg1, s8 *arg2);
extern void fn_1_139440(f32, s32, s32, s32, s32, s16, s16);
extern s32 lbl_1_bss_8E3D0[];
extern const f32 lbl_1_rodata_8B9C;
extern const f32 lbl_1_rodata_8BA0;
extern const f32 lbl_1_rodata_8BA4;
extern const f32 lbl_1_rodata_87D0;
extern int fn_1_D66B0(void);
extern void fn_1_8CED0(void* arg0, int arg1, int arg2);
extern s32 fn_1_131C08(void *arg0);
extern u32 fn_1_8D3F8(void* arg0, void* arg1, void* arg2, void* arg3);
extern const s16 lbl_1_rodata_8558[42];
extern s16 fn_1_12C930(s16 arg0);
extern f32 fn_1_4B068(const char *text);
extern const f32 lbl_1_rodata_8C44;
extern const f32 lbl_1_rodata_8C48;
extern const f32 lbl_1_rodata_8C70;
extern const f32 lbl_1_rodata_8C74;
extern PtrTab lbl_1_rodata_8C4C;
extern s32 fn_1_13B548(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
extern const f32 lbl_1_rodata_87AC;
extern const f32 lbl_1_rodata_882C;
extern const f32 lbl_1_rodata_8830;
extern const f32 lbl_1_rodata_8834;
extern const f32 lbl_1_rodata_8A4C;
extern const f32 lbl_1_rodata_8B58;
extern const f32 lbl_1_rodata_8B84;
extern const f32 lbl_1_rodata_8BEC;
extern const f32 lbl_1_rodata_8D78;
extern const f32 lbl_1_rodata_8D7C;
extern u16 lbl_1_rodata_8CB0[200];
extern u8 lbl_1_bss_9C[12];
extern void fn_1_133E04(s32 arg0, s32 arg1);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern void fn_1_140EE8(u8 arg0, int arg1, int arg2);
extern u16 fn_1_A5DB0(void);
extern u16 fn_1_A5D88(void);
extern void fn_1_7B558(s32 arg0, sptr arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void fn_1_138144(sptr arg0, s32 arg1);
extern void fn_1_13C5EC(u8 arg0);
extern uptr fn_1_13F7F8(s16 arg0, s16 arg1);
extern int sprintf(char *s, const char *format, ...);
extern const f32 lbl_1_rodata_8A54;
extern const f32 lbl_1_rodata_8B30;
extern const f32 lbl_1_rodata_8DBC;
extern const f32 lbl_1_rodata_8DCC;
extern const f32 lbl_1_rodata_87B4;
extern const u32 lbl_1_rodata_8DC0;
extern const f32 lbl_1_rodata_8818;
extern const u32 lbl_1_rodata_8DC4;
extern const f32 lbl_1_rodata_8DD0;
extern const u32 lbl_1_rodata_8DC8;
extern const f32 lbl_1_rodata_8DDC;
extern const f32 lbl_1_rodata_8DE0;
extern const f32 lbl_1_rodata_8DE4;
extern const f32 lbl_1_rodata_8DD4;
extern const f32 lbl_1_rodata_8B34;
extern const f32 lbl_1_rodata_8DD8;
extern const f32 lbl_1_rodata_8A58;
extern int fn_1_B7E98(int index);
extern void fn_1_13EE60(s16 arg0, s16 arg1, void *arg2);
extern void fn_1_13EF64(s16 x, s16 y, s16 z, StatRecord *rec, s32 image, StatColor *colorp, void *callback, f32 alpha);
extern u32 lbl_1_rodata_8E8C;
extern u8 lbl_1_rodata_8EB4[];
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_141338(u8 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4);
extern void fn_1_141360(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
extern void fn_1_494DC(s16 index);
extern const f32 lbl_1_rodata_9208;
extern void fn_1_4966C(f32 value1, f32 value2);
extern const f32 lbl_1_rodata_920C;
extern const f32 lbl_1_rodata_85EC;
extern const f32 lbl_1_rodata_9210;
extern u32 lbl_1_rodata_9214[3];
extern u16 lbl_1_rodata_9220[6];
extern const f32 lbl_1_rodata_8E9C;
extern void fn_1_1375C0(u32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);
extern const f32 lbl_1_rodata_8BB8;
extern const f32 lbl_1_rodata_8BBC;
extern s32 fn_1_131B90(void *obj);
extern void fn_1_13A9B8(f32 arg7, f32 arg8, s16 arg0, s16 arg1, int arg2, s16 arg3, s16 arg4, int arg5, int arg6);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_13E080(s32 x, s32 y, u32 image, s32 height);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_FC414(void *arg0, int arg1);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_7F3AC(void *car);
extern fn_1_1358BC_Table lbl_1_rodata_88BC;
extern const f32 lbl_1_rodata_8960;
extern void fn_1_4962C(void);
extern char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4);
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern SelImageTable lbl_1_rodata_8964;
extern struct fn_1_1363F0_Color lbl_1_rodata_8A0C;
extern void fn_1_136714(f32, f32, f32, s32, s32, s32, s32, void *);
extern void fn_1_495FC(void);
extern void fn_1_4965C(u8 value);
extern struct ColorWord lbl_1_rodata_8A48;
extern void fn_1_137364(s16 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4);
extern u8 fn_1_B7C00(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 fn_1_141F94(u8 arg0);
extern void fn_1_136CC4(u32 arg0, u32 arg1, u32 arg2, s16 arg3);
extern void fn_1_13A848(s16 arg0, s16 arg1, s32 arg2, s16 arg3, int arg4, f32 arg5, f32 arg6);
extern void fn_1_13A994(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, s32 arg5, f32 arg6, f32 arg7);
extern const f32 lbl_1_rodata_86D0;
extern f32 lbl_1_rodata_8A50;
extern f32 lbl_1_rodata_8B40;
extern u8 fn_1_1358BC__fzgx_offset_108[];
extern u8 fn_1_1358BC__fzgx_offset_114[];
extern u8 fn_1_1358BC__fzgx_offset_120[];
extern u8 fn_1_1358BC__fzgx_offset_128[];
extern u8 fn_1_1358BC__fzgx_offset_C0[];
extern u8 fn_1_1358BC__fzgx_offset_CC[];
extern u8 fn_1_1358BC__fzgx_offset_D8[];
extern u8 fn_1_1358BC__fzgx_offset_E4[];
extern u8 fn_1_1358BC__fzgx_offset_F0[];
extern u8 fn_1_1358BC__fzgx_offset_FC[];
extern u8 fn_1_135B80__fzgx_offset_7C[];
extern u8 fn_1_135B80__fzgx_offset_88[];
extern u8 fn_1_135B80__fzgx_offset_94[];
extern u8 fn_1_135B80__fzgx_offset_A0[];
extern u8 fn_1_135B80__fzgx_offset_AC[];
extern u8 fn_1_135B80__fzgx_offset_B8[];
extern u8 fn_1_135B80__fzgx_offset_C4[];
extern u8 fn_1_135B80__fzgx_offset_D0[];
extern u8 fn_1_135B80__fzgx_offset_DC[];
extern u8 fn_1_135B80__fzgx_offset_E4[];
extern u8 fn_1_135D7C__fzgx_offset_1F0[];
extern u8 fn_1_135D7C__fzgx_offset_1FC[];
extern u8 fn_1_135D7C__fzgx_offset_208[];
extern u8 fn_1_135D7C__fzgx_offset_214[];
extern u8 fn_1_135D7C__fzgx_offset_220[];
extern u8 fn_1_135D7C__fzgx_offset_22C[];
extern u8 fn_1_135D7C__fzgx_offset_238[];
extern u8 fn_1_135D7C__fzgx_offset_244[];
extern u8 fn_1_135D7C__fzgx_offset_250[];
extern u8 fn_1_135D7C__fzgx_offset_258[];
extern u8 fn_1_1373B0__fzgx_offset_AC[];
extern u8 fn_1_1373B0__fzgx_offset_B4[];
extern u8 fn_1_1373B0__fzgx_offset_BC[];
extern u8 fn_1_1373B0__fzgx_offset_C4[];
extern u8 fn_1_1373B0__fzgx_offset_CC[];
extern u8 fn_1_1373B0__fzgx_offset_D4[];
extern u8 fn_1_1373B0__fzgx_offset_DC[];
extern u8 fn_1_1373B0__fzgx_offset_E4[];
extern u8 fn_1_1373B0__fzgx_offset_EC[];
extern u8 fn_1_1373B0__fzgx_offset_F4[];
extern u8 lbl_1_data_40F58__fzgx_offset_0[];
extern u8 lbl_1_data_40F5C__fzgx_offset_0[];
extern u8 lbl_1_data_40F68__fzgx_offset_0[];
extern u8 lbl_1_data_40F74__fzgx_offset_0[];
extern u8 lbl_1_data_40F80__fzgx_offset_0[];
extern u8 lbl_1_data_40F8C__fzgx_offset_0[];
extern u8 lbl_1_data_40F94__fzgx_offset_0[];
extern u8 lbl_1_data_40F9C__fzgx_offset_0[];
extern u8 lbl_1_data_40FA4__fzgx_offset_0[];
extern u8 lbl_1_data_40FAC__fzgx_offset_0[];
extern u8 lbl_1_data_40FB8__fzgx_offset_0[];
extern u8 lbl_1_data_40FC8__fzgx_offset_0[];
extern u8 lbl_1_data_40FD8__fzgx_offset_0[];
extern u8 lbl_1_data_40FE0__fzgx_offset_0[];
extern u8 lbl_1_data_40FE8__fzgx_offset_0[];
extern u8 lbl_1_data_40FF4__fzgx_offset_0[];
extern u8 lbl_1_data_41000__fzgx_offset_0[];
extern u8 lbl_1_data_41010__fzgx_offset_0[];
extern u8 lbl_1_data_41018__fzgx_offset_0[];
extern u8 lbl_1_data_41024__fzgx_offset_0[];
extern u8 lbl_1_data_41030__fzgx_offset_0[];
extern u8 lbl_1_data_41040__fzgx_offset_0[];
extern u8 lbl_1_data_41048__fzgx_offset_0[];
extern u8 lbl_1_data_41054__fzgx_offset_0[];
extern u8 lbl_1_data_41060__fzgx_offset_0[];
extern u8 lbl_1_data_41070__fzgx_offset_0[];
extern u8 lbl_1_data_41078__fzgx_offset_0[];
extern u8 lbl_1_data_41084__fzgx_offset_0[];
extern u8 lbl_1_data_4108C__fzgx_offset_0[];
extern u8 lbl_1_data_41098__fzgx_offset_0[];
extern u8 lbl_1_data_410A8__fzgx_offset_0[];
extern u8 lbl_1_data_410B4__fzgx_offset_0[];
extern u8 lbl_1_data_410C0__fzgx_offset_0[];
extern u8 lbl_1_data_410C8__fzgx_offset_0[];
extern u8 lbl_1_data_410DC__fzgx_offset_0[];
extern u8 lbl_1_data_410EC__fzgx_offset_0[];
extern u8 lbl_1_data_410FC__fzgx_offset_0[];
extern u8 lbl_1_data_41108__fzgx_offset_0[];
extern u8 lbl_1_data_41114__fzgx_offset_0[];
extern u8 lbl_1_data_41124__fzgx_offset_0[];
extern u8 lbl_1_data_4112C__fzgx_offset_0[];
extern u8 lbl_1_data_41138__fzgx_offset_0[];
extern u8 lbl_1_data_41140__fzgx_offset_0[];
extern u8 lbl_1_data_41148__fzgx_offset_0[];
extern u8 lbl_1_data_41150__fzgx_offset_0[];
extern u8 lbl_1_data_4120C__fzgx_offset_0[];
extern u8 lbl_1_data_4122C__fzgx_offset_0[];
extern u8 lbl_1_data_41230__fzgx_offset_0[];
extern u8 lbl_1_data_41274__fzgx_offset_0[];
extern u8 lbl_1_data_41294__fzgx_offset_0[];
extern u8 lbl_1_data_412B8__fzgx_offset_0[];
extern u8 lbl_1_data_412FC__fzgx_offset_0[];
extern u8 lbl_1_data_41340__fzgx_offset_0[];
extern u8 lbl_1_data_41348__fzgx_offset_0[];
extern u8 lbl_1_data_41350__fzgx_offset_0[];
extern u8 lbl_1_data_41358__fzgx_offset_0[];
extern u8 lbl_1_data_41364__fzgx_offset_0[];
extern u8 lbl_1_data_41374__fzgx_offset_0[];
extern u8 lbl_1_data_4137C__fzgx_offset_0[];
extern u8 lbl_1_data_41388__fzgx_offset_0[];
extern u8 lbl_1_data_41390__fzgx_offset_0[];
extern u8 lbl_1_data_4139C__fzgx_offset_0[];
extern u8 lbl_1_data_413A4__fzgx_offset_0[];
extern u8 lbl_1_data_413B0__fzgx_offset_0[];
extern u8 lbl_1_data_413C0__fzgx_offset_0[];
extern u8 lbl_1_data_413D0__fzgx_offset_0[];
extern u8 lbl_1_data_413E0__fzgx_offset_0[];
extern u8 lbl_1_data_413EC__fzgx_offset_0[];
extern u8 lbl_1_data_413F8__fzgx_offset_0[];
extern u8 lbl_1_data_41400__fzgx_offset_0[];
extern u8 lbl_1_data_41408__fzgx_offset_0[];
extern u8 lbl_1_data_41410__fzgx_offset_0[];
extern u8 lbl_1_data_41418__fzgx_offset_0[];
extern u8 lbl_1_data_41420__fzgx_offset_0[];
extern u8 lbl_1_data_41428__fzgx_offset_0[];
extern u8 lbl_1_data_41430__fzgx_offset_0[];
extern u8 lbl_1_data_41438__fzgx_offset_0[];
extern u8 lbl_1_data_41448__fzgx_offset_0[];
extern u8 lbl_1_data_41458__fzgx_offset_0[];
extern u8 lbl_1_data_41468__fzgx_offset_0[];
extern u8 lbl_1_data_41478__fzgx_offset_0[];
extern u8 lbl_1_data_41484__fzgx_offset_0[];
extern u8 lbl_1_data_4148C__fzgx_offset_0[];
extern u8 lbl_1_data_4149C__fzgx_offset_0[];
extern u8 lbl_1_data_414A8__fzgx_offset_0[];
extern u8 lbl_1_data_414C0__fzgx_offset_0[];
extern u8 lbl_1_data_418A4__fzgx_offset_0[];
extern u8 lbl_1_data_418BC__fzgx_offset_0[];
extern u32 lbl_801A66A0;
extern const f32 lbl_1_rodata_8B98;
extern int fn_1_139A3C(s16 arg0);
extern void fn_1_14FC80(s16 arg0, uptr arg1);
extern void fn_1_22B10(MachineParameterRecord *, f32);
extern void fn_1_229EC(MachineParameterRecord *, f32 *, f32 *);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_1_A9868(void);
extern void fn_1_AA350(s16 *x, s16 *y, u8 *color, u32 n);
extern void fn_1_AA538(void);
extern void fn_800724C8(void);
extern void fn_8007245C(u32 value);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_800720B0(s32 arg0);
extern void fn_80072864(u32 arg0);
extern fn_1_139440_Color lbl_1_rodata_8B88;
extern fn_1_139440_Color lbl_1_rodata_8B8C;
extern fn_1_139440_Color lbl_1_rodata_8B90;
extern fn_1_139440_Color lbl_1_rodata_8B94;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8664;
extern const f32 lbl_1_rodata_8BAC;
extern const f32 lbl_1_rodata_8BB0;
extern const f32 lbl_1_rodata_8BB4;
extern u8 fn_1_D6740(u8);
extern const f32 lbl_1_rodata_8C10;
extern u8 lbl_1_data_21078[45 * sizeof(void *)];
extern const u32 lbl_1_rodata_8DF8;
extern const f32 lbl_1_rodata_86C4;
extern const f32 lbl_1_rodata_8E00;
extern const f32 lbl_1_rodata_8E04;
extern const f32 lbl_1_rodata_8E08;
extern const f32 lbl_1_rodata_8E0C;
extern const u32 lbl_1_rodata_8DFC;
extern const f32 lbl_1_rodata_8E10;
extern const f32 lbl_1_rodata_8E14;
extern const f32 lbl_1_rodata_8E1C;
extern const f32 lbl_1_rodata_8E20;
extern const f32 lbl_1_rodata_8E18;
extern const f32 lbl_1_rodata_8E24;
extern const f32 lbl_1_rodata_8E28;
extern const f32 lbl_1_rodata_8E2C;
extern const f32 lbl_1_rodata_8E30;
extern const f32 lbl_1_rodata_8E34;
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_128E8C(u32 unused, FnData *data);
extern void fn_1_50164(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
extern void fn_1_52250(void *, void *);
extern void fn_1_1358BC(s16 arg0, s16 arg1, int arg2, s16 arg3, f32 arg8, f32 arg9, s16 lang, s16 arg5, s16 arg6, s16 arg7, f32 arg10);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, void *out);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern u32 lbl_1_rodata_9194[10];
extern u32 lbl_1_rodata_85AC[15];
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);
extern const f32 lbl_1_rodata_8808;
extern const f32 lbl_1_rodata_8BF4;
extern const f32 lbl_1_rodata_87E8;
extern const f32 lbl_1_rodata_8E90;
extern const f32 lbl_1_rodata_8E94;
extern const f32 lbl_1_rodata_8EA0;
extern const f32 lbl_1_rodata_8E98;
extern const f32 lbl_1_rodata_8EA4;
extern const f32 lbl_1_rodata_8EA8;
extern const f32 lbl_1_rodata_8EAC;
extern const f32 lbl_1_rodata_8EB0;
extern const f32 lbl_1_rodata_8B6C;
#ifdef __MWERKS__
extern u32 lbl_1_rodata_8F40;
#endif
extern u8 lbl_1_rodata_9018[54 * sizeof(char *)];
extern u8 lbl_1_rodata_90F0[24 * sizeof(char *)];
extern u32 lbl_801A66A8;
extern u32 lbl_1_rodata_9150;
extern u32 lbl_1_rodata_9154;
extern const f32 lbl_1_rodata_9158;
extern const f32 lbl_1_rodata_85F8;
extern const f32 lbl_1_rodata_8B2C;
extern const f32 lbl_1_rodata_9164;
extern const f32 lbl_1_rodata_915C;
extern const f32 lbl_1_rodata_9160;
extern const f32 lbl_1_rodata_9168;
extern const f32 lbl_1_rodata_916C;
extern u32 fn_1_4DCB8(u32 value);
extern void fn_1_4953C(u16);
extern f32 lbl_8006D188(u32);
extern u32 lbl_1_rodata_9170;
extern u32 lbl_1_rodata_91C0[11];
extern const f32 lbl_1_rodata_91EC;
extern const f32 lbl_1_rodata_91F0;
extern struct fn_1_141A80_Copy lbl_1_rodata_9248;
extern void fn_1_4CE48(f32 limit, const char *text);
extern u32 lbl_1_bss_8E424;
extern u8 lbl_1_bss_8B5F0;
extern u8 lbl_1_bss_8B5F1;
extern const f32 lbl_1_rodata_92B8;
extern const f32 lbl_1_rodata_8D9C;
extern const f32 lbl_1_rodata_87F4;
extern u8 fn_1_F8CF0(s32 shift);
extern u32 lbl_1_rodata_8744[4];
extern const f32 lbl_1_rodata_8678;
extern const f32 lbl_1_rodata_87A4;
extern const f32 lbl_1_rodata_87A8;
extern const f32 lbl_1_rodata_87B0;
extern const f32 lbl_1_rodata_87BC;
extern const f32 lbl_1_rodata_87C4;
extern const f32 lbl_1_rodata_87D4;
extern const f32 lbl_1_rodata_87D8;
extern const f32 lbl_1_rodata_87E0;
extern const f32 lbl_1_rodata_87EC;
extern const f32 lbl_1_rodata_87F0;
extern const f32 lbl_1_rodata_8800;
extern const f32 lbl_1_rodata_8804;
extern const f32 lbl_1_rodata_8824;
extern const f32 lbl_1_rodata_8828;
extern uptr lbl_1_bss_38460[7];
extern u32 lbl_1_rodata_877C[3];
extern u32 lbl_1_rodata_8788[3];
extern u32 lbl_1_rodata_8798;
extern u32 lbl_1_rodata_879C;
extern u32 lbl_1_rodata_87A0;
extern const f32 lbl_1_rodata_87B8;
extern const f32 lbl_1_rodata_87C0;
extern const f32 lbl_1_rodata_87C8;
extern const f32 lbl_1_rodata_87CC;
extern const f32 lbl_1_rodata_87E4;
extern const f32 lbl_1_rodata_880C;
extern const f64 lbl_1_rodata_8810;
extern const f32 lbl_1_rodata_881C;
extern const f32 lbl_1_rodata_8820;
extern f32 fn_1_A6FE8(void);
extern f64 fn_80088598(f64 x, f64 y);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern u32 fn_80074D08(u32 arg0);
extern u32 lbl_1_rodata_8794;
extern u32 lbl_8006D7F4(f32, f32, f32);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E0C8(void *);
extern void fn_1_52088(void);
extern void fn_1_556B8(void *value);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_A714C(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
extern void fn_8006F038(Sig_fn_8006F038_Vec3 *, Sig_fn_8006F038_Vec3 *, s16);
extern void fn_80072558(void);
extern void fn_800749B0(u32 index, void *transform);
extern void lbl_8006DCDC(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E13C(void *);
extern const f32 lbl_1_rodata_8838;
extern const f32 lbl_1_rodata_883C;
extern const f32 lbl_1_rodata_8848;
extern const f32 lbl_1_rodata_8850;
extern const f32 lbl_1_rodata_885C;
extern const f32 lbl_1_rodata_8854;
extern const f32 lbl_1_rodata_8858;
extern u32 lbl_1_rodata_8A5C[39];
extern u32 lbl_1_rodata_8AF8[6];
extern u32 lbl_1_rodata_8B10[6];
extern const f32 lbl_1_rodata_8B28;
extern const f32 lbl_1_rodata_8B38;
extern const f32 lbl_1_rodata_8B3C;
extern void fn_1_1392E0(Fn1392E0Arg0 *arg0, Fn1392E0Arg1 *arg1);
extern const f32 lbl_1_rodata_8B5C;
extern void fn_1_49768(u8 value);
extern const f32 lbl_1_rodata_8B60;
extern void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
extern const f32 lbl_1_rodata_8B64;
extern const f32 lbl_1_rodata_8B68;
extern u32 lbl_1_rodata_8B44;
extern const f32 lbl_1_rodata_8B70;
extern u32 lbl_1_rodata_8B48;
extern const f32 lbl_1_rodata_8B74;
extern u32 lbl_1_rodata_8B4C;
extern u32 lbl_1_rodata_8B50;
extern u32 lbl_1_rodata_8B54;
extern const f32 lbl_1_rodata_8BC0;
extern const f32 lbl_1_rodata_8BC4;
extern const f32 lbl_1_rodata_8BC8;
extern const f32 lbl_1_rodata_8BCC;
extern const f32 lbl_1_rodata_8BD0;
extern const f32 lbl_1_rodata_8BD4;
extern const f32 lbl_1_rodata_8BD8;
extern const f32 lbl_1_rodata_8BF0;
extern const f32 lbl_1_rodata_8BF8;
extern const f32 lbl_1_rodata_8BFC;
extern const f32 lbl_1_rodata_8C00;
extern const f32 lbl_1_rodata_8C04;
extern const f32 lbl_1_rodata_8C08;
extern const f32 lbl_1_rodata_864C;
extern const f32 lbl_1_rodata_8C0C;
extern struct fn_1_13ABA8_lbl_1_rodata_8C14 lbl_1_rodata_8C14;
extern struct fn_1_13ABA8_lbl_1_rodata_8C2C lbl_1_rodata_8C2C;
extern s32 fn_1_13B24C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, const char* arg4);
extern const f32 lbl_1_rodata_8C9C;
extern const f64 lbl_1_rodata_8CA0;
extern const f64 lbl_1_rodata_8CA8;
extern struct fn_1_13B548_lbl_1_rodata_8C78 lbl_1_rodata_8C78;
extern struct fn_1_13B548_lbl_1_rodata_8C80 lbl_1_rodata_8C80;
extern struct fn_1_13B548_lbl_1_rodata_8C84 lbl_1_rodata_8C84;
extern struct fn_1_13B548_lbl_1_rodata_8C88 lbl_1_rodata_8C88;
extern u32 lbl_1_rodata_8C7C;
extern u32 lbl_1_rodata_8C8C;
extern u32 lbl_1_rodata_8C90;
extern u32 lbl_1_rodata_8C94;
extern u32 lbl_1_rodata_8C98;
extern void fn_1_141C10(u8 arg0);
extern void fn_1_14108C(s16 arg0, s32 arg1, s32 arg2);
extern void fn_1_141614(s16 arg0);
extern void fn_1_141754(s32 arg0, s32 arg1);
extern u32 fn_1_40F34(void);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fn_1_141A80(s16 arg0);
extern f32 lbl_1_bss_8E3E0;
extern fn_1_13C5EC_Color lbl_1_rodata_8D80;
extern fn_1_13C5EC_Color lbl_1_rodata_8D84;
extern u32 lbl_1_rodata_8DA0;
extern u32 lbl_1_rodata_8DA4;
extern u32 lbl_1_rodata_8DA8;
extern const f32 lbl_1_rodata_8A2C;
extern const f32 lbl_1_rodata_8D94;
extern const f32 lbl_1_rodata_8DAC;
extern const f32 lbl_1_rodata_8DB0;
extern const f32 lbl_1_rodata_8DB4;
extern const f32 lbl_1_rodata_8DB8;
extern s32 fn_1_12F258(void);
extern const f32 lbl_1_rodata_8DF0;
extern const f32 lbl_1_rodata_8684;
extern u32 lbl_1_rodata_8DE8;
extern const f32 lbl_1_rodata_8DF4;
extern u32 lbl_1_rodata_8DEC;
extern const fn_1_13EA9C_Str17 lbl_1_rodata_8E38;
extern const fn_1_13EA9C_Str29 lbl_1_rodata_8E4C;
extern const f32 lbl_1_rodata_8648;
extern const f32 lbl_1_rodata_8670;
extern const f32 lbl_1_rodata_8E6C;
extern const f32 lbl_1_rodata_8E70;
extern const f32 lbl_1_rodata_8E74;
extern const f32 lbl_1_rodata_8E78;
extern const f32 lbl_1_rodata_8E7C;
extern const f32 lbl_1_rodata_8E80;
extern const f32 lbl_1_rodata_8E84;
extern const f32 lbl_1_rodata_8E88;
extern int fn_1_8623C(void);
extern void fn_1_53FE4(FontDrawPacket *, u8);
extern Tbl lbl_1_rodata_91F4;
extern const f32 lbl_1_rodata_8A24;
extern void fn_1_52718(const FontDrawPacket *packet);
extern struct S16 lbl_1_rodata_922C;
extern u32 lbl_1_rodata_923C[3]; /* The strings past lbl_1_data_40F58 are separate objects (lbl_1_data_41AF8 ..), not one block. */

typedef struct {
    u32 v[8];
} Word32;
void fn_1_1332FC(s32 left, s32 top, u8 page);
typedef struct {
    u32 v[16];
} Defaults;
void fn_1_13354C(s32 arg0, s32 arg1, u32 arg2);
typedef struct { s32 a[4]; } fn_1_133748_Offsets;
void fn_1_133748(s32 x, s32 y);
typedef struct {
    s16 v[9];
} IdTable;
void fn_1_133968(void);
void fn_1_133A8C(void);
void fn_1_133BD8(void);
void fn_1_133DBC(s32 arg0);
void fn_1_133DE0(s32 arg0);
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_conversions(s32 a, u32 b);
#pragma section code_type ".text"
#pragma pool_data off
void fn_1_133E04(s32 arg0, s32 arg1);
#undef loc_70
#undef loc_7C
#undef loc_3C
#undef camera_pos
#undef camera_target
#undef v39
#undef v33
#undef v36
#undef loopCount
#undef v29
#undef v31
#undef v40
#pragma pool_data reset
void fn_1_134A4C(void);
void fn_1_134AD4(void);
void fn_1_134EE4(s32 arg0, s32 arg1, s32 arg2, f32 farg0);
void fn_1_135894(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y, s16 lang, s16 slot, int arg6);
#ifndef __MWERKS__
extern char fn_1_1358BC__lbl_1_data_41A30[4] __asm__("lbl_1_data_41A30");
#endif

typedef struct SelImagePacket {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 format;
    u32 flags;
    u8 color[4], color_add[4];
    u32 unk_40;
    u16 width, height;
    void* pixels;
    void* secondary;
    void* vertex_callback;
    u32 unk_54;
} SelImagePacket; /* 0x81C0-byte machine entry */
typedef struct SelMachineEntry {
    u32 flags;
    u8 pad_4[0x819C];
    u8 image_index;
    u8 pad_81A1[3];
    u8 body;
    u8 pad_81A5[7];
    u8 cockpit;
    u8 pad_81AD[7];
    u8 booster;
    u8 pad_81B5[0xB];
} SelMachineEntry;
#pragma pool_data off
extern const Fn1_136174_Color lbl_1_rodata_8A08; /* {0xB7, 0xCE, 0xEA, 0xFF} */
#pragma pool_data reset
struct fn_1_1363F0_Copy88 { u32 a[18]; void *ptrs[3]; u32 tail; };
extern const f32 lbl_1_rodata_8A10, lbl_1_rodata_8A14, lbl_1_rodata_8A18, lbl_1_rodata_8A1C;
extern const f32 lbl_1_rodata_8A20, lbl_1_rodata_8668;
void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5,
                 s32 arg6, void* arg7);
struct FzgxCopy_4 { u32 words[1]; };
void fn_1_136CC4(u32 arg0, u32 arg1, u32 arg2, s16 arg3);
void fn_1_137288(s16 index, u8* value0, u8* value1, u8* value2, s16 selector);
void fn_1_137364(s16 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4);
void fn_1_1373B0(s16 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4);
void fn_1_13750C(s32 x, s32 y, u32 card, s32 slot);
void fn_1_137548(s32 x, s32 y, u32 card, s32 slot);
void fn_1_137584(s32 x, s32 y, u32 card, s32 slot);
typedef struct {
    u32 id;
    f32 y, bgX, bgY, w, h, x, barY, barH, leftX, rightX, textX, textY;
} PanelConfig;
typedef struct { PanelConfig a[3]; } PanelConfigs;
typedef struct {
    u32 id;
    f32 x, y, z, sx, sy;
    u32 a[5];
    f32 alpha;
    u32 flags;
    u32 b[5];
    void *pixels;
    void *secondary;
    void (*callback)(void *, void *);
    f32 user;
} PanelPacket;
typedef struct { s32 a[6]; } PanelWidths;
inline f32 panel_ratio(f32 divisor, f32 numerator);
void fn_1_1375C0(u32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);
void fn_1_1380F0(void* arg0);
void fn_1_138120(void* arg0);
void fn_1_138144(sptr arg0, s32 arg1);
extern const f32 lbl_1_rodata_8B78; /* 613.0f */
extern const f32 lbl_1_rodata_8B7C; /* 519.0f */
extern const f32 lbl_1_rodata_8B80; /* 591.0f */
static uptr fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58[746] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4E4F4E00, 0x4D415354, 0x45522052, 0x45435600, 0x4D415354, 0x45522053, 0x454E4400, 0x534C4156,
    0x45205345, 0x4E440000, 0x534C4156, 0x45205245, 0x43560000, 0x494E4954, 0x0, 0x54455354,
    0x0, 0x54455354, 0x454E4400, 0x53455455, 0x50000000, 0x53455455, 0x505F444F, 0x4E450000,
    0x53455455, 0x505F434F, 0x554E5445, 0x52000000, 0x53455455, 0x505F434E, 0x545F444F, 0x4E450000,
    0x554E4C49, 0x4E4B0000, 0x434F494E, 0x0, 0x454E5452, 0x595F5741, 0x49540000, 0x4348414C,
    0x4C454E47, 0x45520000, 0x4348414C, 0x4C454E47, 0x45525F4F, 0x4B000000, 0x454E5452, 0x59000000,
    0x454E5452, 0x595F4F4B, 0x0, 0x53494E47, 0x4C454348, 0x45434B00, 0x53494E47, 0x4C454348,
    0x45434B5F, 0x4F4B0000, 0x434F5552, 0x53450000, 0x434F5552, 0x53455F4F, 0x4B000000, 0x434F5552,
    0x53455F44, 0x41544100, 0x434F5552, 0x53455F44, 0x4154415F, 0x4F4B0000, 0x4D414348, 0x494E4500,
    0x4D414348, 0x494E455F, 0x4F4B0000, 0x434F4E46, 0x49470000, 0x434F4E46, 0x49475F4F, 0x4B000000,
    0x434F554E, 0x54455241, 0x444A5553, 0x54000000, 0x4C494E4B, 0x57414954, 0x0, 0x4C494E4B,
    0x57414954, 0x4F4B0000, 0x4C494E4B, 0x53454C00, 0x4C494E4B, 0x44454C49, 0x56455259, 0x53544152,
    0x54000000, 0x4C494E4B, 0x44454C49, 0x56455259, 0x0, 0x4C494E4B, 0x44454C49, 0x56455259,
    0x4F4B0000, 0x4C494E4B, 0x53454C4F, 0x4B000000, 0x434F5552, 0x53455649, 0x45570000, 0x434F5552,
    0x53455649, 0x45575F4F, 0x4B000000, 0x4C494E4B, 0x52455100, 0x4C494E4B, 0x5354414E, 0x44425900,
    0x4C494E4B, 0x4F4B0000, 0x4C494E4B, 0x0, 0x50415553, 0x45000000, 0x4552524F, 0x52000000,
    (uptr)lbl_1_data_40F58__fzgx_offset_0, (uptr)lbl_1_data_40F5C__fzgx_offset_0, (uptr)lbl_1_data_40F68__fzgx_offset_0, (uptr)lbl_1_data_40F74__fzgx_offset_0, (uptr)lbl_1_data_40F80__fzgx_offset_0, (uptr)lbl_1_data_40F8C__fzgx_offset_0, (uptr)lbl_1_data_40F94__fzgx_offset_0, (uptr)lbl_1_data_40F9C__fzgx_offset_0,
    (uptr)lbl_1_data_40FA4__fzgx_offset_0, (uptr)lbl_1_data_40FAC__fzgx_offset_0, (uptr)lbl_1_data_40FB8__fzgx_offset_0, (uptr)lbl_1_data_40FC8__fzgx_offset_0, (uptr)lbl_1_data_40FD8__fzgx_offset_0, (uptr)lbl_1_data_40FE0__fzgx_offset_0, (uptr)lbl_1_data_40FE8__fzgx_offset_0, (uptr)lbl_1_data_40FF4__fzgx_offset_0,
    (uptr)lbl_1_data_41000__fzgx_offset_0, (uptr)lbl_1_data_41010__fzgx_offset_0, (uptr)lbl_1_data_41018__fzgx_offset_0, (uptr)lbl_1_data_41024__fzgx_offset_0, (uptr)lbl_1_data_41030__fzgx_offset_0, (uptr)lbl_1_data_41040__fzgx_offset_0, (uptr)lbl_1_data_41048__fzgx_offset_0, (uptr)lbl_1_data_41054__fzgx_offset_0,
    (uptr)lbl_1_data_41060__fzgx_offset_0, (uptr)lbl_1_data_41070__fzgx_offset_0, (uptr)lbl_1_data_41078__fzgx_offset_0, (uptr)lbl_1_data_41084__fzgx_offset_0, (uptr)lbl_1_data_4108C__fzgx_offset_0, (uptr)lbl_1_data_41098__fzgx_offset_0, (uptr)lbl_1_data_410A8__fzgx_offset_0, (uptr)lbl_1_data_410B4__fzgx_offset_0,
    (uptr)lbl_1_data_410C0__fzgx_offset_0, (uptr)lbl_1_data_410C8__fzgx_offset_0, (uptr)lbl_1_data_410DC__fzgx_offset_0, (uptr)lbl_1_data_410EC__fzgx_offset_0, (uptr)lbl_1_data_410FC__fzgx_offset_0, (uptr)lbl_1_data_41108__fzgx_offset_0, (uptr)lbl_1_data_41114__fzgx_offset_0, (uptr)lbl_1_data_41124__fzgx_offset_0,
    (uptr)lbl_1_data_4112C__fzgx_offset_0, (uptr)lbl_1_data_41138__fzgx_offset_0, (uptr)lbl_1_data_41140__fzgx_offset_0, (uptr)lbl_1_data_41148__fzgx_offset_0, (uptr)lbl_1_data_41150__fzgx_offset_0, 0x436F6E74, 0x726F6C6C, 0x65722025,
    0x64206973, 0x20646973, 0x636F6E6E, 0x65637465, 0x640A0000, 0x0, 0x83528393, 0x8367838D,
    0x815B8389, 0x256482AA, 0x82CA82AF, 0x82C482A2, 0x82DC82B7, 0xA835283, 0x93836783, 0x8D815B83,  /* fzgx-allow: A1 retail data bytes */
    0x89837C81, 0x5B836725, 0x6482C982, 0xB382B582, 0xC482AD82, 0xBE82B382, 0xA2000000, 0x506C6561,
    0x73652073, 0x65742075, 0x7020796F, 0x7572206D, 0x61636869, 0x6E652E20, 0x0, 0x837D8356,
    0x839382F0, 0x835A8362, 0x83658342, 0x8393834F, 0x82B582C4, 0x82AD82BE, 0x82B382A2, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
    0x50726573, 0x73207468, 0x6520436F, 0x6E74726F, 0x6C205374, 0x69636B20, 0x4C656674, 0x206F7220,
    0x52696768, 0x7420746F, 0x2073656C, 0x65637420, 0x4D616368, 0x696E6520, 0x53657474, 0x696E6773,
    0x2E000000, 0x83528393, 0x8367838D, 0x815B838B, 0x83588365, 0x83428362, 0x834E82CC, 0x8DB68945,  /* fzgx-allow: A1 retail data bytes */
    0x82C58141, 0x837D8356, 0x839382F0, 0x835A8362, 0x83658342, 0x8393834F, 0x82B582C4, 0x82AD82BE,
    0x82B382A2, 0x81420000, 0x20456E74, 0x65720000, 0x208C8892, 0xE8000000, 0x2043616E, 0x63656C00,  /* fzgx-allow: A1 retail data bytes */
    0x20834C83, 0x83839383, 0x5A838B00, 0x20436861, 0x6E676520, 0x436F6C6F, 0x72000000, 0x20904691,
    0xD682A600, 0x20526574, 0x75726E20, 0x0, 0x2096DF82, 0xE9000000, 0x2044656C, 0x65746520,
    0x0, 0x208FC182, 0xB7000000, 0x204C6F61, 0x64204768, 0x6F737400, 0x20835381, 0x5B835883,
    0x67838D81, 0x5B836800, 0x2053656C, 0x65637420, 0x47686F73, 0x74000000, 0x20835381, 0x5B835883,
    0x67914991, 0xF0000000, 0x2050656E, 0x2073697A, 0x65000000, 0x20837983, 0x93835483, 0x43835900,
    0x20526F74, 0x61746500, 0x2089F193, 0x5D000000, 0x20496E76, 0x65727400, 0x2094BD93, 0x5D000000,
    0x2048656C, 0x70000000, 0x20837783, 0x8B837600, 0x20536176, 0x65000000, 0x20835A81, 0x5B837500,
    0x204C6F61, 0x64204761, 0x72616765, 0x0, 0x20834B83, 0x8C815B83, 0x57838D81, 0x5B836800,
    0x2053656C, 0x65637420, 0x736C6F74, 0x0, 0x20835883, 0x8D836283, 0x67914991, 0xF0000000,
    0x20506565, 0x6C206F66, 0x66200000, 0x2082CD82, 0xAA82B700, 0x20446966, 0x66696375, 0x6C747981,
    0x46000000, 0x2093EF88, 0xD5937881, 0x46000000, 0x54686520, 0x4E657874, 0x20436F75, 0x72736520,
    0x69732025, 0x732E0000, 0x8E9F82CC, 0x8352815B, 0x835882CD, 0x257382C5, 0x82B78142, 0x0,
    (uptr)lbl_1_data_4120C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41230__fzgx_offset_0, (uptr)lbl_1_data_41274__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41294__fzgx_offset_0, (uptr)lbl_1_data_412B8__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_412FC__fzgx_offset_0, (uptr)lbl_1_data_41340__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41348__fzgx_offset_0,
    (uptr)lbl_1_data_41350__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41358__fzgx_offset_0, (uptr)lbl_1_data_41364__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41374__fzgx_offset_0, (uptr)lbl_1_data_4137C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41388__fzgx_offset_0, (uptr)lbl_1_data_41390__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4139C__fzgx_offset_0,
    (uptr)lbl_1_data_413A4__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_413B0__fzgx_offset_0, (uptr)lbl_1_data_413C0__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_413D0__fzgx_offset_0, (uptr)lbl_1_data_413E0__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_413EC__fzgx_offset_0, (uptr)lbl_1_data_413F8__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41400__fzgx_offset_0,
    (uptr)lbl_1_data_41408__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41410__fzgx_offset_0, (uptr)lbl_1_data_41418__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41420__fzgx_offset_0, (uptr)lbl_1_data_41428__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41430__fzgx_offset_0, (uptr)lbl_1_data_41438__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41448__fzgx_offset_0,
    (uptr)lbl_1_data_41458__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41468__fzgx_offset_0, (uptr)lbl_1_data_41478__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_41484__fzgx_offset_0, (uptr)lbl_1_data_4148C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0,
    (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4149C__fzgx_offset_0, (uptr)lbl_1_data_414A8__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_4122C__fzgx_offset_0, (uptr)lbl_1_data_414C0__fzgx_offset_0,
    0x5, 0x1, 0x3, 0x3, 0x3, 0x1, 0x4, 0x1,
    0x4, 0x2, 0x4, 0x1, 0x1, 0x4, 0x2, 0x1,
    0x2, 0x3, 0x2, 0x3, 0x2, 0x2, 0x2, 0x3,
    0x5, 0x1, 0x4, 0x5, 0x2, 0x2, 0x2, 0x2,
    0x3, 0x2, 0x3, 0x2, 0x5, 0x1, 0x3, 0x2,
    0x4, 0x1, 0x2, 0x4, 0x1, 0x3, 0x1, 0x4,
    0x1, 0x2, 0x4, 0x3, 0x3, 0x1, 0x3, 0x3,
    0x1, 0x5, 0x2, 0x2, 0x5, 0x2, 0x2, 0x5,
    0x1, 0x3, 0x2, 0x1, 0x5, 0x1, 0x3, 0x3,
    0x2, 0x1, 0x5, 0x4, 0x1, 0x4, 0x3, 0x1,
    0x4, 0x5, 0x2, 0x2, 0x1, 0x2, 0x5, 0x1,
    0x5, 0x1, 0x1, 0x2, 0x4, 0x1, 0x2, 0x5,
    0x5, 0x1, 0x3, 0x3, 0x3, 0x1, 0x2, 0x1,
    0x5, 0x4, 0x1, 0x4, 0x2, 0x3, 0x2, 0x4,
    0x2, 0x1, 0x2, 0x4, 0x2, 0x1, 0x4, 0x2,
    0x2, 0x2, 0x3, 0x506C6561, 0x73652077, 0x61697420, 0x61206D6F, 0x6D656E74,
    0x2E200000, 0x82B582CE, 0x82E782AD, 0x82A891D2, 0x82BF89BA, 0x82B382A2, 0x81420000, (uptr)lbl_1_data_418A4__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    (uptr)lbl_1_data_418BC__fzgx_offset_0, (uptr)lbl_1_data_418BC__fzgx_offset_0, (uptr)lbl_1_data_418BC__fzgx_offset_0, (uptr)lbl_1_data_418BC__fzgx_offset_0, (uptr)lbl_1_data_418BC__fzgx_offset_0, 0x82A982BB, 0x82AD82B6, 0x82E382A4,
    0x82B5205B, 0x20302E30, 0x3C2D3E31, 0x2E30205D, 0x2082B382, 0xA282B182, 0xA482BB82, 0xAD82B682,
    0xE382A482, 0xB50A0000, 0x2A0A0000, 0x25640000, 0x4E554C4C, 0xA000000, 0x25645020, 0x834A8389,
    0x815B5B25, 0x645D0A00, 0x82A482B5, 0x82EB82E4, 0x82D182B3, 0x82B382EA, 0x0, 0x82A482B5,  /* fzgx-allow: A1 retail data bytes */
    0x82EB82AA, 0x82DD82D0, 0x82A982EA, 0x0, 0x81F482C9, 0x82E182F1, 0x82AC82E7, 0x82B781F4,
    0x0, 0x8358815B, 0x83558393, 0x819A82AD, 0x82DD82B1, 0x0, 0x82728272, 0x8B898389,
    0x8343835A, 0x83938358, 0x0, 0x837D8358, 0x835E815B, 0x83898343, 0x835A8393, 0x83580000,
    0x83708343, 0x838D8362, 0x83678CF3, 0x95E290B6, 0x0, 0x82528251, 0x8B898389, 0x8343835A,
    0x83938358, 0x0, 0x73656C5F, 0x73746174, 0x69635F64, 0x6973702E, 0x63000000, 0x4572726F,
    0x72213A73, 0x656C735F, 0x64697370, 0x5F746174, 0x65626F75, 0x200A0000, 0x4572726F, 0x72213A73,
    0x656C735F, 0x64697370, 0x5F746174, 0x65626F75, 0x5F6B6167, 0x69200A00, 0x25730A00, (uptr)fn_1_1358BC__fzgx_offset_C0,
    (uptr)fn_1_1358BC__fzgx_offset_E4, (uptr)fn_1_1358BC__fzgx_offset_108, (uptr)fn_1_1358BC__fzgx_offset_128, (uptr)fn_1_1358BC__fzgx_offset_CC, (uptr)fn_1_1358BC__fzgx_offset_F0, (uptr)fn_1_1358BC__fzgx_offset_114, (uptr)fn_1_1358BC__fzgx_offset_128, (uptr)fn_1_1358BC__fzgx_offset_D8,
    (uptr)fn_1_1358BC__fzgx_offset_FC, (uptr)fn_1_1358BC__fzgx_offset_120, (uptr)fn_1_135B80__fzgx_offset_7C, (uptr)fn_1_135B80__fzgx_offset_A0, (uptr)fn_1_135B80__fzgx_offset_C4, (uptr)fn_1_135B80__fzgx_offset_E4, (uptr)fn_1_135B80__fzgx_offset_88, (uptr)fn_1_135B80__fzgx_offset_AC,
    (uptr)fn_1_135B80__fzgx_offset_D0, (uptr)fn_1_135B80__fzgx_offset_E4, (uptr)fn_1_135B80__fzgx_offset_94, (uptr)fn_1_135B80__fzgx_offset_B8, (uptr)fn_1_135B80__fzgx_offset_DC, (uptr)fn_1_135D7C__fzgx_offset_1F0, (uptr)fn_1_135D7C__fzgx_offset_214, (uptr)fn_1_135D7C__fzgx_offset_238,
    (uptr)fn_1_135D7C__fzgx_offset_258, (uptr)fn_1_135D7C__fzgx_offset_1FC, (uptr)fn_1_135D7C__fzgx_offset_220, (uptr)fn_1_135D7C__fzgx_offset_244, (uptr)fn_1_135D7C__fzgx_offset_258, (uptr)fn_1_135D7C__fzgx_offset_208, (uptr)fn_1_135D7C__fzgx_offset_22C, (uptr)fn_1_135D7C__fzgx_offset_250,
    0x3F3F3F3F, 0x3F0A0000, 0x3F3F3F3F, 0x0, 0x25346400, 0x3F000000, (uptr)fn_1_1373B0__fzgx_offset_AC, (uptr)fn_1_1373B0__fzgx_offset_B4,
    (uptr)fn_1_1373B0__fzgx_offset_BC, (uptr)fn_1_1373B0__fzgx_offset_C4, (uptr)fn_1_1373B0__fzgx_offset_CC, (uptr)fn_1_1373B0__fzgx_offset_D4, (uptr)fn_1_1373B0__fzgx_offset_DC, (uptr)fn_1_1373B0__fzgx_offset_E4, (uptr)fn_1_1373B0__fzgx_offset_EC, (uptr)fn_1_1373B0__fzgx_offset_F4,
    0x42414C41, 0x4E434500
};
#ifdef __MWERKS__
static u32 fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BA8[4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x20202020, 0x434F4C4F, 0x52202020, 0x204F4B00
};
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_41AF8);
#define fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BA8 ((u32 *)(lbl_1_data_41AF8__fzgx_owner + 0x8))
#endif
#ifdef __MWERKS__
static u32 fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BB8[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x83A183AF, 0x0
};
#else
FZGX_OWNER(lbl_1_data_41AF8);
#define fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BB8 ((u32 *)(lbl_1_data_41AF8__fzgx_owner + 0x18))
#endif
#ifdef __MWERKS__
static u32 fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BC0[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x839F0000
};
#else
FZGX_OWNER(lbl_1_data_41AF8);
#define fn_1_138E44__fzgx_pool_data_lbl_1_data_40F58_BC0 ((u32 *)(lbl_1_data_41AF8__fzgx_owner + 0x20))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_data_layout_lbl_1_data_40F58(void);
#pragma section code_type ".text"
void fn_1_138E44(s32 x, s32 y, s32 idx);
void fn_1_13923C(u32 arg0, u32 arg1);
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} Fn1392E0Elem;
void fn_1_1392E0(Fn1392E0Arg0 *arg0, Fn1392E0Arg1 *arg1);

int fn_1_139A3C(s16 arg0);
typedef GameLink Arg0Struct;
void fn_1_139AEC(Arg0Struct *arg0);
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} BssEntry20;
typedef GameLink StaticDispObj;
void fn_1_139D60(StaticDispObj *self);
typedef struct {
    u8 pad_0[0x44];
    f32 unk_44;
} Fn139F18Child;
typedef GameLink Fn139F18Obj;
void fn_1_139F18(Fn139F18Obj* self);
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u8 unk_34[0x24];
    FONT_PACKET_HOST_TAIL
} Track;
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u16 unk_2E;
    u16 unk_30;
    u16 unk_32;
    u32 unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    u32 unk_3C;
    u8 unk_40[4];
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    u16 unk_54;
    u16 unk_56;
    u32 unk_58;
    u8 unk_5C[4];
} fn_1_13A038_Sig_fn_1_8CED0_Fn1_8CED0State;
void fn_1_13A038(StatDispCar *car);
typedef struct fn_1_13A21C_Player {
    u8 pad_0[0xE];
    s16 character;
    u8 pad_10[0x10];
} fn_1_13A21C_Player;
typedef GameLink fn_1_13A21C_Obj;
void fn_1_13A21C(fn_1_13A21C_Obj *obj);
typedef GameLink fn_1_13A460_Arg0_t;
struct fn_1_13A460_Ent {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
};
inline f32 fn_1_13A460_read_pointer(struct fn_1_13A460_Loc * owner);
void fn_1_13A460(fn_1_13A460_Arg0_t *arg0);
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;
typedef struct {
u8 pad_0[0x19];
u8 unk_19;
} fn_1_13A654_Obj_1_bss_8B3A0_AtA4;
typedef struct {
s16 unk_0;
u8 pad_2[0x2];
s16 unk_4;
u8 pad_6[0x2];
s16 unk_8;
u8 pad_A[0x4];
s16 unk_E;
u8 pad_10[0x4];
u8 unk_14;
u8 pad_15[0x19];
s16 unk_2E;
u8 pad_30[0x5C];
s16 unk_8C;
u8 pad_8E[0x2];
s16 unk_90;
s16 unk_92;
u32 unk_94;
u8 pad_98[0x6];
u8 unk_9E;
u8 unk_9F;
u8 pad_A0[0x4];
fn_1_13A654_Obj_1_bss_8B3A0_AtA4 *unk_A4;
u8 pad_A8[0x8];
s16 unk_B0;
s16 unk_B2;
u8 pad_B4[0xC];
s16 unk_C0;
s16 unk_C2;
u8 pad_C4[0xC];
s16 unk_D0;
s16 unk_D2;
u8 pad_D4[0xC];
u32 unk_E0;
u32 unk_E4;
u32 unk_E8;
u32 unk_EC;
u32 unk_F0;
u32 unk_F4;
u32 unk_F8;
u32 unk_FC;
u32 unk_100;
u32 unk_104;
u32 unk_108;
u32 unk_10C;
u32 unk_110;
u32 unk_114;
u32 unk_118;
u32 unk_11C;
u32 unk_120;
u32 unk_124;
u8 unk_128;
u8 unk_129;
u8 pad_12A[0x2];
s16 unk_12C;
s16 unk_12E;
s16 unk_130;
s16 unk_132;
s16 unk_134;
s16 unk_136;
s16 unk_138;
s16 unk_13A;
s16 unk_13C;
u8 pad_13E[0x2];
u32 unk_140;
u8 pad_144[0x2];
s16 unk_146;
s16 unk_148;
u8 pad_14A[0x2];
} fn_1_13A654_Obj_1_bss_8B3A0;
typedef struct {
u8 unk_0;
u8 pad_1[0x17];
} fn_1_13A654_Obj_1_bss_8CA28;
struct Elem { u8 pad_0[0xe]; s16 unk_E; u8 pad_10[0x10]; };
typedef GameLink Arg;
struct fn_1_13A654_Copy88 { f32 a[22]; FONT_PACKET_HOST_TAIL };
void fn_1_13A654(Arg *arg0);
void fn_1_13A848(s16 arg0, s16 arg1, s32 arg2, s16 arg3, int arg4, f32 arg5, f32 arg6);
void fn_1_13A994(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, s32 arg5, f32 arg6, f32 arg7);

u8 lbl_1_data_41AF8[0x24] = {
    0x42U, 0x41U, 0x4CU, 0x41U, 0x4EU, 0x43U, 0x45U, 0x00U, 0x20U, 0x20U, 0x20U, 0x20U, 0x43U, 0x4FU, 0x4CU, 0x4FU, 0x52U, 0x20U, 0x20U, 0x20U, 0x20U, 0x4FU, 0x4BU, 0x00U, 0x83U, 0xA1U, 0x83U, 0xAFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x83U, 0x9FU, 0x00U, 0x00U
};
u8 lbl_1_data_41B1C[0x6] = "\077\077\077\077\077";
u8 lbl_1_data_41B24[0x18] = {
    0x3FU, 0x3FU, 0x3FU, 0x3FU, 0x3FU, 0x3FU, 0x3FU, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x83U, 0xA0U, 0x00U, 0x00U, 0x83U, 0xB2U, 0x00U, 0x00U, 0x83U, 0xB4U, 0x00U, 0x00U
};
u8 lbl_1_data_41B3C[0x18] = {
    0x83U, 0xA4U, 0x00U, 0x00U, 0x83U, 0xADU, 0x83U, 0xB5U, 0x83U, 0xD0U, 0x00U, 0x00U, 0x83U, 0xADU, 0x83U, 0xB5U, 0x00U, 0x00U, 0x00U, 0x00U, 0x83U, 0xB0U, 0x00U, 0x00U
};
void fn_1_13ABA8(u32 arg0);
#undef DRAW_CASE
s32 fn_1_13B24C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, const char* arg4);
void fn_1_13B328(u32 arg0, s32 arg1);
s32 fn_1_13B548(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void fn_1_13C134(void);
void fn_1_13C16C(void);
struct Copy88 { u32 words[18]; void *ptrs[3]; u32 tail; };
struct Copy200 { const char *words[10][5]; };
void fn_1_13C1A0(u8 *arg0);
#pragma pool_data off
void fn_1_13C5EC(u8 arg0);
#pragma pool_data reset
u8 lbl_1_data_41E1C[0x8] = "NO DATA";
u8 lbl_1_data_41E24[0xF] = "%02d;%02d<%03d";
char lbl_1_data_41E34[16] = "Very Heavy Load";
u8 lbl_1_data_41E44[0x9] = {0x92U, 0xB4U, 0x8FU, 0x64U, 0x97U, 0xCAU, 0x8BU, 0x89U, 0x00U};
inline s32 fn_1_13D460_strip_position(s32 x, s32 y);
void fn_1_13D460(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_1_13DA0C(void);
void fn_1_13DC54(void);
typedef struct {
	u32 image;
	f32 x;
	f32 y;
	f32 z;
	u8 pad0[0x1C];
	f32 field_2C;
	u32 flags;
	u8 pad1[4];
	u32 unk_38;
	u8 color_add[3];
	u8 pad2[0x9];
	void *pad48[3];
	u32 pad54;
} fn_1_13DDB8_Packet;
void fn_1_13DDB8(void);
void fn_1_13E054(s32 x, s32 y);
void fn_1_13E080(s32 x, s32 y, u32 image, s32 height);
void fn_1_13EA9C(void *arg0);
void fn_1_13EDDC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
typedef struct {
    u32 flags;
    u8 pad_4[0x819c];
    u8 unk_81a0;
    u8 pad_81a1[3];
    u8 unk_81a4;
    u8 pad_81a5[7];
    u8 unk_81ac;
    u8 pad_81ad[7];
    u8 unk_81b4;
    u8 pad_81b5[0xb];
} fn_1_13EE60_BurnerEntry;
void fn_1_13EE60(s16 arg0, s16 arg1, void *arg2);
extern f32 lbl_8006D0B4(f32); /* square root */
inline f32 stat_clamp(f32 x, f32 lo, f32 hi);
void fn_1_13EF64(s16 x, s16 y, s16 z, StatRecord *rec, s32 image, StatColor *colorp, void *callback, f32 alpha);
typedef struct {
    s16 first;
    u16 pad;
    uptr vals[6];
} fn_1_13F72C_Entry;
typedef struct {
    fn_1_13F72C_Entry e[5];
} EntryTable;
char *fn_1_13F72C(f32 farg0, s16 arg0, char *arg1);
uptr fn_1_13F7F8(s16 arg0, s16 arg1);
void fn_1_13F81C(void);
void fn_1_13F848(u32 arg0);
uptr fn_1_13F8B0(u32 key);
void fn_1_13F8C4(void);
void fn_1_13F948(void);
void fn_1_13F974(u32 slot_arg);
uptr fn_1_13F9DC(u32 slot);
void fn_1_13F9F0(void);
u32 fn_1_13FA88(s16 arg0);
int fn_1_13FB24(u32 arg0);
struct fn_1_13FB8C_Copy88 { u32 a[18]; void *ptrs[3]; u32 tail; };
#if FZGX_RETAIL_LAYOUT
struct fn_1_13FB8C_Copy96 { u32 a[24]; };
struct fn_1_13FB8C_Copy216 { u32 a[54]; };
#else
struct fn_1_13FB8C_Copy96 { char *a[24]; };
struct fn_1_13FB8C_Copy216 { char *a[54]; };
#endif
inline s16 fn_1_13FB8C_hidden(s16 row, Obj_1_bss_8B3A0 *state);
inline s16 fn_1_13FB8C_hidden0(s16 row, Obj_1_bss_8B3A0 *state);
inline f32 fn_1_13FB8C_max(f32 a);
inline void fn_1_13FB8C_fade_in(f32 delta, f32 half, f32 *alpha);
inline f32 fn_1_13FB8C_clamp(f32 t);
#define PANEL_MAX(a,b) fn_1_13FB8C_max((a))
#define PANEL_CLAMP(v,lo,hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define PACKET_F(n) (((f32 *)&packet)[(n)])
#define PACKET_B(n) (((u8 *)&packet)[(n)])
u8 lbl_1_data_42118[28] = {
    0x83U, 0x7DU, 0x83U, 0x58U, 0x83U, 0x5EU, 0x81U, 0x5BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x73U, 0x20U, 0x00U, 0x81U, 0xA3U, 0x00U, 0x00U, 0x25U, 0x30U, 0x32U, 0x64U, 0x00U, 0x00U, 0x00U, 0x00U
};
u32 lbl_1_data_42194 = FZGX_BE32_WORD(0x819A0000U);
#undef PANEL_MAX
#undef PANEL_CLAMP
#undef PACKET_F
#undef PACKET_B
#undef PRINT_VALUE
extern const f32 lbl_1_rodata_861C, lbl_1_rodata_8638, lbl_1_rodata_863C, lbl_1_rodata_8818;
extern const f32 lbl_1_rodata_9178, lbl_1_rodata_917C, lbl_1_rodata_9180, lbl_1_rodata_9188, lbl_1_rodata_918C, lbl_1_rodata_9190;
extern const f32 lbl_1_rodata_85F0, lbl_1_rodata_8A30, lbl_1_rodata_9174, lbl_1_rodata_9184;
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
#define CLAMP(x) (f32)((x) < lbl_1_rodata_861C ? lbl_1_rodata_861C : (x) > lbl_1_rodata_863C ? lbl_1_rodata_863C : (x))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))
inline f32 max_f(f32 a, f32 b);
inline void inv_clamp(f32 *out, f32 x, f32 d);
inline f32 half_f(f32 h);
inline f32 clamp_f(f32 x);
inline void position_f(FontDrawPacket *p, f32 x, f32 y, f32 z);
#define position(p,x,y,z) position_f((p),(s16)(x),(s16)(y),(z))
void fn_1_14083C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 arg5, f32 arg6);
#undef position
#undef MAXF
#undef CLAMP
void fn_1_140EE8(u8 arg0, int arg1, int arg2);
typedef struct {
    u32 words[11];
} fn_1_14108C_Ids;
typedef struct {
    u32 unk0;      // 0x00
    f32 x;         // 0x04
    f32 y;         // 0x08
    f32 z;         // 0x0c
    f32 unk10;     // 0x10
    f32 unk14;     // 0x14
    u32 unk18[6];  // 0x18
    u32 unk30;     // 0x30
    u32 unk34[5];  // 0x34
    void *unk48[3];
    u32 unk54;
} fn_1_14108C_Packet;
void fn_1_14108C(s16 arg0, s32 arg1, s32 arg2);
void fn_1_141338(u8 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4);
inline f32 fn_1_141360_operand(f32 right, f32 left);
void fn_1_141360(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
void fn_1_141614(s16 arg0);
typedef struct {
    u32 w[3];
} Copy9214;
typedef struct {
    u32 w0;
    u32 w1;
    u16 h;
} Copy9220;
void fn_1_141754(s32 arg0, s32 arg1);
void fn_1_1418EC(u32 arg0, u32 arg1);
void fn_1_141A80(s16 arg0);
extern u8 fn_1_F8CF0(s32);
inline s32 fn_1_141C10_elapsed(const u32 *last);
typedef struct fn_1_141F94_Entry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} fn_1_141F94_Entry;
u8 fn_1_141F94(u8 arg0);
typedef struct fn_1_142004_Entry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} fn_1_142004_Entry;
int fn_1_142004(u8 arg0);
void fn_1_1420A4(void);

extern void fzgx_pool_sink(const void *, f32);
extern void fzgx_pool_sink_d(const void *, f64);
/* fzgx:begin fn_1_13FB24 */
int fn_1_13FB24(u32 arg0) {
    switch ((s16)arg0) {
    case 6:
        return 1;
    case 3:
        return 1;
    case 7:
        return 1;
    case 1:
        return 1;
    case 5:
        if (lbl_1_bss_8B3A0.unk_12C != 0) {
            break;
        }
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_13FB24 */
