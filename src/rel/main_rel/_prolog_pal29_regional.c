/* PAL (GFZP01) regional pieces of rel/main_rel/_prolog/fn_1_634.c: the USA blocks of functions whose bytes the PAL retail object carries unchanged, built from the USA prologue.
   USA does not build this file. */
#include "types.h"
#include "mmu.h"
#include "mmu_addr.h"
#include "dolphin/os/OSArena.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "dolphin/hw_regs.h"
#include "fzgx_interior.h"
#include "rel/main_rel/game_mode.h"

extern struct ArenaData lbl_1_data_8;
extern struct fn_1_634_lbl_1_bss_54 lbl_1_bss_54;
extern void fn_8006FFC4(u32);
extern u32 fn_1_48780(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66BC;
extern struct fn_1_904_lbl_1_bss_4 lbl_1_bss_4;
extern struct fn_1_914_lbl_1_bss_0 lbl_1_bss_0;
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_37E98(void);
#ifdef __MWERKS__
extern u32 lbl_1_bss_96C;
#endif
extern void camera_set_state_flag(u8);
extern void fn_1_D31E0(void);
#ifdef __MWERKS__
extern struct fn_1_12B4_lbl_1_bss_962 lbl_1_bss_962;
#endif
extern u32 lbl_1_data_2A20;
typedef void (*Fn)(void);
typedef struct { u8 pad[0x20]; Fn f20; Fn f24; Fn f28; } T28;
typedef struct { u8 pad[0x20]; Fn f20; Fn f24; Fn f28; Fn f2c; } T30;
extern T28 lbl_1_data_7C0[];
extern void fn_80008BEC(void *, int, u32);
extern u32 OSGetTick(void);
extern u32 fn_1_156754(u32);
extern u32 fn_1_A5864(void);
extern u32 fn_1_F7578(void);
extern u8 lbl_1_bss_8E6B0[308];
extern void fn_1_14FCE4(void *data, s32 value);
struct fn_1_798_slot {
    u8 unk_0[8];
    s32 value_8;
    u8 unk_C[0x3C];
};
extern struct fn_1_798_slot lbl_1_bss_8E7E4[];
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_128C(void);
extern void OSReport(const char *, ...);
struct fn_1_6D4_Data;
struct fn_1_814_Arg0;
extern void fn_1_6D4(struct fn_1_6D4_Data *);
extern void fn_1_814(struct fn_1_814_Arg0 *);

/* fzgx:begin fn_1_634 */
struct fn_1_634_lbl_1_bss_54 {
    u32 unk_0;
};

void * fn_1_634(void) {
    fn_8006FFC4(lbl_1_bss_54.unk_0);
    return &lbl_1_bss_54;
}
/* fzgx:end fn_1_634 */

/* fzgx:begin fn_1_668 */
struct ArenaData {
    uptr *arena_lo;
    u32 arena_lo_size;
    uptr *aligned_lo;
    u32 aligned_lo_size;
};

void fn_1_668(void) {
    uptr arena_lo;
    uptr aligned_lo;

    arena_lo = (uptr)OSGetArenaLo();
    OSGetArenaHi();
    *lbl_1_data_8.arena_lo = arena_lo;
    aligned_lo = (arena_lo + lbl_1_data_8.arena_lo_size + 0x1f) & ~0x1f;
    *lbl_1_data_8.aligned_lo = aligned_lo;
    aligned_lo = (aligned_lo + lbl_1_data_8.aligned_lo_size + 0x1f) & ~0x1f;
    OSSetArenaLo((void *)aligned_lo);
}
/* fzgx:end fn_1_668 */

/* fzgx:begin fn_1_6D4 */
struct fn_1_6D4_Data {
    s16 unk_0;
    s16 unk_2;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    s16 unk_A;
    u8 unk_C[2];
    s16 unk_E;
    u8 pad_10[0x1e];
    s16 unk_2E;
    u8 pad_30[0x1e];
    s16 unk_4E;
    u8 pad_50[0x1e];
    s16 unk_6E;
    u8 pad_70[0x22];
    u16 unk_92;
    u8 pad_94[0xb];
    u8 unk_9F;
    u8 unk_A0;
    u8 unk_A1;
    u8 unk_A2;
    u8 pad_A3;
    void *unk_A4;
    u8 pad_A8[0x84];
    u16 unk_12C;
    u16 unk_12E;
    u16 unk_130;
    u16 unk_132;
    u16 unk_134;
    u16 unk_136;
    u16 unk_138;
    u16 unk_13A;
    u16 unk_13C;
};

void fn_1_6D4(struct fn_1_6D4_Data *data) {
    fn_80008BEC(data, 0, sizeof(Obj_1_bss_8B3A0));
    data->unk_A4 = 0;
    fn_80008BEC(data->unk_C, 0, 0x80);
    data->unk_E = (u16)-1;
    data->unk_9F = 0;
    data->unk_2E = (u16)-1;
    data->unk_A0 = 0;
    data->unk_4E = (u16)-1;
    data->unk_A1 = 0;
    data->unk_6E = (u16)-1;
    data->unk_A2 = 0;
    data->unk_0 = (u16)-1;
    data->unk_2 = (u16)-1;
    data->unk_4 = 1;
    data->unk_6 = 0x1e;
    data->unk_8 = 0;
    data->unk_A = (u16)-1;
    data->unk_92 = 8;
    data->unk_12C = 0;
    data->unk_12E = 0;
    data->unk_130 = 0;
    data->unk_132 = 1;
    data->unk_134 = 1;
    data->unk_136 = 1;
    data->unk_138 = 1;
    data->unk_13C = 3;
    data->unk_13A = 0;
}
/* fzgx:end fn_1_6D4 */

/* fzgx:begin fn_1_798 */
void fn_1_798(void) {
    s32 value;
    s16 index;

    fn_1_14FCE4(lbl_1_bss_8E6B0, 0x4d);
    fn_80008BEC(lbl_1_bss_8E7E4, 0, 0x5a4);
    value = -1;
    for (index = 0; index < 0x14; index++) {
        ((struct fn_1_798_slot *)&lbl_1_bss_8E7E4)[index].value_8 = value;
    }
}
/* fzgx:end fn_1_798 */

/* fzgx:begin fn_1_904 */
struct fn_1_904_lbl_1_bss_4 {
    u32 unk_0;
};

u32 fn_1_904(void) {
    return lbl_1_bss_4.unk_0;
}
/* fzgx:end fn_1_904 */

/* fzgx:begin fn_1_914 */
struct fn_1_914_lbl_1_bss_0 {
    u32 unk_0;
};

u32 fn_1_914(void) {
    return lbl_1_bss_0.unk_0;
}
/* fzgx:end fn_1_914 */

/* fzgx:begin fn_1_924 */
void fn_1_924(void) {
    lbl_1_bss_96A = 36;
    fn_1_37E98();
}
/* fzgx:end fn_1_924 */

/* fzgx:begin fn_1_950 */
// fn_1_950: empty in retail (single blr).
void fn_1_950(void) {
}
/* fzgx:end fn_1_950 */

/* fzgx:begin fn_1_954 */
// fn_1_954: empty in retail (single blr).
void fn_1_954(void) {
}
/* fzgx:end fn_1_954 */

/* fzgx:begin fn_1_958 */
// fn_1_958: empty in retail (single blr).
void fn_1_958(void) {
}
/* fzgx:end fn_1_958 */

/* fzgx:begin fn_1_95C */
extern u32 fn_1_12B88(char *path, u8 *dest, u8 *work);
extern void DCFlushRange(void *addr, u32 size);
extern size_t strlen(const char *s);
extern sptr fn_1_15C35C(s32 a, s32 b, s32 c, s32 d);
extern char lbl_1_data_45C[3];
#ifndef __MWERKS__
extern void fn_80006E10(void *); /* host: the MWCC unit calls it unprototyped */
#endif

/*
 * Loads game/cardata.lz once before the first frame into 0x6000 bytes below the arena top, turns every
 * word of each 0xB4-byte block high byte first except the four bytes at 0x48, puts each block's name
 * address in its word 0, and maps the table at 0x23800000. fn_1_15C35C(a, b, c, d) is a * b - c + d:
 * every constant goes through it.
 */
void fn_1_95C(void) {
    char path[16];
    u32 *part;
    u32 w;
    u32 *dst;
    u8 *data;
    u32 *machine;
    u32 j;
    u32 name;
    u32 i;
    uptr size;
    u8 *group;

    /* "game" (the directory), then "cardata.lz" */
    path[0] = 'g';
    fn_80008BEC(&path[1], 'a', 10);
    path[2] += 12;
    path[4] = 0;
    path[3] += 4;
    fn_80006E10(path);
    path[0] -= 4;
    path[2] += 5;
    path[3] -= 1;
    path[4] += 'a';
    path[5] += 0x13;
    path[7] -= 0x33;
    path[8] += 0xB;
    path[9] += 0x19;
    path[10] = 0;

    size = fn_1_15C35C(60, 400, 0, 576); /* 0x6000 */
    data = (u8 *)(((uptr)OSGetArenaHi() - size) & ~0xFFF);
    if (fn_1_12B88(path, data, data - 0x2000) != 0) {
        OSSetArenaHi(data);
        fn_80008BEC(path, 0, 12);
        /* 0x23800000, 0x6000 */
        fn_800074C4(fn_1_15C35C(224, 0x280000, 0xFF953892, 0x153892), data, fn_1_15C35C(60, 400, 0, 576), 0, 0, 3);

        /* the 41 machines, last id first, each taking the next name from 0x23801CE0 */
        name = fn_1_15C35C(458, 0x140000, 0x645892, 0x1C5892) + 0x1CE0;
        for (i = 0; i < fn_1_15C35C(10, 8, 54, 15); i++) {
            machine = (u32 *)(data + fn_1_15C35C(3, 8, 4, 20) * 0xB4 - i * 0xB4);
            for (w = 0, dst = machine; w < 45; dst++, w++) {
                if (w != 18) {
                    *dst = __lwbrx(machine, w * 4);
                }
            }
            machine[0] = name;
            name += strlen((char *)FZGX_MMU_ADDR(name)) + 1;
        }

        /* the custom parts from 0x1F04: 25 bodies, 25 cockpits, 25 boosters, all named 0x238053C0 */
        name = fn_1_15C35C(458, 0x140000, 0x645892, 0x1C5892) + 0x53C0;
        size = (uptr)data + 0x1F04; /* size is free again: it holds the parts base (retail register order) */
        for (j = 0; j < 3; j++) {
            group = (u8 *)size + j * fn_1_15C35C(6, 2, j + 7, j + 20) * 0xB4;
            for (i = 0; i < fn_1_15C35C(2, 6, 7, 20); i++) {
                part = (u32 *)(group + fn_1_15C35C(10, 3, 8, 2) * 0xB4 - i * 0xB4);
                for (w = 0, dst = part; w < 45; dst++, w++) {
                    if (w != 18) {
                        *dst = __lwbrx(part, w * 4);
                    }
                }
                part[0] = name;
            }
        }

        DCFlushRange(data, (u32)fn_1_15C35C(60, 400, 0, 576));
        fn_800075AC((uptr)data, fn_1_15C35C(60, 400, 0, 576), 1);
    }
    fn_80006E10(lbl_1_data_45C);
}
/* fzgx:end fn_1_95C */

/* fzgx:begin fn_1_E34 */
void fn_1_E34(void) {
    s32 v0;
    fn_1_A5864();
    fn_1_F7578();
    v0 = 0;
    do {
    fn_1_156754(v0);
    v0++;
    } while (v0 < 4);
}
/* fzgx:end fn_1_E34 */

/* fzgx:begin fn_1_E78 */
extern void fn_1_3BC0(void);
extern u32 fn_1_A59AC(void);

void fn_1_E78(void) {
    fn_1_A59AC();
    fn_1_3BC0();
}
/* fzgx:end fn_1_E78 */

/* fzgx:begin fn_1_E9C */
#pragma peephole off
#pragma opt_propagation off
#pragma opt_common_subs off
void fn_1_E9C(void) {
    s8 value = -1;
    GameModeState *state = (GameModeState *)&lbl_1_bss_960;

    state->mode = value;
    state->submode = value;
    state->prev_mode = value;
    state->prev_submode = value;
    state->next_mode = 0;
    state->next_submode = value;
    state->unk_C = 0;
}
#pragma opt_common_subs reset

#pragma opt_propagation reset

#pragma peephole reset
/* fzgx:end fn_1_E9C */
