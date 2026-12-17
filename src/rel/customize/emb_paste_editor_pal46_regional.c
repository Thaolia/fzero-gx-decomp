/* PAL (GFZP01) code-only regional fragments of rel/customize/emb_paste_editor.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/memcard_card.h"
#include "fzgx_interior.h"
#include "rel/customize/globals.h"
/* symbols.txt sizes lbl_3_data_32F0 as one byte; retail reads and writes 0x32F0 and 0x32F1, the
 * two card rows' states, and as an array the reset stores schedule as retail's do */
/* the generated headers type lbl_3_bss_7EE40 and lbl_3_bss_87040 as one 0x81C0-byte object each (this TU
 * indexes their four 0x2060-byte entries, PasteSlot below), lbl_3_bss_87000 without its two banks and
 * lbl_3_bss_9F640 without its two vectors */
#define lbl_3_data_32F0 _h_lbl_3_data_32F0
#define lbl_3_bss_7EE40 _h_lbl_3_bss_7EE40
#define lbl_3_bss_87040 _h_lbl_3_bss_87040
#define lbl_3_bss_87000 _h_lbl_3_bss_87000
#define lbl_3_bss_9F640 _h_lbl_3_bss_9F640
#include "rel/customize/customize_entry.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/customize/emb_paste_editor.h"
#include "game/main_rel/car_types.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"
#include "rel/customize/emb_memcard.h"
#include "rel/customize/emb_preview.h"
#include "rel/customize/customize_slot.h"
#undef lbl_3_data_32F0
#undef lbl_3_bss_7EE40
#undef lbl_3_bss_87040
#undef lbl_3_bss_87000
#undef lbl_3_bss_9F640
extern u8 lbl_3_data_32F0[2];
#include "rel/main_rel/game.h"
#include "layout_check.h"
struct Sig_fn_8004E278_fn_8004E278_Arg0 {
    u32 unk_0;
};
typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } PastePos;
/* lbl_3_bss_7EDD8 is one object (Obj_3_bss_7EDD8); retail's views of it called the 6 bytes at 0x26 a
 * PastePos and the words at 0x2C an array. The real members are scalars. */
#define EDITOR_FLAGS(o) ((u32 *)&(o).unk_2C)
#ifdef __MWERKS__
#define EDITOR_POS(o) ((o).unk_26)
#else
#define EDITOR_POS(o) (*(PastePos *)&(o).unk_26)
#endif
typedef struct { Vec a; Vec b; } PasteView; /* one 0x2060-byte entry of a paste slot */
typedef struct PasteEntry {
    s16 unk_0;
    u8 pad_2[0x2];
    u32 unk_4;
    PastePos unk_8;
    u8 pad_E[0x2];
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x10];
    PasteView unk_28;
    f32 unk_40;
    f32 unk_44;
    u8 pad_48[0x2018];
} PasteEntry; /* one paste slot (0x81C0 bytes): a header and four entries */
typedef struct PasteSlot {
    u32 unk_0;
    u8 pad_4[0x3];
    u8 unk_7;
    u8 unk_8;
    u8 pad_9[0x17];
    PasteEntry unk_20[4];
    u8 pad_81A0[0x20];
} PasteSlot;
extern PasteSlot lbl_3_bss_7EE40;
extern PasteSlot lbl_3_bss_87040;
#include "rel/customize/paste_banks.h"
#include "rel/main_rel/game_mode.h"
#ifndef __MWERKS__
#include "rel/customize/data/lbl_3_data_1A70.h"
#include "rel/customize/data/lbl_3_data_1B24.h"
#include "rel/customize/data/lbl_3_data_1C04.h"
#include "rel/customize/data/lbl_3_data_3308.h"
#include "rel/customize/data/lbl_3_data_3320.h"
#endif
extern PasteBanks lbl_3_bss_87000; /* lbl_3_bss_9F640: the editor camera (eye, target) */
typedef struct PasteCam {
    u32 unk_0;
    PasteView view;
    u32 unk_1C;
    u32 unk_20;
} PasteCam;
extern PasteCam lbl_3_bss_9F640;
typedef struct {
    f32 stick_x;
    f32 stick_y;
    f32 substick_x;
    f32 substick_y;
    f32 trigger_l;
    f32 trigger_r;
    u8 pad_18[0x8];
} AnalogPad;
typedef Car Customize;
typedef struct { u32 x; u32 y; u32 z; } fn_3_12E4C_Vec3;
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;
extern u8 lbl_3_bss_9F664;
#ifdef __MWERKS__
extern u8 lbl_3_bss_9F664__fzgx_offset_1[43];
#else
FZGX_OWNER(lbl_3_bss_9F664);
#define lbl_3_bss_9F664__fzgx_offset_1 ((u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x1))
#endif
extern u32 lbl_801A6410;
extern void fn_1_B9BE0(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int index);
extern void fn_1_B9CCC(s32 index, u32 flags);
extern s32 fn_1_B7CD4(void);
extern void *fn_1_45D0(u32 heap, u32 size, char *file, u32 line);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_B9C0C(void);
extern void fn_1_FE004(void);
extern const u8 lbl_3_rodata_288[];
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_FC414(void *arg0, int arg1); /* int: the promoted types of the K&R definition's s16 parameters */
extern void fn_3_11994(int arg0, int arg1, sptr arg2, sptr arg3);
extern void fn_3_12FD4(u32 arg0, u32 arg1, u32 arg2, f32 *arg3, f32 *arg4);
extern int fn_3_11930(void);
extern void lbl_8006D5A4(Vec *a, Vec *b, Vec *out, f32 t);
extern u32 camera_update_state(void *);
extern void fn_3_11A38(void);
#ifdef __MWERKS__
extern void fzgx_touch(void *);
#endif
extern u32 lbl_801A66B4;
extern s32 fn_1_1310E0(void);
extern u32 fn_1_B7F08(void);
extern void fn_3_12D4(void);
extern void fn_1_130EE8(uptr arg0, uptr arg1);
extern void fn_1_130F98(void);
extern void fn_1_131004(void);
extern void fn_1_131050(void *value, u32 state);
extern void fn_3_11974(void);
extern void fn_3_131C(s32 arg0, void *arg1);
extern void fn_3_14C4(u8 *arg0);
#ifdef __MWERKS__
extern u8 lbl_3_data_1A44__fzgx_offset_0[];
extern u8 lbl_3_data_1A6C__fzgx_offset_0[];
extern u8 lbl_3_data_1A70__fzgx_offset_0[];
extern u8 lbl_3_data_1ACC__fzgx_offset_0[];
extern u8 lbl_3_data_1B24__fzgx_offset_0[];
extern u8 lbl_3_data_1BB4__fzgx_offset_0[];
extern u8 lbl_3_data_1C04__fzgx_offset_0[];
#else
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
#endif
extern AnalogPad lbl_1_bss_BF0[];
extern Customize *lbl_3_bss_7EDCC;
extern void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void fn_80072558(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_8006E250(void *, void *);
extern f64 __fabs(f64);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_3_E6F8(void);
extern int fn_1_FD324(void *arg0);
extern void fn_1_FDC00(void *arg0, void *arg1, f32 arg2);
extern void fn_1_FD27C(void *arg0, void *arg1);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_A176C(void *h, s32 track);
extern uptr fn_1_435C(uptr value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2);
extern void *fn_1_7F254(void *arg0, s16 arg1);
extern s32 fn_1_F7BE4(s16 arg0);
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
extern u8 lbl_3_data_32F4__fzgx_offset_0[];
extern u8 lbl_3_data_3320__fzgx_offset_0[];
#else
extern void fn_3_10260(void);
#define fn_3_10260__fzgx_offset_0 ((u8 *)fn_3_10260)
extern void fn_3_104C4(void);
#define fn_3_104C4__fzgx_offset_0 ((u8 *)fn_3_104C4)
extern void fn_3_106FC(void);
#define fn_3_106FC__fzgx_offset_0 ((u8 *)fn_3_106FC)
extern void fn_3_10B68(void);
#define fn_3_10B68__fzgx_offset_0 ((u8 *)fn_3_10B68)
extern void fn_3_10CB8(void);
#define fn_3_10CB8__fzgx_offset_0 ((u8 *)fn_3_10CB8)
extern void fn_3_113AC(void);
#define fn_3_113AC__fzgx_offset_0 ((u8 *)fn_3_113AC)
extern void fn_3_1180C(void);
#define fn_3_1180C__fzgx_offset_0 ((u8 *)fn_3_1180C)
extern void fn_3_118BC(void);
#define fn_3_118BC__fzgx_offset_0 ((u8 *)fn_3_118BC)
extern void fn_3_F984(void);
#define fn_3_F984__fzgx_offset_0 ((u8 *)fn_3_F984)
extern void fn_3_FD30(void);
#define fn_3_FD30__fzgx_offset_0 ((u8 *)fn_3_FD30)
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
FZGX_OWNER(lbl_3_data_32F4);
#define lbl_3_data_32F4__fzgx_offset_0 ((u8 *)(lbl_3_data_32F4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_3320);
#define lbl_3_data_3320__fzgx_offset_0 ((u8 *)(lbl_3_data_3320__fzgx_owner + 0x0))
#endif
extern u8 lbl_3_rodata_4C8[0xc];
extern u8 lbl_3_rodata_4D4[0xc];
extern void fn_1_14DC68(void *, s16);
extern void fn_1_7F3AC(void *car);
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern void fn_1_426C(u32 arg0);
extern void fn_1_FDFF4(void);
extern u8 lbl_3_bss_8F200[];
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif

inline u8 copy_row(s32 row, u8 *state);
void fn_3_F984(void);
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_FD30_fzgx_pool_prime7(void);
#pragma section code_type ".text"
#endif
typedef struct {
    u8 pad_0[0x8];
    u8 unk_8;
    u8 pad_9[0x81B7];
} fn_3_FD30_SlotHeader;
typedef struct {
    fn_3_FD30_SlotHeader *unk_0;
    u8 pad_4[0x8];
} fn_3_FD30_EditorSlots;
#ifdef __MWERKS__
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x4];
    u32 unk_C;
    u32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[0x2];
    u32 unk_18;
    s16 unk_1C;
    u8 pad_1E[0x8];
    PastePos unk_26;
    u32 unk_2C[4];
    u8 pad_3C[0xA];
    u8 unk_46;
    u8 unk_47;
    u8 pad_48[0x20];
} fn_3_FD30_EditorSave;
#else
typedef Obj_3_bss_7EDD8 fn_3_FD30_EditorSave;
#endif
typedef struct {
    u32 w[9];
} fn_3_FD30_EditorView;
typedef struct {
    u32 unk_0;
    PasteView unk_4;
    u8 pad_1C[0x8];
} fn_3_FD30_EditorLight;
typedef struct {
    u8 pad_0[0x34];
    f32 unk_34;
    u8 pad_38[0xB8];
    f32 unk_F0;
    u8 pad_F4[0xA8];
    f32 unk_19C;
    u8 pad_1A0[0x24];
    f32 unk_1C4;
} fn_3_FD30_EditorConsts;
#ifdef __MWERKS__
static fn_3_FD30_EditorSlots fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDC0;
static u8 *fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDCC;
#else
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDC0 (*(fn_3_FD30_EditorSlots *)&lbl_3_bss_7EDC0)
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDCC (*(u8 **)&EMB_PREVIEW_CAR.unk_0)
#endif
static u8 fn_3_FD30_fzgx_pool_fzgx_bss_gap_7EDD0[0x4];
static u8 fn_3_FD30_fzgx_pool_lbl_3_bss_7EDD4;
static u8 fn_3_FD30_fzgx_pool_lbl_3_bss_7EDD5;
#ifdef __MWERKS__
static u8 fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDCC__fzgx_offset_A;
#else
FZGX_OWNER(lbl_3_bss_7EDCC);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDCC__fzgx_offset_A (EMB_PREVIEW_CAR.unk_A)
#endif
#ifdef __MWERKS__
static fn_3_FD30_EditorSave fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDD8;
#else
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
#endif
static u8 fn_3_FD30_fzgx_pool_fzgx_bss_gap_7EE40[0x8200];
#ifdef __MWERKS__
static PasteSlot fn_3_FD30__fn_3_FD30_lbl_3_bss_87040;
static u8 fn_3_FD30__fn_3_FD30_lbl_3_bss_8F200[0x10440];
static fn_3_FD30_EditorView fn_3_FD30__fn_3_FD30_lbl_3_bss_9F640;
#else
FZGX_OWNER(lbl_3_bss_87040);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_87040 (*(PasteSlot *)lbl_3_bss_87040__fzgx_owner)
FZGX_OWNER(lbl_3_bss_8F200);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_8F200 (*(u8 (*)[0x10440])lbl_3_bss_8F200__fzgx_owner)
FZGX_OWNER(lbl_3_bss_9F640);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_9F640 (*(fn_3_FD30_EditorView *)lbl_3_bss_9F640__fzgx_owner)
#endif
static u8 fn_3_FD30_fzgx_pool_fzgx_bss_gap_9F664[0x4];
#ifdef __MWERKS__
static f32 fn_3_FD30__fn_3_FD30_lbl_3_bss_9F665__fzgx_offset_3;
static fn_3_FD30_EditorView fn_3_FD30__fn_3_FD30_lbl_3_bss_9F665__fzgx_offset_7;
#else
FZGX_OWNER(lbl_3_bss_9F664);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_9F665__fzgx_offset_3 (*(f32 *)(lbl_3_bss_9F664__fzgx_owner + 0x4))
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_9F665__fzgx_offset_7 (*(fn_3_FD30_EditorView *)(lbl_3_bss_9F664__fzgx_owner + 0x8))
#endif
#ifdef __MWERKS__
static fn_3_FD30_EditorLight fn_3_FD30__fn_3_FD30_lbl_3_bss_9F690;
static u8 fn_3_FD30__fn_3_FD30_lbl_3_bss_9F690__fzgx_offset_24;
#else
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_9F690 (*(fn_3_FD30_EditorLight *)lbl_3_bss_9F690__fzgx_owner)
#define fn_3_FD30__fn_3_FD30_lbl_3_bss_9F690__fzgx_offset_24 (*(u8 *)(lbl_3_bss_9F690__fzgx_owner + 0x24))
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_FD30_fzgx_data_layout_lbl_3_bss_7EDC0(void);
#pragma section code_type ".text"
#endif
inline s16 fn_3_FD30_count_used(PasteSlot *slot);
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
inline void fn_3_FD30_initialize_entry(PasteSlot *slot, fn_3_FD30_EditorSave *state, u8 *character);
void fn_3_FD30(void);
#undef p
#undef CLAMP
typedef Car fn_3_10260_Car;
typedef struct {
    u8 unk_0;
    u8 pad_1[0x7];
} fn_3_10260_Sel;
typedef struct {
    u8 pad_0[0x81A4];
    fn_3_10260_Sel unk_81A4[3];
    u8 pad_81BC[0x4];
} fn_3_10260_Slot;
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[0x6];
    s16 unk_1C;
    u8 pad_1E[0x28];
    u8 unk_46;
    u8 pad_47[0x21];
} fn_3_10260_State;
#else
typedef Obj_3_bss_7EDD8 fn_3_10260_State;
#endif
#ifdef __MWERKS__
fn_3_10260_Slot *fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDC0;
u8 fn_3_10260_fzgx_pool_gap_7EDC4[0x8];
fn_3_10260_Car *fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDCC;
u8 fn_3_10260_fzgx_pool_gap_7EDD0[0x8];
fn_3_10260_State fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDD8;
#else
#define fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDC0 (*(fn_3_10260_Slot **)&lbl_3_bss_7EDC0.unk_0)
#define fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDCC (*(fn_3_10260_Car **)&EMB_PREVIEW_CAR.unk_0)
#define fn_3_10260__fn_3_10260_fzgx_obj_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10260_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_3_10260(void);
inline void fn_3_104C4_finish(Obj_3_bss_7EDD8 *q, u32 state);
void fn_3_104C4(void);
typedef struct {
    u16 unk_0;
    u8 pad_2[0x12];
} fn_3_106FC_Buttons;
typedef struct { f32 x, y, z; } fn_3_106FC_ViewVec;
typedef struct { fn_3_106FC_ViewVec eye; fn_3_106FC_ViewVec at; } fn_3_106FC_ViewVecs;
typedef struct {
    Obj_3_bss_87040 *slot;
    u32 state;
    u8 *slots;
    u32 zero;
    fn_3_106FC_ViewVecs *view;
    Obj_3_bss_9F690 *cam;
} fn_3_106FC_EditSetup;
#define BANK_COUNT(p) (lbl_3_bss_87000.banks[(p)->unk_3C].count)
#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))
typedef struct {
    u8 pad_0[0x34];
    f32 zero;    /* 0x034 */
    u8 pad_38[0x70];
    f32 five;    /* 0x0A8 */
    u8 pad_AC[0x11C];
    f32 scale;   /* 0x1C8: 0.35f */
} fn_3_106FC_Pool;
#ifdef __MWERKS__
#define FN_3_106FC_POOL_SCALE(p) (p)->scale
#else
extern const f32 lbl_3_rodata_450;
#define FN_3_106FC_POOL_SCALE(p) lbl_3_rodata_450
#endif
void fn_3_106FC(void);
#undef BANK_COUNT
#undef CLAMP
void fn_3_10B68(void);
typedef struct {
    u32 unk_0;
    PasteView view;
    u32 unk_1C;
    u32 unk_20;
} fn_3_10CB8_Cam;
typedef struct {
    PasteSlot *unk_0;
    u8 pad_4[0x8];
} fn_3_10CB8_Slots;
#ifdef __MWERKS__
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x2];
    s16 unk_A;
    u32 unk_C;
    u32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[0x2];
    u32 unk_18;
    s16 unk_1C;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
    s16 unk_22;
    s16 unk_24;
    PastePos unk_26;
    u32 unk_2C[4];
    u8 unk_3C;
    u8 pad_3D[0x9];
    u8 unk_46;
    u8 unk_47;
    s16 unk_48;
    u8 pad_4A[0x2];
    s16 unk_4C;
    s16 unk_4E;
    u8 unk_50;
    u8 unk_51;
    u8 pad_52[0x16];
} fn_3_10CB8_State;
#else
typedef Obj_3_bss_7EDD8 fn_3_10CB8_State;
#endif
#ifdef __MWERKS__
fn_3_10CB8_Slots fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDC0;
u8 fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDCC[0xC];
fn_3_10CB8_State fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDD8;
#else
#define fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDC0 (*(fn_3_10CB8_Slots *)&lbl_3_bss_7EDC0)
FZGX_OWNER(lbl_3_bss_7EDCC);
#define fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDCC (*(u8 (*)[sizeof(EmbPreviewCar)])&EMB_PREVIEW_CAR)
#define fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
#endif
u8 fn_3_10CB8_fzgx_pad_7EE40[0x20800];
#ifdef __MWERKS__
fn_3_10CB8_Cam fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F640;
#else
FZGX_OWNER(lbl_3_bss_9F640);
#define fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F640 (*(fn_3_10CB8_Cam *)(lbl_3_bss_9F640__fzgx_owner + 0x0))
#endif
u8 fn_3_10CB8_fzgx_pad_9F664[0x8];
#ifdef __MWERKS__
fn_3_10CB8_Cam fn_3_10CB8_fzgx_obj_lbl_3_bss_9F66C;
fn_3_10CB8_Cam fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F690;
#else
FZGX_OWNER(lbl_3_bss_9F664);
#define fn_3_10CB8_fzgx_obj_lbl_3_bss_9F66C (*(fn_3_10CB8_Cam *)(lbl_3_bss_9F664__fzgx_owner + 0x8))
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F690 (*(fn_3_10CB8_Cam *)(lbl_3_bss_9F690__fzgx_owner + 0x0))
#endif
u8 fn_3_10CB8_fzgx_pad_9F6B4[0x4];
#ifdef __MWERKS__
f32 fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6B8;
PastePos fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6BC;
#else
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6B8 (*(f32 *)(lbl_3_bss_9F690__fzgx_owner + 0x28))
#define fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6BC (*(PastePos *)(lbl_3_bss_9F690__fzgx_owner + 0x2C))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10CB8_fzgx_pool_primer_0(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10CB8_fzgx_pool_primer_38(f64 *d);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10CB8_fzgx_pool_primer_50(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10CB8_fzgx_pool_primer_C0(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_10CB8_fzgx_pool_primer_F4(f32 *o);
void fn_3_10CB8_fzgx_bss_primer(void);
#pragma section code_type ".text"
#endif
#define STATE fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_7EDD8
#define CAM fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F640
#define CAM_TARGET fn_3_10CB8_fzgx_obj_lbl_3_bss_9F66C
#define VIEW fn_3_10CB8__fn_3_10CB8_fzgx_obj_lbl_3_bss_9F690
#define BLEND fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6B8
#define POS_TARGET fn_3_10CB8_fzgx_obj_lbl_3_bss_9F6BC
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
inline void fn_3_10CB8_count_active(void);
inline void fn_3_10CB8_set_vec(Vec *v, f32 x, f32 y, f32 z);
inline f32 fn_3_10CB8_clamp_blend(f32 *bound, f32 blend);
void fn_3_10CB8(void);
#undef STATE
#undef CAM
#undef CAM_TARGET
#undef VIEW
#undef BLEND
#undef POS_TARGET
#undef CLAMP
typedef struct {
    PasteSlot *unk_0;
    u8 pad_4[0x8];
} fn_3_113AC_Slots;
#ifdef __MWERKS__
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x36];
    u8 unk_46;
    u8 unk_47;
    u8 pad_48[0x20];
} fn_3_113AC_Save;
#else
typedef Obj_3_bss_7EDD8 fn_3_113AC_Save;
#endif
#ifdef __MWERKS__
static fn_3_113AC_Slots fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0;
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_0[0x8];
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8;
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9;
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A;
#else
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0 (*(fn_3_113AC_Slots *)&lbl_3_bss_7EDC0)
FZGX_OWNER(lbl_3_bss_7EDCC);
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_0 (*(u8 (*)[8])&EMB_PREVIEW_CAR.unk_0)
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8 (EMB_PREVIEW_CAR.unk_8)
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9 (EMB_PREVIEW_CAR.unk_9)
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A (EMB_PREVIEW_CAR.unk_A)
#endif
#ifdef __MWERKS__
static fn_3_113AC_Save fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8;
#else
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
#endif
static u8 fn_3_113AC_fzgx_pool_fzgx_bss_gap_7EE40[0x208F4 - 0x80];
#ifdef __MWERKS__
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24;
static u8 fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_28[0xC];
static u32 fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34;
#else
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 (*(u8 *)(lbl_3_bss_9F690__fzgx_owner + 0x24))
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_28 (*(u8 (*)[12])(lbl_3_bss_9F690__fzgx_owner + 0x28))
#define fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34 (*(u32 *)(lbl_3_bss_9F690__fzgx_owner + 0x34))
#endif

#ifdef __MWERKS__

#else
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_74 ((char **)&lbl_3_data_1A70.at_44)
#endif

#ifdef __MWERKS__

#else
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_15C ((char **)&lbl_3_data_1B24.at_78)
#endif

#ifdef __MWERKS__

#else
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_20C ((char **)&lbl_3_data_1C04.at_48)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_113AC_fzgx_data_layout_lbl_3_data_1A40(void);
#pragma section code_type ".text"
#endif
#define SLOT_SIZE sizeof(PasteSlot)
void fn_3_113AC(void);
#undef SLOT_SIZE
void fn_3_1180C(void);
void fn_3_118BC(void);
int fn_3_11930(void);
void fn_3_11974(void);
void fn_3_11994();

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_0(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_38(f64 *d);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_50(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_70(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_AC(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_C0(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_1A0(f32 *o);
#pragma section code_type ".text"
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11A38_fzgx_pool_primer_1C8(f32 *o);
#pragma section code_type ".text"
#endif
#define STATE lbl_3_bss_7EDD8
#define VIEW (*(PasteCam *)&lbl_3_bss_9F690)
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
inline void fn_3_11A38_set_vec(Vec *v, f32 x, f32 y, f32 z);
void fn_3_11A38(void);
#undef STATE
#undef VIEW
#undef CLAMP
void fn_3_11F60(uptr value0, uptr value1);
void fn_3_11FA0(void);
void fn_3_11FB4(u8 value_47, u8 value_46, uptr value_7EDC0);
char *fn_3_11FD0(u32 index, u32 value);
typedef struct fn_3_11FF0_Vec3 { f32 x, y, z; } fn_3_11FF0_Vec3;
typedef struct fn_3_11FF0_Triple { u16 a, b, c; } fn_3_11FF0_Triple;
typedef struct fn_3_11FF0_Part {
    u32 flags;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6[2];
    u8 unk_8;
    u8 pad_9[0x17];
    s16 unk_20;
    u8 pad_22[6];
    fn_3_11FF0_Triple unk_28;
    u8 pad_2E[2];
    f32 unk_30;
    f32 unk_34;
    u8 pad_38[0x2028];
} fn_3_11FF0_Part;
typedef struct fn_3_11FF0_PartSel {
    u8 id;
    u8 pad[7];
} fn_3_11FF0_PartSel;
typedef struct fn_3_11FF0_Entry {
    fn_3_11FF0_Part parts[4];
    u8 pad_8180[0x20];
    u8 kind;
    u8 pad_81A1[3];
    fn_3_11FF0_PartSel sel[3];
    u8 pad_81BC[4];
} fn_3_11FF0_Entry;
typedef Car fn_3_11FF0_Model;
#ifdef __MWERKS__
typedef struct fn_3_11FF0_EditorState {
    u32 unk_0;
    u32 unk_4;
    u16 unk_8;
    s16 unk_A;
    u32 unk_C;
    u32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[2];
    u32 unk_18;
    u16 unk_1C;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
    u16 unk_22;
    s16 unk_24;
    fn_3_11FF0_Triple unk_26;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u8 unk_3C;
    u8 pad_3D[3];
    u32 unk_40;
    s16 unk_44;
    u8 unk_46;
    u8 unk_47;
    u16 unk_48;
    u16 unk_4A;
    u16 unk_4C;
    u16 unk_4E;
    u8 unk_50;
    u8 unk_51;
    u8 pad_52[0x16];
} fn_3_11FF0_EditorState;
#define EDITOR_TRIPLE(o) ((o).unk_26)
#else
typedef Obj_3_bss_7EDD8 fn_3_11FF0_EditorState;
#define EDITOR_TRIPLE(o) (*(fn_3_11FF0_Triple *)&(o).unk_26)
#endif
typedef struct fn_3_11FF0_Bank {
    u16 unk_0;
    u8 pad_2[2];
    void *unk_4;
    void **unk_8;
} fn_3_11FF0_Bank;
typedef struct fn_3_11FF0_Slots {
    fn_3_11FF0_Bank banks[2];
    u16 count;
    u8 pad_1A[2];
    u8 *flags;
    void **items;
    u8 pad_24[0x1C];
} fn_3_11FF0_Slots;
CHECK_SIZE(fn_3_11FF0_Slots, 0x40);
CHECK_OFFSET(fn_3_11FF0_Slots, flags, 0x1C);
CHECK_OFFSET(fn_3_11FF0_Slots, items, 0x20);
#ifdef __MWERKS__
typedef struct fn_3_11FF0_Work {
    fn_3_11FF0_Model *model;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10410];
    u32 unk_10420;
    int (*unk_10424)(void *);
    void (*unk_10428)(void);
    void (*unk_1042C)(void);
    u8 pad_10430[0x10];
} fn_3_11FF0_Work;
#else
typedef CustomizeMachineSlot fn_3_11FF0_Work;
#endif
typedef struct fn_3_11FF0_Camera {
    u32 unk_0;
    fn_3_11FF0_Vec3 unk_4;
    fn_3_11FF0_Vec3 unk_10;
    u8 pad_1C[4];
    u16 unk_20;
    u8 pad_22[2];
} fn_3_11FF0_Camera;
typedef struct fn_3_11FF0_Camera2 {
    u32 unk_0;
    fn_3_11FF0_Vec3 unk_4;
    fn_3_11FF0_Vec3 unk_10;
    u8 pad_1C[4];
    u16 unk_20;
    u8 pad_22[0x20B6];
} fn_3_11FF0_Camera2; /* .data of emb_paste_editor.c, from lbl_3_data_1A40 */
typedef struct fn_3_11FF0_DataSec {
    u8 pad_0[0x189C];
    char file[0x2C];
    void *tbl1[11];
    void *tbl2[6];
    u8 unk_190C[4];
} fn_3_11FF0_DataSec;
typedef struct fn_3_11FF0_Parts {
    s16 a, b, c, pad;
    s32 flag, pad_C;
} fn_3_11FF0_Parts; /* .bss of emb_paste_editor.c: static objects are addressed off the section base */
#ifdef __MWERKS__
static fn_3_11FF0_Entry *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0;
#define s_entries fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0
static u32 fn_3_11FF0_fzgx_pool_s_unk_7EDC4;
static void *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8; /* 0x7EDC8 */
static fn_3_11FF0_Model *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0; /* lbl_3_bss_7EDCC */
static void *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_4;
static u16 fn_3_11FF0_fzgx_pool_s_unk_7EDD4;
static u8 fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_A;
static fn_3_11FF0_EditorState fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8;
fn_3_11FF0_Entry fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40;
static fn_3_11FF0_Slots fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000;
static fn_3_11FF0_Entry fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040;
static fn_3_11FF0_Work fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200;
static fn_3_11FF0_Camera fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F640;
static u8 fn_3_11FF0_fzgx_pool_lbl_3_bss_9F664[0x2C];
static fn_3_11FF0_Camera2 fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690;
#else
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0 (*(fn_3_11FF0_Entry **)&lbl_3_bss_7EDC0.unk_0)
#define s_entries fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0
static u32 fn_3_11FF0_fzgx_pool_s_unk_7EDC4;
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8 (*(void **)&lbl_3_bss_7EDC0.unk_8)
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0 (*(fn_3_11FF0_Model **)&EMB_PREVIEW_CAR.unk_0)
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_4 (*(void **)&EMB_PREVIEW_CAR.unk_4)
static u16 fn_3_11FF0_fzgx_pool_s_unk_7EDD4;
FZGX_OWNER(lbl_3_bss_7EDCC);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_A (EMB_PREVIEW_CAR.unk_A)
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
FZGX_OWNER(lbl_3_bss_7EE40);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40 (*(fn_3_11FF0_Entry *)lbl_3_bss_7EE40__fzgx_owner)
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000 (*(fn_3_11FF0_Slots *)&lbl_3_bss_87000)
FZGX_OWNER(lbl_3_bss_87040);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040 (*(fn_3_11FF0_Entry *)lbl_3_bss_87040__fzgx_owner)
FZGX_OWNER(lbl_3_bss_8F200);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200 (*(fn_3_11FF0_Work *)lbl_3_bss_8F200__fzgx_owner)
FZGX_OWNER(lbl_3_bss_9F640);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F640 (*(fn_3_11FF0_Camera *)lbl_3_bss_9F640__fzgx_owner)
static u8 fn_3_11FF0_fzgx_pool_lbl_3_bss_9F664[0x2C];
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690 (*(fn_3_11FF0_Camera2 *)lbl_3_bss_9F690__fzgx_owner)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#endif
#define CUR (s_entries[fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_46])
#define HEAP lbl_801A6410


#ifdef __MWERKS__

#else
#define fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl1 (*(struct {void *view[6];} *)&lbl_3_data_3308)
#endif
#ifdef __MWERKS__

#else
#define fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl2 ((void **)&lbl_3_data_3320.at_14)
#endif
#ifdef __MWERKS__

#else

#endif
#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_prime1(void);
#endif

#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
#endif
#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_prime3(void);
#endif

#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
#endif
#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_prime5(void);
#endif

#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
#endif
#ifdef __MWERKS__
__declspec(section ".fzgxpool") void fn_3_11FF0_fzgx_pool_prime7(void);
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_3_11FF0_fzgx_base_order_data(void); /* fixes the .bss layout: objects are emitted in first-access order */
void fn_3_11FF0_fzgx_bss_order(void);
#pragma section code_type ".text"
#endif
void fn_3_11FF0(void);
#undef s_entries
#undef CUR
#undef HEAP
struct fn_3_12910_tbl_ent {
    u32 unk_0;
    u8 *unk_4;
    void (*unk_8)(void);
};
void fn_3_12910(void);
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x2];
    s16 unk_A;
    u8 pad_C[0x38];
    s16 unk_44;
    u8 pad_46[0x22];
} Sound;
#else
typedef Obj_3_bss_7EDD8 Sound;
#endif
typedef struct {
    u16 count;
    void *data;
    void **items;
} fn_3_12B14_Entry;
typedef struct {
    fn_3_12B14_Entry entries[2];
    u8 pad_18[0x4];
    u8 *flags;
    void **items;
    u8 pad_24[0x1C];
} Pool; /* a view of lbl_3_bss_87000 (PasteBanks), as fn_3_11FF0_Slots */
CHECK_SIZE(Pool, 0x40);
CHECK_OFFSET(Pool, flags, 0x1C);
CHECK_OFFSET(Pool, items, 0x20);
typedef struct {
    u8 pad_0[0x4];
    Vec3u eye;
    Vec3u at;
    u8 pad_1C[0x4];
    s16 unk_20;
    u8 pad_22[0x2];
} fn_3_12B14_Cam; /* The TU's .bss objects in retail order, addressed off one section base. */
#ifdef __MWERKS__
static void *fn_3_12910__fzgx_obj_lbl_3_bss_7EDC0;
static u32 fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_4;
static u32 fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8;
static Car *fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC;
static u32 fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4;
static u32 fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_8;
static Sound fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8;
static u8 fn_3_12910__fzgx_obj_lbl_3_bss_7EE40[0x81C0];
#else
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDC0 (*(void **)&lbl_3_bss_7EDC0.unk_0)
#define fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_4 (*(u32 *)lbl_3_bss_7EDC0.pad_4)
#define fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8 (lbl_3_bss_7EDC0.unk_8)
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC (*(Car **)&EMB_PREVIEW_CAR.unk_0)
FZGX_OWNER(lbl_3_bss_7EDCC);
#define fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4 (*(uptr *)&EMB_PREVIEW_CAR.unk_4)
#define fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_8 (*(u32 *)&EMB_PREVIEW_CAR.unk_8)
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
FZGX_OWNER(lbl_3_bss_7EE40);
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EE40 (*(u8 (*)[33216])(lbl_3_bss_7EE40__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
static Pool fn_3_12910__fzgx_obj_lbl_3_bss_87000;
static u8 fn_3_12910__fzgx_obj_lbl_3_bss_87040[0x81C0];
static u8 fn_3_12910__fzgx_obj_lbl_3_bss_8F200[0x10440];
static fn_3_12B14_Cam fn_3_12910__fzgx_obj_lbl_3_bss_9F640;
static u8 fn_3_12910__lbl_3_bss_9F664__fzgx_offset_0[1];
static u8 fn_3_12910__lbl_3_bss_9F665__fzgx_offset_0;
static u8 fn_3_12910__lbl_3_bss_9F665__fzgx_offset_1;
static u8 fn_3_12910__lbl_3_bss_9F665__fzgx_offset_2;
static u8 fn_3_12910__lbl_3_bss_9F665__fzgx_offset_3[40];
static fn_3_12B14_Cam fn_3_12910__fzgx_obj_lbl_3_bss_9F690;
static u8 fn_3_12910__lbl_3_bss_9F690__fzgx_offset_24[0x14];
static Vec3u fn_3_12910__lbl_3_bss_9F690__fzgx_offset_38;
static Vec3u fn_3_12910__lbl_3_bss_9F690__fzgx_offset_44;
#else
#define fn_3_12910__fzgx_obj_lbl_3_bss_87000 (*(Pool *)&lbl_3_bss_87000)
FZGX_OWNER(lbl_3_bss_87040);
#define fn_3_12910__fzgx_obj_lbl_3_bss_87040 (*(u8 (*)[33216])(lbl_3_bss_87040__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8F200);
#define fn_3_12910__fzgx_obj_lbl_3_bss_8F200 (*(u8 (*)[66624])(lbl_3_bss_8F200__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_9F640);
#define fn_3_12910__fzgx_obj_lbl_3_bss_9F640 (*(fn_3_12B14_Cam *)(lbl_3_bss_9F640__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_9F664);
#define fn_3_12910__lbl_3_bss_9F664__fzgx_offset_0 (*(u8 (*)[1])(lbl_3_bss_9F664__fzgx_owner + 0x0))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_0 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x1))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_1 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x2))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_2 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x3))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_3 (*(u8 (*)[40])(lbl_3_bss_9F664__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_9F690);
#define fn_3_12910__fzgx_obj_lbl_3_bss_9F690 (*(fn_3_12B14_Cam *)(lbl_3_bss_9F690__fzgx_owner + 0x0))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_24 (*(u8 (*)[20])(lbl_3_bss_9F690__fzgx_owner + 0x24))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_38 (*(Vec3u *)(lbl_3_bss_9F690__fzgx_owner + 0x38))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_44 (*(Vec3u *)(lbl_3_bss_9F690__fzgx_owner + 0x44))
#endif
#ifdef __MWERKS__
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_bss_primer(void);
#endif
#define FILE_NAME (((char *)&lbl_3_data_32DC))
#ifdef __MWERKS__
#define POOL_ITEM_SETUP off = k * 4;
#define POOL_ITEM (*(void **)((u8 *)pool->items + off))
#else
#define POOL_ITEM_SETUP
#define POOL_ITEM (pool->items[k])
#endif
void fn_3_12B14(void);
#undef FILE_NAME
#undef POOL_ITEM
#undef POOL_ITEM_SETUP
typedef struct { u32 unused0; u32 unused1; fn_3_12E4C_Vec3 first; fn_3_12E4C_Vec3 second; } Data;
typedef struct { u8 pad_000[0x508]; fn_3_12E4C_Vec3 first; fn_3_12E4C_Vec3 second; } SpecialData;
void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second);
void fn_3_12FD4(u32 arg0, u32 arg1, u32 arg2, f32 *arg3, f32 *arg4);
void fn_3_1304C(void);
void fn_3_13050(void);
void fn_3_13054(void);
void fn_3_13058(void);
void fn_3_1305C(void);
void fn_3_13060(void);
void fn_3_13064(void);
void fn_3_13068(void);
void fn_3_1306C(void);
void fn_3_13070(void);
void fn_3_13074(void);
void fn_3_13078(void);

/* fzgx:begin fn_3_12B14 */
#ifdef __MWERKS__
#else
#endif
#ifdef __MWERKS__
#else
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDC0 (*(void **)&lbl_3_bss_7EDC0.unk_0)
#define fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_4 (*(u32 *)lbl_3_bss_7EDC0.pad_4)
#define fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8 (lbl_3_bss_7EDC0.unk_8)
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC (*(Car **)&EMB_PREVIEW_CAR.unk_0)
#define fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4 (*(uptr *)&EMB_PREVIEW_CAR.unk_4)
#define fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_8 (*(u32 *)&EMB_PREVIEW_CAR.unk_8)
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8
#define fn_3_12910__fzgx_obj_lbl_3_bss_7EE40 (*(u8 (*)[33216])(lbl_3_bss_7EE40__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
#else
#define fn_3_12910__fzgx_obj_lbl_3_bss_87000 (*(Pool *)&lbl_3_bss_87000)
#define fn_3_12910__fzgx_obj_lbl_3_bss_87040 (*(u8 (*)[33216])(lbl_3_bss_87040__fzgx_owner + 0x0))
#define fn_3_12910__fzgx_obj_lbl_3_bss_8F200 (*(u8 (*)[66624])(lbl_3_bss_8F200__fzgx_owner + 0x0))
#define fn_3_12910__fzgx_obj_lbl_3_bss_9F640 (*(fn_3_12B14_Cam *)(lbl_3_bss_9F640__fzgx_owner + 0x0))
#define fn_3_12910__lbl_3_bss_9F664__fzgx_offset_0 (*(u8 (*)[1])(lbl_3_bss_9F664__fzgx_owner + 0x0))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_0 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x1))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_1 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x2))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_2 (*(u8 *)(lbl_3_bss_9F664__fzgx_owner + 0x3))
#define fn_3_12910__lbl_3_bss_9F665__fzgx_offset_3 (*(u8 (*)[40])(lbl_3_bss_9F664__fzgx_owner + 0x4))
#define fn_3_12910__fzgx_obj_lbl_3_bss_9F690 (*(fn_3_12B14_Cam *)(lbl_3_bss_9F690__fzgx_owner + 0x0))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_24 (*(u8 (*)[20])(lbl_3_bss_9F690__fzgx_owner + 0x24))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_38 (*(Vec3u *)(lbl_3_bss_9F690__fzgx_owner + 0x38))
#define fn_3_12910__lbl_3_bss_9F690__fzgx_offset_44 (*(Vec3u *)(lbl_3_bss_9F690__fzgx_owner + 0x44))
#endif
#ifdef __MWERKS__
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_bss_primer(void) {
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_7EDC0);
    fzgx_touch(&fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_4);
    fzgx_touch(&fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8);
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC);
    fzgx_touch(&fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4);
    fzgx_touch(&fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_8);
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8);
    fzgx_touch(fn_3_12910__fzgx_obj_lbl_3_bss_7EE40);
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_87000);
    fzgx_touch(fn_3_12910__fzgx_obj_lbl_3_bss_87040);
    fzgx_touch(fn_3_12910__fzgx_obj_lbl_3_bss_8F200);
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_9F640);
    fzgx_touch(fn_3_12910__lbl_3_bss_9F664__fzgx_offset_0);
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_3_12910__lbl_3_bss_9F665__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_3_12910__lbl_3_bss_9F665__fzgx_offset_1;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_3_12910__lbl_3_bss_9F665__fzgx_offset_2;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_3_12910__lbl_3_bss_9F665__fzgx_offset_3;
    fzgx_touch(&fn_3_12910__fzgx_obj_lbl_3_bss_9F690);
    fzgx_touch(fn_3_12910__lbl_3_bss_9F690__fzgx_offset_24);
    fzgx_touch(&fn_3_12910__lbl_3_bss_9F690__fzgx_offset_38);
    fzgx_touch(&fn_3_12910__lbl_3_bss_9F690__fzgx_offset_44);
}
#endif
#define FILE_NAME (((char *)&lbl_3_data_32DC))
#ifdef __MWERKS__
#define POOL_ITEM_SETUP off = k * 4;
#define POOL_ITEM (*(void **)((u8 *)pool->items + off))
#else
#define POOL_ITEM_SETUP
#define POOL_ITEM (pool->items[k])
#endif
void fn_3_12B14(void) {
    Vec3u eye;
    Vec3u at;
    void ***items;
    u8 k;
    void **data;
#ifdef __MWERKS__
    u32 off;
#endif
    Pool *pool;
    u8 i;
    u8 j;

    fn_1_FC414(fn_3_12910__fzgx_obj_lbl_3_bss_8F200, 1);
    eye = fn_3_12910__lbl_3_bss_9F690__fzgx_offset_38 = (*((const Vec3u *)&lbl_3_rodata_4C8));
    at = fn_3_12910__lbl_3_bss_9F690__fzgx_offset_44 = (*((const Vec3u *)&lbl_3_rodata_4D4));
    fn_3_12910__fzgx_obj_lbl_3_bss_9F690.eye = eye;
    fn_3_12910__fzgx_obj_lbl_3_bss_9F640.eye = eye;
    fn_3_12910__fzgx_obj_lbl_3_bss_9F690.at = at;
    fn_3_12910__fzgx_obj_lbl_3_bss_9F640.at = at;
    fn_3_12910__fzgx_obj_lbl_3_bss_9F640.unk_20 = 0;
    camera_update_state(&fn_3_12910__fzgx_obj_lbl_3_bss_9F640);

    if (fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC->unk_390 & 0x04000000) {
        fn_1_14DC68(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC->unk_3A0, 1);
        fn_1_7F3AC(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC);
        fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC->unk_3A0), FILE_NAME, 0xb8c);
        fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC), FILE_NAME, 0xb8d);
    } else {
        fn_1_7F3AC(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC);
        fn_1_80F1C(fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8.unk_44, fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC);
        fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC), FILE_NAME, 0xb93);
    }

    if (fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8.unk_A != -1) {
        fn_1_435C(fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8.unk_4);
        fn_1_426C(fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8.unk_A);
        fn_3_12910__fzgx_obj_lbl_3_bss_7EDD8.unk_A = -1;
    }

    for (i = 0; i < 2; i++) {
        data = &fn_3_12910__fzgx_obj_lbl_3_bss_87000.entries[i].data;
        fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(*data), FILE_NAME, 0xba0);
        items = &fn_3_12910__fzgx_obj_lbl_3_bss_87000.entries[i].items;
        for (j = 0; j < fn_3_12910__fzgx_obj_lbl_3_bss_87000.entries[i].count; j++) {
            if ((*items)[j] != NULL) {
                fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)((*items)[j]), FILE_NAME, 0xba5);
                (*items)[j] = NULL;
            }
        }
        fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(*items), FILE_NAME, 0xba9);
        *data = NULL;
        *items = NULL;
    }

    pool = &fn_3_12910__fzgx_obj_lbl_3_bss_87000;
#ifndef __MWERKS__
    if (pool->items == NULL || pool->flags == NULL) {
        /* fn_3_11FF0 allocates the pool only for a non-empty template file, and this teardown clears it: nothing to free */
        fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC = NULL;
        fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8 = 0;
        fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4 = 0;
        fn_1_FDFF4();
        return;
    }
#endif
    for (k = 0; k < 0xEE; k++) {
        POOL_ITEM_SETUP
        if (POOL_ITEM != NULL && pool->flags[k] != 0) {
            fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(POOL_ITEM), FILE_NAME, 0xbb2);
        }
        POOL_ITEM = NULL;
    }
    fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(pool->items), FILE_NAME, 0xbb7);
    fn_1_46B4((((u32 *)&lbl_801A6410))[0], (void *)(pool->flags), FILE_NAME, 0xbb8);
    pool->flags = NULL;
    pool->items = NULL;
    fn_3_12910__fzgx_obj_lbl_3_bss_7EDCC = NULL;
    fn_3_12910__lbl_3_bss_7EDC0__fzgx_offset_8 = 0;
    fn_3_12910__lbl_3_bss_7EDCC__fzgx_offset_4 = 0;
    fn_1_FDFF4();
}
#undef FILE_NAME
#undef POOL_ITEM
#undef POOL_ITEM_SETUP
/* fzgx:end fn_3_12B14 */

/* fzgx:begin fn_3_1304C */
void fn_3_1304C(void) {
}
/* fzgx:end fn_3_1304C */

/* fzgx:begin fn_3_13050 */
void fn_3_13050(void) {
}
/* fzgx:end fn_3_13050 */

/* fzgx:begin fn_3_13054 */
void fn_3_13054(void) {
}
/* fzgx:end fn_3_13054 */

/* fzgx:begin fn_3_13058 */
void fn_3_13058(void) {
}
/* fzgx:end fn_3_13058 */

/* fzgx:begin fn_3_1305C */
void fn_3_1305C(void) {
}
/* fzgx:end fn_3_1305C */

/* fzgx:begin fn_3_13060 */
void fn_3_13060(void) {
}
/* fzgx:end fn_3_13060 */

/* fzgx:begin fn_3_13064 */
void fn_3_13064(void) {
}
/* fzgx:end fn_3_13064 */

/* fzgx:begin fn_3_13068 */
void fn_3_13068(void) {
}
/* fzgx:end fn_3_13068 */

/* fzgx:begin fn_3_1306C */
void fn_3_1306C(void) {
}
/* fzgx:end fn_3_1306C */

/* fzgx:begin fn_3_13070 */
void fn_3_13070(void) {
}
/* fzgx:end fn_3_13070 */

/* fzgx:begin fn_3_13074 */
void fn_3_13074(void) {
}
/* fzgx:end fn_3_13074 */

/* fzgx:begin fn_3_13078 */
void fn_3_13078(void) {
}
/* fzgx:end fn_3_13078 */
