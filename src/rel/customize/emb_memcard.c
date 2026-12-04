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
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail loads &lbl_3_bss_7ED58 into r3 for these calls, but
 * the definition (memcard.c) takes no parameter */
extern void fn_1_BC29C(MemcardWork *work);
#define EMB_BC29C_CALL(arg) fn_1_BC29C(arg)
#else
extern void fn_1_BC29C(void);
#define EMB_BC29C_CALL(arg) fn_1_BC29C()
#endif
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
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: fn_1_49514 takes the colour by value (MWCC passes a
 * pointer to a copy); the callers keep it as an RGBA word, so MWCC keeps the word's address */
extern void fn_1_49514(u32 *);
#define FONT_COLOR_ARG(w) (&(w))
#else
#define FONT_COLOR_ARG(w) font_color_word(w)
#endif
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

/* fzgx:begin fn_3_BD98 */
MemcardWork lbl_3_bss_7ED58;
uptr *lbl_3_bss_7EDA0;

void (*lbl_3_data_1958[6])(void) = {
    fn_3_C128, fn_3_C188, fn_3_C234, fn_3_C28C, fn_3_C328, fn_3_C3B4,
};
char *lbl_3_data_19F8[6] = {
    "EMB_MEMCARD_WAIT",
    "EMB_MEMCARD_ACTION_INIT",
    "EMB_MEMCARD_SAVE_PROC",
    "EMB_MEMCARD_LOAD_PROC",
    "EMB_MEMCARD_DEL_PROC",
    "EMB_MEMCARD_FINISH",
};
s32 lbl_3_data_1A10 = -1;
s32 lbl_3_data_1A14 = -1;
s32 lbl_3_data_1A18 = -1;

void fn_3_BD98(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_3_bss_7ED58);
    lbl_3_bss_7ED58.flags |= 0x10;
    lbl_3_bss_7ED58.mode = 9;
    lbl_3_data_1A18 = 0;
    lbl_3_data_1A10 = fn_3_1307C() & 0xff;
    lbl_3_bss_7EDA0 = lbl_3_bss_A1784;
}
/* fzgx:end fn_3_BD98 */

/* fzgx:begin fn_3_BE10 */
void fn_3_BE10(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_3_bss_7ED58);
    lbl_3_bss_7ED58.flags |= 0x10;
    lbl_3_bss_7ED58.mode = 10;
    lbl_3_data_1A18 = 0;
    lbl_3_data_1A10 = fn_3_1307C() & 0xff;
    lbl_3_bss_7EDA0 = lbl_3_bss_A1784;
}
/* fzgx:end fn_3_BE10 */

/* fzgx:begin fn_3_BE88 */
void fn_3_BE88(void) {
    if (fn_1_4C10() == 0) {
        if (lbl_3_data_1A18 >= 0) {
            lbl_3_data_1A14 = lbl_3_data_1A18;
            lbl_3_data_1A18 = -1;
        }
        lbl_3_data_1958[lbl_3_data_1A14]();
    }
}
/* fzgx:end fn_3_BE88 */

/* fzgx:begin fn_3_BEF0 */
void fn_3_BEF0(void) {
    EMB_BC29C_CALL(&lbl_3_bss_7ED58);
    fn_1_B9C0C();
}
/* fzgx:end fn_3_BEF0 */

/* fzgx:begin fn_3_BF1C */
void fn_3_BF1C(void) {
    s32 mode;

    if (lbl_3_bss_A1798 == 0) {
        return;
    }
    fn_1_4FD64();
    fn_80074918(0, 7, 0);
    fn_80074788(1);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 0xFF, 0xFF, 4);
    fn_80072C24(0, 0xF, 0xF, 0xF, 2);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 1);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80072864(2);
    fn_8007245C(0x200);
    {
        EmbColor color = {0x00, 0x00, 0x00, 0xA0};

        fn_800371F8(1, color);
    }
    fn_8003462C(0x80, 7, 4);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(-1.0f);
    GX_WRITE_F32(640.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(-1.0f);
    GX_WRITE_F32(640.0f);
    GX_WRITE_F32(480.0f);
    GX_WRITE_F32(-1.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(480.0f);
    GX_WRITE_F32(-1.0f);
    if (fn_1_B7C00() != 0) {
        return;
    }
    mode = lbl_3_data_1A14;
    if (mode == 5 || (u32)(mode - 2) <= 1 || mode == 4) {
        return;
    }
    fn_1_BC310(&lbl_3_bss_7ED58);
}
/* fzgx:end fn_3_BF1C */

/* fzgx:begin fn_3_C128 */
void fn_3_C128(void) {
    s16 result;

    lbl_3_bss_A179C = 0;
    result = fn_1_BA144(&lbl_3_bss_7ED58);
    if (result == 0) {
        lbl_3_data_1A18 = 1;
    } else if (result == 1) {
        lbl_3_bss_A179C = 1;
    }
}
/* fzgx:end fn_3_C128 */

/* fzgx:begin fn_3_C188 */
void fn_3_C188(void) {
    s8 status;

    status = lbl_3_bss_7ED58.status;
    if (status == 1) {
        lbl_3_bss_7ED58.buffer = lbl_3_bss_7EDA0[lbl_3_data_1A10];
        lbl_3_bss_7ED58.size = 0x2000;
        lbl_3_bss_7ED58.unk_10 = 4;
        lbl_3_data_1A18 = 2;
    } else if (status == 2) {
        lbl_3_data_1A18 = 3;
    } else if (status == 8) {
        lbl_3_data_1A18 = 4;
    }
    fn_1_C0510(&lbl_3_bss_7ED58);
}
/* fzgx:end fn_3_C188 */

/* fzgx:begin fn_3_C234 */
void fn_3_C234(void) {
    if (!fn_1_B7C00()) {
        if (fn_1_B7CD4() == 0) {
            OSReport("result_code: %d\n", fn_1_B7C5C());
        }
        lbl_3_data_1A18 = 5;
    }
}
/* fzgx:end fn_3_C234 */

/* fzgx:begin fn_3_C28C */
void fn_3_C28C(void) {
    MemcardWork *work = &lbl_3_bss_7ED58;

    fn_80008BA8((void *)lbl_3_bss_7EDA0[lbl_3_data_1A10], (void *)work->buffer, work->size);
    if (work->buffer != 0) {
        fn_1_46B4(lbl_801A6410, (void *)work->buffer, "emb_memcard.c", 316);
        work->buffer = 0;
        work->size = 0;
    }
    lbl_3_data_1A18 = 5;
}
/* fzgx:end fn_3_C28C */

/* fzgx:begin fn_3_C328 */
void fn_3_C328(void) {
    MemcardWork *work;

    if (!fn_1_B7C00()) {
        work = &lbl_3_bss_7ED58;
        fn_1_C1394(work);
        if (work->buffer != 0) {
            fn_1_46B4(lbl_801A6410, (void *)work->buffer, "emb_memcard.c", 340);
            work->buffer = 0;
            work->size = 0;
        }
        lbl_3_data_1A18 = 0;
    }
}
/* fzgx:end fn_3_C328 */

/* fzgx:begin fn_3_C3B4 */
void fn_3_C3B4(void) {
    EMB_BC29C_CALL(&lbl_3_bss_7ED58);
    fn_1_B9C0C();
    lbl_3_bss_A179C = 1;
    lbl_3_data_1A14 = -1;
    lbl_3_data_1A18 = -1;
}
/* fzgx:end fn_3_C3B4 */

/* fzgx:begin fn_3_C400 */
#define DRAW() fn_1_4F734(&pkt)
#define INIT() (pkt = *(FontDrawPacket *)lbl_1_rodata_26F8)
/* Pool primer: retail lays the TU literal pool out in first-use order, so the
 * loop's 129/15 come before 10/0 (the loop hoists them). Reference the
 * literals in retail order first; the section is dropped at integration. */
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_pool_fn_3_C400(void) {
    fzgx_pool_sink(50.0f);
    fzgx_pool_sink(500.0f);
    fzgx_pool_sink(31.2f);
    fzgx_pool_sink(312.0f);
    fzgx_pool_sink(68.0f);
    fzgx_pool_sink(20.0f);
    fzgx_pool_sink(96.0f);
    fzgx_pool_sink(1.36f);
    fzgx_pool_sink(161.0f);
    fzgx_pool_sink(1.015625f);
    fzgx_pool_sink(129.0f);
    fzgx_pool_sink(15.0f);
    fzgx_pool_sink(10.0f);
    fzgx_pool_sink(0.0f);
    fzgx_pool_sink(86.0f);
    fzgx_pool_sink(0.5f);
    fzgx_pool_sink(139.0f);
    fzgx_pool_sink(75.0f);
}
#pragma section code_type ".text"
#endif
#pragma opt_propagation off
void fn_3_C400() {
    u8 *p_lbl_1_rodata_26F8;
    s32 v12;
#define v7 (v6 + 169) /* recomputed expression: retail keeps it as a CSE web above the locals */
    s32 left;
    s32 right;
    s32 offset;
    s32 v0;
    s32 clamped;
    s32 c;
    s32 clamped2;
    s32 c2;
    f32 v35;
    f32 x;
    f32 v37;
    f32 v38;
    f32 v39;
    f32 v36;
    s32 v47;
    s32 alpha;
    Obj_3_bss_7EE40 *slot;
    s16 v6;
    s32 v40;
    s16 v1;
    s16 v50;
    s16 v51;
    FontDrawPacket pkt;
    v6 = 0;
    v40 = 0;
    if ((s8)fn_1_A5DC4() != 0) {
        v0 = lbl_3_bss_7EDD8.unk_24;
        c = v0 - 5;
        if (c < 0) clamped = 0;
        else { clamped = 10; if (c <= 10) clamped = c; }
        offset = ((f32)(50.0f * clamped) - 500.0f);
        c = v0 - 15;
        if (c < 0) clamped = 0;
        else { clamped = 10; if (c <= 10) clamped = c; }
        v1 = clamped;
    } else {
        v0 = lbl_3_bss_7EDD8.unk_24;
        c2 = v0 - 5;
        if (c2 < 0) clamped2 = 0;
        else { clamped2 = 10; if (c2 <= 10) clamped2 = c2; }
        offset = ((f32)(31.2f * clamped2) - 312.0f);
        c2 = v0 - 15;
        if (c2 < 0) clamped2 = 0;
        else { clamped2 = 10; if (c2 <= 10) clamped2 = c2; }
        v1 = clamped2;
    }
    v6 = offset;
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 68.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 0, 144, 28);
        DRAW();
    }
    v12 = v6 + 313;
    if (v12 >= 0) {
        INIT();
        pkt.flags = 5;
        pkt.image = 0x8924;
        pkt.x = v7;
        pkt.y = 68.0f;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 0, 144, 28);
        DRAW();
    }
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 96.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        DRAW();
    }
    if (v12 >= 0) {
        INIT();
        x = v7;
        pkt.image = 0x8924;
        pkt.y = 96.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        DRAW();
    }
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 161.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 32, 144, 12);
        DRAW();
    }
    if (v12 >= 0) {
        INIT();
        x = v7;
        pkt.image = 0x8924;
        pkt.y = 161.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 32, 144, 12);
        DRAW();
    }
    alpha = v1 * 65535;
    v35 = 1.015625f;
    v36 = 10.0f;
    v37 = v35 * v1;
    v39 = v37 / v36;
    p_lbl_1_rodata_26F8 = lbl_1_rodata_26F8;
    v40 = 0;
    while ((u8)v40 < 4) {
        pkt = *(FontDrawPacket *)p_lbl_1_rodata_26F8;
        if ((s8)fn_1_A5DC4() != 0 && (u8)v40 == 0)
            pkt.x = ((u8)v40 * 69 + 65);
        else
            pkt.x = ((u8)v40 * 69 + 66);
        pkt.y = 129.0f;
        pkt.z = 15.0f;
        v38 = 0.0f;
        pkt.flags = 10;
        if ((s8)fn_1_A5DC4() != 0) {
            if ((u8)v40 != 0)
                pkt.scale_x = v1 / 10.0f;
            else
                pkt.scale_x = v1 / 10.0f;
        } else {
            pkt.scale_x = v37 / 10.0f;
        }
        pkt.scale_y = v39;
        pkt.rotation_z = (alpha / v36);
        if (v38 != pkt.scale_x && v38 != pkt.scale_y) {
            slot = (Obj_3_bss_7EE40 *)((u8 *)&lbl_3_bss_7EE40 + (u8)v40 * 0x2060);
            if (slot->unk_24 & 0x80000000) {
                fn_1_4FC50(&pkt, 5, 64, 64, (u8 *)slot + 128);
            } else {
                pkt.image = 0x8916;
                pkt.scale_x = v1 / v36;
                pkt.scale_y = pkt.scale_x;
                DRAW();
            }
        }
        v40++;
    }
    v47 = lbl_3_bss_7EDD8.unk_15 * 69;
    v50 = v47 + 21;
    v51 = v47 + 77;
    INIT();
    pkt.image = 0x890B;
    if ((left = v50 + v6) + fn_1_48690(0x890B) >= 0) {
        x = left;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 5;
        DRAW();
    }
    if ((right = v51 + v6) + fn_1_48690(0x890B) >= 0) {
        x = right;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 5;
        pkt.flags |= 0x80000;
        DRAW();
    }
    if (left + fn_1_48690(0x890B) >= 0) {
        x = left;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 0x100005;
        DRAW();
    }
    if (right + fn_1_48690(0x890B) >= 0) {
        x = right;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags |= 0x80000;
        DRAW();
    }
    if (v6 + 38 + fn_1_48690(0x8914) >= 0) {
        INIT();
        x = (v6 + 38);
        pkt.image = 0x8914;
        pkt.y = 75.0f;
        pkt.x = x;
        pkt.z = 10.0f;
        pkt.flags = 5;
        DRAW();
    }
}

#undef v7
#undef DRAW
#undef INIT
#pragma opt_propagation reset
/* fzgx:end fn_3_C400 */

/* fzgx:begin fn_3_CE94 */
#pragma section code_type ".fzgxpool"
static const unsigned long fn_3_C400__fzgx_pool_table2[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_C400__fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
static const unsigned long fn_3_C400__fzgx_pool_table3[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const unsigned long *volatile cp; cp = fn_3_C400__fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
static const unsigned long fn_3_C400__fzgx_pool_table4[1] = {0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_C400__fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 185.0f;
    s = 180.0f;
    s = 276.0f;
    s = 116.0f;
    s = 7.0f;
    s = 205.0f;
    s = 11.399999618530273f;
    s = 40.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 274.0f;
    s = 0.5833333134651184f;
    s = 0.5416666865348816f;
    s = 0.4583333432674408f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

struct fn_3_CE94_lbl_3_bss_7EE40_0_E8288 {
    u8 pad_0[0x24];
    u32 unk_24;
    u8 pad_28[0x2038];
};
struct fn_3_CE94_Copy88 { u32 a[22]; };
struct fn_3_CE94_CardSlot { u8 pad_0[5]; u8 unk_5; u8 pad_6[2]; u8 unk_8; u8 pad_9[0x81C0 - 9]; };
struct fn_3_CE94_lbl_3_rodata_288 {
    f32 unk_0; f32 unk_4; f32 unk_8; f32 unk_C;
    u8 pad_10[4]; f32 unk_14; u8 pad_18[0x14]; f32 unk_2C;
    f32 unk_30; f32 unk_34; u8 pad_38[4]; f32 unk_3C;
    u8 pad_40[8]; f64 unk_48;
    u32 unk_50; u32 unk_54; u32 unk_58;
    f32 unk_5C; f32 unk_60; f32 unk_64; f32 unk_68;
    f32 unk_6C; f32 unk_70; f32 unk_74; f32 unk_78;
    f32 unk_7C; f32 unk_80; f32 unk_84; f32 unk_88;
    f32 unk_8C; f32 unk_90; f32 unk_94; f64 unk_98;
};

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
static u32 fn_3_C400__fzgx_pool_init_fzgx_data_464_head[6] = {
    0x4E4F0000, 0x82A282A2, 0x82A60000, 0x59455300, 0x82CD82A2, 0x0
};
typedef struct { char *first[6]; char *second[6]; } TextTable;
#ifdef __MWERKS__
static TextTable fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_texts = {
    {(char *)lbl_3_data_1EA4__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1EA8__fzgx_offset_0},
    {(char *)lbl_3_data_1EB0__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1EB4__fzgx_offset_0}
};
#else
/* read-only copy of the retail table; lbl_3_data_1EB4 holds the same pointers */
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
static union { char v[4]; u32 w[1]; } fzgx_pool_init_fzgx_format = {{0x25, 0x73, 0x0A}};  /* fzgx-allow: A1 retail data bytes and bindings */
static union { u8 v[12]; u32 w[3]; } fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_on = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x2F, 0x62, 0x63, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x2F, 0x00, 0x00
}};
static union { u8 v[12]; u32 w[3]; } fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_off = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x2F, 0x62, 0x63, 0x66, 0x66, 0x66, 0x32, 0x30, 0x30, 0x2F, 0x00, 0x00
}};
static union { u8 v[20]; u32 w[5]; } fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_fmt2 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x20, 0x20, 0x20, 0x20, 0x25, 0x73, 0x25, 0x73, 0x25, 0x73,
    0x0A, 0x00, 0x00, 0x00
}};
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
static inline Obj_3_bss_7EDC0_At0 *card_slot(u32 offset) { return (Obj_3_bss_7EDC0_At0 *)((u8 *)lbl_3_bss_7EDC0.unk_0 + offset); }
#pragma opt_pointer_analysis on
static inline s32 clamp_menu(s32 n) { return n < 0 ? 0 : n > 10 ? 10 : n; }
#pragma opt_lifetimes off
void fn_3_CE94(s16 arg3) {
    Obj_3_bss_7EDD8 *p_lbl_3_bss_7EDD8;
    s16 v0;
    s32 v1;
    s32 v2;
    u32 v5;
    f64 v6;
    f32 v7;
    f32 v8;
    f32 v9;
    u32 v10;
    f64 v12;
    f32 v13;
    u32 v14;
    f64 v15;
    FontDrawPacket loc_14;
    char buffer[256];
    u32 color0, color1, color2;

    struct { s32 value; } x0;
    s32 y0, y1, y2;
    s32 x1;
    u8 *slot;
    s32 t0;
    s32 x2;
    s16 dy0, dy1;
    t0 = fn_1_A5DC4();
    v0 = arg3;
    if ((s8)t0 != 0) {
        v1 = lbl_3_bss_7EDD8.unk_24 - 5;
        v0 = (f32)(50.0f * clamp_menu(v1)) - 500.0f;
    } else {
        v2 = lbl_3_bss_7EDD8.unk_24 - 5;
        v0 = (f32)(31.2f * clamp_menu(v2)) - 312.0f;
    }
    loc_14 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v5 = 0x8918;
    v6 = 4503601774854144.0;
    loc_14.image = v5;
    v7 = (v0 + 38);
    loc_14.x = v7;
    loc_14.y = 185.0f;
    loc_14.z = 15.0f;
    loc_14.flags = 5;
    fn_1_4F734(&loc_14);
    loc_14 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v8 = 7.0f;
    v9 = (v0 + 30);
    loc_14.image = 12;
    loc_14.x = v9;
    loc_14.y = 180.0f;
    loc_14.z = 20.0f;
    loc_14.flags = 5;
    fn_1_50190(&loc_14, 276.0f, 116.0f, v8, v8, v8, v8);
    loc_14 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v10 = v0 + 32;
    v12 = 4503601774854144.0;
    loc_14.image = 0x8921;
    v13 = (s32)v10;
    loc_14.x = v13;
    loc_14.y = 205.0f;
    loc_14.z = 15.0f;
    fn_1_51678(&loc_14, 12, 7, 22, 2, 2);
    loc_14.flags = 5;
    loc_14.scale_x = 11.4f;
    fn_1_4F734(&loc_14);
    p_lbl_3_bss_7EDD8 = (Obj_3_bss_7EDD8 *)&lbl_3_bss_7EDD8;
    if (card_slot(p_lbl_3_bss_7EDD8->unk_46 * 0x81C0)->unk_8 > 1) {
        if (*(u32 *)((u8 *)&((Obj_3_bss_7EE40 *)&lbl_3_bss_7EE40)->unk_24 + p_lbl_3_bss_7EDD8->unk_15 * 0x2060) & 0x80000000 ||
            (p_lbl_3_bss_7EDD8->unk_C & 0x18000000)) {
            loc_14 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
            v14 = 0x891E;
            v15 = 4503601774854144.0;
            loc_14.image = v14;
            loc_14.x = (s32)v10;
            loc_14.y = (lbl_3_bss_7EDD8.unk_1C * 25 + 214);
            loc_14.z = 15.0f;
            *(f32 *)((u8 *)&loc_14 + 0x2C) = 0.5f;
            if ((__rlwnm(lbl_3_bss_7EDD8.unk_C, 32 - (28), 31, 31))) {
                loc_14.color[0] = (40.0f + (f32)(40.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.color[1] = (80.0f + (f32)(80.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.color[2] = (80.0f + (f32)(80.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.flags = 5;
            } else {
                loc_14.color[0] = 80;
                loc_14.color[1] = 160;
                loc_14.color[2] = 160;
                loc_14.flags = 5;
            }
            fn_1_50164(&loc_14, 274.0f, 20.0f, 0.0f, 0.0f);
        }
    }
    fn_1_49410();
    color0 = fn_3_C400__fzgx_pool_table2[0];
    fn_1_49514(FONT_COLOR_ARG(color0));
    fn_1_495C8(0);
    fn_1_4954C(10.0f);
    if (*(&lbl_3_bss_7EDC0.unk_0->unk_5 + p_lbl_3_bss_7EDD8->unk_46 * 0x81C0) >= 41) {
        if (lbl_801A66B4 != 5) {
            dy0 = -2;
            fn_1_49590(0.5f);
            fn_1_495B0(0x80000000);
            fn_1_4955C(0.5833333134651184f, 0.5833333134651184f);
        } else {
            dy0 = 0;
            fn_1_4955C(0.5f, 0.5f);
        }
        x0.value = v0 + 40;
        y0 = dy0;
        fn_1_496FC(x0.value, (y0 + 219));
        fn_1_4AE0C(fzgx_format, fzgx_text_240[lbl_801A66B4]);
        fn_1_496FC(x0.value, (y0 + 244));
        fn_1_4AE0C(fzgx_format, fzgx_text_27C[lbl_801A66B4]);
        fn_1_496FC(x0.value, (y0 + 269));
        fn_1_4AE0C(fzgx_format, fzgx_text_2B8[lbl_801A66B4]);
        if (lbl_801A66B4 != 5) fn_1_4955C(0.5416666865348816f, 0.5416666865348816f);
        else fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_14EA74(*((u8 *)&lbl_3_bss_7EE40 + 0x81A4), buffer, lbl_801A66B4);
        x1 = v0 + 158;
        fn_1_496FC(x1, (y0 + 220));
        fn_1_4AE0C(fzgx_format, buffer);
        fn_1_496FC(x1, (y0 + 245));
        fn_1_14EA74(*((u8 *)&lbl_3_bss_7EE40 + 0x81AC), buffer, lbl_801A66B4);
        fn_1_4AE0C(fzgx_format, buffer);
        fn_1_496FC(x1, (y0 + 270));
        fn_1_14EA74(*((u8 *)&lbl_3_bss_7EE40 + 0x81B4), buffer, lbl_801A66B4);
        fn_1_4AE0C(fzgx_format, buffer);
    } else {
        if (lbl_801A66B4 != 5) {
            dy1 = -2;
            fn_1_49590(0.5f);
            fn_1_495B0(0x80000000);
            fn_1_4955C(0.5833333134651184f, 0.5833333134651184f);
        } else {
            dy1 = 0;
            fn_1_4955C(0.5f, 0.5f);
        }
        if (((Obj_3_bss_7EE40 *)&lbl_3_bss_7EE40)->unk_8 >= 2) {
            color1 = fn_3_C400__fzgx_pool_table3[0];
            fn_1_49514(FONT_COLOR_ARG(color1));
            slot = (u8 *)&lbl_3_bss_7EE40 + 0x10000;
            if (((slot)[-0x7E60]) == 4) {
                x2 = v0 + 40;
                y1 = dy1;
                fn_1_496FC(x2, (y1 + 219));
                fn_1_4AE0C(fzgx_format, fzgx_text_304[lbl_801A66B4]);
                fn_1_496FC(x2, (y1 + 244));
                fn_1_4AE0C(fzgx_format, fzgx_text_354[lbl_801A66B4]);
            }
            if (((slot)[-0x7E60]) == 40) {
                y2 = dy1;
                x1 = v0 + 40;
                fn_1_496FC(x1, (y2 + 219));
                fn_1_4AE0C(fzgx_format, fzgx_text_3A4[lbl_801A66B4]);
                fn_1_496FC(x1, (y2 + 244));
                fn_1_4AE0C(fzgx_format, fzgx_text_3F8[lbl_801A66B4]);
                fn_1_496FC(x1, (y2 + 269));
                fn_1_4AE0C(fzgx_format, fzgx_text_44C[lbl_801A66B4]);
            }
        }
    }
    color2 = fn_3_C400__fzgx_pool_table4[0];
    fn_1_49514(FONT_COLOR_ARG(color2));
}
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
#pragma opt_pointer_analysis reset
#pragma opt_lifetimes reset
/* fzgx:end fn_3_CE94 */

/* fzgx:begin fn_3_D9A0 */
struct fn_3_D9A0_lbl_3_bss_87000_0_E12 {
    u16 unk_0;
    u16 pad_2;
    u8 *unk_4;
    void **unk_8;
};
struct fn_3_D9A0_Copy88 { u32 a[22]; };
struct fn_3_D9A0_lbl_3_bss_87000 {
    struct fn_3_D9A0_lbl_3_bss_87000_0_E12 unk_0[1];
};

#pragma section code_type ".fzgxpool"
static void fzgx_fn_3_D9A0_pool_tail(void) {
    fn_3_D9A0_primer_f(320.0f);
    fn_3_D9A0_primer_f(240.0f);
    fn_3_D9A0_primer_f(5.0f);
    fn_3_D9A0_primer_f(6.1f);
    fn_3_D9A0_primer_f(0.8f);
    fn_3_D9A0_primer_f(228.0f);
    fn_3_D9A0_primer_f(252.0f);
    fn_3_D9A0_primer_f(0.1f);
    fn_3_D9A0_primer_f(-30.0f);
    fn_3_D9A0_primer_f(750.0f);
    fn_3_D9A0_primer_f(48.0f);
    fn_3_D9A0_primer_f(660.0f);
    fn_3_D9A0_primer_f(44.0f);
    fn_3_D9A0_primer_f(24.0f);
    fn_3_D9A0_primer_f(302.0f);
    fn_3_D9A0_primer_f(70.0f);
    fn_3_D9A0_primer_f(330.0f);
    fn_3_D9A0_primer_f(1.27f);
    fn_3_D9A0_primer_f(390.0f);
    fn_3_D9A0_primer_f(308.0f);
    fn_3_D9A0_primer_f(1.0f);
    fn_3_D9A0_primer_f(368.0f);
    fn_3_D9A0_primer_f(360.0f);
    fn_3_D9A0_primer_f(30.0f);
    fn_3_D9A0_primer_f(0.4f);
    fn_3_D9A0_primer_f(32768.0f);
    fn_3_D9A0_primer_f(0.90625f);
    fn_3_D9A0_primer_f(0.921875f);
    fn_3_D9A0_primer_f(0.9375f);
}
#pragma section code_type ".text"

static inline f32 packet_x(s16 x, f32 offset) { return offset + x; }
static inline s32 packet_offset(s32 x, s32 offset) { return x + offset; }

static inline s32 clamp15(s32 n) {
    return n < 0 ? 0 : n > 15 ? 15 : n;
}

void fn_3_D9A0(void) {
    struct fn_3_D9A0_lbl_3_bss_87000 *p_lbl_3_bss_87000;
    u8 *p_lbl_1_rodata_26F8;
    Obj_3_bss_7EDD8 *p_arrow;
    Obj_3_bss_7EDD8 *p_lbl_3_bss_7EDD8;
    u32 index;
    s32 fade;
    s16 v19;
    s16 v68;
    u32 v66;
    s32 v0;
    s16 v1;
    u8 v67;
    Obj_3_bss_7EDD8 *p_selected;
    Obj_3_bss_7EDD8 *p_bottom;
    s32 v2;
    s32 v4;
    f32 v11;
    f32 v14;
    f32 v40;
    f32 v47;
    f32 v51;
    f32 v57;
    s32 n;
    s32 d;
    s32 cn;
    s32 cd;
    u8 start;
    void *image;
    struct fn_3_D9A0_lbl_3_bss_87000_0_E12 *entry;
    FontDrawPacket loc_8;

    if ((s8)fn_1_A5DC4() != 0) {
        v2 = lbl_3_bss_7EDD8.unk_24;
        n = (s16)v2 < 0 ? 0 : v2 > 15 ? 15 : v2;
        d = v2 - 15;
        v0 = (-30.0f + (750.0f - (f32)(48.0f * n)));
        v1 = clamp15(d);
    } else {
        v4 = lbl_3_bss_7EDD8.unk_24;
        n = (s16)v4 < 0 ? 0 : v4 > 15 ? 15 : v4;
        d = v4 - 15;
        v0 = (660.0f - (f32)(44.0f * n));
        v1 = clamp15(d);
    }
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.image = 0x8925;
    v11 = packet_x(v0, 24.0f);
    loc_8.y = 302.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    loc_8.x = v11;
    fn_1_51678(&loc_8, 0x8925, 0, 0, 296, 28);
    fn_1_4F734(&loc_8);
    v14 = packet_x(v0, 320.0f);
    loc_8.flags |= 0x80000;
    loc_8.x = v14;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.image = 0x8925;
    loc_8.x = v11;
    loc_8.y = 330.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    fn_1_51678(&loc_8, 0x8925, 0, 28, 296, 8);
    loc_8.scale_y = 1.27f;
    fn_1_4F734(&loc_8);
    loc_8.x = v14;
    loc_8.flags |= 0x80000;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.image = 0x8925;
    loc_8.x = v11;
    loc_8.y = 390.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    fn_1_51678(&loc_8, 0x8925, 0, 36, 296, 12);
    fn_1_4F734(&loc_8);
    loc_8.x = v14;
    loc_8.flags |= 0x80000;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    v19 = v0;
    loc_8.image = 0x8915;
    loc_8.x = (v19 + 38);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.x = (v19 + 405);
    p_lbl_3_bss_7EDD8 = &lbl_3_bss_7EDD8;
    loc_8.image = 0x891C;
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 0) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.image = 0x891D;
    loc_8.x = (v19 + 510);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 1) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    loc_8.image = 0x891B;
    loc_8.x = (v19 + 300);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 2) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    if ((lbl_3_bss_7EDD8.unk_C & 0x8000000) != 0) {
        loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        p_selected = &lbl_3_bss_7EDD8;
        loc_8.image = 0x890B;
        n = p_selected->unk_1F * 62;
        n += v19;
        loc_8.x = (n + 31);
        loc_8.y = 320.0f;
        loc_8.z = 60.0f;
        loc_8.flags = 5;
        fn_1_4F734(&loc_8);
        {
            s32 sum;
            n = p_selected->unk_1F * 62;
            sum = n;
            sum += v19;
            loc_8.x = (sum + 80);
            loc_8.flags |= 0x80000;
            fn_1_4F734(&loc_8);
            n = p_selected->unk_1F * 62;
            sum = n;
            sum += v19;
            loc_8.x = (sum + 31);
            loc_8.y = 368.0f;
            loc_8.z = 60.0f;
            loc_8.flags = 0x100005;
            fn_1_4F734(&loc_8);
            {
                u32 final_sum;
                n = p_selected->unk_1F * 62;
                final_sum = v19;
                final_sum = n + final_sum;
                loc_8.x = (s32)(final_sum + 80);
                loc_8.flags |= 0x80000;
                fn_1_4F734(&loc_8);
            }
        }
    }
    loc_8 = *(FontDrawPacket *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    p_arrow = &lbl_3_bss_7EDD8;
    loc_8.image = 0x8901;
    loc_8.x = (v19 + 30);
    loc_8.y = 360.0f;
    loc_8.z = 30.0f;
    loc_8.flags = 10;
    if (p_arrow->unk_1E != 0) {
        v47 = lbl_8006D188((s32)(32768.0f * (p_arrow->unk_20 / 10.0f)));
        v51 = (0.4f * v47);
        loc_8.scale_x = (1.0f + v51);
        loc_8.scale_y = loc_8.scale_x;
        loc_8.alpha = (1.0f - v51);
        fn_1_4F734(&loc_8);
        if (p_arrow->unk_20 < 10) {
            p_arrow->unk_20++;
        }
    }
    if ((p_arrow->unk_1E + 9) < ((struct fn_3_D9A0_lbl_3_bss_87000 *)&lbl_3_bss_87000)->unk_0[p_lbl_3_bss_7EDD8->unk_3C].unk_0) {
        p_bottom = &lbl_3_bss_7EDD8;
        v47 = lbl_8006D188((s32)(32768.0f * (p_bottom->unk_21 / 10.0f)));
        v57 = (0.4f * v47);
        loc_8.scale_x = (1.0f + v57);
        loc_8.scale_y = loc_8.scale_x;
        loc_8.alpha = (1.0f - v57);
        loc_8.x = (v19 + 610);
        loc_8.flags |= 0x80000;
        fn_1_4F734(&loc_8);
        if (p_bottom->unk_21 < 10) {
            p_bottom->unk_21++;
        }
    }
    {
    v68 = p_arrow->unk_1E;
    index = v68 * sizeof(void *);
    v66 = 65535;
    fade = v1;
    p_lbl_1_rodata_26F8 = (u8 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    p_lbl_3_bss_87000 = (struct fn_3_D9A0_lbl_3_bss_87000 *)&lbl_3_bss_87000;
    for (; (start = p_arrow->unk_1E), v68 < start + 9; index += sizeof(void *), v68++) {
        loc_8 = *(FontDrawPacket *)p_lbl_1_rodata_26F8;
        v67 = v68 - start;
        n = v67 * 62;
        n += v19;
        loc_8.x = packet_offset(n, 72);
        loc_8.y = 360.0f;
        loc_8.z = 30.0f;
        loc_8.flags = 10;
        if ((s8)fn_1_A5DC4() != 0) {
            n = clamp15(fade - v67);
            d = clamp15(15 - v67);
            loc_8.scale_x = (0.90625f * n) / d;
        } else {
            n = clamp15(fade - v67);
            d = clamp15(15 - v67);
            loc_8.scale_x = (0.921875f * n) / d;
        }
        {
            struct { s32 value; } numerator;
            numerator.value = fade - v67;
            cn = clamp15(numerator.value);
            d = 15 - v67;
            cd = clamp15(d);
            v40 = (numerator.value * (s32)v66) / (f32)d;
            loc_8.scale_y = (0.9375f * cn) / cd;
#ifdef __MWERKS__
            *(u16 *)((u8 *)&loc_8 + 0x28) = (u16)v40;
#else
            /* a negative float wraps as the PowerPC's fctiwz does (AArch64's (u16) saturates it to 0); the
               MWCC branch keeps the original cast because an (s32) step reorders the schedule */
            *(u16 *)((u8 *)&loc_8 + 0x28) = (u16)FZGX_F2S32(v40);
#endif
        }
        entry = &((struct fn_3_D9A0_lbl_3_bss_87000 *)&lbl_3_bss_87000)->unk_0[p_lbl_3_bss_7EDD8->unk_3C];
        if (entry->unk_8 == 0 || (image = *(void **)((u8 *)entry->unk_8 + index)) == 0 || entry->unk_4[v68] == 0) {
            loc_8.image = 0x8917;
            fn_1_4F734(&loc_8);
        } else {
            fn_1_4FC50(&loc_8, 5, 64, 64, image);
        }
    }
    }
}
/* fzgx:end fn_3_D9A0 */

/* fzgx:begin fn_3_E5D4 */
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
/* lbl_3_bss_7EDC0 and lbl_3_bss_7EDCC hold pointers: outside MWCC the copies name their members */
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
/* the projection context is a CustomizeMachineSlot, whose callbacks widen outside MWCC */
FZGX_OWNER(lbl_3_bss_8F200);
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

/* fzgx:begin fn_3_E6F8 */
typedef struct { f32 v[4][4]; } Matrix44;
typedef struct { f32 v[3][4]; } Matrix34;

static const Vec pool_origin = {0.0f,0.0f,0.0f};
static const Rot pool_rot1 = {0,0,0};
static const Vec pool_a1 = {0.0f,5.0f,-15.0f};
static const Vec pool_b1 = {0.0f,2.5f,-15.0f};
static const Vec pool_a2 = {0.0f,5.0f,-15.0f};
static const Vec pool_b2 = {0.0f,2.5f,-15.0f};
static const Rot pool_rot2 = {0,0,0};
static const Vec pool_a3 = {0.0f,5.0f,-15.0f};
static const Vec pool_b3 = {0.0f,2.5f,-15.0f};
/* Volatile sinks preserve the shared retail literal-pool order. */
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_3(volatile f32 *f, volatile f64 *d) { /* fzgx-allow: S2 preserve retail literal-pool order */
    f[0] = 55.0000000f;
    f[1] = 90000.0000f;
    f[2] = 95.0000000f;
    f[3] = 17.0000000f;
}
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

#pragma opt_propagation off
#define clamp_fade(x) ((x) < 0 ? 0.0f : (f32)(x) > 10.0f ? 10.0f : (f32)(x))
void fn_3_E6F8(void) {
    Obj_3_bss_7EDD8 *state;
    Obj_3_bss_7EDD8 *state3;
    Obj_3_bss_7EDD8 *state2;
    u8 *slot_flags;
    u32 flags;
    s16 phase;
    s32 tick;
    s16 fade;
    Obj_3_bss_7EDD8 * state3_2;
    f32 upper, lower;
    const char *on, *off;
    s32 choice;
    FontDrawPacket packet1;
    FontDrawPacket packet2;
    Matrix44 projection;
    Matrix34 matrix;
    Cam camera;
    Vec a1, b1, a2, b2, a3, b3, origin;
    Rot rot, rot1, rot2, rot3, rot_default;
    void *second;
    void *first;
    C_MTXPerspective(projection.v[0], 55.0f, fn_1_A6FE8(), 0.10000000149011612f, 90000.0f);
    fn_800737E4(&projection, 0);
    fn_3_F878();
    state = STATE;
    if ((BIT(state->unk_C, 7) && state->unk_24 <= -15) ||
        (BIT(STATE->unk_10, 8) && BIT(state->unk_C, 7))) {
        fn_1_FD844(SRC, CTX);
        CTX_DRAW = (Callback)fn_1_FD1D4;
    } else {
        u8 *src;
        u8 *source_base;
        s32 off;
        f32 x;
        source_base = SRC;
        src = (u8 *)STATE;
#if FZGX_RETAIL_LAYOUT
#define EMB_STATE_IDX_OFS 0x15
#else
/* the state object holds pointers, so its unk_15 member is not at retail's byte 0x15 on the host */
#define EMB_STATE_IDX_OFS LAYOUT_OFFSETOF(Obj_3_bss_7EDD8, unk_15)
#endif
        off = src[EMB_STATE_IDX_OFS] * 0x2060;
        src = source_base + off;
        x = MEM(f32, src, 0x60);
        if (0.0f != x) {
            f32 y = MEM(f32, src, 0x64);
            if (0.0f != y) {
                src = (u8 *)&lbl_3_bss_7EE40 + off;
                MEM(f32,src,0x60) = x;
                MEM(f32,src,0x64) = y;
            }
        }
        fn_1_FD844(&lbl_3_bss_7EE40, CTX);
        CTX_DRAW = (Callback)fn_1_FD27C;
    }
    fn_1_133DBC(0);
    if (!(state->unk_C & 0x01000000)) {
        fn_1_134AD4();
        if (state->unk_C & 0x40000000) {
            flags = 0x28000000;
            if (fn_3_11930()) flags |= 0x100000;
            if (BIT(lbl_3_bss_7EE40[STATE->unk_15].flags,1)) flags |= 0x20000;
            fn_1_13ABA8(flags);
        } else if (state->unk_C & 0x02000000) {
            fn_1_13ABA8(0x20000000);
        } else if (state->unk_C & 0x08000000) {
            fn_1_13ABA8(0x28040000);
        } else {
            fn_1_13ABA8(0x28000000);
        }
        fn_1_138120(fn_3_11FD0(lbl_801A66B4, state->unk_C));
        packet1 = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
        packet1.image = 0x890c;
        packet1.flags = 5;
        packet1.x = 95.0f;
        packet1.y = 17.0f;
        packet1.z = 10.0f;
        fn_1_4F734(&packet1);
    }
    state2 = STATE;
    if (state2->unk_24 <= -15 || (state->unk_C & 0x01000000) || (state->unk_C & 0x02000000)) {
        state3 = STATE;
        rot = pool_rot1;
        slot_flags = (u8 *)&lbl_3_bss_7EE40 + 0x24;
        if (BIT(MEM(u32,slot_flags,state3->unk_15 * 0x2060),1))
            rot.y = MEM(s16,SLOT(state3->unk_15),0x2a);
        camera_update_state(&lbl_3_bss_9F640);
        lbl_8006DCA4();
        mathutil_mtxA_rotate_x(STATE->unk_26);
        mathutil_mtxA_rotate_y(STATE->unk_28);
        fn_80072558();
        lbl_8006DB74(&matrix);
        if (BIT(state->unk_C,7)) {
            phase = state2->unk_24;
            if (phase <= -15 || (STATE->unk_10 & 0x01000000)) {
                sptr index = 0;
                CAR->lod = index;
                if (CAR->unk_390 & 0x04000000) {
                    first = (void *)index;
                    second = (void *)index;
                    origin = pool_origin;
                    switch (STATE->unk_1C) {
                    case 0: fn_1_14DE80(CAR->unk_3A0,&first,&second,0,1.0f); break;
                    case 1: fn_1_14E054(CAR->unk_3A0,&origin,0,1.0f); break;
                    case 2: fn_1_14E198(CAR->unk_3A0,&origin,0,1.0f); break;
                    }
                } else {
                    s16 mode = STATE->unk_1C;
                    if (mode == 0) fn_1_87238(CAR,0,1.0f);
                    else if (CAR->kind == 4) {
                        fn_1_55210(CAR->lods[index].models[mode]);
                    } else if (CAR->kind == 0x28) {
                        fn_1_55210(((index)[CAR->lods]).models[mode + 2]);
                    }
                }
                lbl_8006DBAC(&matrix);
                fn_80072558();
                fn_1_FCFA4(CTX);
                if (!BIT(MEM(u32,slot_flags,state3->unk_15 * 0x2060),1)) {
                    f32 zero = 0.0f;
                    f32 depth = 5.0f;
                    camera.eye.x = zero;
                    camera.eye.y = zero;
                    camera.eye.z = depth;
                    camera.target.x = zero;
                    camera.target.y = zero;
                    camera.target.z = zero;
                    camera.roll = 0;
                    camera_update_state(&camera);
                    fn_80072558();
                    fn_1_FD388(((state3->unk_15 * 0x2060) + ((0x20) + SRC)), 5.0f / lbl_3_bss_9F640.eye.z);
                }
            } else {
                rot1 = rot;
                b1 = pool_b1;
                a1 = pool_a1;
                fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a1,&b1,&rot1,phase,10.0f);
            }
        } else {
            tick = state2->unk_24 - 15;
            if (tick >= 0 && !(state->unk_C & 0x02000000)) {
                rot2 = rot;
                b2 = pool_b2;
                a2 = pool_a2;
                fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a2,&b2,&rot2,tick,10.0f);
            } else {
#ifdef __MWERKS__
                /* WARNING: compiler-diff device, not original code: the definition takes no parameter */
                fn_3_E5D4(&lbl_3_bss_9F640);
#else
                fn_3_E5D4();
#endif
                lbl_8006DBAC(&matrix);
                fn_80072558();
                fn_1_FCFA4(CTX);
            }
        }
    } else {
        rot_default = pool_rot2;
        lbl_8006DBAC(&matrix);
        fn_80072558();
        if (BIT(lbl_3_bss_7EE40[state2->unk_15].flags,1))
            rot_default.y = lbl_3_bss_7EE40[state2->unk_15].rotation;
        rot3 = rot_default;
        b3 = pool_b3;
        a3 = pool_a3;
        fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a3,&b3,&rot3,state2->unk_24,10.0f);
    }
    if (!(state->unk_C & 0x80000000)) {
        u8 *slots;
        s32 selected_offset;
        fn_3_C400();
        tick = STATE->unk_46 * 0x81c0;
        selected_offset = tick;
        slots = (u8 *)fn_3_C400__fzgx_obj_lbl_3_bss_7EDC0;
        if (MEM(u32,slots,selected_offset) & 0x40000000) fn_3_CE94(lbl_801A66B4);
        else if (*(u8 *)((uptr)slots + 0x10000 + selected_offset - 0x7e60) == 4 || *(u8 *)((uptr)slots + 0x10000 + selected_offset - 0x7e60) == 0x28) fn_3_CE94(lbl_801A66B4);
        fn_3_D9A0();
        fn_3_F044();
        state3_2 = STATE;
        fade = state3_2->unk_22;
        if (fade > 0) {
            packet2 = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
            packet2.image = 12;
            packet2.x = 320.0f;
            packet2.y = 240.0f;
            packet2.z = 5.0f;
            packet2.flags = 10;
            fn_1_50A90(&packet2,7,7,(s32)(31.200000762939453f*clamp_fade(fade)),(s32)(6.099999904632568f*clamp_fade(fade)));
            if (state3_2->unk_22 == 10) {
                fn_1_4955C(0.800000011920929f,0.800000011920929f);
                fn_1_495C8(9);
                fn_1_496FC(320.0f,228.0f);
                fn_1_4AE0C((char *)fzgx_pool_init_fzgx_format.v,fn_3_11FD0(lbl_801A66B4,0x20000000));
                fn_1_496FC(320.0f,252.0f);
                fn_1_495C8(9);
                fn_1_4954C(0.10000000149011612f);
                choice = STATE->unk_18;
                off = (char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_off.v;
                if (choice) off = (char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_on.v;
                on = (char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_on.v;
                if (choice) on = (char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_off.v;
                fn_1_4AE0C((char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_fmt2.v,on,(char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_texts.second[lbl_801A66B4],(char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_on.v,off,(char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_texts.first[lbl_801A66B4],(char *)fn_3_C400__fzgx_pool_native_lbl_3_data_1A40_on.v);
            }
        }
    }
}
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
#pragma opt_propagation reset
/* fzgx:end fn_3_E6F8 */

/* fzgx:begin fn_3_F044 */
struct fn_3_F044_Copy88 { u32 a[22]; };

#define F(off) ((off) == 0x14 ? 20.0f : (off) == 0x3c ? 0.5f : (off) == 0xf8 ? 360.0f : (off) == 0xfc ? 30.0f : (off) == 0x108 ? 0.90625f : (off) == 0x110 ? 0.9375f : (off) == 0x188 ? 354.0f : (off) == 0x18c ? 310.0f : (off) == 0x190 ? 365.0f : (off) == 0x194 ? 143.0f : (off) == 0x198 ? 19.2999f : (off) == 0x19c ? 0.01f : (off) == 0x1a0 ? 0.75f : (off) == 0x1a4 ? 351.0f : (off) == 0x1a8 ? 387.0f : (off) == 0x1ac ? 0.6f : (off) == 0x1b0 ? 0.7f : (off) == 0x1b4 ? 348.0f : 384.0f)
#define COPY() (packet = *(FontDrawPacket *)&lbl_1_rodata_26F8)
struct fn_3_F044_TextEntry {
    const char *t0;
    u8 pad4[20]; const char *t0x18;
    u8 pad1c[20]; const char *t0x30;
    u8 pad34[20]; const char *t0x48;
    u8 pad4c[20]; const char *t0x60;
    u8 pad64[20]; const char *t0x78;
    u8 pad7c[20]; const char *t0x90;
};
#define TEXT(off) ((const char *)lbl_3_data_318C[lbl_801A66B4 + (off) / 4])
static inline Obj_3_bss_7EE40 *fn_3_F044_slot(u32 index) {
    uptr slot;
    slot = (uptr)&lbl_3_bss_7EE40;
    slot += index * 0x2060;
    return (Obj_3_bss_7EE40 *)slot;
}
#define SLOT() fn_3_F044_slot(lbl_3_bss_7EDD8.unk_15)

#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_4(volatile f32 *f, volatile f64 *d) { /* volatile: sinks keep the retail literal-pool order */
    f[4] = 354.000000f;
    f[5] = 310.000000f;
    f[6] = 365.000000f;
    f[7] = 143.000000f;
    f[8] = 19.2999001f;
    f[9] = 0.00999999978f;
    f[10] = 0.750000000f;
    f[11] = 351.000000f;
    f[12] = 387.000000f;
    f[13] = 0.600000024f;
    f[14] = 0.699999988f;
    f[15] = 348.000000f;
    f[16] = 384.000000f;
}
#pragma section code_type ".text"
void fn_3_F044(void) {
    u8 *p_lbl_3_rodata_288;
    s16 v0;
    s32 v1;
    s32 v3;
    s16 v2;
    u32 v4;
    FontDrawPacket packet;
    p_lbl_3_rodata_288 = (u8 *)&lbl_3_rodata_288;
    v0 = lbl_3_bss_7EDD8.unk_24;
    if (v0 < -15) {
        v1 = -15;
    } else {
        v1 = v0 > 0 ? 0 : v0;
    }
    v2 = (-(v1 * 62 + 930));
    COPY();
    v3 = v2 + 82;
    packet.image = 0x8927;
    packet.x = v3;
    packet.y = F(0x188);
    packet.z = F(0xfc);
    packet.flags = 10;
    fn_1_50A90(&packet, 7, 0, 104, 104);
    v4 = lbl_3_bss_7EDD8.unk_3C;
    if (v4 < 3) {
        COPY();
        if (v4 == 0) packet.image = 0x891c;
        else if (v4 == 1) packet.image = 0x891d;
        else if (v4 == 2) packet.image = 0x891b;
        packet.x = v2 + 38;
        packet.y = F(0x18c);
        packet.z = F(0x14);
        packet.flags = 5;
        fn_1_4F734(&packet);
    }
    if (lbl_3_bss_7EDD8.unk_C & 0x03000000) {
        COPY();
        packet.x = v3;
        packet.y = F(0xf8);
        packet.z = F(0x14);
        packet.flags = 10;
        packet.scale_x = F(0x108);
        packet.scale_y = F(0x110);
        fn_1_4FC50(&packet, 5, 64, 64, lbl_3_bss_87040 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x80);
    }
    COPY();
    packet.image = 12;
    packet.x = v2 + 375;
    packet.y = F(0x190);
    packet.z = F(0xfc);
    packet.flags = 10;
    fn_1_50A90(&packet, 7, 7, 468, 74);
    COPY();
    packet.image = 12;
    packet.x = F(0x194) + v2;
    packet.y = F(0x190);
    packet.z = F(0x14);
    fn_1_51678(&packet, 12, 7, 22, 2, 2);
    packet.scale_x = F(0x198);
    packet.flags = 5;
    fn_1_4F734(&packet);
    if (lbl_801A66B4 == 5) {
        fn_1_4AEC0(1);
        fn_1_4954C(F(0x19c));
        fn_1_495C8(8);
        fn_1_495B0(0x80000000);
        fn_1_49590(F(0x3c));
        fn_1_4955C(F(0x1a0), F(0x1a0));
        fn_1_496FC(v2 + 178, F(0x1a4));
        fn_1_4A0D8(TEXT(0));
        fn_1_496FC(v2 + 312, F(0x1a4));
        fn_1_4A0D8(TEXT(0x18));
        fn_1_496FC(v2 + 492, F(0x1a8));
        fn_1_4A0D8(TEXT(0x30));
        fn_1_496FC(v2 + 362, F(0x1a8));
        fn_1_4A0D8(TEXT(0x48));
        fn_1_496FC(v2 + 158, F(0x1a8));
        fn_1_4955C(F(0x1ac), F(0x1b0));
        fn_1_4A0D8(TEXT(0x60));
        fn_1_496FC(v2 + 481, F(0x1a4));
        fn_1_4955C(F(0x1a0), F(0x1a0));
        if (SLOT()->unk_24 & 0x80000000)
            fn_1_4A0D8(TEXT(0x90));
        else
            fn_1_4A0D8(TEXT(0x78));
        fn_1_4AEC0(0);
    } else {
        fn_1_4954C(F(0x19c));
        fn_1_495C8(8);
        fn_1_495B0(0x80000000);
        fn_1_49590(F(0x3c));
        fn_1_4955C(F(0x1ac), F(0x1ac));
        fn_1_496FC(v2 + 163, F(0x1b4));
        fn_1_4A0D8(TEXT(0));
        fn_1_496FC(v2 + 340, F(0x1b4));
        fn_1_4A0D8(TEXT(0x18));
        fn_1_496FC(v2 + 521, F(0x1b8));
        fn_1_4A0D8(TEXT(0x30));
        fn_1_496FC(v2 + 432, F(0x1b8));
        fn_1_4A0D8(TEXT(0x48));
        fn_1_496FC(v2 + 150, F(0x1b8));
        fn_1_4A0D8(TEXT(0x60));
        fn_1_496FC(v2 + 500, F(0x1b4));
        if (SLOT()->unk_24 & 0x80000000)
            fn_1_4A0D8(TEXT(0x90));
        else
            fn_1_4A0D8(TEXT(0x78));
    }
}
#undef F
#undef COPY
#undef TEXT
#undef SLOT
/* fzgx:end fn_3_F044 */

/* fzgx:begin fn_3_F878 */
struct CustomizeData {
    u8 pad34[0x34];
    f32 value34;
    u8 pad1ac[0x174];
    f32 value1ac;
    u8 pad1bc[0xc];
    u32 value1bc;
    f32 value1c0;
};

/* data-> reads the TU's literal pool through a view based at lbl_3_rodata_288; past its 0xF0 bytes
   the data unit defines the literals as separate objects, so outside MWCC those reads name them. */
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
void fn_3_F878(void) {
    struct GXLightObj second;
    struct Vec3 first;
    EmbLightColor value;
    f32 scale;
    struct CustomizeData *data;

    data = (struct CustomizeData *)lbl_3_rodata_288;
    lbl_8006DCA4();
    scale = FN_3_F878_POOL(data, value1c0);
    lbl_8006E1D8(&first, scale, scale, scale);
    fn_1_7BCCC(&first);
    fn_80035680(&second, first.x, first.y, first.z);
    fn_80035690(&second, first.x, first.y, first.z);
    fn_80035420(&second, data->value34, 0);
    value = *(EmbLightColor *)&FN_3_F878_POOL(data, value1bc);
    fn_800356AC(&second, value);
    GXInitLightDistAttn(&second, data->value34, data->value34, 0);
    fn_1_7BB80(&second, 1);
    fn_1_7BD6C(1);
    scale = FN_3_F878_POOL(data, value1ac);
    fn_80074CF4(scale, scale, scale);
}
/* fzgx:end fn_3_F878 */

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
