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
Obj_1_bss_6F648 lbl_1_bss_6F648;
char lbl_1_bss_6F658[0x1000];
Obj_1_bss_6F648 lbl_1_bss_70658[0x100];
s32 lbl_1_bss_71658;
s32 lbl_1_bss_7165C;
s32 lbl_1_bss_71660[4];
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
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *value);
#endif
extern void fn_1_A943C(u32 arg0, u32 arg1);
extern void fn_1_A9464(u16 arg0, u16 arg1);
extern void fn_1_A942C(u8 value);
extern void fn_1_A96BC(void);
extern FontInfo lbl_1_data_1AEA8[];
extern char *strchr(const char *str, int c);
extern char *strrchr(const char *str, int c);

/* fzgx:begin fn_1_A8FA0 noprologue */
#include "types.h"

extern char *strcpy(char *, const char *);
extern size_t strlen(const char *);

/* lbl_1_bss_6F648 heads a cluster of this TU's .bss objects addressed off one base */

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
/* fzgx:end fn_1_A8FA0 */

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

/* fzgx:begin fn_1_A93C4 */
void fn_1_A93C4(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    s8 loc_8[8];
    v0 = ((arg0 & 0xC0) | 63);
    v1 = (((arg0 << 2) & 0xC0) | 63);
    v2 = (((arg0 << 4) & 0xC0) | 63);
    loc_8[4] = v0;
    loc_8[5] = v1;
    loc_8[6] = v2;
    loc_8[7] = (((arg0 & 0x3) << 6) | 63);
    *(u32 *)&loc_8[0] = *(u32 *)&loc_8[4];
    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)loc_8));
}
/* fzgx:end fn_1_A93C4 */

/* fzgx:begin fn_1_A9420 */
// Stores the current value in the driver's status byte.
void fn_1_A9420(u8 value) {
    lbl_1_bss_6F648.unk_0 = value;
}
/* fzgx:end fn_1_A9420 */

/* fzgx:begin fn_1_A942C */
// Stores the value in the driver's secondary byte-sized state field.
void fn_1_A942C(u8 value) {
    lbl_1_bss_6F648.unk_1 = value;
}
/* fzgx:end fn_1_A942C */

/* fzgx:begin fn_1_A943C */
extern void (*lbl_1_bss_7168C)(void);

struct fn_1_A943C_lbl_1_bss_6F648 {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x1];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
};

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
// Set the two values and mark the shared state as ready.
void fn_1_A9464(u16 arg0, u16 arg1) {
    u8 flags;

    flags = lbl_1_bss_6F648.unk_2;
    lbl_1_bss_6F648.unk_4 = arg0;
    lbl_1_bss_6F648.unk_6 = arg1;
    lbl_1_bss_6F648.unk_8 = 0;
    lbl_1_bss_6F648.unk_2 = flags | 2;
}
/* fzgx:end fn_1_A9464 */

/* fzgx:begin fn_1_A948C */
/* an entry of the font table lbl_1_data_1AEA8 */

/* the retail TU's .data and .bss objects this function uses, at their retail offsets, so MWCC addresses them
 * off one section base each */

/* opt_lifetimes off keeps end one variable across both assignments, so the size and the end pointer share
 * a register as in retail (addi r28,r3,1; add r28,r5,r28) */
#pragma opt_lifetimes off
int fn_1_A948C(const char *str) {
    char *end = (char *)strlen(str) + 1;
    char *dst = lbl_1_bss_6F648.unk_C;
    s32 scale_x;
    s32 scale_y;
    s32 lines;
    Obj_1_bss_6F648 *p;

    end = dst + (uptr)end;

    if (lbl_1_data_3599C == 0) {
        return 0;
    }
    if (end >= lbl_1_bss_6F658 + sizeof(lbl_1_bss_6F658)) {
        if (lbl_1_bss_7165C == 0) {
            OSReport("[ERROR] print.c : all_str\n");
            lbl_1_bss_7165C = 1;
        }
        return 0;
    }
    if (lbl_1_bss_71658 + 1 >= 0x100) {
        if (lbl_1_bss_71660[0] == 0) {
            OSReport("[ERROR] print.c : ps_comm\n");
            lbl_1_bss_71660[0] = 1;
        }
        return 0;
    }
    lbl_1_bss_70658[lbl_1_bss_71658] = lbl_1_bss_6F648;
    strcpy(dst, str);
    p = &lbl_1_bss_6F648;
    lbl_1_bss_71658++;
    lbl_1_bss_6F648.unk_C = end;
    if ((p->unk_2 >> 1) & 1) {
        scale_x = lbl_1_data_1AEA8[lbl_1_data_35990[lbl_1_bss_6F648.unk_0]].width;
    } else {
        scale_x = 1;
    }
    if ((p->unk_2 >> 1) & 1) {
        scale_y = lbl_1_data_1AEA8[lbl_1_data_35990[lbl_1_bss_6F648.unk_0]].height;
    } else {
        scale_y = 1;
    }
    if (strrchr(str, '\n') != NULL) {
        lbl_1_bss_6F648.unk_8 = scale_x * (strlen(strrchr(str, '\n')) - 1);
    } else {
        lbl_1_bss_6F648.unk_8 += scale_x * strlen(str);
    }
    for (lines = 0; strchr(str, '\n') != NULL; lines++) {
        str = strchr(str, '\n') + 1;
    }
    lbl_1_bss_6F648.unk_6 += lines * scale_y;
    return 1;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_A948C */

/* fzgx:begin fn_1_A96BC */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void fn_1_A96BC(void) {
    lbl_1_bss_71658 = 0;
    lbl_1_bss_6F648.unk_C = lbl_1_bss_6F658;
}
/* fzgx:end fn_1_A96BC */

/* fzgx:begin fn_1_A96DC */
void fn_1_A96DC(void) {
    lbl_1_data_3599C = 1;
}
/* fzgx:end fn_1_A96DC */

/* fzgx:begin fn_1_A96EC */
// Clear the driver's first state field.
void fn_1_A96EC(void) {
    lbl_1_data_3599C = 0;
}
/* fzgx:end fn_1_A96EC */

/* fzgx:begin fn_1_A96FC noprologue */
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

u32 lbl_1_bss_71670;
RelModule lbl_1_bss_71674;
void (*lbl_1_bss_7167C)(void);
void (*lbl_1_bss_71680)(void);
void (*lbl_1_bss_71684)(void);
void (*lbl_1_bss_71688)(void);
void (*lbl_1_bss_7168C)(void);

// Initialize the driver state and format its startup data.
void fn_1_A96FC(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, "fze.%s.rel", lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}
/* fzgx:end fn_1_A96FC */

/* fzgx:begin fn_1_A9764 noprologue */
void fn_1_A9764(void) {
    lbl_1_bss_7167C();
}
/* fzgx:end fn_1_A9764 */

/* fzgx:begin fn_1_A9790 noprologue */
void fn_1_A9790(void) {
    lbl_1_bss_71680();
}
/* fzgx:end fn_1_A9790 */

/* fzgx:begin fn_1_A97BC noprologue */
void fn_1_A97BC(void) {
    fn_1_A5C98(&lbl_1_bss_71674);
}
/* fzgx:end fn_1_A97BC */

/* fzgx:begin fn_1_A97E4 noprologue */
void fn_1_A97E4(void) {
    lbl_1_bss_71684();
}
/* fzgx:end fn_1_A97E4 */

/* fzgx:begin fn_1_A9810 noprologue */
void fn_1_A9810(void) {
    lbl_1_bss_71688();
}
/* fzgx:end fn_1_A9810 */

/* fzgx:begin fn_1_A983C noprologue */
void fn_1_A983C(void) {
    lbl_1_bss_7168C();
}
/* fzgx:end fn_1_A983C */
