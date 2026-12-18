#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/font_info.h"
#include "rel/main_rel/rob_object.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
/* driver.h types these two by their retail size; fn_1_A96FC's block owns their definitions. */
#define lbl_1_data_35A70 fzgx_driver_h_lbl_1_data_35A70
#define lbl_1_bss_71674 fzgx_driver_h_lbl_1_bss_71674
#include "rel/main_rel/driver_pose.h"
#include "rel/main_rel/driver.h"
#undef lbl_1_data_35A70
#undef lbl_1_bss_71674
/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define DRIVER_C_PROLOGUE
#include "rel/main_rel/prog.h"
#include "psvec.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/car.h"
#include "rel/main_rel/motasglist.h"
#include "rel/main_rel/driver_model.h"
#include "fzgx_endian.h"
#include "dolphin/hw_regs.h"
#include "runtime/va_list.h"
#include "mathutil_lc.h"
/* The objects of this TU (retail .bss 0x6F648..0x71690): MWCC lays uninitialised objects out in the order the code
 * first uses them, which is retail's. lbl_1_bss_71660 is the last flag followed by three words that no code reads: an
 * unreferenced object would come last in the section, not here, so they are part of it. */
extern Obj_1_bss_6F648 lbl_1_bss_6F648;
extern char lbl_1_bss_6F658[0x1000];
extern Obj_1_bss_6F648 lbl_1_bss_70658[0x100];
extern s32 lbl_1_bss_71658;
extern s32 lbl_1_bss_7165C;
extern s32 lbl_1_bss_71660[4];
u32 lbl_1_data_35990[3] = {3, 3, 0};
s32 lbl_1_data_3599C = 1;
typedef f32 fzgx_Mtx[3][4];
typedef DriverModelMtx A7B5C_Mtx;
typedef DriverModelVec3 fn_1_A7B5C_Vec3;
typedef DriverModel A7B5C_Obj;
typedef MotaSkel A7B5C_Src;
typedef struct { f32 x, y, z; } fzgx_Vec;
typedef DriverModel fn_1_A89B0_Obj;
typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;
#include "game/main_rel/car_types.h"
/* the three consecutive pointers at Car::unk_394 */
#define CAR_SLOT(c, i) (*(void **)((u8 *)(c) + (i) * (s32)sizeof(void *) + (uptr)&((Car *)0)->unk_394))
extern char *strcpy(char *dst, const char *src);
extern size_t strlen(const char *str);
extern u32 fn_1_451C(void);
extern int sprintf(char *s, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);
struct TextureList;
extern void OSReport(const char *msg, ...);
extern void fn_1_A9420(u8 value);
extern int fn_1_A948C(const char *str);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16 index);
extern void fn_1_520A0(void);
extern void fn_1_52088(void);
extern void fn_1_49714(f32 value1, f32 value2, f32 value3);
extern void fn_1_49680(f32 value1, f32 value2);
extern void fn_1_A93C4(u32 arg0);
extern void fn_1_4A0D8(const char *s);
extern void fn_1_520CC(void);
#include "font_color.h"
extern void fn_1_A943C(u32 arg0, u32 arg1);
extern void fn_1_A9464(u16 arg0, u16 arg1);
extern void fn_1_A942C(u8 value);
extern void fn_1_A96BC(void);
extern FontInfo lbl_1_data_1AEA8[];
extern char *strchr(const char *str, int c);
extern char *strrchr(const char *str, int c);

/* PAL (GFZP01) regional fragments of rel/main_rel/print.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
   addressing and the literal pool order), with every function outside the fragment's window (FZGX_LO..FZGX_HI, block indices) placed in .fzgxpool,
   which the link ignores. Blocks that carry a device marker are not copied: their functions are prototypes and fillers restore the literals and strings they leave in .rodata / .data. USA does not build this file. */
#ifndef FZGX_LO
#define FZGX_LO 1
#define FZGX_HI 0
#endif
#define FZGX_IN(i) ((i) >= FZGX_LO && (i) <= FZGX_HI)
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
/* .bss objects in retail address order */
Obj_1_bss_6F648 lbl_1_bss_6F648;
char lbl_1_bss_6F658[0x1000];
Obj_1_bss_6F648 lbl_1_bss_70658[0x100];
s32 lbl_1_bss_71658;
s32 lbl_1_bss_7165C;
s32 lbl_1_bss_71660[4];
u32 lbl_1_bss_71670;
RelModule lbl_1_bss_71674;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_6F648;
    s = *(u8 *)&lbl_1_bss_6F658;
    s = *(u8 *)&lbl_1_bss_70658;
    s = *(u8 *)&lbl_1_bss_71658;
    s = *(u8 *)&lbl_1_bss_7165C;
    s = *(u8 *)&lbl_1_bss_71660;
    s = *(u8 *)&lbl_1_bss_71670;
    s = *(u8 *)&lbl_1_bss_71674;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#include "types.h"
extern char *strcpy(char *, const char *);
extern size_t strlen(const char *); /* lbl_1_bss_6F648 heads a cluster of this TU's .bss objects addressed off one base */
FZGX_SC
void fn_1_A8FA0(void) {
    s32 dup[0x100];
    s32 i;
    s32 n;
    size_t len;
    char *name;
    s32 j;

    lbl_1_bss_6F648.unk_C = lbl_1_bss_6F658;
    n = 0;
    for (i = 0; i < lbl_1_bss_71658; i++) {
        if (lbl_1_bss_70658[i].unk_2 & 1) {
            name = lbl_1_bss_70658[i].unk_C;
            len = strlen(name);
            if (i != 0) {
                lbl_1_bss_70658[n] = lbl_1_bss_70658[i];
                strcpy(lbl_1_bss_6F648.unk_C, name);
            }
            lbl_1_bss_70658[n].unk_C = lbl_1_bss_6F648.unk_C;
            n++;
            lbl_1_bss_6F648.unk_C += len + 1;
        }
    }
    lbl_1_bss_71658 = n;

    for (i = n - 1; i >= 0; i--) {
        dup[i] = 0;
    }

    for (i = n - 1; i >= 1; i--) {
        if (dup[i] == 0) {
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_70658[i].unk_4 == lbl_1_bss_70658[j].unk_4 &&
                    lbl_1_bss_70658[i].unk_6 == lbl_1_bss_70658[j].unk_6 &&
                    lbl_1_bss_70658[i].unk_2 == lbl_1_bss_70658[j].unk_2 &&
                    lbl_1_bss_70658[i].unk_0 == lbl_1_bss_70658[j].unk_0) {
                    dup[j] = 1;
                }
            }
        }
    }

    lbl_1_bss_6F648.unk_C = lbl_1_bss_6F658;
    n = 0;
    for (i = 0; i < lbl_1_bss_71658; i++) {
        if (dup[i] == 0) {
            len = strlen(lbl_1_bss_70658[i].unk_C);
            name = lbl_1_bss_70658[i].unk_C;
            if (i != 0) {
                lbl_1_bss_70658[n] = lbl_1_bss_70658[i];
                strcpy(lbl_1_bss_6F648.unk_C, name);
            }
            lbl_1_bss_70658[n].unk_C = lbl_1_bss_6F648.unk_C;
            n++;
            lbl_1_bss_6F648.unk_C += len + 1;
        }
    }
    lbl_1_bss_71658 = n;
}
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9250(int arg) {
    int i;

    fn_1_49410();
    fn_1_494DC((((u32 *)&lbl_1_data_35990))[(u8)arg]);
    fn_1_520A0();
    fn_1_52088();

    for (i = 0; i < (int)lbl_1_bss_71658; i++) {
        if ((u8)arg == lbl_1_bss_70658[i].unk_0) {
            if (((lbl_1_bss_70658[i].unk_2 >> 1) & 1) != 0) {
                fn_1_49714(
                    (lbl_1_bss_70658[i].unk_4 + lbl_1_bss_70658[i].unk_8),
                    lbl_1_bss_70658[i].unk_6,
                    lbl_1_bss_70658[i].unk_4);
            } else {
                fn_1_49680(
                    (lbl_1_bss_70658[i].unk_4 + lbl_1_bss_70658[i].unk_8),
                    lbl_1_bss_70658[i].unk_6);
            }
            fn_1_A93C4(lbl_1_bss_70658[i].unk_1);
            fn_1_4A0D8( (const char *)(const u8 *)((lbl_1_bss_70658[i].unk_C)));
        }
    }

    fn_1_49410();
    fn_1_520CC();
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_A93C4_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "[ERROR] print.c : all_str\n";
    p = "[ERROR] print.c : ps_comm\n";
}
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9420(u8 value) {
    lbl_1_bss_6F648.unk_0 = value;
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A942C(u8 value) {
    lbl_1_bss_6F648.unk_1 = value;
}
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
extern void (*lbl_1_bss_7168C)(void);
struct fn_1_A943C_lbl_1_bss_6F648 {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x1];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
};
FZGX_SC
void fn_1_A943C(u32 arg0, u32 arg1) {
    u8 v0;
    v0 = (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_4 = arg0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_6 = arg1;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_8 = 0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2 = (v0 & 0xFFFFFFFD);
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9464(u16 arg0, u16 arg1) {
    u8 flags;

    flags = lbl_1_bss_6F648.unk_2;
    lbl_1_bss_6F648.unk_4 = arg0;
    lbl_1_bss_6F648.unk_6 = arg1;
    lbl_1_bss_6F648.unk_8 = 0;
    lbl_1_bss_6F648.unk_2 = flags | 2;
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
int fn_1_A948C(const char *str);
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A96BC(void) {
    lbl_1_bss_71658 = 0;
    lbl_1_bss_6F648.unk_C = lbl_1_bss_6F658;
}
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A96DC(void) {
    lbl_1_data_3599C = 1;
}
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A96EC(void) {
    lbl_1_data_3599C = 0;
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game_mode.h"
#ifndef DRIVER_C_PROLOGUE
typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;
#endif
extern u32 fn_1_451C(void);
extern int sprintf(char *buffer, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);
char *lbl_1_data_35A70[18] = {
    "advertise", "sel", "", "option", "test", "customize", "car_colchg", "acsetup", "movie",
    "story", "title", "testmode", "replay", "pilotpoint", "winning", "profile", "interview", "",
};
extern u32 lbl_1_bss_71670;
extern RelModule lbl_1_bss_71674;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
FZGX_SC
void fn_1_A96FC(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, "fzp.%s.rel", lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9764(void) {
    lbl_1_bss_7167C();
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9790(void) {
    lbl_1_bss_71680();
}
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A97BC(void) {
    fn_1_A5C98(&lbl_1_bss_71674);
}
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A97E4(void) {
    lbl_1_bss_71684();
}
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A9810(void) {
    lbl_1_bss_71688();
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_A983C(void) {
    lbl_1_bss_7168C();
}

/* fzgx:begin fn_1_A8FA0 */
/* fzgx:end fn_1_A8FA0 */

/* fzgx:begin fn_1_A9250 */
/* fzgx:end fn_1_A9250 */

/* fzgx:begin fn_1_A93C4 */
/* fzgx:end fn_1_A93C4 */

/* fzgx:begin fn_1_A9420 */
/* fzgx:end fn_1_A9420 */

/* fzgx:begin fn_1_A942C */
/* fzgx:end fn_1_A942C */

/* fzgx:begin fn_1_A943C */
/* fzgx:end fn_1_A943C */

/* fzgx:begin fn_1_A9464 */
/* fzgx:end fn_1_A9464 */

/* fzgx:begin fn_1_A948C */
/* fzgx:end fn_1_A948C */

/* fzgx:begin fn_1_A96BC */
/* fzgx:end fn_1_A96BC */

/* fzgx:begin fn_1_A96DC */
/* fzgx:end fn_1_A96DC */

/* fzgx:begin fn_1_A96EC */
/* fzgx:end fn_1_A96EC */

/* fzgx:begin fn_1_A96FC */
/* fzgx:end fn_1_A96FC */

/* fzgx:begin fn_1_A9764 */
/* fzgx:end fn_1_A9764 */

/* fzgx:begin fn_1_A9790 */
/* fzgx:end fn_1_A9790 */

/* fzgx:begin fn_1_A97BC */
/* fzgx:end fn_1_A97BC */

/* fzgx:begin fn_1_A97E4 */
/* fzgx:end fn_1_A97E4 */

/* fzgx:begin fn_1_A9810 */
/* fzgx:end fn_1_A9810 */

/* fzgx:begin fn_1_A983C */
/* fzgx:end fn_1_A983C */
