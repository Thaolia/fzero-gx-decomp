/* Previously matched Japan/PAL units of background.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#endif

extern u8 lbl_1_rodata_EB4[124];
extern void *lbl_801A6410;
extern f32 lbl_1_rodata_4104[59];
extern void fn_1_98804(Obj_1_data_27DE0 *obj);
extern u32 lbl_1_rodata_4210;
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern u8 fn_1_7B074(void);
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);
extern void *fn_1_36AD0(void);

extern u32 lbl_1_rodata_4210;
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern const f32 lbl_1_rodata_4100;
extern void *memset(void *dest, int value, u32 size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u32 lbl_1_rodata_85AC[15];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);

/* fzgx:begin fn_1_9A958 noprologue */
#ifdef __MWERKS__
#include "types.h"

struct fn_1_9A958_data {
    u8 pad0[0x720];
    s16 current;
    u8 pad1[0x792];
    void *entries[0x58];
    u8 indices[1];
    u8 pad2[0x1A9B];
    char string_a[0xC];
    char string_b[0x4];
    char string_c[0x4];
};

extern struct fn_1_9A958_data lbl_1_data_2A0C0;
extern int sprintf(char *, const char *, ...);
extern s32 fn_1_465D0(char *, s32);

#pragma opt_propagation off
void fn_1_9A958(int index, int flag) {
    struct fn_1_9A958_data *data = &lbl_1_data_2A0C0;
    u8 *indices = data->indices;
    u8 buffer_a[0x20];
    u8 buffer_b[0x20];
    int idx = indices[index];
    void *entry;
    void ** table;

    if (data->current != idx) {
        int offset = idx * 4;
        table = data->entries;
        entry = *(void **)((u8 *)table + offset);
        if (entry != 0) {
            sprintf((char *)buffer_a, data->string_a, data->string_b, entry);
            sprintf((char *)buffer_b, data->string_c, data->string_b, entry);
            if (flag != 0) {
                fn_1_465D0((char *)buffer_a, 2);
                fn_1_465D0((char *)buffer_b, 2);
            } else {
                fn_1_465D0((char *)buffer_a, 1);
                fn_1_465D0((char *)buffer_b, 1);
            }
        }
    }
}
#else
/* same host form as background.c: the retail view runs past the 0x10-byte string lbl_1_data_2A0C0 */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/background.h"
#include "rel/main_rel/data/lbl_1_data_2AF68.h"

extern int sprintf(char *, const char *, ...);
extern s32 fn_1_465D0(char *, s32);

/* Name of background i: lbl_1_data_2AF68.at_C (0: none) for i == 0, then at_10, at_14, ... */
static const char *fn_1_9A958_name(u8 i) {
    if (i == 0) {
        return (const char *)(uptr)lbl_1_data_2AF68.at_C;
    }
    return *(const char **)((u8 *)&lbl_1_data_2AF68 + __builtin_offsetof(Data_lbl_1_data_2AF68, at_10) +
                            (i - 1) * sizeof(u8 *));
}

void fn_1_9A958(int index, int flag) {
    const char *strings = (const char *)lbl_1_data_2CB60;
    int idx = ((const u8 *)&lbl_1_data_2B0D4)[index];
    u8 buffer_a[0x20];
    u8 buffer_b[0x20];
    const char *entry;

    if (lbl_1_data_2A7E0.unk_0 != idx) {
        entry = fn_1_9A958_name(idx);
        if (entry != 0) {
            sprintf((char *)buffer_a, strings + 0x10, strings + 0x1C, entry);
            sprintf((char *)buffer_b, strings + 0x20, strings + 0x1C, entry);
            if (flag != 0) {
                fn_1_465D0((char *)buffer_a, 2);
                fn_1_465D0((char *)buffer_b, 2);
            } else {
                fn_1_465D0((char *)buffer_a, 1);
                fn_1_465D0((char *)buffer_b, 1);
            }
        }
    }
}
#endif
/* fzgx:end fn_1_9A958 */
