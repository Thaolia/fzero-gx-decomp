/* PAL (GFZP01) code-only regional fragments of rel/main_rel/sprite.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
/* Compile settings (units.json): GC/2.5 with -fp_contract off. The flag is this TU's measured setting, not
 * per-function steering: with contraction on, fn_1_530C8 and fn_1_539CC fuse multiply-adds that retail does
 * not have (289 and 80 words off), and no function of the TU needs it on. font.c shows the same in five
 * functions (fn_1_492F0, fn_1_4A0D8, fn_1_4B6D4, fn_1_4B788, fn_1_4C16C). */
#include "types.h"
#include "dolphin/gx_wgpipe.h"
#include "dolphin/types.h"
#define lbl_1_bss_4C688 globals_h_lbl_1_bss_4C688
#include "rel/main_rel/globals.h"
#undef lbl_1_bss_4C688
#include "runtime/va_list.h"
#include "font.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/bitmap_resource.h"
#include "psvec_fill.h"
#include "rel/main_rel/ord_tbl_work.h"
typedef struct FontColor {
    u8 r, g, b, a;
} FontColor; /* fn_1_487EC */
#include "dolphin/gx/GXTexture.h"
/* fn_1_48D80 */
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
} ShapeParams; /* sprite object, .bss 4C688[64] */
typedef struct Sprite {
    s32 active;
    u8 unk_4;
    u16 unk_6;
    FontDrawPacket packet;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    f32 unk_6C;
    f32 unk_70;
    f32 unk_74;
    void (*update)(struct Sprite *);
    void (*draw)(struct Sprite *);
} Sprite; /* fn_1_4E220 */
typedef enum {
    GX_TF_I4 = 0x0,
    GX_TF_I8 = 0x1,
    GX_TF_IA4 = 0x2,
    GX_TF_IA8 = 0x3,
    GX_TF_RGB565 = 0x4,
    GX_TF_RGB5A3 = 0x5,
    GX_TF_RGBA8 = 0x6,
    GX_TF_CMPR = 0xE,
    GX_CTF_R4 = 0x0 | 0x20,
    GX_CTF_RA4 = 0x2 | 0x20,
    GX_CTF_RA8 = 0x3 | 0x20,
    GX_CTF_YUVA8 = 0x6 | 0x20,
    GX_CTF_A8 = 0x7 | 0x20,
    GX_CTF_R8 = 0x8 | 0x20,
    GX_CTF_G8 = 0x9 | 0x20,
    GX_CTF_B8 = 0xA | 0x20,
    GX_CTF_RG8 = 0xB | 0x20,
    GX_CTF_GB8 = 0xC | 0x20,
    GX_TF_Z8 = 0x1 | 0x10,
    GX_TF_Z16 = 0x3 | 0x10,
    GX_TF_Z24X8 = 0x6 | 0x10,
    GX_CTF_Z4 = 0x0 | 0x10 | 0x20,
    GX_CTF_Z8M = 0x9 | 0x10 | 0x20,
    GX_CTF_Z8L = 0xA | 0x10 | 0x20,
    GX_CTF_Z16L = 0xC | 0x10 | 0x20,
    GX_TF_A8 = GX_CTF_A8,
} GXTexFmt; /* fn_1_4E220 */
typedef enum {
    GX_CLAMP,
    GX_REPEAT,
    GX_MIRROR,
    GX_MAX_TEXWRAPMODE,
} GXTexWrapMode; /* fn_1_4E220 */
typedef struct {
    f32 m[12];
} Mtx; /* fn_1_4EDAC */
typedef struct DrawFields {
    u32 id;
    f32 x, y, depth;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 angle_z, angle_y;
    f32 alpha;
    u32 flags;
    f32 pivot;
    FontColor color, add_color;
    s32 format;
    u16 width, height;
    void *image;
    FontDrawPacket *texture;
    void (*callback)(FontDrawPacket *, Vec3 *);
} DrawFields; /* fn_1_50190 */
struct Pkt88 { u32 words[sizeof(FontDrawPacket) / 4]; }; /* fn_1_508C4 */
typedef struct fn_1_508C4_FontObject {
    u32 unk0;
    f32 start_x;
    f32 start_y;
    f32 pos_x;
    f32 scale_x;
    f32 scale_y;
    u8 data[sizeof(FontDrawPacket) - 0x18];
} fn_1_508C4_FontObject; /* fn_1_508C4 */
struct fn_1_50A90_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_519FC */
typedef struct {
    u8 pad0[0xc];
    f32 x;
    f32 y;
    u8 pad1[4];
    f32 z;
    f32 w;
} fn_1_51C74_FontData; /* fn_1_519FC */
struct fn_1_52250_Arg0 {
    u8 pad_0[0x48];
    void *pad_48[3];
    f32 unk_54;
}; /* fn_1_519FC */
struct fn_1_52250_Arg1 {
    f32 unk_0;
    u8 pad_4[0x8];
    f32 unk_C;
}; /* fn_1_5233C */
struct fn_1_5233C_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_5233C */
struct ShadowEntry { FontColor color; f32 x, y; }; /* fn_1_52718 */
typedef struct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 pad_C[0x4];
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x10];
    s16 unk_28;
} FontState_52718; /* fn_1_53B14 */
typedef struct {
    u32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[7];
    f32 unk2C;
    s32 unk30;
    s32 unk34;
    u32 unk38;
    s32 unk3C[3];
    void *unk48[3];
    s32 unk54;
} Fn53B14Params; /* fn_1_53BD8 */
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[7];
    f32 unk2C;
    s32 unk30;
    s32 unk34;
    u32 unk38;
    s32 unk3C[3];
    void *unk48[3];
    s32 unk54;
} Fn53BD8Params; /* fn_1_53C9C */
typedef struct Pk {
    s32 a;
    f32 x, y, z;
    s32 pad1[7];
    f32 al;
    s32 b;
    s32 pad2;
    s32 col;
    s32 pad3[3];
    void *pad48[3];
    s32 pad54;
} Pk; /* fn_1_53E40 */
typedef struct {
	u32 field_0;
	f32 field_4;
	f32 field_8;
	f32 field_c;
	u8 pad_10[0x1c];
	f32 field_2c;
	u32 field_30;
	u8 pad_34[4];
	u32 field_38;
	u8 pad_3c[0xc];
	void *pad_48[3];
	u8 pad_54[4];
} Record; /* fn_1_53FE4 */
typedef struct {
    u32 p;
    u8 pad[0xC];
    f32 f10, f14, f18, f1c, f20, f24;
} Fn53Obj;
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSReport(const char *, ...);
extern u32 __cvt_fp2unsigned(f64);
extern int fn_1_159588(int arg);
extern s32 fn_1_3F164(void);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern s32 fn_1_486F8(u32);
extern u16 fn_1_A5D88(void);
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_A6F1C(void);
extern f32 fn_1_A6FE8(void);
extern void fn_1_A71CC(void);
extern void fn_1_A722C(void);
extern void *fn_80008BA8(void *, const void *, u32);
extern void fn_8003462C(u32, u32, u32);
extern void fn_800371F8(u32, FontColor);
extern void fn_80038F10(f32* out);
extern void fn_800720B0(int);
extern void fn_8007245C(u32 value);
extern void fn_800724C8(void);
extern void fn_80072558(void);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_800729B0(s32, s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80073678(u32);
extern void fn_80073778(void *, s32);
extern void fn_800737E4(void *, s32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern u32 fn_80074188(u32, u32, u32, u32);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_80074918(u8, s32, u8);
extern int fn_8008077C(char *buf, const char *format, __va_list args);
extern f32 lbl_8006D188(s16);
extern void lbl_8006D758(void);
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DD7C(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E1B0(Vec3 *, Vec3 *);
extern u32 lbl_801A66A0;
extern u32 lbl_801A66B4;
extern OrdTblWork *lbl_801A66CC; /* The 2D draw state of the AV system (dol/av/avsystem.c); only the members this TU touches. */
typedef struct SpriteAvState {
    u8 unk_0[0x98];
    Vec3 origin[4];           /* the four sprite corners fn_1_4EDAC fills and fn_1_492F0 adjusts */
    f32 projection[4][4];
    u8 unk_108[0x197 - 0x108];
    u8 perspective;
} SpriteAvState;
extern SpriteAvState *lbl_801A6D00;
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
void fn_1_48D80(FontDrawPacket *packet);
void fn_1_492F0(ShapeParams *arg, f32 out[4][3]);
void fn_1_4954C(f32 value);
void fn_1_4955C(f32 value1, f32 value2);
void fn_1_495C8(u8 value);
void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49738(void (*value)(void *, void *));
f32 fn_1_4B068(const char *text);
f32 fn_1_4B090(const char *text);
f32 *fn_1_4DCD0(void);
f32 *fn_1_4DCE0(void);
f32 *fn_1_4DCF0(void);
f32 *fn_1_4DD00(void);
f32 *fn_1_4DD10(void);
s16 *fn_1_4DD20(void);
f32 *fn_1_4DD30(void);
u8 *fn_1_4DD40(void);
u8 *fn_1_4DD50(void);
u8 *fn_1_4DD60(void);
u8 *fn_1_4DD70(void);
u8 *fn_1_4DD80(void);
u8 *fn_1_4DD90(void);
u16 *fn_1_4DDA0(void);
u32 *fn_1_4DDB0(void);
void fn_1_4DDC0(void);
Sprite *fn_1_4DE04(void);
void fn_1_4DE44(void);
void fn_1_4DEC0(void);
Sprite *fn_1_4DF60(void);
void fn_1_4E060(void);
int fn_1_4E0A4(u16 *left, u16 *right);
void fn_1_4E0F4(void);
void fn_1_4E220(FontDrawPacket *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void fn_1_4E500(void);
void fn_1_4E638(s32 arg);
void fn_1_4E6F4(void);
s32 fn_1_4E724(FontDrawPacket *arg);
s32 fn_1_4E92C(const FontDrawPacket *src, u32 format, s16 width, s16 height, void *pixels);
s32 fn_1_4EB74(const FontDrawPacket *self);
s32 fn_1_4EC74(const FontDrawPacket *packet);
void fn_1_4F724(void);
s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
void fn_1_4FD64(void);
void fn_1_50164(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void fn_1_508C4(fn_1_508C4_FontObject *obj, f32 dx, f32 dy);
void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
void fn_1_51914(const FontDrawPacket *src);
void fn_1_51990(FontDrawPacket *packet);
f32 fn_1_519AC(u32 format);
f32 fn_1_519FC(f32 x);
f32 fn_1_51AC0(f32 y);
f32 fn_1_51B84(f32 w);
f32 fn_1_51BFC(f32 h);
void fn_1_51C74(fn_1_51C74_FontData *obj);
void fn_1_51E60(FontDrawPacket *src);
void fn_1_52070(u32 value);
void fn_1_52088(void);
void fn_1_520A0(void);
void fn_1_520CC(void);
f32 fn_1_520F8(s32 value);
f32 fn_1_521B8(s32 value);
void fn_1_52250(struct fn_1_52250_Arg0 *arg0, struct fn_1_52250_Arg1 *arg1);
void fn_1_52270(const FontDrawPacket *packet);
void fn_1_5233C(void *arg0, void *arg1);
void fn_1_52690(const FontDrawPacket *packet);
void fn_1_52718(const FontDrawPacket *packet);
void fn_1_527B4(void);
void fn_1_52968(s32 x, s32 y, f32 depth, const char *format, ...);
void fn_1_52B68(void *arg0, void *arg1);
void fn_1_52B8C(void *arg0, void *arg1);
void fn_1_52BB0(void *arg0, void *arg1);
void fn_1_52BD4(void *arg0, void *arg1);
void fn_1_52BF8(void *arg0, void *arg1, s16 arg2);
void fn_1_530C8(void * arg0);
void fn_1_535A0(FontColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);
void fn_1_53830(u32 period, f32 x, u8 val, volatile u8 *a, volatile u8 *b); /* volatile: carried device, see the definition */
FontColor fn_1_539CC(const FontColor *a, const FontColor *b, f32 t);
void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_1_53C9C(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t);
void fn_1_53E40(u8 *color, const char *name, f32 x, f32 y, f32 z, f32 w, f32 h);
void fn_1_53FE4(Fn53Obj *arg, u8 idx);
char *fn_1_5415C(u32 number, s32 column);
char *fn_1_5417C(u32 number);
char *fn_1_541A8(u32 number, s32 column);
void fn_1_54278(s32 arg0, s32 arg1);
void fn_1_5428C(f32 value);
s32 fn_1_54298(void);
s32 fn_1_542A8(void);
f32 fn_1_542B8(void); /* TU B (sprite.c) .bss */
extern FontDrawPacket *lbl_1_bss_4C678;
extern s32 lbl_1_bss_4C67C;
extern s32 lbl_1_bss_4C680;
extern s32 lbl_1_bss_4C684;
extern Sprite lbl_1_bss_4C688[64];
extern GXTexObj lbl_1_bss_4E688;
extern s32 lbl_1_bss_4E6A8;
extern s32 lbl_1_bss_4E6AC;
extern GXTexObj lbl_1_bss_4E6B0;
extern s16 lbl_1_bss_646D4;
extern s16 lbl_1_bss_646D6;
extern s16 lbl_1_bss_646D8;
extern s16 lbl_1_bss_646DA;
extern s16 lbl_1_bss_646DC;
extern s16 lbl_1_bss_646DE;
extern s32 lbl_1_bss_646E0;
extern s32 lbl_1_bss_646E4;
extern GXTexObj lbl_1_bss_646E8;
extern FontDrawPacket *lbl_1_data_1C504; /* TU B .rodata: the default sprite packet */
extern const FontDrawPacket lbl_1_rodata_26F8;

f32 *fn_1_4DCD0(void);
f32 *fn_1_4DCE0(void);
f32 *fn_1_4DCF0(void);
f32 *fn_1_4DD00(void);
f32 *fn_1_4DD10(void);
s16 *fn_1_4DD20(void);
f32 *fn_1_4DD30(void);
u8 *fn_1_4DD40(void);
u8 *fn_1_4DD50(void);
u8 *fn_1_4DD60(void);
u8 *fn_1_4DD70(void);
u8 *fn_1_4DD80(void);
u8 *fn_1_4DD90(void);
u16 *fn_1_4DDA0(void);
u32 *fn_1_4DDB0(void);
void fn_1_4DDC0(void);
Sprite *fn_1_4DE04(void);
void fn_1_4DE44(void);
void fn_1_4DEC0(void);
Sprite *fn_1_4DF60(void);
void fn_1_4E060(void);
int fn_1_4E0A4(u16 *left, u16 *right);
void fn_1_4E0F4(void);
void fn_1_4E220(FontDrawPacket *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void fn_1_4E500(void);
void fn_1_4E638(s32 arg);
void fn_1_4E6F4(void);
s32 fn_1_4E724(FontDrawPacket *arg);
s32 fn_1_4E92C(const FontDrawPacket *src, u32 format, s16 width, s16 height, void *pixels);
s32 fn_1_4EB74(const FontDrawPacket *self);
s32 fn_1_4EC74(const FontDrawPacket *packet);
inline void draw_vertex(Vec3 *v, f32 u, f32 t);
inline u32 draw_perspective(FontDrawPacket *packet);
inline u8 draw_min255(s32 value);
void fn_1_4EDAC(FontDrawPacket *arg0, f32 arg1, f32 arg2);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern FontDrawPacket lbl_1_bss_4E6D0[0x600];      /* PAL retail .bss 0x44408 is 0x21000 bytes = 0x600 packets of 0x58 (USA 0x400) */
#else
extern FontDrawPacket lbl_1_bss_4E6D0[0x400];
#endif
extern u32 lbl_1_data_1C500;
extern FontDrawPacket *lbl_1_data_1C504;
extern f32 lbl_1_data_1C508;
extern u16 lbl_1_bss_646D0;
extern u16 lbl_1_bss_646D2;
void SprBufChg(void);
void fn_1_4F724(void);
int fn_1_4F734(FontDrawPacket *input);
s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
void fn_1_4FD64(void);
void fn_1_50164(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
#define MIN(a, b) ((a) < (b) ? (a) : (b))
void fn_1_508C4(fn_1_508C4_FontObject *obj, f32 dx, f32 dy);
#define PF(o) (*(f32 *)((u8 *)&packet + (o)))
#define FLAGS (*(u32 *)((u8 *)&packet + 48))
#define COPY() (packet = *(struct fn_1_50A90_Copy88 *)arg0)
#define SETUP(a,b,c,d) fn_1_51678((void *)((FontDrawPacket *)&packet), *(u32 *)arg0, (s16)(a), (s16)(b), (s16)(c), (s16)(d))
#define DRAW() fn_1_4F734((FontDrawPacket *)&packet)
void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
inline int in_range(int value, int lower, int upper);
void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
void fn_1_51678(FontDrawPacket *p, u32 image, s16 x, s16 y, s16 width, s16 height);
void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
#undef PF
#undef FLAGS
#undef COPY
#undef SETUP
#undef DRAW
void fn_1_51914(const FontDrawPacket *src);
void fn_1_51990(FontDrawPacket *packet);
f32 fn_1_519AC(u32 format); /* ordinal suffixes: rows 1st, 2nd, 3rd, nth; one column per language */
extern char *font_ordinal_suffix[4][6];
f32 fn_1_519FC(f32 x);
f32 fn_1_51AC0(f32 y);
f32 fn_1_51B84(f32 w);
f32 fn_1_51BFC(f32 h);
void fn_1_51C74(fn_1_51C74_FontData *obj);
void fn_1_51E60(FontDrawPacket *src);
void fn_1_52070(u32 value);
void fn_1_52088(void);
void fn_1_520A0(void);
void fn_1_520CC(void);
f32 fn_1_520F8(s32 value);
f32 fn_1_521B8(s32 value);
void fn_1_52250(struct fn_1_52250_Arg0 *arg0, struct fn_1_52250_Arg1 *arg1);
void fn_1_52270(const FontDrawPacket *packet);
inline void pos(f32 x, f32 y, f32 z);
inline void xy(f32 x, f32 y);
#define VERT(X,Y,U,V) pos((X),(Y),z); GX_FIFO_LITERAL_F32((U)); GX_FIFO_LITERAL_F32((V))
void fn_1_5233C(void *arg0, void *arg1);
void fn_1_52690(const FontDrawPacket *packet);
#undef VERT
void fn_1_52718(const FontDrawPacket *packet);
void fn_1_527B4(void);
void fn_1_52968(s32 x, s32 y, f32 depth, const char *format, ...);
void fn_1_52B68(void *arg0, void *arg1);
void fn_1_52B8C(void *arg0, void *arg1);
void fn_1_52BB0(void *arg0, void *arg1);
void fn_1_52BD4(void *arg0, void *arg1);
void fn_1_52BF8(void *arg0, void *arg1, s16 arg2);
void fn_1_530C8(void *arg0);
#define FN_1_535A0_COLOR(packet) (*(FontColor *)(packet).color)
void fn_1_535A0(FontColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);
#undef FN_1_535A0_COLOR
void fn_1_53830(u32 period, f32 x, u8 val, volatile u8 *a, volatile u8 *b); /* volatile: prototype of a function the USA TU defines */
f32 sprite_scale_80_60(f32 x);
FontColor fn_1_539CC(const FontColor *a, const FontColor *b, f32 t);
void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_1_53C9C(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t);
void fn_1_53E40(u8 *color, const char *name, f32 x, f32 y, f32 z, f32 w, f32 h);
void fn_1_53FE4(Fn53Obj *arg, u8 idx);
char *fn_1_5415C(u32 number, s32 column);
char *fn_1_5417C(u32 number);
char *fn_1_541A8(u32 number, s32 column);
void fn_1_54278(s32 arg0, s32 arg1);
void fn_1_5428C(f32 value);
s32 fn_1_54298(void);
s32 fn_1_542A8(void);
f32 fn_1_542B8(void);
#undef MIN

/* fzgx:begin fn_1_4DCD0 */
f32 *fn_1_4DCD0(void) {
    return &lbl_1_bss_4C688[0].packet.x;
}
/* fzgx:end fn_1_4DCD0 */

/* fzgx:begin fn_1_4DCE0 */
f32 *fn_1_4DCE0(void) {
    return &lbl_1_bss_4C688[0].packet.y;
}
/* fzgx:end fn_1_4DCE0 */

/* fzgx:begin fn_1_4DCF0 */
f32 *fn_1_4DCF0(void) {
    return &lbl_1_bss_4C688[0].packet.z;
}
/* fzgx:end fn_1_4DCF0 */

/* fzgx:begin fn_1_4DD00 */
f32 *fn_1_4DD00(void) {
    return &lbl_1_bss_4C688[0].packet.scale_x;
}
/* fzgx:end fn_1_4DD00 */

/* fzgx:begin fn_1_4DD10 */
f32 *fn_1_4DD10(void) {
    return &lbl_1_bss_4C688[0].packet.scale_y;
}
/* fzgx:end fn_1_4DD10 */

/* fzgx:begin fn_1_4DD20 */
s16 *fn_1_4DD20(void) {
    return &lbl_1_bss_4C688[0].packet.rotation_z;
}
/* fzgx:end fn_1_4DD20 */

/* fzgx:begin fn_1_4DD30 */
f32 *fn_1_4DD30(void) {
    return &lbl_1_bss_4C688[0].packet.alpha;
}
/* fzgx:end fn_1_4DD30 */

/* fzgx:begin fn_1_4DD40 */
u8 *fn_1_4DD40(void) {
    return &lbl_1_bss_4C688[0].packet.color[0];
}
/* fzgx:end fn_1_4DD40 */

/* fzgx:begin fn_1_4DD50 */
u8 *fn_1_4DD50(void) {
    return &lbl_1_bss_4C688[0].packet.color[1];
}
/* fzgx:end fn_1_4DD50 */

/* fzgx:begin fn_1_4DD60 */
u8 *fn_1_4DD60(void) {
    return &lbl_1_bss_4C688[0].packet.color[2];
}
/* fzgx:end fn_1_4DD60 */

/* fzgx:begin fn_1_4DD70 */
u8 *fn_1_4DD70(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[0];
}
/* fzgx:end fn_1_4DD70 */

/* fzgx:begin fn_1_4DD80 */
u8 *fn_1_4DD80(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[1];
}
/* fzgx:end fn_1_4DD80 */

/* fzgx:begin fn_1_4DD90 */
u8 *fn_1_4DD90(void) {
    return &lbl_1_bss_4C688[0].packet.color_add[2];
}
/* fzgx:end fn_1_4DD90 */

/* fzgx:begin fn_1_4DDA0 */
u16 *fn_1_4DDA0(void) {
    return &lbl_1_bss_4C688[0].unk_6;
}
/* fzgx:end fn_1_4DDA0 */

/* fzgx:begin fn_1_4DDB0 */
u32 *fn_1_4DDB0(void) {
    return &lbl_1_bss_4C688[0].unk_60;
}
/* fzgx:end fn_1_4DDB0 */

/* fzgx:begin fn_1_4DDC0 */
void fn_1_4DDC0(void) {
    Sprite *sprite = lbl_1_bss_4C688;
    s32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
}
/* fzgx:end fn_1_4DDC0 */

/* fzgx:begin fn_1_4DE04 */
Sprite *fn_1_4DE04(void) {
    Sprite *sprite = lbl_1_bss_4C688;
    s32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
    return sprite;
}
/* fzgx:end fn_1_4DE04 */

/* fzgx:begin fn_1_4DE44 */
void fn_1_4DE44(void) {
    int i;
    Sprite *sprite;

    if (fn_1_3F164() == 0) {
        sprite = lbl_1_bss_4C688;
        for (i = 0; i < 64; i++, sprite++) {
            if (sprite->active != 0 && sprite->update != NULL) {
                sprite->update(sprite);
            }
        }
    }
}
/* fzgx:end fn_1_4DE44 */

/* fzgx:begin fn_1_4DEC0 */
void fn_1_4DEC0(void) {
    FontDrawPacket packet;
    void (*draw)(Sprite *);
    s32 i;
    Sprite *sprite;

    i = 0;
    sprite = lbl_1_bss_4C688;
    do {
        if (sprite->active != 0) {
            draw = sprite->draw;
            if (draw == NULL) {
                packet = sprite->packet;
                fn_1_4F734(&packet);
            } else {
                draw(sprite);
            }
        }
        i += 1;
        sprite++;
    } while (i < 64);
}
/* fzgx:end fn_1_4DEC0 */

/* fzgx:begin fn_1_4DF60 */
Sprite *fn_1_4DF60(void) {
    int i;
    Sprite *sprite;

    sprite = lbl_1_bss_4C688;
    for (i = 0; i < 64; i++, sprite++) {
        if (sprite->active == 0) {
            break;
        }
    }

    if (sprite->active != 0) {
        return NULL;
    }

    sprite->active = 1;
    sprite->packet = lbl_1_rodata_26F8;
    sprite->unk_6 = 0;
    sprite->unk_68 = 0;
    sprite->unk_64 = 0;
    sprite->unk_60 = 0;
    sprite->unk_74 = 0.0f;
    sprite->unk_70 = 0.0f;
    sprite->unk_6C = 0.0f;
    sprite->draw = NULL;
    sprite->update = NULL;
    sprite->unk_4 = 0;
    return sprite;
}
/* fzgx:end fn_1_4DF60 */

/* fzgx:begin fn_1_4E060 */
void fn_1_4E060(void) {
    Sprite *sprite = lbl_1_bss_4C688;
    u32 i;

    for (i = 0; i < 64; i++, sprite++) {
        sprite->active = 0;
    }
}
/* fzgx:end fn_1_4E060 */

/* fzgx:begin fn_1_4E0A4 */
int fn_1_4E0A4(u16 *left, u16 *right) {
    u16 left_index;
    FontDrawPacket *packets;
    u16 right_index;
    f32 left_value;
    f32 right_value;

    left_index = *left;
    packets = lbl_1_data_1C504;
    right_index = *right;

    left_value = packets[left_index].z;
    right_value = packets[right_index].z;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value == right_value) {
        return 0;
    }
    return 1;
}
/* fzgx:end fn_1_4E0A4 */

/* fzgx:begin fn_1_4E0F4 */
void fn_1_4E0F4(void) {
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 0x3c, 0, 0x7d);
    fn_800734A8(0, 0, 0, 0xff);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 0xf, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_800720B0(0);
    fn_80072864(2);
}
/* fzgx:end fn_1_4E0F4 */

/* fzgx:begin fn_1_4E220 */
void fn_1_4E220(FontDrawPacket *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    Mtx mtx;
    u32 v1;
    s32 v2;
    u32 image;
    BitmapImages *images;
    u32 v7;
    f32 size;
    f32 width;
    f32 height;

    lbl_8006D7F4(arg0->x, arg0->y, 0.0f);
    lbl_8006E15C(arg0->scale_x, arg0->scale_y, 1.0f);
    if (arg0->rotation_z != 0) {
        mathutil_mtxA_rotate_z(arg0->rotation_z);
    }
    lbl_8006DD7C();
    lbl_8006DB74(&mtx);
    v1 = arg2 & 0xFF;
    v2 = arg4 & 0xFF;
    fn_800745A4(v1, 1, 4, v2, 0, 125);
    GXLoadTexMtxImm((const f32 (*)[4])&mtx, v2, 1);
    if (arg0->flags & 0x800000) {
        size = fn_1_519AC(arg0->format);
        width = arg0->width;
        height = arg0->height;
        size = width * size;
        size = height * size;
        DCFlushRange(arg0->pixels, __cvt_fp2unsigned(size));
        {
            u32 w = arg0->width, h = arg0->height;
            GXInitTexObj(&lbl_1_bss_4E688, arg0->pixels, w, h, (GXTexFmt)arg0->format, GX_CLAMP, GX_CLAMP, 0);
        }
        fn_80073778(&lbl_1_bss_4E688, arg3 & 0xFF);
    } else {
        image = arg0->image;
        images = lbl_1_data_FCD4[(image >> 8) & 0xFFFF].images;
        if (!(0.0f != arg0->scale_x && 0.0f != arg0->scale_y && images != 0)) {
            return;
        } else {
            fn_80073778(images->textures[image & 0xFF], arg3 & 0xFF);
        }
    }
    v7 = arg1 & 0xFF;
    fn_80073C6C(v7);
    fn_800734A8(v7, v1, arg3 & 0xFF, 255);
    if ((GXTexFmt)arg0->format == GX_TF_I4 || (GXTexFmt)arg0->format == GX_TF_I8) {
        fn_80072C24(v7, 15, 15, 15, 0);
        fn_80072D64(v7, 0, 0, 0, 1, 0);
        fn_80072CC4(v7, 7, 0, 4, 7);
        fn_80072E20(v7, 0, 0, 0, 1, 0);
    } else {
        fn_800729B0(2, 0, 0, 0, 0);
        fn_80072AB0(v7, 0, 2);
        fn_80072C24(v7, 8, 15, 0, 15);
        fn_80072D64(v7, 8, 0, 0, 1, 0);
        fn_80072CC4(v7, 4, 7, 0, 7);
        fn_80072E20(v7, 14, 0, 0, 1, 0);
    }
}
/* fzgx:end fn_1_4E220 */

/* fzgx:begin fn_1_4E500 */
void fn_1_4E500(void) {
    fn_1_A71CC();
    fn_1_4E0F4();
    lbl_8006D758();
    fn_80072558();
}
/* fzgx:end fn_1_4E500 */

/* fzgx:begin fn_1_4E6F4 */
void fn_1_4E6F4(void) {
    fn_1_A722C();
    fn_80074918(1, 3, 1);
}
/* fzgx:end fn_1_4E6F4 */

/* fzgx:begin fn_1_4EB74 */
s32 fn_1_4EB74(const FontDrawPacket *self) {
    u32 index;
    BitmapImageInfo *info;
    f32 x;
    f32 y;

    if (self->flags & 0x02000000) {
        return 0;
    }

    fn_1_159588(self->image);

    index = (self->image >> 8) & 0xffff;
    if (lbl_1_data_FCD4[index].loaded == 0) {
        return 0;
    }

    info = &lbl_1_data_FCD4[index].images->info[self->image & 0xff];
    x = info->width;
    y = info->height;
    fn_80073778((void *)(lbl_1_data_FCD4[index].images->textures[self->image & 0xff]), 0);
    fn_1_4EDAC((FontDrawPacket *)self, x, y);
    return 1;
}
/* fzgx:end fn_1_4EB74 */

/* fzgx:begin fn_1_508C4 */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
void fn_1_508C4(fn_1_508C4_FontObject *obj, f32 dx, f32 dy) {
    fn_1_508C4_FontObject work;
    s32 x;
    s32 y;
    s32 x_start;
    s32 x_end;
    s32 y_end;
    s32 width;
    s32 height;
    s32 y_start;

    x_start = obj->start_x;
    x_end = (obj->start_x + dx);
    y_start = obj->start_y;
    y_end = (obj->start_y + dy);

    width = (obj->scale_x * fn_1_48690(obj->unk0));
    height = (obj->scale_y * fn_1_486C4(obj->unk0));

    for (y = y_start; y < y_end; y += height) {
        for (x = x_start; x < x_end; x += width) {
            s32 h;
            s32 w;

            work = *obj;
            h = MIN(y_end - y, height);
            w = MIN(x_end - x, width);
            fn_1_51678((void *)((FontDrawPacket *)&work), obj->unk0, 0, 0, w, h);
            work.start_x = x;
            work.start_y = y;
            fn_1_4F734((FontDrawPacket *)&work);
        }
    }
}
/* fzgx:end fn_1_508C4 */

/* fzgx:begin fn_1_51678 */
void fn_1_51678(FontDrawPacket *p, u32 image, s16 x, s16 y, s16 width, s16 height) {
    f32 inv_height, inv_width;
    s32 texture_height, texture_width;
    p->image = image;
    texture_height = (s16)fn_1_486C4(image);
    texture_width = (s16)fn_1_48690(image);
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    {
        f32 v, u, sy, sx;
        sx = width * inv_width;
        sy = height * inv_height;
        u = x * inv_width;
        v = y * inv_height;
        p->scale_x *= sx;
        p->scale_y *= sy;
        p->u0 = u;
        p->v0 = v;
    }
    p->u1 = inv_width * (x + width);
    p->v1 = inv_height * (y + height);
}
/* fzgx:end fn_1_51678 */

/* fzgx:begin fn_1_517EC */
void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height) { f32 inv_height, inv_width;
    inv_width = 1.0f / texture_width;
    inv_height = 1.0f / texture_height;
    p->scale_x *= width * inv_width;
    p->scale_y *= height * inv_height;
    p->u0 = x * inv_width;
    p->v0 = y * inv_height;
    p->u1 = inv_width * (x + width);
    p->v1 = inv_height * (y + height);
}
#undef PF
#undef FLAGS
#undef COPY
#undef SETUP
#undef DRAW
/* fzgx:end fn_1_517EC */

/* fzgx:begin fn_1_51914 */
void fn_1_51914(const FontDrawPacket *src) {
    FontDrawPacket packet = *src;

    lbl_1_bss_4C678 = &lbl_1_data_1C504[lbl_1_bss_646D2];
    packet.flags |= 0x2000000;
    fn_1_4F734(&packet);
}
/* fzgx:end fn_1_51914 */

/* fzgx:begin fn_1_52690 */
void fn_1_52690(const FontDrawPacket *packet) {
    u32 width = packet->width, height = packet->height;

    GXInitTexObj(&lbl_1_bss_646E8, packet->pixels, width, height, packet->format, 0, 0, 0);
    GXInitTexObjLOD(&lbl_1_bss_646E8, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_80073778(&lbl_1_bss_646E8, 0);
}
#undef VERT
/* fzgx:end fn_1_52690 */

/* fzgx:begin fn_1_52718 */
void fn_1_52718(const FontDrawPacket *packet) {
    FontColor color;

    color.r = packet->color[0];
    color.g = packet->color[1];
    color.b = packet->color[2];
    color.a = 255.0f * packet->alpha;
    fn_800371F8(1, color);
    fn_800371F8(2, *(FontColor *)packet->color_add);
    fn_800728A8(1, 1, 1, 0);
}
/* fzgx:end fn_1_52718 */

/* fzgx:begin fn_1_527B4 */
void fn_1_527B4(void) {
    u8 scratch[0x30];
    FontState_52718 *state;
    BitmapResource *entry;
    BitmapImages *obj;
    u32 value;
    u32 index;

    state = (FontState_52718 *)lbl_1_bss_4C678;
    if (state != 0) {
        fn_80074918(1, 3, 1);
        lbl_8006D7F4(state->unk_4, state->unk_8, 0.0f);
        lbl_8006E15C(state->unk_10, state->unk_14, 1.0f);
        mathutil_mtxA_rotate_z(state->unk_28);
        lbl_8006DD7C();
        lbl_8006DB74((void *)&scratch[0]);
        fn_800745A4(1, 1, 4, 0x21, 0, 0x7d);
        GXLoadTexMtxImm((const f32 (*)[4])scratch, 0x21, 1);
        value = state->unk_0;
        index = (value >> 8) & 0xffff;
        entry = lbl_1_data_FCD4;
        entry += index;
        obj = entry->images;
        if (0.0f == state->unk_10 ||
            0.0f == state->unk_14 ||
            obj == 0) {
            return;
        }
        fn_80073778((void *)(((u8 *)obj->textures + ((value & 0xff) << 5))), 1);
    }
    fn_80074660(2);
    fn_80073678(2);
    fn_80073C6C(1);
    fn_800734A8(1, 1, 1, 0xff);
    fn_80072C24(0, 0xf, 0xf, 0xf, 0xf);
    fn_80072C24(1, 4, 0xc, 8, 0xf);
    fn_80072D64(1, 0, 0, 0, 1, 0);
    fn_80072CC4(1, 7, 7, 7, 0);
    fn_80072E20(1, 0, 0, 0, 1, 0);
}
/* fzgx:end fn_1_527B4 */

/* fzgx:begin fn_1_52B68 */
void fn_1_52B68(void *arg0, void *arg1) {
    fn_1_52BF8(arg0, arg1, 0);
}
/* fzgx:end fn_1_52B68 */

/* fzgx:begin fn_1_52B8C */
void fn_1_52B8C(void *arg0, void *arg1) {
    fn_1_52BF8(arg0, arg1, 0x1000);
}
/* fzgx:end fn_1_52B8C */

/* fzgx:begin fn_1_52BB0 */
void fn_1_52BB0(void *arg0, void *arg1) {
    fn_1_52BF8(arg0, arg1, 0x2000);
}
/* fzgx:end fn_1_52BB0 */

/* fzgx:begin fn_1_52BD4 */
void fn_1_52BD4(void *arg0, void *arg1) {
    fn_1_52BF8(arg0, arg1, 0x3000);
}
/* fzgx:end fn_1_52BD4 */

/* fzgx:begin fn_1_52BF8 */
void fn_1_52BF8(void *arg0, void *arg1, s16 arg2) {
    s16 s = arg2;
    s32 t1;
    s32 t2;

    (void)arg1;
    lbl_8006D758();
    t1 = s + 0x4000;
    (*(f32 *)(((uptr)lbl_801A6D00) + 12)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t1));
    (*(f32 *)(((uptr)lbl_801A6D00) + 28)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(arg2));
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, (0x1EU), (1U));
    t2 = s + 0x8000;
    (*(f32 *)(((uptr)lbl_801A6D00) + 12)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t2));
    (*(f32 *)(((uptr)lbl_801A6D00) + 28)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t1));
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, (0x21U), (1U));
    t1 = s + 0xC000;
    (*(f32 *)(((uptr)lbl_801A6D00) + 12)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t1));
    (*(f32 *)(((uptr)lbl_801A6D00) + 28)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t2));
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, (0x24U), (1U));
    (*(f32 *)(((uptr)lbl_801A6D00) + 12)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188((s + 0x10000)));
    (*(f32 *)(((uptr)lbl_801A6D00) + 28)) = ((*(f32 *)&((FontDrawPacket *)(arg0))->unk_54) * lbl_8006D188(t1));
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, (0x27U), (1U));
    fn_8007245C((0x2200U));
    fn_80073678((5U));
    fn_80074660((4U));
    fn_800745A4((0U), (1), (4), (0x1EU), (0U), (0x7DU));
    fn_800745A4((1U), (1), (4), (0x21U), (0U), (0x7DU));
    fn_800745A4((2U), (1), (4), (0x24U), (0U), (0x7DU));
    fn_800745A4((3U), (1), (4), (0x27U), (0U), (0x7DU));
    fn_80073C6C((0));
    fn_80073C6C((1));
    fn_80073C6C((2));
    fn_80073C6C((3));
    fn_80073C6C((4));
    fn_800734A8((0U), (0U), (0U), (0xFFU));
    fn_800734A8((1U), (1U), (0U), (0xFFU));
    fn_800734A8((2U), (2U), (0U), (0xFFU));
    fn_800734A8((3U), (3U), (0U), (0xFFU));
    fn_800734A8((4U), (0xFFU), (0xFFU), (0xFFU));
    fn_80072C24((0), (0xF), (0xF), (0xF), (8));
    fn_80072D64((0U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((0U), (7U), (7U), (7U), (4U));
    fn_80072E20((0), (0), (0), (0), (1U), (0));
    fn_80072C24((1), (0xF), (8), (0xC), (0));
    fn_80072D64((1U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((1U), (4U), (7U), (7U), (0U));
    fn_80072E20((1), (0), (0), (0), (1U), (0));
    fn_80072C24((2), (0xF), (8), (0xC), (0));
    fn_80072D64((2U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((2U), (4U), (7U), (7U), (0U));
    fn_80072E20((2), (0), (0), (0), (1U), (0));
    fn_80072C24((3), (0xF), (8), (0xC), (0));
    fn_80072D64((3U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((3U), (4U), (7U), (7U), (0U));
    fn_80072E20((3), (0), (0), (0), (1U), (0));
    fn_80072C24((4), (0xF), (2), (0), (4));
    fn_80072D64((4U), (0U), (0U), (0U), (1U), (0U));
    fn_80072CC4((4U), (7U), (1U), (0U), (2U));
    fn_80072E20((4), (0), (0), (0), (1U), (0));
    fn_80074918((1U), (3), (1U));
}
/* fzgx:end fn_1_52BF8 */

/* fzgx:begin fn_1_530C8 */
void fn_1_530C8(void *arg0) {
    lbl_8006D758();
    *(f32 *)((u8 *)lbl_801A6D00 + 12) = *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-6144);
    *(f32 *)((u8 *)lbl_801A6D00 + 28) = 0.125f + *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-22528);
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, 30, 1);
    *(f32 *)((u8 *)lbl_801A6D00 + 12) = *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-2048);
    *(f32 *)((u8 *)lbl_801A6D00 + 28) = 0.125f + *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-18432);
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, 33, 1);
    *(f32 *)((u8 *)lbl_801A6D00 + 12) = *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(2048);
    *(f32 *)((u8 *)lbl_801A6D00 + 28) = 0.125f + *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-14336);
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, 36, 1);
    *(f32 *)((u8 *)lbl_801A6D00 + 12) = *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(6144);
    *(f32 *)((u8 *)lbl_801A6D00 + 28) = 0.125f + *(f32 *)&((FontDrawPacket *)arg0)->unk_54 * lbl_8006D188(-10240);
    GXLoadTexMtxImm((const f32 (*)[4])lbl_801A6D00, 39, 1);
    fn_8007245C(8704);
    fn_80073678(5);
    fn_80074660(4);
    fn_800745A4(0, 1, 4, 30, 0, 125);
    fn_800745A4(1, 1, 4, 33, 0, 125);
    fn_800745A4(2, 1, 4, 36, 0, 125);
    fn_800745A4(3, 1, 4, 39, 0, 125);
    fn_80073C6C(0);
    fn_80073C6C(1);
    fn_80073C6C(2);
    fn_80073C6C(3);
    fn_80073C6C(4);
    fn_800734A8(0, 0, 0, 255);
    fn_800734A8(1, 1, 0, 255);
    fn_800734A8(2, 2, 0, 255);
    fn_800734A8(3, 3, 0, 255);
    fn_800734A8(4, 255, 255, 255);
    fn_80072C24(0, 15, 15, 15, 8);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 4);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80072C24(1, 15, 8, 12, 0);
    fn_80072D64(1, 0, 0, 0, 1, 0);
    fn_80072CC4(1, 4, 7, 7, 0);
    fn_80072E20(1, 0, 0, 0, 1, 0);
    fn_80072C24(2, 15, 8, 12, 0);
    fn_80072D64(2, 0, 0, 0, 1, 0);
    fn_80072CC4(2, 4, 7, 7, 0);
    fn_80072E20(2, 0, 0, 0, 1, 0);
    fn_80072C24(3, 15, 8, 12, 0);
    fn_80072D64(3, 0, 0, 0, 1, 0);
    fn_80072CC4(3, 4, 7, 7, 0);
    fn_80072E20(3, 0, 0, 0, 1, 0);
    fn_80072C24(4, 15, 2, 0, 4);
    fn_80072D64(4, 0, 0, 0, 1, 0);
    fn_80072CC4(4, 7, 1, 0, 2);
    fn_80072E20(4, 0, 0, 0, 1, 0);
    fn_80074918(1, 3, 1);
}
/* fzgx:end fn_1_530C8 */

/* fzgx:begin fn_1_535A0 */
#define FN_1_535A0_COLOR(packet) (*(FontColor *)(packet).color)
void fn_1_535A0(FontColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness) {
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.image = 0x12;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= width / 8.0f;
    packet.scale_y *= thickness / 8.0f;
    FN_1_535A0_COLOR(packet) = color;
    fn_1_4F734(&packet);

    packet = lbl_1_rodata_26F8;
    packet.image = 0x12;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= thickness / 8.0f;
    packet.scale_y *= height / 8.0f;
    FN_1_535A0_COLOR(packet) = color;
    fn_1_4F734(&packet);

    packet = lbl_1_rodata_26F8;
    packet.image = 0x12;
    packet.x = x;
    packet.y = y + height;
    packet.z = z;
    packet.scale_x *= width / 8.0f;
    packet.scale_y *= thickness / 8.0f;
    packet.flags = 0xD;
    FN_1_535A0_COLOR(packet) = color;
    fn_1_4F734(&packet);

    packet = lbl_1_rodata_26F8;
    packet.image = 0x12;
    packet.x = x + width;
    packet.y = y;
    packet.z = z;
    packet.scale_x *= thickness / 8.0f;
    packet.scale_y *= height / 8.0f;
    packet.flags = 0x7;
    FN_1_535A0_COLOR(packet) = color;
    fn_1_4F734(&packet);
}
#undef FN_1_535A0_COLOR
/* fzgx:end fn_1_535A0 */
