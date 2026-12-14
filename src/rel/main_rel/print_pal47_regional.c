/* PAL (GFZP01) code-only regional fragments of rel/main_rel/print.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
extern u32 lbl_1_data_35990[3];
extern s32 lbl_1_data_3599C;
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

#include "types.h"
extern char *strcpy(char *, const char *);
extern size_t strlen(const char *); /* lbl_1_bss_6F648 heads a cluster of this TU's .bss objects addressed off one base */
void fn_1_A8FA0(void);
void fn_1_A9250(int arg);

void fn_1_A9420(u8 value);
void fn_1_A942C(u8 value);
extern void (*lbl_1_bss_7168C)(void);
struct fn_1_A943C_lbl_1_bss_6F648 {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x1];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
};
void fn_1_A943C(u32 arg0, u32 arg1);
void fn_1_A9464(u16 arg0, u16 arg1);
int fn_1_A948C(const char *str);
void fn_1_A96BC(void);
void fn_1_A96DC(void);
void fn_1_A96EC(void);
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
extern char *lbl_1_data_35A70[18];
extern u32 lbl_1_bss_71670;
extern RelModule lbl_1_bss_71674;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
void fn_1_A96FC(void);
void fn_1_A9764(void);
void fn_1_A9790(void);
void fn_1_A97BC(void);
void fn_1_A97E4(void);
void fn_1_A9810(void);
void fn_1_A983C(void);

/* fzgx:begin fn_1_A9250 */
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
/* fzgx:end fn_1_A9250 */

/* fzgx:begin fn_1_A9420 */
void fn_1_A9420(u8 value) {
    lbl_1_bss_6F648.unk_0 = value;
}
/* fzgx:end fn_1_A9420 */

/* fzgx:begin fn_1_A942C */
void fn_1_A942C(u8 value) {
    lbl_1_bss_6F648.unk_1 = value;
}
/* fzgx:end fn_1_A942C */

/* fzgx:begin fn_1_A943C */
void fn_1_A943C(u32 arg0, u32 arg1) {
    u8 v0;
    v0 = (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_4 = arg0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_6 = arg1;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_8 = 0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2 = (v0 & 0xFFFFFFFD);
}
/* fzgx:end fn_1_A943C */

/* fzgx:begin fn_1_A9464 */
void fn_1_A9464(u16 arg0, u16 arg1) {
    u8 flags;

    flags = lbl_1_bss_6F648.unk_2;
    lbl_1_bss_6F648.unk_4 = arg0;
    lbl_1_bss_6F648.unk_6 = arg1;
    lbl_1_bss_6F648.unk_8 = 0;
    lbl_1_bss_6F648.unk_2 = flags | 2;
}
/* fzgx:end fn_1_A9464 */

/* fzgx:begin fn_1_A96DC */
void fn_1_A96DC(void) {
    lbl_1_data_3599C = 1;
}
/* fzgx:end fn_1_A96DC */

/* fzgx:begin fn_1_A96EC */
void fn_1_A96EC(void) {
    lbl_1_data_3599C = 0;
}
/* fzgx:end fn_1_A96EC */
