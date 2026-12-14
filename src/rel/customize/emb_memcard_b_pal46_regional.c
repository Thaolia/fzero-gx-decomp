/* PAL (GFZP01) code-only regional fragments of rel/customize/emb_memcard_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_numconv.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "fzgx_interior.h"
#include "rel/customize/globals.h"
#include "dolphin/gx.h"
/* the header types lbl_3_bss_7EE40 as one 0x81C0-byte object; this TU indexes its four 0x2060-byte slots */
#define lbl_3_bss_7EE40 _h_lbl_3_bss_7EE40
#include "rel/customize/customize_entry.h"
#include "game/main_rel/car_types.h"
#include "rel/customize/emb_memcard.h"
#include "rel/customize/emb_preview.h"
#include "rel/customize/customize_slot.h"
#undef lbl_3_bss_7EE40
#include "font.h"
/* the memory card request of the emblem save and load menu, passed to the main_rel card routines */
typedef struct MemcardWork {
    u32 flags;
    u8 mode;
    u8 pad_5[3];
    uptr buffer;
    u32 size;
    u32 unk_10;
    s8 status;
    u8 pad_15[0x33];
} MemcardWork;
typedef struct EmbColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} EmbColor;
struct GXLightObj {
    u32 dummy[16];
};
typedef struct {
    u8 r, g, b, a;
} EmbLightColor;
typedef struct MemCardSlot {
    u32 unk0;
    u32 flags;
    u8 pad[0x2058];
} MemCardSlot;
typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x24]; u32 flags; u16 unk28; s16 rotation; u8 pad2c[0x60-0x2c]; f32 x, y; u8 pad68[0x2060-0x68]; } Slot2060;
extern Slot2060 lbl_3_bss_7EE40[];
typedef struct { u32 unk0; Vec eye, target; f32 unk1c; s16 roll; u16 unk22; } Cam;
typedef struct { s16 x, y, z; } Rot;
extern u32 lbl_801A6410;
extern uptr *lbl_3_bss_A1784;
extern s32 lbl_3_bss_A1798;
extern u32 lbl_3_bss_A179C;
extern int fn_1_4C10(void);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_4FD64(void);
extern u8 fn_1_B7C00(void);
extern u32 fn_1_B7C5C(void);
extern s32 fn_1_B7CD4(void); /* retail caller fn_3_C234 compares the whole r3 (cmpwi), the definition in main_rel returns u8 */
extern void fn_1_B9BE0(void);
extern void fn_1_B9C0C(void);
extern void fn_1_B9DE8(MemcardWork *);
extern s8 fn_1_BA144(MemcardWork *);
extern void fn_1_BC310(MemcardWork *);
extern void fn_1_C0510(MemcardWork *);
extern void fn_1_C1394(MemcardWork *);
extern u8 fn_3_1307C(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);
extern void fn_800371F8(s32, EmbColor);
extern void fn_8007245C(u32 value);
extern void fn_80072864(u32 arg0);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_80074660(u32 arg0);
extern void fn_80074788(u32 arg0);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void OSReport(const char *msg, ...);
extern void fn_3_C128(void);
extern void fn_3_C188(void);
extern void fn_3_C234(void);
extern void fn_3_C28C(void);
extern void fn_3_C328(void);
extern void fn_3_C3B4(void);
extern u32 lbl_3_rodata_288[60];
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct Vec3 *);
extern void fn_80035680(struct GXLightObj *, f32, f32, f32);
extern void fn_80035690(struct GXLightObj *, f32, f32, f32);
extern void fn_80035420(struct GXLightObj *, f32, int);
extern void fn_800356AC(struct GXLightObj *, EmbLightColor);
extern void GXInitLightDistAttn(struct GXLightObj *, f32, f32, int);
extern void fn_1_7BB80(struct GXLightObj *, int);
extern u32 fn_1_7BD6C(s32 mask);
extern void fn_80074CF4(f32 arg0, f32 arg1, f32 arg2);
extern s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern s8 fn_1_A5DC4(void);
extern u8 lbl_1_rodata_26F8[];
extern u16 fn_1_48690(u32 unused);
#ifdef __MWERKS__
extern void fzgx_pool_sink(f32);
#endif
extern void fn_80008BEC(void *dest, int value, u32 size);
#include "rel/customize/paste_banks.h"
extern PasteBanks lbl_3_bss_87000;
extern void fn_3_D9A0_primer_f(f32);
extern const f32 lbl_3_rodata_378;
extern void fn_1_870BC(Car *car, s8 a, sptr b, s16 c, u8 d, f32 x);
extern void fn_1_151BDC(void *arg0);
extern void fn_1_14E2DC(void *parts, s16 index, f32 alpha);
extern u8 lbl_3_bss_87040[33216];
extern u32 fn_1_4AEC0(u32 value);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern f32 lbl_8006D188(u32);
extern void fn_1_50164(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
extern void fn_1_49410(void);
#include "font_color.h"
extern void fn_1_495C8(u8 value);
extern void fn_1_4954C(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern u32 lbl_801A66A0;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern u8 fn_3_10260__fzgx_offset_0[];
extern u8 fn_3_104C4__fzgx_offset_0[];
extern u8 fn_3_106FC__fzgx_offset_0[];
extern u8 fn_3_10B68__fzgx_offset_0[];
extern u8 fn_3_10CB8__fzgx_offset_0[];
extern u8 fn_3_113AC__fzgx_offset_0[];
extern u8 fn_3_1180C__fzgx_offset_0[];
extern u8 fn_3_118BC__fzgx_offset_0[];
extern u8 fn_3_F984__fzgx_offset_0[];
extern u8 fn_3_FD30__fzgx_offset_0[];
extern u8 lbl_3_data_1A44__fzgx_offset_0[];
extern u8 lbl_3_data_1A6C__fzgx_offset_0[];
extern u8 lbl_3_data_1A70__fzgx_offset_0[];
extern u8 lbl_3_data_1ACC__fzgx_offset_0[];
extern u8 lbl_3_data_1B24__fzgx_offset_0[];
extern u8 lbl_3_data_1BB4__fzgx_offset_0[];
extern u8 lbl_3_data_1C04__fzgx_offset_0[];
extern u8 lbl_3_data_1C64__fzgx_offset_0[];
extern u8 lbl_3_data_1C70__fzgx_offset_0[];
extern u8 lbl_3_data_1C98__fzgx_offset_0[];
extern u8 lbl_3_data_1CA8__fzgx_offset_0[];
extern u8 lbl_3_data_1CD4__fzgx_offset_0[];
extern u8 lbl_3_data_1CE4__fzgx_offset_0[];
extern u8 lbl_3_data_1D10__fzgx_offset_0[];
extern u8 lbl_3_data_1D24__fzgx_offset_0[];
extern u8 lbl_3_data_1D5C__fzgx_offset_0[];
extern u8 lbl_3_data_1D74__fzgx_offset_0[];
extern u8 lbl_3_data_1DAC__fzgx_offset_0[];
extern u8 lbl_3_data_1DC4__fzgx_offset_0[];
extern u8 lbl_3_data_1DFC__fzgx_offset_0[];
extern u8 lbl_3_data_1E14__fzgx_offset_0[];
extern u8 lbl_3_data_1E50__fzgx_offset_0[];
extern u8 lbl_3_data_1E68__fzgx_offset_0[];
extern u8 lbl_3_data_1EA4__fzgx_offset_0[];
extern u8 lbl_3_data_1EA8__fzgx_offset_0[];
extern u8 lbl_3_data_1EB0__fzgx_offset_0[];
extern u8 lbl_3_data_1EB4__fzgx_offset_0[];
extern u8 lbl_3_data_2DCC__fzgx_offset_0[];
extern u8 lbl_3_data_2DE0__fzgx_offset_0[];
extern u8 lbl_3_data_2DFC__fzgx_offset_0[];
extern u8 lbl_3_data_2E24__fzgx_offset_0[];
extern u8 lbl_3_data_2E54__fzgx_offset_0[];
extern u8 lbl_3_data_2E64__fzgx_offset_0[];
extern u8 lbl_3_data_2E80__fzgx_offset_0[];
extern u8 lbl_3_data_2E90__fzgx_offset_0[];
extern u8 lbl_3_data_2EAC__fzgx_offset_0[];
extern u8 lbl_3_data_2EC0__fzgx_offset_0[];
extern u8 lbl_3_data_2EE0__fzgx_offset_0[];
extern u8 lbl_3_data_2EF4__fzgx_offset_0[];
extern u8 lbl_3_data_2F04__fzgx_offset_0[];
extern u8 lbl_3_data_2F20__fzgx_offset_0[];
extern u8 lbl_3_data_2F3C__fzgx_offset_0[];
extern u8 lbl_3_data_2F50__fzgx_offset_0[];
extern u8 lbl_3_data_2F64__fzgx_offset_0[];
extern u8 lbl_3_data_3068__fzgx_offset_0[];
extern u8 lbl_3_data_307C__fzgx_offset_0[];
extern u8 lbl_3_data_309C__fzgx_offset_0[];
extern u8 lbl_3_data_30AC__fzgx_offset_0[];
extern u8 lbl_3_data_30C8__fzgx_offset_0[];
extern u8 lbl_3_data_30D4__fzgx_offset_0[];
extern u8 lbl_3_data_30E0__fzgx_offset_0[];
extern u8 lbl_3_data_30EC__fzgx_offset_0[];
extern u8 lbl_3_data_30FC__fzgx_offset_0[];
extern u8 lbl_3_data_3120__fzgx_offset_0[];
extern u8 lbl_3_data_315C__fzgx_offset_0[];
extern u8 lbl_3_data_3168__fzgx_offset_0[];
extern u8 lbl_3_data_3174__fzgx_offset_0[];
extern u8 lbl_3_data_3180__fzgx_offset_0[];
#else
FZGX_OWNER(fn_3_10260);
#define fn_3_10260__fzgx_offset_0 ((u8 *)(fn_3_10260__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_104C4);
#define fn_3_104C4__fzgx_offset_0 ((u8 *)(fn_3_104C4__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_106FC);
#define fn_3_106FC__fzgx_offset_0 ((u8 *)(fn_3_106FC__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_10B68);
#define fn_3_10B68__fzgx_offset_0 ((u8 *)(fn_3_10B68__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_10CB8);
#define fn_3_10CB8__fzgx_offset_0 ((u8 *)(fn_3_10CB8__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_113AC);
#define fn_3_113AC__fzgx_offset_0 ((u8 *)(fn_3_113AC__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_1180C);
#define fn_3_1180C__fzgx_offset_0 ((u8 *)(fn_3_1180C__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_118BC);
#define fn_3_118BC__fzgx_offset_0 ((u8 *)(fn_3_118BC__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_F984);
#define fn_3_F984__fzgx_offset_0 ((u8 *)(fn_3_F984__fzgx_owner + 0x0))
FZGX_OWNER(fn_3_FD30);
#define fn_3_FD30__fzgx_offset_0 ((u8 *)(fn_3_FD30__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1A44);
#define lbl_3_data_1A44__fzgx_offset_0 ((u8 *)(lbl_3_data_1A44__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1A6C);
#define lbl_3_data_1A6C__fzgx_offset_0 ((u8 *)(lbl_3_data_1A6C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1A70);
#define lbl_3_data_1A70__fzgx_offset_0 ((u8 *)(lbl_3_data_1A70__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1ACC);
#define lbl_3_data_1ACC__fzgx_offset_0 ((u8 *)(lbl_3_data_1ACC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1B24);
#define lbl_3_data_1B24__fzgx_offset_0 ((u8 *)(lbl_3_data_1B24__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1BB4);
#define lbl_3_data_1BB4__fzgx_offset_0 ((u8 *)(lbl_3_data_1BB4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1C04);
#define lbl_3_data_1C04__fzgx_offset_0 ((u8 *)(lbl_3_data_1C04__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1C64);
#define lbl_3_data_1C64__fzgx_offset_0 ((u8 *)(lbl_3_data_1C64__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1C70);
#define lbl_3_data_1C70__fzgx_offset_0 ((u8 *)(lbl_3_data_1C70__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1C98);
#define lbl_3_data_1C98__fzgx_offset_0 ((u8 *)(lbl_3_data_1C98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1CA8);
#define lbl_3_data_1CA8__fzgx_offset_0 ((u8 *)(lbl_3_data_1CA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1CD4);
#define lbl_3_data_1CD4__fzgx_offset_0 ((u8 *)(lbl_3_data_1CD4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1CE4);
#define lbl_3_data_1CE4__fzgx_offset_0 ((u8 *)(lbl_3_data_1CE4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1D10);
#define lbl_3_data_1D10__fzgx_offset_0 ((u8 *)(lbl_3_data_1D10__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1D24);
#define lbl_3_data_1D24__fzgx_offset_0 ((u8 *)(lbl_3_data_1D24__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1D5C);
#define lbl_3_data_1D5C__fzgx_offset_0 ((u8 *)(lbl_3_data_1D5C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1D74);
#define lbl_3_data_1D74__fzgx_offset_0 ((u8 *)(lbl_3_data_1D74__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1DAC);
#define lbl_3_data_1DAC__fzgx_offset_0 ((u8 *)(lbl_3_data_1DAC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1DC4);
#define lbl_3_data_1DC4__fzgx_offset_0 ((u8 *)(lbl_3_data_1DC4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1DFC);
#define lbl_3_data_1DFC__fzgx_offset_0 ((u8 *)(lbl_3_data_1DFC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1E14);
#define lbl_3_data_1E14__fzgx_offset_0 ((u8 *)(lbl_3_data_1E14__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1E50);
#define lbl_3_data_1E50__fzgx_offset_0 ((u8 *)(lbl_3_data_1E50__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1E68);
#define lbl_3_data_1E68__fzgx_offset_0 ((u8 *)(lbl_3_data_1E68__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1EA4);
#define lbl_3_data_1EA4__fzgx_offset_0 ((u8 *)(lbl_3_data_1EA4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1EA8);
#define lbl_3_data_1EA8__fzgx_offset_0 ((u8 *)(lbl_3_data_1EA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1EB0);
#define lbl_3_data_1EB0__fzgx_offset_0 ((u8 *)(lbl_3_data_1EB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_1EB4);
#define lbl_3_data_1EB4__fzgx_offset_0 ((u8 *)(lbl_3_data_1EB4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2DCC);
#define lbl_3_data_2DCC__fzgx_offset_0 ((u8 *)(lbl_3_data_2DCC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2DE0);
#define lbl_3_data_2DE0__fzgx_offset_0 ((u8 *)(lbl_3_data_2DE0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2DFC);
#define lbl_3_data_2DFC__fzgx_offset_0 ((u8 *)(lbl_3_data_2DFC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2E24);
#define lbl_3_data_2E24__fzgx_offset_0 ((u8 *)(lbl_3_data_2E24__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2E54);
#define lbl_3_data_2E54__fzgx_offset_0 ((u8 *)(lbl_3_data_2E54__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2E64);
#define lbl_3_data_2E64__fzgx_offset_0 ((u8 *)(lbl_3_data_2E64__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2E80);
#define lbl_3_data_2E80__fzgx_offset_0 ((u8 *)(lbl_3_data_2E80__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2E90);
#define lbl_3_data_2E90__fzgx_offset_0 ((u8 *)(lbl_3_data_2E90__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2EAC);
#define lbl_3_data_2EAC__fzgx_offset_0 ((u8 *)(lbl_3_data_2EAC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2EC0);
#define lbl_3_data_2EC0__fzgx_offset_0 ((u8 *)(lbl_3_data_2EC0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2EE0);
#define lbl_3_data_2EE0__fzgx_offset_0 ((u8 *)(lbl_3_data_2EE0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2EF4);
#define lbl_3_data_2EF4__fzgx_offset_0 ((u8 *)(lbl_3_data_2EF4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2F04);
#define lbl_3_data_2F04__fzgx_offset_0 ((u8 *)(lbl_3_data_2F04__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2F20);
#define lbl_3_data_2F20__fzgx_offset_0 ((u8 *)(lbl_3_data_2F20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2F3C);
#define lbl_3_data_2F3C__fzgx_offset_0 ((u8 *)(lbl_3_data_2F3C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2F50);
#define lbl_3_data_2F50__fzgx_offset_0 ((u8 *)(lbl_3_data_2F50__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_2F64);
#define lbl_3_data_2F64__fzgx_offset_0 ((u8 *)(lbl_3_data_2F64__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3068);
#define lbl_3_data_3068__fzgx_offset_0 ((u8 *)(lbl_3_data_3068__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_307C);
#define lbl_3_data_307C__fzgx_offset_0 ((u8 *)(lbl_3_data_307C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_309C);
#define lbl_3_data_309C__fzgx_offset_0 ((u8 *)(lbl_3_data_309C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30AC);
#define lbl_3_data_30AC__fzgx_offset_0 ((u8 *)(lbl_3_data_30AC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30C8);
#define lbl_3_data_30C8__fzgx_offset_0 ((u8 *)(lbl_3_data_30C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30D4);
#define lbl_3_data_30D4__fzgx_offset_0 ((u8 *)(lbl_3_data_30D4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30E0);
#define lbl_3_data_30E0__fzgx_offset_0 ((u8 *)(lbl_3_data_30E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30EC);
#define lbl_3_data_30EC__fzgx_offset_0 ((u8 *)(lbl_3_data_30EC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_30FC);
#define lbl_3_data_30FC__fzgx_offset_0 ((u8 *)(lbl_3_data_30FC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3120);
#define lbl_3_data_3120__fzgx_offset_0 ((u8 *)(lbl_3_data_3120__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_315C);
#define lbl_3_data_315C__fzgx_offset_0 ((u8 *)(lbl_3_data_315C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3168);
#define lbl_3_data_3168__fzgx_offset_0 ((u8 *)(lbl_3_data_3168__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3174);
#define lbl_3_data_3174__fzgx_offset_0 ((u8 *)(lbl_3_data_3174__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3180);
#define lbl_3_data_3180__fzgx_offset_0 ((u8 *)(lbl_3_data_3180__fzgx_owner + 0x0))
#endif
extern s16 fn_3_F948(MemCardSlot *slot);
extern void fn_1_87238(Car *car, s8 index, f32 f1);
extern Cam lbl_3_bss_9F640;
extern f32 fn_1_A6FE8(void);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void fn_800737E4(void *, s32);
extern void fn_3_F878(void);
extern void fn_1_FD844(void *, void *);
extern void fn_1_FD1D4(void *, void *);
extern void fn_1_FD27C(void *, void *);
extern void fn_1_133DBC(s32 arg0);
extern void fn_1_134AD4(void);
extern int fn_3_11930(void);
extern void fn_1_13ABA8(u32 arg0);
extern char *fn_3_11FD0(u32 index, u32 value); /* returns an entry of the lbl_3_data_2F78 string table */
extern void fn_1_138120(void* arg0);
extern void camera_update_state(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_80072558(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_14DE80(void *parts, void **out1, void **out2, s16 index, f32 alpha);
extern void fn_1_14E054(void *parts, void *part, s16 index, f32 alpha);
extern void fn_1_14E198(void *parts, void *part, s16 index, f32 alpha);
extern void fn_1_55210(void *value);
extern void fn_1_FCFA4(void *arg0);
extern void fn_1_FD388(void *slot, f32 scale); /* retail passes both; the main_rel definition is (void) */
extern void fn_3_2C73C(void *, void *, Vec *, Vec *, Rot *, f32, f32);
extern void fn_3_D9A0(void);
extern void fn_3_F044(void);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

#define DRAW() fn_1_4F734(&pkt)
#define INIT() (pkt = *(FontDrawPacket *)lbl_1_rodata_26F8)
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_pool_fn_3_C400(void);
#pragma section code_type ".text"
#endif
void fn_3_C400();
#undef v7
#undef DRAW
#undef INIT
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") void fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime5(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
u16 fn_3_C400__lbl_3_data_1A40 = 0xFFFF;
#else
FZGX_OWNER(lbl_3_data_1A40);
#define fn_3_C400__lbl_3_data_1A40 (*(u16 *)(lbl_3_data_1A40__fzgx_owner + 0x0))
#endif
static union { struct { u32 w_0[28]; void *p_70[6]; u32 w_88[52]; void *p_158[6]; u32 w_170[38]; void *p_208[6]; u32 w_220[7]; } s; u8 v[0x23C]; } fzgx_pool_init_fzgx_data_4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x53617669, 0x6E672063, 0x75727265, 0x6E742063, 0x68616E67, 0x65732E0A,
     0x20497320, 0x74686973, 0x204F4B3F, 0x20000000, 0x0, 0x8CBB5B82,
     0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF, 0x5B82D682, 0xF15D8D58,
     0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B5, 0x82DC82B7, 0x81420A82,  /* fzgx-allow: A1 retail data bytes */
     0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000},
    {lbl_3_data_1A44__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A70__fzgx_offset_0},
    {0x50617374, 0x6564206F, 0x626A6563, 0x74732068, 0x61766520, 0x6368616E,
     0x6765642E, 0xA205072, 0x65706172, 0x696E6720, 0x746F2073, 0x61766520,
     0x616E6420, 0x72657475, 0x726E2074, 0x6F207468, 0x65204761, 0x72616765,
     0x2E0A4973, 0x20746869, 0x73204F4B, 0x3F200000, 0x935C5B82, 0xCD5D82E8,
     0x95745B82, 0xC25D82AF, 0x82AA95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182,
     0xA45D82B3, 0x82EA82C4, 0x82A282DC, 0x82B78142, 0xA835A81, 0x5B837582,
     0xB582C491, 0x4F5B82DC, 0x82A65D82, 0xCC89E65B, 0x82AA5D96, 0xCA5B82DF,
     0x82F15D82, 0xC996DF5B, 0x82E082C7, 0x5D82E882, 0xDC82B781, 0x420A82E6,
     0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F000000},
    {lbl_3_data_1ACC__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1B24__fzgx_offset_0},
    {0x52657475, 0x726E696E, 0x6720746F, 0x20746865, 0x20707265, 0x76696F75,
     0x73207363, 0x7265656E, 0xA207769, 0x74686F75, 0x74207361, 0x76696E67,
     0x20637572, 0x72656E74, 0x20636861, 0x6E676573, 0x2E0A2049, 0x73207468,
     0x6973204F, 0x4B3F2000, 0x835A815B, 0x837582B9, 0x82B882C9, 0x914F5B82,
     0xDC82A65D, 0x82CC89E6, 0x5B82AA5D, 0x96CA5B82, 0xDF82F15D, 0x82C996DF,
     0x5B82E082, 0xC75D82E8, 0x82DC82B7, 0x81420A82, 0xE682EB82, 0xB582A282,  /* fzgx-allow: A1 retail data bytes */
     0xC582B782, 0xA93F0000},
    {lbl_3_data_1BB4__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1C04__fzgx_offset_0},
    {0x426F6479, 0x20506172, 0x74730000, 0x837B8366, 0x83428370, 0x815B8363,  /* fzgx-allow: A1 retail data bytes */
     0x0}
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_240 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1C64__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1C70__fzgx_offset_0
}};
static union { u8 v[0x24]; u32 w[9]; } fzgx_pool_init_fzgx_data_258 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x43, 0x6F, 0x63, 0x6B, 0x70, 0x69, 0x74, 0x20, 0x50, 0x61, 0x72, 0x74, 0x73, 0x00, 0x00, 0x00,
    0x83, 0x52, 0x83, 0x4E, 0x83, 0x72, 0x83, 0x62, 0x83, 0x67, 0x83, 0x70, 0x81, 0x5B, 0x83, 0x63
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_27C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1C98__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1CA8__fzgx_offset_0
}};
static union { u8 v[0x24]; u32 w[9]; } fzgx_pool_init_fzgx_data_294 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42, 0x6F, 0x6F, 0x73, 0x74, 0x65, 0x72, 0x20, 0x50, 0x61, 0x72, 0x74, 0x73, 0x00, 0x00, 0x00,
    0x83, 0x75, 0x81, 0x5B, 0x83, 0x58, 0x83, 0x5E, 0x81, 0x5B, 0x83, 0x70, 0x81, 0x5B, 0x83, 0x63
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_2B8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1CD4__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1CE4__fzgx_offset_0
}};
static union { u8 v[0x34]; u32 w[13]; } fzgx_pool_init_fzgx_data_2D0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x46, 0x69, 0x72, 0x65, 0x20, 0x53, 0x74, 0x69, 0x6E, 0x67, 0x72, 0x61, 0x79, 0x20, 0x42, 0x6F,
    0x64, 0x79, 0x00, 0x00, 0x83, 0x74, 0x83, 0x40, 0x83, 0x43, 0x83, 0x41, 0x83, 0x58, 0x83, 0x65,
    0x83, 0x42, 0x83, 0x93, 0x83, 0x4F, 0x83, 0x8C, 0x83, 0x43, 0x82, 0xCC, 0x83, 0x7B, 0x83, 0x66,
    0x83, 0x42
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_304 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1D10__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1D24__fzgx_offset_0
}};
static union { u8 v[0x38]; u32 w[14]; } fzgx_pool_init_fzgx_data_31C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x46, 0x69, 0x72, 0x65, 0x20, 0x53, 0x74, 0x69, 0x6E, 0x67, 0x72, 0x61, 0x79, 0x20, 0x50, 0x61,
    0x72, 0x74, 0x73, 0x20, 0x31, 0x00, 0x00, 0x00, 0x83, 0x74, 0x83, 0x40, 0x83, 0x43, 0x83, 0x41,
    0x83, 0x58, 0x83, 0x65, 0x83, 0x42, 0x83, 0x93, 0x83, 0x4F, 0x83, 0x8C, 0x83, 0x43, 0x82, 0xCC,
    0x83, 0x70, 0x81, 0x5B, 0x83, 0x63
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_354 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1D5C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1D74__fzgx_offset_0
}};
static union { u8 v[0x38]; u32 w[14]; } fzgx_pool_init_fzgx_data_36C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x52, 0x61, 0x69, 0x6E, 0x62, 0x6F, 0x77, 0x20, 0x50, 0x68, 0x6F, 0x65, 0x6E, 0x69, 0x78, 0x20,
    0x42, 0x6F, 0x64, 0x79, 0x00, 0x00, 0x00, 0x00, 0x83, 0x8C, 0x83, 0x43, 0x83, 0x93, 0x83, 0x7B,
    0x81, 0x5B, 0x83, 0x74, 0x83, 0x46, 0x83, 0x6A, 0x83, 0x62, 0x83, 0x4E, 0x83, 0x58, 0x82, 0xCC,
    0x83, 0x7B, 0x83, 0x66, 0x83, 0x42
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_3A4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1DAC__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1DC4__fzgx_offset_0
}};
static union { u8 v[0x3c]; u32 w[15]; } fzgx_pool_init_fzgx_data_3BC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x52, 0x61, 0x69, 0x6E, 0x62, 0x6F, 0x77, 0x20, 0x50, 0x68, 0x6F, 0x65, 0x6E, 0x69, 0x78, 0x20,
    0x50, 0x61, 0x72, 0x74, 0x73, 0x20, 0x31, 0x00, 0x83, 0x8C, 0x83, 0x43, 0x83, 0x93, 0x83, 0x7B,
    0x81, 0x5B, 0x83, 0x74, 0x83, 0x46, 0x83, 0x6A, 0x83, 0x62, 0x83, 0x4E, 0x83, 0x58, 0x82, 0xCC,
    0x83, 0x70, 0x81, 0x5B, 0x83, 0x63, 0x82, 0x50
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_3F8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1DFC__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1E14__fzgx_offset_0
}};
static union { u8 v[0x3c]; u32 w[15]; } fzgx_pool_init_fzgx_data_410 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x52, 0x61, 0x69, 0x6E, 0x62, 0x6F, 0x77, 0x20, 0x50, 0x68, 0x6F, 0x65, 0x6E, 0x69, 0x78, 0x20,
    0x50, 0x61, 0x72, 0x74, 0x73, 0x20, 0x32, 0x00, 0x83, 0x8C, 0x83, 0x43, 0x83, 0x93, 0x83, 0x7B,
    0x81, 0x5B, 0x83, 0x74, 0x83, 0x46, 0x83, 0x6A, 0x83, 0x62, 0x83, 0x4E, 0x83, 0x58, 0x82, 0xCC,
    0x83, 0x70, 0x81, 0x5B, 0x83, 0x63, 0x82, 0x51
}};
static union { const char *v[6]; u32 w[6]; } fzgx_pool_init_fzgx_text_44C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (const char *)lbl_3_data_1E50__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1A6C__fzgx_offset_0, (const char *)lbl_3_data_1E68__fzgx_offset_0
}};

typedef struct { char *first[6]; char *second[6]; } TextTable;
#ifdef __MWERKS__
static TextTable fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_texts = {
    {(char *)lbl_3_data_1EA4__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1EA8__fzgx_offset_0},
    {(char *)lbl_3_data_1EB0__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1EB4__fzgx_offset_0}
};
#else
#include "rel/customize/data/lbl_3_data_1EB4.h"
#define fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_texts (*(TextTable *)&lbl_3_data_1EB4.at_8)
#endif
static union { struct { u32 w_0[1059]; void *p_108C[60]; u32 w_117C[73]; void *p_12A0[42]; u32 w_1348[1]; void *p_134C[2]; u32 w_1354[1]; void *p_1358[2]; u32 w_1360[1]; void *p_1364[2]; u32 w_136C[1]; void *p_1370[2]; u32 w_1378[1]; void *p_137C[2]; u32 w_1384[1]; void *p_1388[2]; u32 w_1390[1]; void *p_1394[2]; u32 w_139C[1]; void *p_13A0[2]; u32 w_13A8[1]; void *p_13AC[2]; u32 w_13B4[1]; void *p_13B8[2]; } s; u8 v[0x13C0]; } fzgx_pool_init_fzgx_data_464 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x3F000000, 0x3ECCCCCD, 0xC0200000, 0xBF800000, 0xC0400000, 0x40200000,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40600000, 0x3F19999A, 0x3ECCCCCD, 0xBFCCCCCD, 0xBF4CCCCD,
     0xC02CCCCD, 0x3FCCCCCD, 0x3FCCCCCD, 0x4019999A, 0x3F19999A, 0x3ECCCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3ED70A3D, 0xBFE66666, 0xBF4CCCCD, 0xC0400000, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFE66666, 0xBF4CCCCD,
     0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F19999A, 0x3ED70A3D,  /* fzgx-allow: A1 retail data bytes */
     0xC0200000, 0xBF4CCCCD, 0xC0266666, 0x40200000, 0x40000000, 0x40266666,  /* fzgx-allow: A1 retail data bytes */
     0x3F266666, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40266666, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD,
     0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40266666, 0x3F000000, 0x3ECCCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x40000000, 0x40266666,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC0333333, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x400CCCCD, 0x40333333, 0x3F19999A, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0333333, 0x40000000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3EE66666,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0xBF4CCCCD, 0xC00CCCCD, 0x40000000, 0x40000000, 0x40333333,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x40200000, 0x404CCCCD, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD,
     0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333, 0x3F19999A, 0x3EB33333,  /* fzgx-allow: A1 retail data bytes */
     0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333,  /* fzgx-allow: A1 retail data bytes */
     0x3F19999A, 0x3EB33333, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD,
     0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x40400000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3EC28F5C, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x40133333, 0x40400000, 0x3F266666, 0x3EF5C28F, 0xBFE66666, 0xBF4CCCCD,
     0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000,  /* fzgx-allow: A1 retail data bytes */
     0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40400000, 0x3F000000, 0x3E0F5C29, 0xBFE66666, 0xBF4CCCCD,
     0xC02CCCCD, 0x3FE66666, 0x3FE66666, 0x40400000, 0x3F19999A, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x4019999A, 0x40400000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40400000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3EB33333,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x402CCCCD, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC02CCCCD, 0x40000000, 0x400CCCCD, 0x40400000, 0x3F19999A, 0x3E99999A,  /* fzgx-allow: A1 retail data bytes */
     0xC0133333, 0xBF4CCCCD, 0xC0533333, 0x40133333, 0x40333333, 0x40400000,  /* fzgx-allow: A1 retail data bytes */
     0x3F19999A, 0x3E99999A, 0xC0133333, 0xBF4CCCCD, 0xC0400000, 0x40133333,  /* fzgx-allow: A1 retail data bytes */
     0x40133333, 0x40400000, 0x3F000000, 0x3E19999A, 0xC0133333, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0200000, 0x4019999A, 0x40133333, 0x40333333, 0x3F19999A, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFF33333, 0xBF4CCCCD, 0xC0200000, 0x3FF33333, 0x40333333, 0x40533333,  /* fzgx-allow: A1 retail data bytes */
     0x3ECCCCCD, 0x3E19999A, 0xC0200000, 0xBF4CCCCD, 0xC039999A, 0x40200000,  /* fzgx-allow: A1 retail data bytes */
     0x40133333, 0x40533333, 0x3F000000, 0x3E4CCCCD, 0xC0200000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC039999A, 0x40200000, 0x40133333, 0x40533333, 0x3F000000, 0x3E19999A,  /* fzgx-allow: A1 retail data bytes */
     0xBFCCCCCD, 0xBF4CCCCD, 0xBFE66666, 0x3FCCCCCD, 0x3FE66666, 0x40000000,
     0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40200000, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0133333, 0x40000000, 0x400CCCCD, 0x4019999A, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0xBF4CCCCD, 0xC0400000, 0x40000000, 0x400CCCCD, 0x404CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD, 0xC039999A, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x40200000, 0x40333333, 0x3F266666, 0x3E99999A, 0xC0200000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0400000, 0x40200000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xBF4CCCCD, 0xBF800000, 0xC0000000, 0x3FF33333, 0x3F4CCCCD, 0x3F800000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3F000000, 0xBFF33333, 0xBF800000, 0xC0000000, 0x3F4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F4CCCCD, 0x3F800000, 0x3F000000, 0x3F000000, 0xBF000000, 0xBF4CCCCD,
     0xBFE66666, 0x3F000000, 0x3FE66666, 0x3F666666, 0x3F000000, 0x3EAE147B,
     0xC0133333, 0xBF333333, 0xC0000000, 0x40133333, 0x3FF33333, 0x3FC00000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3ECCCCCD, 0xC0266666, 0xBF333333, 0xBFC00000, 0x40266666,  /* fzgx-allow: A1 retail data bytes */
     0x3FA66666, 0x40133333, 0x3F000000, 0x3F000000, 0xC0133333, 0xBF800000,  /* fzgx-allow: A1 retail data bytes */
     0xC0133333, 0x40133333, 0x40000000, 0x40133333, 0x3F000000, 0x3F000000,  /* fzgx-allow: A1 retail data bytes */
     0xBFB33333, 0xBF800000, 0xC0133333, 0x3FB33333, 0x3FC00000, 0x40266666,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0000000, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x3F99999A, 0x40266666, 0x3F000000, 0x3E99999A, 0xC0200000, 0xBF666666,  /* fzgx-allow: A1 retail data bytes */
     0xC00CCCCD, 0x40200000, 0x3FE66666, 0x40000000, 0x3F000000, 0x3E99999A,  /* fzgx-allow: A1 retail data bytes */
     0xC0066666, 0xBF8CCCCD, 0xBFB33333, 0x40066666, 0x40066666, 0x40200000,  /* fzgx-allow: A1 retail data bytes */
     0x3EE66666, 0x3F000000, 0xC0133333, 0xBF800000, 0xC0200000, 0x40133333,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40200000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0133333, 0x40000000, 0x3FC00000, 0x402CCCCD, 0x3F000000, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0333333, 0xBF000000, 0xBFE66666, 0x40266666, 0x3FC00000, 0x3FE66666,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3DCCCCCD, 0xC0333333, 0xBF4CCCCD, 0xBFD9999A, 0x40333333,  /* fzgx-allow: A1 retail data bytes */
     0x3FD9999A, 0x40133333, 0x3F000000, 0x3E800000, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0200000, 0x40000000, 0x3FC00000, 0x40200000, 0x3F000000, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0xBF4CCCCD, 0xBFE66666, 0x3FE66666, 0x3FE66666, 0x40133333,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E800000, 0xC0200000, 0xBF333333, 0xC0133333, 0x40200000,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x40333333, 0x3F000000, 0x3E800000, 0xC019999A, 0xBF666666,  /* fzgx-allow: A1 retail data bytes */
     0xC0333333, 0x4019999A, 0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFC00000, 0xBF99999A, 0xC019999A, 0x3FC00000, 0x40200000, 0x4019999A,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xBFF33333, 0xBF333333, 0xC0000000, 0x3FF33333,  /* fzgx-allow: A1 retail data bytes */
     0x400CCCCD, 0x40800000, 0x3F000000, 0x3E4CCCCD, 0xC0066666, 0xBF333333,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0x40066666, 0x3FE66666, 0x40400000, 0x3F000000, 0x3DCCCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFD9999A, 0xBF000000, 0xC019999A, 0x3FD9999A, 0x40200000, 0x40400000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3EB851EC, 0xC0000000, 0xBF4CCCCD, 0xBFC00000, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x3FF33333, 0x40333333, 0x3F000000, 0x3E19999A, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC0200000, 0x40000000, 0x3FF33333, 0x400CCCCD, 0x3F000000, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC019999A, 0xBF666666, 0xC019999A, 0x4019999A, 0x40000000, 0x4019999A,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF800000, 0xBFE66666, 0x400CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x40000000, 0x402CCCCD, 0x3F000000, 0x3E19999A, 0xC0466666, 0xBF333333,  /* fzgx-allow: A1 retail data bytes */
     0xC00CCCCD, 0x40466666, 0x40000000, 0x4079999A, 0x3F000000, 0x3E99999A,  /* fzgx-allow: A1 retail data bytes */
     0xC0466666, 0xBF19999A, 0xC0000000, 0x40466666, 0x40000000, 0x40266666,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3ECCCCCD, 0xBFA66666, 0xBF333333, 0xBFB33333, 0x3FA66666,
     0x3FC00000, 0x3FB33333, 0x3F4CCCCD, 0x3C23D70A, 0xBFA66666, 0xBF333333,
     0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FC00000, 0x3F000000, 0x3F000000,
     0xBFB33333, 0xBF666666, 0xC0000000, 0x3FB33333, 0x3FC00000, 0x40200000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF800000, 0xBFC00000, 0x3FB33333,
     0x3FC00000, 0x3FC00000, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD,
     0xBFC00000, 0x3FC00000, 0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E99999A,
     0xBFA66666, 0xBECCCCCD, 0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FCCCCCD,
     0x3F000000, 0x3E99999A, 0xC0066666, 0xBF4CCCCD, 0xBFA66666, 0x40066666,  /* fzgx-allow: A1 retail data bytes */
     0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD, 0xBFC00000, 0xBF800000,
     0xBFCCCCCD, 0x3FC00000, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3E99999A,
     0xC02CCCCD, 0xBF666666, 0xBFE66666, 0x402CCCCD, 0x3FB33333, 0x3FCCCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFCCCCCD, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3DCCCCCD, 0xC0000000, 0xBF4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xBFCCCCCD, 0x40000000, 0x40000000, 0x400CCCCD, 0x3F000000, 0x3E800000,
     0xC019999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x4019999A, 0x3FB33333, 0x3FCCCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3EE66666, 0xBFD9999A, 0xBF666666, 0xBFD9999A, 0x3FD9999A,
     0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFD9999A, 0xBF666666,
     0xBFCCCCCD, 0x3FCCCCCD, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E800000,
     0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FB33333, 0x40000000,
     0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333,
     0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD,
     0xBFCCCCCD, 0x3FB33333, 0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD,
     0xBFF33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FF33333, 0x3FB33333, 0x3FCCCCCD,
     0x3F000000, 0x3E99999A, 0xBFD9999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FD9999A,
     0x3FB33333, 0x3FF33333, 0x3F000000, 0x3E800000, 0xBFF33333, 0xBF4CCCCD,
     0xBFCCCCCD, 0x3FF33333, 0x3FCCCCCD, 0x3FCCCCCD, 0x3F000000, 0x3E99999A,
     0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3FCCCCCD,
     0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333,
     0x40000000, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD,
     0xBFCCCCCD, 0x3FB33333, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3E99999A,
     0xBFCCCCCD, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FCCCCCD, 0x3FD9999A, 0x3FCCCCCD,
     0x3F000000, 0x3EAE147B, 0xBFC00000, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FC00000,
     0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF333333,
     0xBFC00000, 0x3FE66666, 0x3F4CCCCD, 0x3F666666, 0x3F000000, 0x3EE66666,
     0xBFA66666, 0xBF800000, 0xBF4CCCCD, 0x3FA66666, 0x3F99999A, 0x3F4CCCCD,
     0x3F000000, 0x3EE66666, 0xBFB33333, 0xBF800000, 0xBFCCCCCD, 0x3FB33333,
     0x3FC00000, 0x3F333333, 0x3F000000, 0x3E99999A, 0xBFB33333, 0xBFC00000,
     0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3F19999A, 0x3F000000, 0x3ECCCCCD,
     0xBF99999A, 0xBF666666, 0xBFC00000, 0x3F99999A, 0x3FC00000, 0x3F666666,
     0x3F000000, 0x3E99999A, 0xBFA66666, 0xBF8CCCCD, 0xBFB33333, 0x3FA66666,
     0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD,
     0xBFA66666, 0x3FC00000, 0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD,
     0xBFB33333, 0xBFA66666, 0xC019999A, 0x3FB33333, 0x3FA66666, 0x3F800000,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xBFCCCCCD, 0xBFB33333, 0xBF4CCCCD, 0x3FCCCCCD,
     0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E4CCCCD, 0xBFD9999A, 0xBF99999A,
     0xBF99999A, 0x3FD9999A, 0x3F99999A, 0x3F4CCCCD, 0x3F000000, 0x3DCCCCCD,
     0xC0066666, 0xBF4CCCCD, 0xC0000000, 0x40066666, 0x3FC00000, 0x3F4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E800000, 0xBFE66666, 0xBF8CCCCD, 0xBFE66666, 0x3FE66666,
     0x3FE66666, 0x3F666666, 0x3F000000, 0x3E99999A, 0xBFF33333, 0xBF8CCCCD,
     0xBFD9999A, 0x3FF33333, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3EE66666,
     0xC00CCCCD, 0xBFA66666, 0xBFE66666, 0x400CCCCD, 0x3F8CCCCD, 0x3F333333,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E4CCCCD, 0xBF99999A, 0xBF4CCCCD, 0xC0200000, 0x3F99999A,  /* fzgx-allow: A1 retail data bytes */
     0x3FCCCCCD, 0x3F666666, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF99999A,  /* fzgx-allow: A1 retail data bytes */
     0xC0000000, 0x400CCCCD, 0x3F800000, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD, 0x3F8CCCCD, 0x3F4CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F000000, 0x3E99999A, 0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD,  /* fzgx-allow: A1 retail data bytes */
     0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFCCCCCD, 0xBFC00000,
     0xC0000000, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E800000,  /* fzgx-allow: A1 retail data bytes */
     0xBFCCCCCD, 0xBF8CCCCD, 0xBFF33333, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD,
     0x3F000000, 0x3E99999A, 0xC0000000, 0xBF8CCCCD, 0xBFC00000, 0x40000000,  /* fzgx-allow: A1 retail data bytes */
     0x3FB33333, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFC00000, 0xBF99999A,
     0xBFC00000, 0x3FC00000, 0x40066666, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD,
     0xBFCCCCCD, 0xBFB33333, 0xBFC00000, 0x3FCCCCCD, 0x3FA66666, 0x3F4CCCCD,
     0x3F000000, 0x3E19999A, 0xBFF33333, 0xBF99999A, 0xC0000000, 0x3FF33333,  /* fzgx-allow: A1 retail data bytes */
     0x3F99999A, 0x3F800000, 0x3F000000, 0x3EAE147B, 0xBFF33333, 0xBF800000,
     0xBFD9999A, 0x3FF33333, 0x3F800000, 0x3F333333, 0x4C6F6164, 0x696E6720,
     0x456D626C, 0x656D2E2E, 0x2E000000, 0x83478393, 0x8375838C, 0x838082F0,
     0x838D815B, 0x83689286, 0x82C582B7, 0x81420000, 0x53656C65, 0x63742061,  /* fzgx-allow: A1 retail data bytes */
     0x20506C61, 0x63652074, 0x6F205265, 0x67697374, 0x65722074, 0x68652045,
     0x6D626C65, 0x6D2E2000, 0x83478393, 0x8375838C, 0x838082F0, 0x936F985E,
     0x82B782E9, 0x8FEA8F8A, 0x82F09149, 0x91F082B5, 0x82C482AD, 0x82BE82B3,
     0x82A28142, 0x0, 0x52656D6F, 0x76652045, 0x6D626C65, 0x6D3F0000,
     0x83478393, 0x8375838C, 0x838082F0, 0x82CD82AA, 0x82B582DC, 0x82B782A9,
     0x81480000, 0x53656C65, 0x63742050, 0x61727473, 0x2E200000, 0x8370815B,  /* fzgx-allow: A1 retail data bytes */
     0x836382F0, 0x914991F0, 0x82B582C4, 0x82AD82BE, 0x82B382A2, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
     0x53656C65, 0x63742061, 0x6E20456D, 0x626C656D, 0x2E200000, 0x83478393,
     0x8375838C, 0x838082F0, 0x914991F0, 0x82B582C4, 0x82AD82BE, 0x82B382A2,
     0x81420000, 0x8FE38F91, 0x82AB8A6D, 0x94469286, 0x82C582B7, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
     0x4170706C, 0x7920456D, 0x626C656D, 0x2E200000, 0x83478393, 0x8375838C,
     0x838082F0, 0x935C82E8, 0x957482AF, 0x82DC82B7, 0x81420000, 0x436F6D70,  /* fzgx-allow: A1 retail data bytes */
     0x6C657469, 0x6E672070, 0x726F6365, 0x7373696E, 0x672E2E2E, 0x0,
     0x8F4997B9, 0x8F88979D, 0x928682C5, 0x82B78142, 0x0, 0x436F6E66,
     0x69726D69, 0x6E672073, 0x6176652E, 0x2E2E0000, 0x835A815B, 0x83758A6D,
     0x94469286, 0x82C582B7, 0x81420000},  /* fzgx-allow: A1 retail data bytes */
    {lbl_3_data_2DCC__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2DE0__fzgx_offset_0,
     lbl_3_data_2DFC__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2E24__fzgx_offset_0,
     lbl_3_data_2E54__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2E64__fzgx_offset_0,
     lbl_3_data_2E80__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2E90__fzgx_offset_0,
     lbl_3_data_2EAC__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2EC0__fzgx_offset_0,
     lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2EE0__fzgx_offset_0,
     lbl_3_data_2EF4__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2F04__fzgx_offset_0,
     lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0,
     lbl_3_data_2F20__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2F3C__fzgx_offset_0,
     lbl_3_data_2F50__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_2F64__fzgx_offset_0},
    {0x83AD2052, 0x6F746174, 0x65204D61, 0x6368696E, 0x65000000, 0x83AD208E,
     0xD45B82AD, 0x82E982DC, 0x5D82CC89, 0xF15B82A9, 0x82A25D93, 0x5D5B82C4,
     0x82F15D00, 0x83A6204D, 0x6F766520, 0x43616D65, 0x72610000, 0x83A62083,
     0x4A838183, 0x8982CC88, 0xDA5B82A2, 0x5D93AE5B, 0x82C782A4, 0x5D000000,
     0x83A183AF, 0x205A6F6F, 0x6D000000, 0x83A183AF, 0x20835981, 0x5B838000,
     0x83A42050, 0x72657669, 0x65770000, 0x83A42083, 0x76838C83, 0x72838581,
     0x5B000000, 0x83B283B4, 0x20496E63, 0x72656173, 0x652F5265, 0x64756365,
     0x20456D62, 0x6C656D20, 0x53697A65, 0x0, 0x83B283B4, 0x20834783,
     0x93837583, 0x8C838082, 0xCC8A675B, 0x82A982AD, 0x5D91E55B, 0x82BE82A2,
     0x5D81458F, 0x6B5B82B5, 0x82E382AD, 0x205D8FAC, 0x5B2082B5, 0x82E582A4,
     0x5D000000, 0x839F2050, 0x61737465, 0x0, 0x839F2093, 0x5C5B82CD,
     0x5D82E900, 0x839F2050, 0x65656C20, 0x6F666600, 0x839F2082, 0xCD82AA82,
     0xB7000000},
    {lbl_3_data_3068__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_307C__fzgx_offset_0,
     lbl_3_data_309C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_30AC__fzgx_offset_0,
     lbl_3_data_30C8__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_30D4__fzgx_offset_0,
     lbl_3_data_30E0__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_30EC__fzgx_offset_0,
     lbl_3_data_30FC__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_3120__fzgx_offset_0,
     lbl_3_data_315C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_3168__fzgx_offset_0,
     lbl_3_data_3174__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_1A6C__fzgx_offset_0, lbl_3_data_3180__fzgx_offset_0},
    {0x0},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_F984__fzgx_offset_0},
    {0x1},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_FD30__fzgx_offset_0},
    {0x2},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_104C4__fzgx_offset_0},
    {0x3},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_10260__fzgx_offset_0},
    {0x4},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_106FC__fzgx_offset_0},
    {0x5},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_10B68__fzgx_offset_0},
    {0x6},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_10CB8__fzgx_offset_0},
    {0x7},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_118BC__fzgx_offset_0},
    {0x8},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_1180C__fzgx_offset_0},
    {0x9},
    {lbl_3_data_1A6C__fzgx_offset_0, fn_3_113AC__fzgx_offset_0}
}};
static union { char v[4]; u32 w[1]; } fzgx_pool_init_fzgx_format = {{0x25, 0x73, 0x0A}};



#define fzgx_data_4 fzgx_pool_init_fzgx_data_4.v
#define fzgx_text_240 fzgx_pool_init_fzgx_text_240.v
#define fzgx_data_258 fzgx_pool_init_fzgx_data_258.v
#define fzgx_text_27C fzgx_pool_init_fzgx_text_27C.v
#define fzgx_data_294 fzgx_pool_init_fzgx_data_294.v
#define fzgx_text_2B8 fzgx_pool_init_fzgx_text_2B8.v
#define fzgx_data_2D0 fzgx_pool_init_fzgx_data_2D0.v
#define fzgx_text_304 fzgx_pool_init_fzgx_text_304.v
#define fzgx_data_31C fzgx_pool_init_fzgx_data_31C.v
#define fzgx_text_354 fzgx_pool_init_fzgx_text_354.v
#define fzgx_data_36C fzgx_pool_init_fzgx_data_36C.v
#define fzgx_text_3A4 fzgx_pool_init_fzgx_text_3A4.v
#define fzgx_data_3BC fzgx_pool_init_fzgx_data_3BC.v
#define fzgx_text_3F8 fzgx_pool_init_fzgx_text_3F8.v
#define fzgx_data_410 fzgx_pool_init_fzgx_data_410.v
#define fzgx_text_44C fzgx_pool_init_fzgx_text_44C.v
#define fzgx_data_464 fzgx_pool_init_fzgx_data_464.v
#define fzgx_format fzgx_pool_init_fzgx_format.v
inline Obj_3_bss_7EDC0_At0 *card_slot(u32 offset);
inline s32 clamp_menu(s32 n);
#undef fzgx_data_4
#undef fzgx_text_240
#undef fzgx_data_258
#undef fzgx_text_27C
#undef fzgx_data_294
#undef fzgx_text_2B8
#undef fzgx_data_2D0
#undef fzgx_text_304
#undef fzgx_data_31C
#undef fzgx_text_354
#undef fzgx_data_36C
#undef fzgx_text_3A4
#undef fzgx_data_3BC
#undef fzgx_text_3F8
#undef fzgx_data_410
#undef fzgx_text_44C
#undef fzgx_data_464
#undef fzgx_format
struct fn_3_D9A0_lbl_3_bss_87000_0_E12 {
    u16 unk_0;
    u16 pad_2;
    u8 *unk_4;
    void **unk_8;
};
struct fn_3_D9A0_lbl_3_bss_87000 {
    struct fn_3_D9A0_lbl_3_bss_87000_0_E12 unk_0[1];
};
#pragma section code_type ".fzgxpool"
void fzgx_fn_3_D9A0_pool_tail(void);
#pragma section code_type ".text"
inline f32 packet_x(s16 x, f32 offset);
inline s32 packet_offset(s32 x, s32 offset);
inline s32 clamp15(s32 n);
void fn_3_D9A0(void);
typedef struct CustomizeSlot {
    u8 pad[5];
    u8 field5;
    u8 tail[0x81c0 - 6];
} CustomizeSlot;
#ifdef __MWERKS__
typedef struct CustomizeHead {
    u8 pad_1C[0x1c];
    s16 unk_1C;
    u8 pad_1e[0x28];
    u8 unk_46;
    u8 pad_47[0x21];
} CustomizeHead;
#else
typedef Obj_3_bss_7EDD8 CustomizeHead;
#endif
typedef void (*Callback)(void);
#ifdef __MWERKS__
CustomizeSlot *fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0;
u32 fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_4;
uptr fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8;
Car *fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0;
u32 fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4;
u32 fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_8;
CustomizeHead fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0;
Obj_3_bss_7EE40 fn_3_C400__fzgx_obj_lbl_3_bss_7EE40;
u32 fn_3_C400__fzgx_obj_lbl_3_bss_87000[16];
u32 fn_3_C400__fzgx_obj_lbl_3_bss_87040[0x81c0/4];
#else
#define fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0 (*(CustomizeSlot **)&lbl_3_bss_7EDC0.unk_0)
#define fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_4 (*(u32 *)lbl_3_bss_7EDC0.pad_4)
#define fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8 (lbl_3_bss_7EDC0.unk_8)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0 (*(Car **)&EMB_PREVIEW_CAR.unk_0)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4 (*(uptr *)&EMB_PREVIEW_CAR.unk_4)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_8 (*(u32 *)&EMB_PREVIEW_CAR.unk_8)
#define fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0 lbl_3_bss_7EDD8
FZGX_OWNER(lbl_3_bss_7EE40);
#define fn_3_C400__fzgx_obj_lbl_3_bss_7EE40 (*(Obj_3_bss_7EE40 *)(lbl_3_bss_7EE40__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_87000);
#define fn_3_C400__fzgx_obj_lbl_3_bss_87000 (*(u32 (*)[16])(lbl_3_bss_87000__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_87040);
#define fn_3_C400__fzgx_obj_lbl_3_bss_87040 (*(u32 (*)[8304])(lbl_3_bss_87040__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
typedef struct { u8 bytes[0x1042c]; Callback draw; u8 tail[0x10]; } Context;
Context fn_3_C400__fzgx_obj_lbl_3_bss_8F200;
#else
FZGX_OWNER(lbl_3_bss_8F200);
#define fn_3_C400__fzgx_obj_lbl_3_bss_8F200 (*(CustomizeMachineSlot *)lbl_3_bss_8F200__fzgx_owner)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void bss_prime(void);
#pragma section code_type ".text"
#endif
void fn_3_E5D4();
typedef struct { f32 v[4][4]; } Matrix44;
typedef struct { f32 v[3][4]; } Matrix34;









#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_3(volatile f32 *f, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#endif
#define MEM(T,p,o) (*(T *)((u8 *)(p) + (o)))
#define F(o) MEM(f32,pool,o)
#define STATE ((Obj_3_bss_7EDD8 *)&fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0)
#define CAR fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0
#define SRC ((u8 *)fn_3_C400__fzgx_obj_lbl_3_bss_87040)
#define CTX ((u8 *)&fn_3_C400__fzgx_obj_lbl_3_bss_8F200)
#ifdef __MWERKS__
#define CTX_DRAW MEM(Callback, CTX, 0x1042c)
#else
#define CTX_DRAW (*(Callback *)&fn_3_C400__fzgx_obj_lbl_3_bss_8F200.unk_1042C)
#endif
#define SLOT(i) ((u8 *)&lbl_3_bss_7EE40[i])
#define BIT(v,n) __rlwnm(v,n,31,31)
#define clamp_fade(x) ((x) < 0 ? 0.0f : (f32)(x) > 10.0f ? 10.0f : (f32)(x))
void fn_3_E6F8(void);
#undef MEM
#undef F
#undef STATE
#undef CAR
#undef SRC
#undef CTX
#undef CTX_DRAW
#undef SLOT
#undef BIT
#undef clamp_fade
#define F(off) ((off) == 0x14 ? 20.0f : (off) == 0x3c ? 0.5f : (off) == 0xf8 ? 360.0f : (off) == 0xfc ? 30.0f : (off) == 0x108 ? 0.90625f : (off) == 0x110 ? 0.9375f : (off) == 0x188 ? 354.0f : (off) == 0x18c ? 310.0f : (off) == 0x190 ? 365.0f : (off) == 0x194 ? 143.0f : (off) == 0x198 ? 19.2999f : (off) == 0x19c ? 0.01f : (off) == 0x1a0 ? 0.75f : (off) == 0x1a4 ? 351.0f : (off) == 0x1a8 ? 387.0f : (off) == 0x1ac ? 0.6f : (off) == 0x1b0 ? 0.7f : (off) == 0x1b4 ? 348.0f : 384.0f)
#define COPY() (packet = *(FontDrawPacket *)&lbl_1_rodata_26F8)
#define TEXT(off) ((const char *)lbl_3_data_318C[lbl_801A66B4 + (off) / 4])
inline Obj_3_bss_7EE40 *fn_3_F044_slot(u32 index);
#define SLOT() fn_3_F044_slot(lbl_3_bss_7EDD8.unk_15)
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_4(volatile f32 *f, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
void fn_3_F044(void);
#undef F
#undef COPY
#undef TEXT
#undef SLOT
struct CustomizeData {
    u8 pad34[0x34];
    f32 value34;
#ifdef __MWERKS__
    u8 pad1ac[0x174];
    f32 value1ac;
    u8 pad1bc[0xc];
    u32 value1bc;
    f32 value1c0;
#endif
};
#ifdef __MWERKS__
#define FN_3_F878_POOL(p, m) (p)->m
#else
extern const f32 lbl_3_rodata_434;
extern const u32 lbl_3_rodata_444;
extern const f32 lbl_3_rodata_448;
#define FN_3_F878_POOL(p, m) FN_3_F878_POOL_##m
#define FN_3_F878_POOL_value1ac lbl_3_rodata_434
#define FN_3_F878_POOL_value1bc lbl_3_rodata_444
#define FN_3_F878_POOL_value1c0 lbl_3_rodata_448
#endif
void fn_3_F878(void);
s16 fn_3_F948(MemCardSlot *slot);

/* fzgx:begin fn_3_E5D4 */
#ifdef __MWERKS__
#else
#endif
#ifdef __MWERKS__
#else
#define fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0 (*(CustomizeSlot **)&lbl_3_bss_7EDC0.unk_0)
#define fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_4 (*(u32 *)lbl_3_bss_7EDC0.pad_4)
#define fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8 (lbl_3_bss_7EDC0.unk_8)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0 (*(Car **)&EMB_PREVIEW_CAR.unk_0)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4 (*(uptr *)&EMB_PREVIEW_CAR.unk_4)
#define fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_8 (*(u32 *)&EMB_PREVIEW_CAR.unk_8)
#define fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0 lbl_3_bss_7EDD8
#define fn_3_C400__fzgx_obj_lbl_3_bss_7EE40 (*(Obj_3_bss_7EE40 *)(lbl_3_bss_7EE40__fzgx_owner + 0x0))
#define fn_3_C400__fzgx_obj_lbl_3_bss_87000 (*(u32 (*)[16])(lbl_3_bss_87000__fzgx_owner + 0x0))
#define fn_3_C400__fzgx_obj_lbl_3_bss_87040 (*(u32 (*)[8304])(lbl_3_bss_87040__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
#else
#define fn_3_C400__fzgx_obj_lbl_3_bss_8F200 (*(CustomizeMachineSlot *)lbl_3_bss_8F200__fzgx_owner)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void bss_prime(void) {
    volatile u32 sink; /* fzgx-allow: S2 preserve native BSS first-use layout */
    sink = (uptr)fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0;
    sink = fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_4;
    sink = fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8;
    sink = (uptr)fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0;
    sink = fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4;
    sink = fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_8;
    sink = fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0.unk_46;
    sink = *(u8 *)&fn_3_C400__fzgx_obj_lbl_3_bss_7EE40;
    sink = *(u8 *)&fn_3_C400__fzgx_obj_lbl_3_bss_87000;
    sink = *(u8 *)&fn_3_C400__fzgx_obj_lbl_3_bss_87040;
    sink = *(u8 *)&fn_3_C400__fzgx_obj_lbl_3_bss_8F200;
}
#pragma section code_type ".text"
#endif
void fn_3_E5D4() {
#ifdef __MWERKS__
    u8 work[0x440] __attribute__((aligned(32)));
#else
    CustomizeEntry work __attribute__((aligned(32)));
#endif

    if (fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0[fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0.unk_46].field5 < 0x29) {
        fn_1_870BC(fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0, 0, (sptr)fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0, 0, 1, lbl_3_rodata_378);
        if (fn_3_F948((MemCardSlot *)((u8 *)lbl_3_bss_7EE40 + 0x20)) && fn_3_C400__lbl_3_bss_7EDD8__fzgx_offset_0.unk_1C == 0) {
            fn_1_87238(fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_0, 0, lbl_3_rodata_378);
        }
    } else {
#ifdef __MWERKS__
        fn_80008BEC(work, 0, 0x440);
        *(u32 *)(work + 0x390) |= 0x4000000;
        *(u32 *)(work + 0x3a0) = fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8;
        *(u32 *)(work + 0x3a4) = fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4;
        *(u16 *)(work + 0x3ba) = 0;
#else
        fn_80008BEC(&work, 0, CUSTOMIZE_ENTRY_SIZE);
        work.unk_390 |= 0x4000000;
        work.unk_3A0 = (void *)fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8;
        work.unk_3A4 = (void *)fn_3_C400__lbl_3_bss_7EDCC__fzgx_offset_4;
        work.lod = 0;
#endif
        fn_1_151BDC(lbl_3_bss_7EE40);
        fn_1_14E2DC((void *)fn_3_C400__lbl_3_bss_7EDC0__fzgx_offset_8, 0, lbl_3_rodata_378);
    }
}
/* fzgx:end fn_3_E5D4 */

/* fzgx:begin fn_3_F948 */
s16 fn_3_F948(MemCardSlot *slot) {
    s16 i;
    s16 count = 0;
    i = 0;

    while (i < 4) {
        if (slot->flags & (1u << 31)) {
            count++;
        }
        slot++;
        i++;
    }
    return count;
}
/* fzgx:end fn_3_F948 */
