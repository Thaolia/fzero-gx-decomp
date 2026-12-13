/* PAL (GFZP01) regional fragments of rel/customize/emb_paste_editor.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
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
typedef struct { Vec a; Vec b; } PasteView;

/* one 0x2060-byte entry of a paste slot */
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
} PasteEntry;

/* one paste slot (0x81C0 bytes): a header and four entries */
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

extern PasteBanks lbl_3_bss_87000;

/* lbl_3_bss_9F640: the editor camera (eye, target) */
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
extern void fn_1_FC414(void *arg0, int arg1);
/* int: the promoted types of the K&R definition's s16 parameters */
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

/* fzgx:begin fn_3_113AC */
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

static u32 fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40[29 + 0x120 / 4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFF0000, 0x53617669, 0x6E672063, 0x75727265, 0x6E742063, 0x68616E67, 0x65732E0A, 0x20497320,
    0x74686973, 0x204F4B3F, 0x20000000, 0x0, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D,
    0x82CC95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B5, 0x82DC82B7,
    0x81420A82, 0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000  /* fzgx-allow: A1 retail data bytes */
};
#ifdef __MWERKS__
static char *fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_74[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_3_data_1A44__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A70__fzgx_offset_0
};
#else
/* read-only copy of the retail table: the data unit's own object holds the same pointers */
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_74 ((char **)&lbl_3_data_1A70.at_44)
#endif
static u32 fn_3_113AC_fzgx_pool_data_lbl_3_data_1ACC[52 + 0x160 / 4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x50617374, 0x6564206F, 0x626A6563, 0x74732068, 0x61766520, 0x6368616E, 0x6765642E, 0xA205072,
    0x65706172, 0x696E6720, 0x746F2073, 0x61766520, 0x616E6420, 0x72657475, 0x726E2074, 0x6F207468,
    0x65204761, 0x72616765, 0x2E0A4973, 0x20746869, 0x73204F4B, 0x3F200000, 0x935C5B82, 0xCD5D82E8,
    0x95745B82, 0xC25D82AF, 0x82AA95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82B3, 0x82EA82C4,
    0x82A282DC, 0x82B78142, 0xA835A81, 0x5B837582, 0xB582C491, 0x4F5B82DC, 0x82A65D82, 0xCC89E65B,
    0x82AA5D96, 0xCA5B82DF, 0x82F15D82, 0xC996DF5B, 0x82E082C7, 0x5D82E882, 0xDC82B781, 0x420A82E6,
    0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F000000
};
#ifdef __MWERKS__
static char *fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_15C[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_3_data_1ACC__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1B24__fzgx_offset_0
};
#else
/* read-only copy of the retail table: the data unit's own object holds the same pointers */
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_15C ((char **)&lbl_3_data_1B24.at_78)
#endif
static u32 fn_3_113AC_fzgx_pool_data_lbl_3_data_1BB4[38 + 0xE8 / 4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x52657475, 0x726E696E, 0x6720746F, 0x20746865, 0x20707265, 0x76696F75, 0x73207363, 0x7265656E,
    0xA207769, 0x74686F75, 0x74207361, 0x76696E67, 0x20637572, 0x72656E74, 0x20636861, 0x6E676573,
    0x2E0A2049, 0x73207468, 0x6973204F, 0x4B3F2000, 0x835A815B, 0x837582B9, 0x82B882C9, 0x914F5B82,
    0xDC82A65D, 0x82CC89E6, 0x5B82AA5D, 0x96CA5B82, 0xDF82F15D, 0x82C996DF, 0x5B82E082, 0xC75D82E8,
    0x82DC82B7, 0x81420A82, 0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000  /* fzgx-allow: A1 retail data bytes */
};
#ifdef __MWERKS__
static char *fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_20C[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_3_data_1BB4__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1A6C__fzgx_offset_0, (char *)lbl_3_data_1C04__fzgx_offset_0
};
#else
/* read-only copy of the retail table: the data unit's own object holds the same pointers */
#define fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_20C ((char **)&lbl_3_data_1C04.at_48)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_3_113AC_fzgx_data_layout_lbl_3_data_1A40(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data/.bss objects in retail order */
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40;
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_74;
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1ACC;
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_15C;
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1BB4;
    s = *(u8 *)fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_20C;
    s = *(u8 *)&fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0;
    s = *fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_0;
    s = fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8;
    s = fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9;
    s = fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A;
    s = *(u8 *)&fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8;
    s = *(u8 *)fn_3_113AC_fzgx_pool_fzgx_bss_gap_7EE40;
    s = fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24;
    s = *fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_28;
    s = *(u8 *)&fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34;
}
#pragma section code_type ".text"
#endif

#define SLOT_SIZE sizeof(PasteSlot)

void fn_3_113AC(void) {
    s32 idx;
    struct { s16 value; } count;
    struct { s16 value; } i;
    u8 j;
    u16 v;
    u16 *btn;

    if (fn_1_1310E0() != 0) {
        return;
    }
    if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A != 0) {
        idx = lbl_3_bss_F0.unk_6;
        if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 4) {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A = 0;
            fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C |= 0x800000;
            return;
        }
        if ((lbl_1_bss_9F8[idx].unk_10 & 1) || (lbl_1_bss_9F8[idx].unk_12 & 1)) {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 = 0;
            fn_1_A2D84(0xA9011300);
        }
        if (((lbl_1_bss_9F8[idx].unk_10 >> 1) & 1) || ((lbl_1_bss_9F8[idx].unk_12 >> 1) & 1)) {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 = 1;
            fn_1_A2D84(0xA9011300);
        }
        btn = &lbl_1_bss_9F8[idx].unk_8;
        if ((*btn >> 9) & 1) {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 = 1;
        }
        v = *btn;
        if (((v >> 8) & 1) || ((v >> 9) & 1)) {
            if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 1) {
                if (fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 == 0) {
                    fn_1_A2D84(0xA9010100);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34 = 0x40000000;
                } else {
                    fn_1_A2D84(0xA9010200);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C = 0x40000000;
                }
                fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A = 0;
            } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 2) {
                if (fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 == 0) {
                    fn_1_A2D84(0xA9010100);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34 = 0x800000;
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A = 0;
                } else {
                    fn_1_A2D84(0xA9010200);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A = 3;
                }
            } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 3) {
                if (fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24 == 0) {
                    fn_1_A2D84(0xA9010100);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C |= 0x800000;
                } else {
                    fn_1_A2D84(0xA9010200);
                    fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C = 0x40000000;
                }
                fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A = 0;
            }
        } else {
            fn_3_12D4();
            fn_3_14C4(&fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_24);
            if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 1) {
                fn_3_131C(0xDC, fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_74[lbl_801A66B4]);
            } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 2) {
                fn_3_131C(0xDC, fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_15C[lbl_801A66B4]);
            } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_A == 3) {
                fn_3_131C(0xDC, fn_3_113AC_fzgx_pool_data_lbl_3_data_1A40_20C[lbl_801A66B4]);
            }
        }
    } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8 == 0) {
        fn_80008BA8(&lbl_3_bss_87040, &fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0.unk_0[fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_46], SLOT_SIZE);
        count.value = 0;
        for (i.value = count.value; i.value < 4; i.value++) {
            if (lbl_3_bss_7EE40.unk_20[i.value].unk_4 & 0x80000000) {
                count.value++;
            }
        }
        fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0.unk_0[fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_46].unk_7 = count.value;
        lbl_3_bss_7EE40.unk_7 = count.value;
        for (j = 0; j < 4; j++) {
            fn_80008BA8(&fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0.unk_0[fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_46].unk_20[j], &lbl_3_bss_7EE40.unk_20[j],
                        sizeof(PasteEntry));
        }
        fn_1_130EE8(fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_0, fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_4);
        fn_1_131050((void *)fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0.unk_0, fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_47);
        fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8 = 1;
    } else if (fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9 != 0) {
        if ((s32)fn_1_B7F08() != 0) {
            fn_80008BA8(&fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDC0.unk_0[fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_46], &lbl_3_bss_87040, SLOT_SIZE);
        } else {
            fn_3_11974();
        }
        fn_1_131004();
        fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_8 = 0;
        fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9 = 0;
        if (fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34 == 0x800000) {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C |= 0x800000;
        } else {
            fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDD8.unk_C = fn_3_113AC__fn_3_113AC_lbl_3_bss_9F690__fzgx_offset_34;
        }
    } else {
        fn_1_130F98();
        fn_3_113AC__fn_3_113AC_lbl_3_bss_7EDCC__fzgx_offset_9 = 1;
    }
}
#undef SLOT_SIZE
/* fzgx:end fn_3_113AC */

/* fzgx:begin fn_3_F984 */
/* card row `row`: on its first pass fn_1_B9CCC(row, 16); once fn_1_B7CD4 reports done, copies each
 * lbl_1_bss_77380 entry's 0x2000-byte block into a new allocation and stores the clamped count; returns the
 * row's next state */
static inline u8 copy_row(s32 row, u8 *state) {
    u8 i;
    u8 count;
    u8 next;

    if (fn_1_B7E98(row) != 0) {
        if (*state == 0) {
            fn_1_B9CCC(row, 16);
            *state = 1;
            next = 1;
        } else if (fn_1_B7CD4() != 0 && *state == 1) {
            count = 0;
            for (i = 0; i < 128; i++) {
                if (lbl_1_bss_77380[row][i].size == 0 || lbl_1_bss_77380[row][i].info == NULL) {
                    lbl_3_bss_87000.banks[row].items[i] = NULL;
                } else {
                    lbl_3_bss_87000.banks[row].items[i] = fn_1_45D0(lbl_801A6410, 0x2000, (char *)lbl_3_data_32DC, 0x661);
                    fn_80008BA8(lbl_3_bss_87000.banks[row].items[i], lbl_1_bss_77380[row][i].info, 0x2000);
                    lbl_3_bss_87000.banks[row].data[i] = 1;
                    count++;
                }
            }
            lbl_3_bss_87000.banks[row].count = count < 9 ? 9 : count > 128 ? 128 : count;
            *state = 2;
            next = 2;
        } else {
            lbl_3_bss_87000.banks[row].count = 9;
            return 2;
        }
        return next;
    } else {
        return 2;
    }
}

void fn_3_F984(void) {
    if (lbl_3_bss_9F664 == 0) {
        fn_1_B9BE0();
        lbl_3_bss_9F664 = 1;
    } else if (fn_1_B7C00() == 0) {
        if (lbl_3_data_32F0[0] < 2) {
            lbl_3_data_32F0[0] = copy_row(0, &lbl_3_data_32F0[0]);
        } else if (lbl_3_data_32F0[1] < 2) {
            lbl_3_data_32F0[1] = copy_row(1, &lbl_3_data_32F0[1]);
        } else if (lbl_3_bss_9F664__fzgx_offset_1[0] == 0) {
            fn_1_B9C0C();
            lbl_3_bss_9F664__fzgx_offset_1[0] = 1;
        } else {
            lbl_3_data_32F0[1] = 0;
            lbl_3_data_32F0[0] = 0;
            lbl_3_bss_7EDD8.unk_C = 0x40000000;
            lbl_3_bss_9F664 = 0;
            lbl_3_bss_9F664__fzgx_offset_1[0] = 0;
            fn_1_FE004();
        }
    }
}
/* fzgx:end fn_3_F984 */

/* fzgx:begin fn_3_11FF0 */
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

/* a view of lbl_3_bss_87000 (PasteBanks): same size and members at the same offsets on every target,
   and retail's layout wherever pointers are 4 bytes */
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
/* the projection context is a CustomizeMachineSlot (its callbacks widen) */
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
} fn_3_11FF0_Camera2;

/* .data of emb_paste_editor.c, from lbl_3_data_1A40 */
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
} fn_3_11FF0_Parts;

/* .bss of emb_paste_editor.c: static objects are addressed off the section base */
#ifdef __MWERKS__
static fn_3_11FF0_Entry *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0;
#define s_entries fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0
static u32 fn_3_11FF0_fzgx_pool_s_unk_7EDC4;
static void *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8;          /* 0x7EDC8 */
static fn_3_11FF0_Model *fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0;            /* lbl_3_bss_7EDCC */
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
/* the retail objects, not copies: the pointers widen, so name the members */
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
/* Slots and PasteBanks have the same layout on both targets */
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
/* the TU's .rodata literal pool, in retail order, ahead of this function's initializers */

#pragma section code_type ".text"
#endif

#define CUR (s_entries[fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_46])
#define HEAP lbl_801A6410

static uptr fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_gap_0[1575 + 0xB8C / 4] = {0xFFFF0000, 0x53617669, 0x6E672063, 0x75727265, 0x6E742063, 0x68616E67, 0x65732E0A, 0x20497320, 0x74686973, 0x204F4B3F, 0x20000000, 0x00000000, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B5, 0x82DC82B7, 0x81420A82, 0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000, (uptr)lbl_3_data_1A44__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A70__fzgx_offset_0, 0x50617374, 0x6564206F, 0x626A6563, 0x74732068, 0x61766520, 0x6368616E, 0x6765642E, 0x0A205072, 0x65706172, 0x696E6720, 0x746F2073, 0x61766520, 0x616E6420, 0x72657475, 0x726E2074, 0x6F207468, 0x65204761, 0x72616765, 0x2E0A4973, 0x20746869, 0x73204F4B, 0x3F200000, 0x935C5B82, 0xCD5D82E8, 0x95745B82, 0xC25D82AF, 0x82AA95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82B3, 0x82EA82C4, 0x82A282DC, 0x82B78142, 0x0A835A81, 0x5B837582, 0xB582C491, 0x4F5B82DC, 0x82A65D82, 0xCC89E65B, 0x82AA5D96, 0xCA5B82DF, 0x82F15D82, 0xC996DF5B, 0x82E082C7, 0x5D82E882, 0xDC82B781, 0x420A82E6, 0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F000000, (uptr)lbl_3_data_1ACC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1B24__fzgx_offset_0, 0x52657475, 0x726E696E, 0x6720746F, 0x20746865, 0x20707265, 0x76696F75, 0x73207363, 0x7265656E, 0x0A207769, 0x74686F75, 0x74207361, 0x76696E67, 0x20637572, 0x72656E74, 0x20636861, 0x6E676573, 0x2E0A2049, 0x73207468, 0x6973204F, 0x4B3F2000, 0x835A815B, 0x837582B9, 0x82B882C9, 0x914F5B82, 0xDC82A65D, 0x82CC89E6, 0x5B82AA5D, 0x96CA5B82, 0xDF82F15D, 0x82C996DF, 0x5B82E082, 0xC75D82E8, 0x82DC82B7, 0x81420A82, 0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000, (uptr)lbl_3_data_1BB4__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1C04__fzgx_offset_0, 0x426F6479, 0x20506172, 0x74730000, 0x837B8366, 0x83428370, 0x815B8363, 0x00000000, (uptr)lbl_3_data_1C64__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1C70__fzgx_offset_0, 0x436F636B, 0x70697420, 0x50617274, 0x73000000, 0x8352834E, 0x83728362, 0x83678370, 0x815B8363, 0x00000000, (uptr)lbl_3_data_1C98__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1CA8__fzgx_offset_0, 0x426F6F73, 0x74657220, 0x50617274, 0x73000000, 0x8375815B, 0x8358835E, 0x815B8370, 0x815B8363, 0x00000000, (uptr)lbl_3_data_1CD4__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1CE4__fzgx_offset_0, 0x46697265, 0x20537469, 0x6E677261, 0x7920426F, 0x64790000, 0x83748340, 0x83438341, 0x83588365, 0x83428393, 0x834F838C, 0x834382CC, 0x837B8366, 0x83420000, (uptr)lbl_3_data_1D10__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1D24__fzgx_offset_0, 0x46697265, 0x20537469, 0x6E677261, 0x79205061, 0x72747320, 0x31000000, 0x83748340, 0x83438341, 0x83588365, 0x83428393, 0x834F838C, 0x834382CC, 0x8370815B, 0x83630000, (uptr)lbl_3_data_1D5C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1D74__fzgx_offset_0, 0x5261696E, 0x626F7720, 0x50686F65, 0x6E697820, 0x426F6479, 0x00000000, 0x838C8343, 0x8393837B, 0x815B8374, 0x8346836A, 0x8362834E, 0x835882CC, 0x837B8366, 0x83420000, (uptr)lbl_3_data_1DAC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1DC4__fzgx_offset_0, 0x5261696E, 0x626F7720, 0x50686F65, 0x6E697820, 0x50617274, 0x73203100, 0x838C8343, 0x8393837B, 0x815B8374, 0x8346836A, 0x8362834E, 0x835882CC, 0x8370815B, 0x83638250, 0x00000000, (uptr)lbl_3_data_1DFC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1E14__fzgx_offset_0, 0x5261696E, 0x626F7720, 0x50686F65, 0x6E697820, 0x50617274, 0x73203200, 0x838C8343, 0x8393837B, 0x815B8374, 0x8346836A, 0x8362834E, 0x835882CC, 0x8370815B, 0x83638251, 0x00000000, (uptr)lbl_3_data_1E50__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1E68__fzgx_offset_0, 0x4E4F0000, 0x82A282A2, 0x82A60000, 0x59455300, 0x82CD82A2, 0x00000000, (uptr)lbl_3_data_1EA4__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1EA8__fzgx_offset_0, (uptr)lbl_3_data_1EB0__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1EB4__fzgx_offset_0, 0x3F000000, 0x3ECCCCCD, 0xC0200000, 0xBF800000, 0xC0400000, 0x40200000, 0x40000000, 0x40600000, 0x3F19999A, 0x3ECCCCCD, 0xBFCCCCCD, 0xBF4CCCCD, 0xC02CCCCD, 0x3FCCCCCD, 0x3FCCCCCD, 0x4019999A, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD, 0x3F000000, 0x3ED70A3D, 0xBFE66666, 0xBF4CCCCD, 0xC0400000, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F19999A, 0x3ED70A3D, 0xC0200000, 0xBF4CCCCD, 0xC0266666, 0x40200000, 0x40000000, 0x40266666, 0x3F266666, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x40000000, 0x40266666, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x3FCCCCCD, 0x40266666, 0x3F000000, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0266666, 0x3FE66666, 0x40000000, 0x40266666, 0x3F000000, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC0333333, 0x40000000, 0x400CCCCD, 0x40333333, 0x3F19999A, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD, 0xC0333333, 0x40000000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3EE66666, 0xC0000000, 0xBF4CCCCD, 0xC00CCCCD, 0x40000000, 0x40000000, 0x40333333, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x40200000, 0x404CCCCD, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333, 0x3F19999A, 0x3EB33333, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FE66666, 0x40333333, 0x3F19999A, 0x3EB33333, 0xBFE66666, 0xBF4CCCCD, 0xC0333333, 0x3FE66666, 0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x402CCCCD, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3EC28F5C, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x40133333, 0x40400000, 0x3F266666, 0x3EF5C28F, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x400CCCCD, 0x40400000, 0x3F19999A, 0x3ECCCCCD, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x40000000, 0x40400000, 0x3F000000, 0x3E0F5C29, 0xBFE66666, 0xBF4CCCCD, 0xC02CCCCD, 0x3FE66666, 0x3FE66666, 0x40400000, 0x3F19999A, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x4019999A, 0x40400000, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x40400000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC02CCCCD, 0x40000000, 0x400CCCCD, 0x40400000, 0x3F19999A, 0x3E99999A, 0xC0133333, 0xBF4CCCCD, 0xC0533333, 0x40133333, 0x40333333, 0x40400000, 0x3F19999A, 0x3E99999A, 0xC0133333, 0xBF4CCCCD, 0xC0400000, 0x40133333, 0x40133333, 0x40400000, 0x3F000000, 0x3E19999A, 0xC0133333, 0xBF4CCCCD, 0xC0200000, 0x4019999A, 0x40133333, 0x40333333, 0x3F19999A, 0x3E4CCCCD, 0xBFF33333, 0xBF4CCCCD, 0xC0200000, 0x3FF33333, 0x40333333, 0x40533333, 0x3ECCCCCD, 0x3E19999A, 0xC0200000, 0xBF4CCCCD, 0xC039999A, 0x40200000, 0x40133333, 0x40533333, 0x3F000000, 0x3E4CCCCD, 0xC0200000, 0xBF4CCCCD, 0xC039999A, 0x40200000, 0x40133333, 0x40533333, 0x3F000000, 0x3E19999A, 0xBFCCCCCD, 0xBF4CCCCD, 0xBFE66666, 0x3FCCCCCD, 0x3FE66666, 0x40000000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x40000000, 0x40200000, 0x3F000000, 0x3EB33333, 0xC0000000, 0xBF4CCCCD, 0xC0133333, 0x40000000, 0x400CCCCD, 0x4019999A, 0x3F000000, 0x3F000000, 0xC0000000, 0xBF4CCCCD, 0xC0400000, 0x40000000, 0x400CCCCD, 0x404CCCCD, 0x3F000000, 0x3ECCCCCD, 0xC0000000, 0xBF4CCCCD, 0xC039999A, 0x40000000, 0x40200000, 0x40333333, 0x3F266666, 0x3E99999A, 0xC0200000, 0xBF4CCCCD, 0xC0400000, 0x40200000, 0x400CCCCD, 0x40333333, 0x3F000000, 0x3F000000, 0xBF4CCCCD, 0xBF800000, 0xC0000000, 0x3FF33333, 0x3F4CCCCD, 0x3F800000, 0x3F000000, 0x3F000000, 0xBFF33333, 0xBF800000, 0xC0000000, 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000, 0x3F000000, 0x3F000000, 0xBF000000, 0xBF4CCCCD, 0xBFE66666, 0x3F000000, 0x3FE66666, 0x3F666666, 0x3F000000, 0x3EAE147B, 0xC0133333, 0xBF333333, 0xC0000000, 0x40133333, 0x3FF33333, 0x3FC00000, 0x3F000000, 0x3ECCCCCD, 0xC0266666, 0xBF333333, 0xBFC00000, 0x40266666, 0x3FA66666, 0x40133333, 0x3F000000, 0x3F000000, 0xC0133333, 0xBF800000, 0xC0133333, 0x40133333, 0x40000000, 0x40133333, 0x3F000000, 0x3F000000, 0xBFB33333, 0xBF800000, 0xC0133333, 0x3FB33333, 0x3FC00000, 0x40266666, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0000000, 0x40000000, 0x3F99999A, 0x40266666, 0x3F000000, 0x3E99999A, 0xC0200000, 0xBF666666, 0xC00CCCCD, 0x40200000, 0x3FE66666, 0x40000000, 0x3F000000, 0x3E99999A, 0xC0066666, 0xBF8CCCCD, 0xBFB33333, 0x40066666, 0x40066666, 0x40200000, 0x3EE66666, 0x3F000000, 0xC0133333, 0xBF800000, 0xC0200000, 0x40133333, 0x40000000, 0x40200000, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF4CCCCD, 0xC0133333, 0x40000000, 0x3FC00000, 0x402CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC0333333, 0xBF000000, 0xBFE66666, 0x40266666, 0x3FC00000, 0x3FE66666, 0x3F000000, 0x3DCCCCCD, 0xC0333333, 0xBF4CCCCD, 0xBFD9999A, 0x40333333, 0x3FD9999A, 0x40133333, 0x3F000000, 0x3E800000, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x3FC00000, 0x40200000, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFE66666, 0x3FE66666, 0x3FE66666, 0x40133333, 0x3F000000, 0x3E800000, 0xC0200000, 0xBF333333, 0xC0133333, 0x40200000, 0x40000000, 0x40333333, 0x3F000000, 0x3E800000, 0xC019999A, 0xBF666666, 0xC0333333, 0x4019999A, 0x3FCCCCCD, 0x40333333, 0x3F000000, 0x3E4CCCCD, 0xBFC00000, 0xBF99999A, 0xC019999A, 0x3FC00000, 0x40200000, 0x4019999A, 0x3F000000, 0x3E4CCCCD, 0xBFF33333, 0xBF333333, 0xC0000000, 0x3FF33333, 0x400CCCCD, 0x40800000, 0x3F000000, 0x3E4CCCCD, 0xC0066666, 0xBF333333, 0xC0000000, 0x40066666, 0x3FE66666, 0x40400000, 0x3F000000, 0x3DCCCCCD, 0xBFD9999A, 0xBF000000, 0xC019999A, 0x3FD9999A, 0x40200000, 0x40400000, 0x3F000000, 0x3EB851EC, 0xC0000000, 0xBF4CCCCD, 0xBFC00000, 0x40000000, 0x3FF33333, 0x40333333, 0x3F000000, 0x3E19999A, 0xC0000000, 0xBF4CCCCD, 0xC0200000, 0x40000000, 0x3FF33333, 0x400CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC019999A, 0xBF666666, 0xC019999A, 0x4019999A, 0x40000000, 0x4019999A, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF800000, 0xBFE66666, 0x400CCCCD, 0x40000000, 0x402CCCCD, 0x3F000000, 0x3E19999A, 0xC0466666, 0xBF333333, 0xC00CCCCD, 0x40466666, 0x40000000, 0x4079999A, 0x3F000000, 0x3E99999A, 0xC0466666, 0xBF19999A, 0xC0000000, 0x40466666, 0x40000000, 0x40266666, 0x3F000000, 0x3ECCCCCD, 0xBFA66666, 0xBF333333, 0xBFB33333, 0x3FA66666, 0x3FC00000, 0x3FB33333, 0x3F4CCCCD, 0x3C23D70A, 0xBFA66666, 0xBF333333, 0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FC00000, 0x3F000000, 0x3F000000, 0xBFB33333, 0xBF666666, 0xC0000000, 0x3FB33333, 0x3FC00000, 0x40200000, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF800000, 0xBFC00000, 0x3FB33333, 0x3FC00000, 0x3FC00000, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD, 0xBFC00000, 0x3FC00000, 0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E99999A, 0xBFA66666, 0xBECCCCCD, 0xBFC00000, 0x3FA66666, 0x3FA66666, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xC0066666, 0xBF4CCCCD, 0xBFA66666, 0x40066666, 0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD, 0xBFC00000, 0xBF800000, 0xBFCCCCCD, 0x3FC00000, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xC02CCCCD, 0xBF666666, 0xBFE66666, 0x402CCCCD, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFCCCCCD, 0x40000000, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3DCCCCCD, 0xC0000000, 0xBF4CCCCD, 0xBFCCCCCD, 0x40000000, 0x40000000, 0x400CCCCD, 0x3F000000, 0x3E800000, 0xC019999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x4019999A, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3EE66666, 0xBFD9999A, 0xBF666666, 0xBFD9999A, 0x3FD9999A, 0x3FCCCCCD, 0x40400000, 0x3F000000, 0x3E800000, 0xBFD9999A, 0xBF666666, 0xBFCCCCCD, 0x3FCCCCCD, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E800000, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FB33333, 0x40000000, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3F99999A, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFF33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FF33333, 0x3FB33333, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFD9999A, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FD9999A, 0x3FB33333, 0x3FF33333, 0x3F000000, 0x3E800000, 0xBFF33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FF33333, 0x3FCCCCCD, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x40000000, 0x3FCCCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFB33333, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FB33333, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3E99999A, 0xBFCCCCCD, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FCCCCCD, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3EAE147B, 0xBFC00000, 0xBF4CCCCD, 0xBFCCCCCD, 0x3FC00000, 0x3FD9999A, 0x3FCCCCCD, 0x3F000000, 0x3F000000, 0xBFE66666, 0xBF333333, 0xBFC00000, 0x3FE66666, 0x3F4CCCCD, 0x3F666666, 0x3F000000, 0x3EE66666, 0xBFA66666, 0xBF800000, 0xBF4CCCCD, 0x3FA66666, 0x3F99999A, 0x3F4CCCCD, 0x3F000000, 0x3EE66666, 0xBFB33333, 0xBF800000, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3F333333, 0x3F000000, 0x3E99999A, 0xBFB33333, 0xBFC00000, 0xBFCCCCCD, 0x3FB33333, 0x3FC00000, 0x3F19999A, 0x3F000000, 0x3ECCCCCD, 0xBF99999A, 0xBF666666, 0xBFC00000, 0x3F99999A, 0x3FC00000, 0x3F666666, 0x3F000000, 0x3E99999A, 0xBFA66666, 0xBF8CCCCD, 0xBFB33333, 0x3FA66666, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFC00000, 0xBF4CCCCD, 0xBFA66666, 0x3FC00000, 0x3F8CCCCD, 0x3FC00000, 0x3F19999A, 0x3ECCCCCD, 0xBFB33333, 0xBFA66666, 0xC019999A, 0x3FB33333, 0x3FA66666, 0x3F800000, 0x3F000000, 0x3E4CCCCD, 0xBFCCCCCD, 0xBFB33333, 0xBF4CCCCD, 0x3FCCCCCD, 0x3FCCCCCD, 0x3FC00000, 0x3F000000, 0x3E4CCCCD, 0xBFD9999A, 0xBF99999A, 0xBF99999A, 0x3FD9999A, 0x3F99999A, 0x3F4CCCCD, 0x3F000000, 0x3DCCCCCD, 0xC0066666, 0xBF4CCCCD, 0xC0000000, 0x40066666, 0x3FC00000, 0x3F4CCCCD, 0x3F000000, 0x3E800000, 0xBFE66666, 0xBF8CCCCD, 0xBFE66666, 0x3FE66666, 0x3FE66666, 0x3F666666, 0x3F000000, 0x3E99999A, 0xBFF33333, 0xBF8CCCCD, 0xBFD9999A, 0x3FF33333, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3EE66666, 0xC00CCCCD, 0xBFA66666, 0xBFE66666, 0x400CCCCD, 0x3F8CCCCD, 0x3F333333, 0x3F000000, 0x3E4CCCCD, 0xBF99999A, 0xBF4CCCCD, 0xC0200000, 0x3F99999A, 0x3FCCCCCD, 0x3F666666, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF99999A, 0xC0000000, 0x400CCCCD, 0x3F800000, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xC00CCCCD, 0xBF99999A, 0xBFCCCCCD, 0x400CCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xBFCCCCCD, 0xBFC00000, 0xC0000000, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E800000, 0xBFCCCCCD, 0xBF8CCCCD, 0xBFF33333, 0x3FCCCCCD, 0x3F8CCCCD, 0x3F4CCCCD, 0x3F000000, 0x3E99999A, 0xC0000000, 0xBF8CCCCD, 0xBFC00000, 0x40000000, 0x3FB33333, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFC00000, 0xBF99999A, 0xBFC00000, 0x3FC00000, 0x40066666, 0x3F4CCCCD, 0x3F000000, 0x3E4CCCCD, 0xBFCCCCCD, 0xBFB33333, 0xBFC00000, 0x3FCCCCCD, 0x3FA66666, 0x3F4CCCCD, 0x3F000000, 0x3E19999A, 0xBFF33333, 0xBF99999A, 0xC0000000, 0x3FF33333, 0x3F99999A, 0x3F800000, 0x3F000000, 0x3EAE147B, 0xBFF33333, 0xBF800000, 0xBFD9999A, 0x3FF33333, 0x3F800000, 0x3F333333, 0x4C6F6164, 0x696E6720, 0x456D626C, 0x656D2E2E, 0x2E000000, 0x83478393, 0x8375838C, 0x838082F0, 0x838D815B, 0x83689286, 0x82C582B7, 0x81420000, 0x53656C65, 0x63742061, 0x20506C61, 0x63652074, 0x6F205265, 0x67697374, 0x65722074, 0x68652045, 0x6D626C65, 0x6D2E2000, 0x83478393, 0x8375838C, 0x838082F0, 0x936F985E, 0x82B782E9, 0x8FEA8F8A, 0x82F09149, 0x91F082B5, 0x82C482AD, 0x82BE82B3, 0x82A28142, 0x00000000, 0x52656D6F, 0x76652045, 0x6D626C65, 0x6D3F0000, 0x83478393, 0x8375838C, 0x838082F0, 0x82CD82AA, 0x82B582DC, 0x82B782A9, 0x81480000, 0x53656C65, 0x63742050, 0x61727473, 0x2E200000, 0x8370815B, 0x836382F0, 0x914991F0, 0x82B582C4, 0x82AD82BE, 0x82B382A2, 0x81420000, 0x53656C65, 0x63742061, 0x6E20456D, 0x626C656D, 0x2E200000, 0x83478393, 0x8375838C, 0x838082F0, 0x914991F0, 0x82B582C4, 0x82AD82BE, 0x82B382A2, 0x81420000, 0x8FE38F91, 0x82AB8A6D, 0x94469286, 0x82C582B7, 0x81420000, 0x4170706C, 0x7920456D, 0x626C656D, 0x2E200000, 0x83478393, 0x8375838C, 0x838082F0, 0x935C82E8, 0x957482AF, 0x82DC82B7, 0x81420000, 0x436F6D70, 0x6C657469, 0x6E672070, 0x726F6365, 0x7373696E, 0x672E2E2E, 0x00000000, 0x8F4997B9, 0x8F88979D, 0x928682C5, 0x82B78142, 0x00000000, 0x436F6E66, 0x69726D69, 0x6E672073, 0x6176652E, 0x2E2E0000, 0x835A815B, 0x83758A6D, 0x94469286, 0x82C582B7, 0x81420000, (uptr)lbl_3_data_2DCC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2DE0__fzgx_offset_0, (uptr)lbl_3_data_2DFC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2E24__fzgx_offset_0, (uptr)lbl_3_data_2E54__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2E64__fzgx_offset_0, (uptr)lbl_3_data_2E80__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2E90__fzgx_offset_0, (uptr)lbl_3_data_2EAC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2EC0__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2EE0__fzgx_offset_0, (uptr)lbl_3_data_2EF4__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2F04__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2F20__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2F3C__fzgx_offset_0, (uptr)lbl_3_data_2F50__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_2F64__fzgx_offset_0, 0x83AD2052, 0x6F746174, 0x65204D61, 0x6368696E, 0x65000000, 0x83AD208E, 0xD45B82AD, 0x82E982DC, 0x5D82CC89, 0xF15B82A9, 0x82A25D93, 0x5D5B82C4, 0x82F15D00, 0x83A6204D, 0x6F766520, 0x43616D65, 0x72610000, 0x83A62083, 0x4A838183, 0x8982CC88, 0xDA5B82A2, 0x5D93AE5B, 0x82C782A4, 0x5D000000, 0x83A183AF, 0x205A6F6F, 0x6D000000, 0x83A183AF, 0x20835981, 0x5B838000, 0x83A42050, 0x72657669, 0x65770000, 0x83A42083, 0x76838C83, 0x72838581, 0x5B000000, 0x83B283B4, 0x20496E63, 0x72656173, 0x652F5265, 0x64756365, 0x20456D62, 0x6C656D20, 0x53697A65, 0x00000000, 0x83B283B4, 0x20834783, 0x93837583, 0x8C838082, 0xCC8A675B, 0x82A982AD, 0x5D91E55B, 0x82BE82A2, 0x5D81458F, 0x6B5B82B5, 0x82E382AD, 0x205D8FAC, 0x5B2082B5, 0x82E582A4, 0x5D000000, 0x839F2050, 0x61737465, 0x00000000, 0x839F2093, 0x5C5B82CD, 0x5D82E900, 0x839F2050, 0x65656C20, 0x6F666600, 0x839F2082, 0xCD82AA82, 0xB7000000, (uptr)lbl_3_data_3068__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_307C__fzgx_offset_0, (uptr)lbl_3_data_309C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_30AC__fzgx_offset_0, (uptr)lbl_3_data_30C8__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_30D4__fzgx_offset_0, (uptr)lbl_3_data_30E0__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_30EC__fzgx_offset_0, (uptr)lbl_3_data_30FC__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_3120__fzgx_offset_0, (uptr)lbl_3_data_315C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_3168__fzgx_offset_0, (uptr)lbl_3_data_3174__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)lbl_3_data_3180__fzgx_offset_0, 0x00000000, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_F984__fzgx_offset_0, 0x00000001, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_FD30__fzgx_offset_0, 0x00000002, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_104C4__fzgx_offset_0, 0x00000003, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_10260__fzgx_offset_0, 0x00000004, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_106FC__fzgx_offset_0, 0x00000005, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_10B68__fzgx_offset_0, 0x00000006, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_10CB8__fzgx_offset_0, 0x00000007, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_118BC__fzgx_offset_0, 0x00000008, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_1180C__fzgx_offset_0, 0x00000009, (uptr)lbl_3_data_1A6C__fzgx_offset_0, (uptr)fn_3_113AC__fzgx_offset_0, 0x25730A00, 0x2F626366, 0x66666666, 0x662F0000, 0x2F626366, 0x66663230, 0x302F0000, 0x25732573, 0x25732020, 0x20202573, 0x25732573, 0x0A000000}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file[0x2C] = {0x65, 0x6D, 0x62, 0x5F, 0x70, 0x61, 0x73, 0x74, 0x65, 0x5F, 0x65, 0x64, 0x69, 0x74, 0x6F, 0x72, 0x2E, 0x63, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0x2F, 0x65, 0x6D, 0x62, 0x6C, 0x65, 0x6D, 0x2F, 0x73, 0x61, 0x6D, 0x70, 0x6C, 0x65, 0x2E, 0x62, 0x69, 0x6E, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
#ifdef __MWERKS__
static struct {void *view[6]; u8 path[0x14];} fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl1 = {{(void *)lbl_3_data_32F4__fzgx_offset_0, (void *)lbl_3_data_32F4__fzgx_offset_0, (void *)lbl_3_data_32F4__fzgx_offset_0, (void *)lbl_3_data_32F4__fzgx_offset_0, (void *)lbl_3_data_32F4__fzgx_offset_0, (void *)lbl_3_data_32F4__fzgx_offset_0}, {0x2E, 0x2F, 0x65, 0x6D, 0x62, 0x6C, 0x65, 0x6D, 0x2F, 0x63, 0x68, 0x61, 0x72, 0x61, 0x2E, 0x62, 0x69, 0x6E, 0x00, 0x00}}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* read-only copy of the retail table; the data unit's own object holds the same pointers */
#define fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl1 (*(struct {void *view[6];} *)&lbl_3_data_3308)
#endif
#ifdef __MWERKS__
static void *fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl2[6] = {(void *)(uptr)lbl_3_data_3320__fzgx_offset_0, (void *)(uptr)lbl_3_data_3320__fzgx_offset_0, (void *)(uptr)lbl_3_data_3320__fzgx_offset_0, (void *)(uptr)lbl_3_data_3320__fzgx_offset_0, (void *)(uptr)lbl_3_data_3320__fzgx_offset_0, (void *)(uptr)lbl_3_data_3320__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* read-only copy of the retail table; the data unit's own object holds the same pointers */
#define fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl2 ((void **)&lbl_3_data_3320.at_14)
#endif
#ifdef __MWERKS__
static u8 fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_unk_190C[4] = {0x65, 0x6D, 0x62, 0x6C};
#else
/* retail's name is the whole 0x334C string; the scaffold above only keeps its first word */
static u8 fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_unk_190C[18] = "emblem_paste_disp";
#endif

/* the TU's .rodata literal pool, in retail order, ahead of this function's initializers */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 50.0f;
    s = 500.0f;
    s = 31.200000762939453f;
    s = 312.0f;
    s = 68.0f;
    s = 20.0f;
    s = 96.0f;
    s = 1.3600000143051147f;
    s = 161.0f;
    s = 1.015625f;
    s = 129.0f;
    s = 15.0f;
    s = 10.0f;
    s = 0.0f;
    s = 86.0f;
    s = 0.5f;
    s = 139.0f;
    s = 75.0f;
    d = 4503601774854144.0;
}
#endif
static const unsigned long fn_3_11FF0_fzgx_pool_table2[3] = {0xFFFF0000, 0xFFFF0000, 0xFFFFFF00};
  /* fzgx-allow: A1 retail pool bytes */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_11FF0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
#endif
  /* fzgx-allow: S2 pool primer sink */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime3(void) {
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
    s = 320.0f;
    s = 240.0f;
    s = 5.0f;
    s = 6.099999904632568f;
    s = 0.800000011920929f;
    s = 228.0f;
    s = 252.0f;
    s = 0.10000000149011612f;
    s = -30.0f;
    s = 750.0f;
    s = 48.0f;
    s = 660.0f;
    s = 44.0f;
    s = 24.0f;
    s = 302.0f;
    s = 70.0f;
    s = 330.0f;
    s = 1.2699999809265137f;
    s = 390.0f;
    s = 308.0f;
    s = 1.0f;
    s = 368.0f;
    s = 360.0f;
    s = 30.0f;
    s = 0.4000000059604645f;
    s = 32768.0f;
    s = 0.90625f;
    s = 0.921875f;
    s = 0.9375f;
}
#endif
static const unsigned long fn_3_11FF0_fzgx_pool_table4[25] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x40200000, 0xC1700000, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x40200000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x40200000, 0xC1700000};  /* fzgx-allow: A1 float bit patterns (5.0f, -15.625f, 2.5f) in retail pool table, not addresses */
  /* fzgx-allow: A1 retail pool bytes */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_11FF0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
#endif
  /* fzgx-allow: S2 pool primer sink */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 55.0f;
    s = 90000.0f;
    s = 95.0f;
    s = 17.0f;
    s = 354.0f;
    s = 310.0f;
    s = 365.0f;
    s = 143.0f;
    s = 19.29990005493164f;
    s = 0.009999999776482582f;
    s = 0.75f;
    s = 351.0f;
    s = 387.0f;
    s = 0.6000000238418579f;
    s = 0.699999988079071f;
}
static const u32 fn_3_11FF0_fzgx_pool_prime5_pal_ins1[2] = {0x3E800000, 0x3F0CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime5_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_11FF0_fzgx_pool_prime5_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime5_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 348.0f;
    s = 384.0f;
}
#endif
static const unsigned long fn_3_11FF0_fzgx_pool_table6[1] = {0xFFFFFFFF};
  /* fzgx-allow: A1 retail pool bytes */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_11FF0_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
#endif
  /* fzgx-allow: S2 pool primer sink */
#ifdef __MWERKS__
__declspec(section ".fzgxpool") static void fn_3_11FF0_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 200.0f;
    s = 0.05000000074505806f;
    s = 0.3499999940395355f;
    s = 0.0005000000237487257f;
    s = 0.0020000000949949026f;
    s = 0.004999999888241291f;
    d = 0.75;
    s = 256.0f;
    s = 128.0f;
    s = 512.0f;
    s = 2048.0f;
    s = 16383.0f;
    s = 4.5f;
    d = 0.100000001490116119384765625;
    s = 0.02500000037252903f;
    d = 0.5;
}
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_3_11FF0_fzgx_base_order_data(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: the TU references .data in retail order */
    s = *(u8 *)&fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_gap_0;
    s = *(u8 *)&fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file;
    s = *(u8 *)&fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl2;
    s = *(u8 *)&fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_unk_190C;
}
/* fixes the .bss layout: objects are emitted in first-access order */
void fn_3_11FF0_fzgx_bss_order(void) {
    fn_80008BEC(&s_entries, 0, 0);
    fn_80008BEC(&fn_3_11FF0_fzgx_pool_s_unk_7EDC4, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_4, 0, 0);
    fn_80008BEC(&fn_3_11FF0_fzgx_pool_s_unk_7EDD4, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_A, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F640, 0, 0);
    fn_80008BEC(&fn_3_11FF0_fzgx_pool_lbl_3_bss_9F664, 0, 0);
    fn_80008BEC(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690, 0, 0);
}
#pragma section code_type ".text"
#endif

 /* fzgx-allow: A1 measured pool bytes and bindings */

void fn_3_11FF0(void) {
    u8 buffer1[0x2000] __attribute__((aligned(32)));
    u8 buffer2[0x2000] __attribute__((aligned(32)));
    LoadFile file1;
    LoadFile file2;
    fn_3_11FF0_Vec3 pos = {0.0f, 0.0f, 5.0f};
    fn_3_11FF0_Vec3 target = {0.0f, 0.0f, 0.0f};
    fn_3_11FF0_Vec3 up = {0.0f, 1.0f, 0.0f};
    fn_3_11FF0_Parts parts;
    
    s8 mode;
    u8 i, j;
    s32 oldCount;
    s32 count;
    u32 packed;

    fn_1_4A00(1, 15, (void *)(uptr)fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_4);
    fn_1_A176C((void *)lbl_1_bss_6EAD0.unk_0->unk_0, 8);
    fn_80008BA8(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40, &CUR, sizeof(fn_3_11FF0_Entry));
    fn_80008BA8(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040, &CUR, sizeof(fn_3_11FF0_Entry));
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F640.unk_4 = pos;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690.unk_10 = target;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F640.unk_10 = target;
    {
        fn_3_11FF0_Vec3 eye = {0.0f, 0.0f, 5.0f};
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690.unk_4 = eye;
    }
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690.unk_20 = 0;
    camera_update_state(&fn_3_11FF0__fn_3_11FF0_lbl_3_bss_9F690);
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_C = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_10 = 0;
    EDITOR_TRIPLE(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8) = fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[0].unk_28;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_14 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_24 = -1;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_22 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_15 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_18 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_1C = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_1F = 4;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_A = -1;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_1E = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_40 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_C = 0x80000000;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_21 = 10;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_20 = 10;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_3C = 2;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_48 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_4A = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_4C = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_4E = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_50 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_51 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_2C = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_30 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_34 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_38 = 0;
    fn_1_435C(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_4);
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_A = fn_1_3F8C((char *)fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_unk_190C, fn_3_E6F8, NULL, 6);
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0 = fn_1_45D0(HEAP, CUSTOMIZE_ENTRY_SIZE, fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xA81);
    fn_80008BEC(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0, 0, CUSTOMIZE_ENTRY_SIZE);
    if (!(CUR.parts[0].flags & 0x40000000)) {
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDD8.unk_44 = fn_1_80CC4(CUR.parts[0].unk_5, 0, 0, fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0);
        mode = 1;
        if (CUR.kind == 4) {
            CUR.parts[0].unk_8 = 2;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[0].unk_8 = 2;
        } else if (CUR.kind == 40) {
            CUR.parts[0].unk_8 = 3;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[0].unk_8 = 3;
        } else {
            CUR.parts[0].unk_8 = 1;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[0].unk_8 = 1;
        }
        for (i = 0; i < 4; i++) {
            fn_3_12FD4(0, (u8)CUR.parts[i].unk_20, CUR.kind, &CUR.parts[i].unk_30, &CUR.parts[i].unk_34);
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[i].unk_30 = CUR.parts[i].unk_30;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EE40.parts[i].unk_34 = CUR.parts[i].unk_34;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040.parts[i].unk_30 = CUR.parts[i].unk_30;
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87040.parts[i].unk_34 = CUR.parts[i].unk_34;
        }
    } else {
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8 = fn_1_45D0(HEAP, sizeof(StaticDispSet), fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xAA5);
        fn_80008BEC(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8, 0, sizeof(StaticDispSet));
        fn_80008BEC(&parts, 0, sizeof(fn_3_11FF0_Parts));
        {
            for (j = 0; j < 3; j++) {
                ((s16 *)&parts)[j] = CUR.sel[j].id;
            }
            parts.flag = 1;
            mode = 1;
            fn_1_14D8DC((u8 *)&parts, fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8, 1);
        }
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0->unk_3A0 = (CarPart *)fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDC0__fzgx_offset_8;
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0->unk_390 |= 0x04000000;
        for (i = 0; i < 4; i++) {
            fn_3_12FD4(5, (u8)CUR.parts[i].unk_20, CUR.sel[CUR.parts[i].unk_20].id, &CUR.parts[i].unk_30, &CUR.parts[i].unk_34);
        }
    }
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_4 = fn_1_7F254(&CUR, mode);
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0->unk_3A4 = fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_4;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_4 = 4;
#ifdef __MWERKS__
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.model = fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_10424 = fn_1_FD324;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_10428 = (void (*)(void))fn_1_FDC00;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_1042C = (void (*)(void))fn_1_FD27C;
#else
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.obj = fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_10424 = (void *)fn_1_FD324;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_10428 = (void *)fn_1_FDC00;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_1042C = (void *)fn_1_FD27C;
#endif
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_10420 = 0;
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_8F200.unk_C = 0x20000000;
    for (i = 0; i < 2; i++) {
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.banks[i].unk_8 = fn_1_45D0(HEAP, 0x80 * sizeof(void *), fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xACD);
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.banks[i].unk_4 = fn_1_45D0(HEAP, 0x80, fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xACE);
        for (j = 0; j < 0x80; j++) {
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.banks[i].unk_8[j] = 0;
        }
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.banks[i].unk_0 = 9;
    }
    if (fn_1_45730(fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl1.view[lbl_801A66B4], &file1)) {
        packed = fn_1_45B2C(&file1);
        fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.count = packed >> 13;
        if (packed != 0) {
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags = fn_1_45D0(HEAP, 0x100, fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xAE9);
            fn_80008BEC(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags, 0, 0xEE);
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items = fn_1_45D0(HEAP, 0xF0 * sizeof(void *), fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xAEB);
            for (i = 0; i < fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.count; i++) {
                if (fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.count > i) {
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags[i] = 1;
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[i] = fn_1_45D0(HEAP, 0x2000, fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xAF1);
                    fn_80008BEC(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[i], 0, 0x2000);
                    fn_1_458A0(&file1, buffer1, 0x2000, ((i << 13) + 31) & ~31);
                    fn_80008BA8(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[i], buffer1, 0x2000);
                } else {
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags[i] = 0;
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[i] = 0;
                }
            }
        }
        fn_1_45850(&file1);
    }
    if (fn_1_45730(fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_tbl2[lbl_801A66B4], &file2)) {
        oldCount = fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.count;
        count = oldCount;
        packed = fn_1_45B2C(&file2);
        if (packed != 0) {
            for (i = oldCount; i < oldCount + (packed >> 13); i++) {
                if ((i == oldCount + (packed >> 13) - 3 && fn_1_F7BE4(0x15)) ||
                    (i == oldCount + (packed >> 13) - 2 && fn_1_F7BE4(0x21)) ||
                    (i == oldCount + (packed >> 13) - 1 && fn_1_F7BE4(0x21)) ||
                    fn_1_F7BE4((i - oldCount))) {
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags[count] = 1;
                    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[count] = fn_1_45D0(HEAP, 0x2000, fn_3_11FF0_fzgx_pool_native_lbl_3_data_1A40_file, 0xB29);
                    fn_80008BEC(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[count], 0, 0x2000);
                    fn_1_458A0(&file2, buffer2, 0x2000, (((i - oldCount) << 13) + 31) & ~31);
                    fn_80008BA8(fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[count], buffer2, 0x2000);
                    count++;
                }
            }
            for (; i < 0xEE; i++) {
                fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.items[i] = 0;
                fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.flags[i] = 0;
            }
            fn_3_11FF0__fn_3_11FF0_lbl_3_bss_87000.count = count;
        }
        fn_1_45850(&file2);
    }
    fn_3_11FF0__fn_3_11FF0_lbl_3_bss_7EDCC__fzgx_offset_A = 0;
}
#undef s_entries
#undef CUR
#undef HEAP
/* fzgx:end fn_3_11FF0 */
