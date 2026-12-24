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
#include "version.h"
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
    lbl_3_bss_7ED58.mode = VERSION_SELECT(10, 10, 2);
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
        fn_1_46B4(lbl_801A6410, (void *)work->buffer, "emb_memcard.c", VERSION_SELECT(316, 316, 317));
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
            fn_1_46B4(lbl_801A6410, (void *)work->buffer, "emb_memcard.c", VERSION_SELECT(340, 340, 341));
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
