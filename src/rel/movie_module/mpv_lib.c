#include "types.h"
#include "ppc_ops.h"
#include "sofdec/mpvabdec.h"
#include "ppc_lc.h"
#include "sofdec/mpv_context.h"

struct fn_12_CCC4_lbl_12_bss_528C {
    u8 pad_0[0x50];
    u32 unk_50;
};

struct fn_12_CCC4_lbl_12_bss_527C {
    u32 unk_0;
};

struct fn_12_CCC4_lbl_12_bss_6900 {
    u32 *unk_0;
};

struct fn_12_CCC4_lbl_12_bss_6904 {
    u32 *unk_0;
};

struct fn_12_CCC4_lbl_12_bss_6908 {
    u32 *unk_0;
};

typedef s32 MovieCallback;

typedef MPVContext_u1 MovieObject;
extern uptr lbl_12_bss_5280;
extern void fn_12_CBC4(void);
extern uptr lbl_12_bss_528C[25];
extern s32 fn_12_A660(void *, s32);
extern void fn_12_20178(void *movie);
extern struct fn_12_CCC4_lbl_12_bss_527C lbl_12_bss_527C;
extern u32 *lbl_12_bss_6900;
extern u32 *lbl_12_bss_6904;
extern u32 *lbl_12_bss_6908;
extern void fn_12_33364(u32 *dst, u32 *src, u32 size);
extern void fn_12_8B4C(void *object);
extern void fn_12_A774(void *movie);
extern void fn_12_CA84(MovieObject *self, void *buffer, s32 capacity);
extern void fn_12_CA98(void *self, s32 index, void *stream, void (*callback)(void *argument, int index), void *callback_argument);
extern u32 *lbl_12_bss_68F0;
extern u32 *lbl_12_bss_68F4;
extern u32 *lbl_12_bss_68F8;
extern u32 *lbl_12_bss_68FC;
extern s8 *lbl_12_bss_6914;
extern s8 *lbl_12_bss_6918;
extern void fn_12_5548(void *dst);
extern uptr fn_12_CCC4(uptr arg0);
extern int fn_12_2017C(void);
extern void fn_12_20184(void);

#ifndef __MWERKS__
#include "rel/movie_module/data/lbl_12_rodata_8E4.h"

extern u8 lbl_12_bss_4E78[];
extern const char lbl_12_rodata_890[];
extern s32 fn_12_11168(void);
extern void fn_12_33428(u32 *dst, u32 value, u32 count);
extern void fn_12_A790(void);
extern void fn_12_A9C0(void);
extern void fn_12_10F3C(u8 *vlc, void *ixa);
extern void fn_12_6FEC(u8 *arg0);
extern void fn_12_12624(void);
extern void DCT_FsriInit(void);
extern void DCT_FsriInitScaleTbl(float scale_table[64]);
extern void fn_12_20188(void);
extern u32 PPCMfhid2(void);

/* The asm unit fn_12_D0B8 (MPV library init): id decoder contexts (MPVContext_u1, 0x2000 bytes on PowerPC) from the 32-byte
 * aligned work buffer, then the shared work area. HID2 bit 3 (0x10000000, locked cache enabled) is
 * kept only when the first word of lbl_12_bss_4E78 is set; with it, 13 x 7 cache lines of the
 * shared area are allocated and zeroed in the locked cache. lbl_12_bss_4E78 + 4 is the clamp table
 * (0x180 zeros, 0..255, 0x180 x 0xFF); lbl_12_bss_527C points at its ramp. The constant checks
 * are the library's own size checks, false in this build. */
s32 fn_12_D0B8(s32 id, void *buf) {
    s32 err;
    u32 hid2;
    uptr base;
    u8 *slots;
    u8 *work;
    u8 *shared;
    u8 *p;
    u8 *slot;
    s32 off;
    s32 n;
    s32 i;
    s32 k;

    lbl_12_bss_528C[23] = (uptr)lbl_12_rodata_890;
    if ((0x340 & 0x1F) != 0) {
        err = fn_12_A660(0, 0xFF03FF01);
    } else if (fn_12_11168() != 0) {
        err = fn_12_A660(0, 0xFF03FF03);
    } else if (MPV_WORK_AREA_SIZE > 0x2000) {
        err = fn_12_A660(0, 0xFF03FF01);
    } else if (lbl_12_rodata_8E4.at_40 != 0x5A5A5A5A) {
        err = fn_12_A660(0, 0xFF03FF02);
    } else {
        err = 0;
    }
    if (err != 0) {
        if (err == (s32)0xFF03FF05) {
            return err;
        }
        for (;;) {
        }
    }

    hid2 = PPCMfhid2();
    if (*(u32 *)lbl_12_bss_4E78 == 0) {
        hid2 &= ~0x10000000u;
    }
    lbl_12_bss_528C[18] = hid2;
    base = (uptr)buf;
    if (lbl_12_bss_528C[17] != 0) {
        base |= 0x02000000;
    }
    slots = (u8 *)((base + 0x1F) & ~(uptr)0x1F);
    fn_12_33428((u32 *)slots, 0, ((u32)(id * sizeof(MPVContext_u1)) + MPV_WORK_AREA_SIZE) >> 2);
    work = slots + id * sizeof(MPVContext_u1);
    shared = work + 0x14A0;
    if ((lbl_12_bss_528C[18] & 0x10000000) != 0) {
        off = 0;
        for (i = 13; i != 0; i--) {
            for (k = 0; k < 7; k++) {
                ppc_dcbi(shared, off);
                ppc_dcbz_l(shared, off);
                off += 32;
            }
        }
    }
#ifdef __MWERKS__
    fn_12_33364((u32 *)lbl_12_bss_528C, (u32 *)&lbl_12_rodata_8E4, 0x10);
#else
    /* The default configuration, one slot per field: at_20 is a function pointer, wider than the
       32-bit words the retail copy moves. */
    {
        const Data_lbl_12_rodata_8E4 *config = &lbl_12_rodata_8E4;

        lbl_12_bss_528C[0] = config->at_0;
        lbl_12_bss_528C[1] = config->at_4;
        lbl_12_bss_528C[2] = config->at_8;
        lbl_12_bss_528C[3] = config->at_C;
        lbl_12_bss_528C[4] = config->at_10;
        lbl_12_bss_528C[5] = config->at_14;
        lbl_12_bss_528C[6] = config->at_18;
        lbl_12_bss_528C[7] = config->at_1C;
        lbl_12_bss_528C[8] = (uptr)config->at_20;
        lbl_12_bss_528C[9] = config->at_24;
        lbl_12_bss_528C[10] = config->at_28;
        lbl_12_bss_528C[11] = config->at_2C;
        lbl_12_bss_528C[12] = config->at_30;
        lbl_12_bss_528C[13] = config->at_34;
        lbl_12_bss_528C[14] = config->at_38;
        lbl_12_bss_528C[15] = config->at_3C;
    }
#endif
    lbl_12_bss_528C[19] = (uptr)work;
    lbl_12_bss_528C[20] = (uptr)shared;
    lbl_12_bss_528C[21] = id;
    lbl_12_bss_528C[22] = (uptr)slots;
    fn_12_A790();
    fn_12_A9C0();
    fn_12_10F3C(shared + 0x1B0, 0);
    fn_12_6FEC(shared);
    fn_12_12624();

    p = lbl_12_bss_4E78 + 4;
    for (i = 0; i < 0x180; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 0x100; i++) {
        *p++ = (u8)i;
    }
    for (i = 0; i < 0x180; i++) {
        *p++ = 0xFF;
    }
    lbl_12_bss_527C.unk_0 = (u32)(uptr)(lbl_12_bss_4E78 + 4 + 0x180);
    if (shared + 0x760 != 0) {
        fn_12_33364((u32 *)(shared + 0x760), (u32 *)(lbl_12_bss_4E78 + 4), 0x100);
        lbl_12_bss_527C.unk_0 = (u32)(uptr)(shared + 0x8E0);
    }

    n = (s32)lbl_12_bss_528C[21];
    slot = (u8 *)lbl_12_bss_528C[22];
    for (i = 0; i < n; i++) {
        ((MPVContext_u1 *)slot)->state = 1;
        slot += sizeof(MPVContext_u1);
    }
    DCT_FsriInit();
    DCT_FsriInitScaleTbl((float *)(shared + 0x60));
    fn_12_20188();
    return 0;
}
#endif

/* fzgx:begin fn_12_CAB4 */
/* --- rel/movie_module/fn_12_CAB4.c --- */

s32 fn_12_CAB4(void *arg0) {
    uptr v0;
    u32 v1;
    lbl_12_bss_5280 = (uptr)arg0;
    v0 = (uptr)arg0;
    if (arg0 == 0) {
    v0 = -1;
    return v0;
    }
    v1 = ((MPVContext_u1 *)v0)->state;
    v0 = (v1 - 2);
    v0 = ((s32)(v0 | (2 - v1)) >> 31);
    return v0;
}
/* fzgx:end fn_12_CAB4 */

/* fzgx:begin fn_12_CAE4 */
/* --- rel/movie_module/fn_12_CAE4.c --- */

typedef struct MovieManager {
    u8 pad_0000[0x54];
    s32 count;
    MovieObject *objects;
} MovieManager;


#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
s32 fn_12_CAE4(MovieObject *movie, s32 index, MovieCallback callback) {
    MovieCallback *callbacks = 0;
    MovieManager *manager;
    s32 count;
    MovieObject *object;
    s32 i;
    s32 result;
    MovieCallback value;

    value = callback;
    if (index == 8 && callback == 0) {
        value = (sptr)fn_12_CBC4;
    }
    if (movie == 0) {
        manager = (MovieManager *)lbl_12_bss_528C;
        count = manager->count;
        object = manager->objects;
        for (i = 0; i < count; i++) {
            if (object->state == 2) {
                object->condition_state.conditions[index] = value;
            }
            object = (MovieObject *)((u8 *)object + sizeof(MovieObject));
        }
        callbacks = (MovieCallback *)lbl_12_bss_528C;
    } else {
        (((uptr *)&lbl_12_bss_5280))[0] = (uptr)movie;
        if (movie == 0) {
            result = -1;
        } else if (movie->state != 2) {
            result = -1;
        } else {
            result = 0;
        }
        if (result != 0) {
            return fn_12_A660(0, 0xff030202);
        }
        callbacks = (MovieCallback *)movie->condition_state.conditions;
    }
    callbacks[index] = value;
    return 0;
}
#else
s32 fn_12_CAE4(MovieObject *movie, s32 index, MovieCallback callback) {
    MovieObject *object;
    s32 count;
    s32 i;
    s32 result;
    void (*default_callback)(void) = fn_12_CBC4;

    /* Condition 8 is the decoder callback, a pointer wider than the 32-bit value; the library
       defaults are uptr slots (lbl_12_bss_528C). */
    if (movie == 0) {
        count = (s32)lbl_12_bss_528C[21];
        object = (MovieObject *)lbl_12_bss_528C[22];
        for (i = 0; i < count; i++) {
            if (object->state == 2) {
                if (index == 8) {
                    object->condition_state.decoder.callback = (void (*)(void *))default_callback;
                } else {
                    object->condition_state.conditions[index] = callback;
                }
            }
            object = (MovieObject *)((u8 *)object + sizeof(MovieObject));
        }
        lbl_12_bss_528C[index] = (index == 8 && callback == 0) ? (uptr)default_callback : (uptr)callback;
    } else {
        lbl_12_bss_5280 = (uptr)movie;
        result = (movie->state != 2) ? -1 : 0;
        if (result != 0) {
            return fn_12_A660(0, 0xff030202);
        }
        if (index == 8) {
            movie->condition_state.decoder.callback = (void (*)(void *))default_callback;
        } else {
            movie->condition_state.conditions[index] = callback;
        }
    }
    return 0;
}
#endif
/* fzgx:end fn_12_CAE4 */

/* fzgx:begin fn_12_CBC4 */
/* --- rel/movie_module/fn_12_CBC4.c --- */
// fn_12_CBC4: empty in retail (single blr).
void fn_12_CBC4(void) {
}
/* fzgx:end fn_12_CBC4 */

/* fzgx:begin fn_12_CBC8 */
/* --- rel/movie_module/fn_12_CBC8.c --- */

s32 fn_12_CBC8(uptr arg0) {
    u32 v0;
    s32 v1;
    s32 t0;
    uptr movie;

    movie = arg0;
    (((uptr *)&lbl_12_bss_5280))[0] = movie;
    if (movie == 0) {
        t0 = -1;
    } else if (((MPVContext_u1 *)movie)->state != 2) {
        t0 = -1;
    } else {
        t0 = 0;
    }
    if (t0 != 0) {
        return fn_12_A660(0, 0xFF030201);
    }
    fn_12_20178((void *)movie);
    if ((lbl_12_bss_528C[18] & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 256; v0 != 0; v0--) {
            ppc_dcbi((void *)movie, v1);
            v1 += 32;
        }
    }
    ((MPVContext_u1 *)movie)->state = 1;
    return 0;
}
/* fzgx:end fn_12_CBC8 */

/* fzgx:begin fn_12_CCB0 */
/* --- rel/movie_module/fn_12_CCB0.c --- */
typedef struct MovieData {
    u8 unk_90[0x90];
    u32 unk_120;
    u32 unk_124;
} MovieData;

void fn_12_CCB0(const MovieData *movie, u32 *first, u32 *second) {
    *first = movie->unk_120;
    *second = movie->unk_124;
}
/* fzgx:end fn_12_CCB0 */

/* fzgx:begin fn_12_CCC4 */
#pragma use_lmw_stmw on



uptr fn_12_CCC4(uptr arg0) {
    struct fn_12_CCC4_lbl_12_bss_6900 *p_lbl_12_bss_6900;
    struct fn_12_CCC4_lbl_12_bss_6904 *p_lbl_12_bss_6904;
    struct fn_12_CCC4_lbl_12_bss_6908 *p_lbl_12_bss_6908;
    struct fn_12_CCC4_lbl_12_bss_527C *p_lbl_12_bss_527C;
    u32 v3;
    u32 v6;
    uptr v7;
    s32 v8;
#ifdef __MWERKS__
    v3 = (*((struct fn_12_CCC4_lbl_12_bss_528C *)&lbl_12_bss_528C)).unk_50;
#else
    v3 = (u32)lbl_12_bss_528C[0x50 / 4]; /* the work area, slot 20 */
#endif
    p_lbl_12_bss_6900 = (struct fn_12_CCC4_lbl_12_bss_6900 *)&lbl_12_bss_6900;
    p_lbl_12_bss_6904 = (struct fn_12_CCC4_lbl_12_bss_6904 *)&lbl_12_bss_6904;
    p_lbl_12_bss_6908 = (struct fn_12_CCC4_lbl_12_bss_6908 *)&lbl_12_bss_6908;
    p_lbl_12_bss_527C = (struct fn_12_CCC4_lbl_12_bss_527C *)&lbl_12_bss_527C;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_8) = (u32)(uptr)lbl_12_bss_68F0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_4) = ((u32)(uptr)lbl_12_bss_68F4 - 16);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_2) = ((u32)(uptr)lbl_12_bss_68F8 - 32);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_1) = ((u32)(uptr)lbl_12_bss_68FC - 32);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_0a) = (u32)(uptr)p_lbl_12_bss_6900->unk_0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_0b) = (u32)(uptr)p_lbl_12_bss_6904->unk_0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->run_level_0c) = (u32)(uptr)p_lbl_12_bss_6908->unk_0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->index_1260) = (v3 + 352);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->index_1280) = (v3 + 384);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->index_1120) = (v3 + 32);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->index_1100) = v3;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->index_1160) = (v3 + 96);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->clip_base) = p_lbl_12_bss_527C->unk_0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->sources.field_00) = *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->clip_base);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->sources.residual) = (arg0 + 832);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->sources.prediction0) = (arg0 + 3264);
    v6 = (*(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->sources.prediction0) + 384);
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->sources.prediction1) = v6;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_324[0]) = (arg0 + 1088);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_324[4]) = (arg0 + 1216);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_324[8]) = (arg0 + 1344);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_324[12]) = (arg0 + 1472);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_324[16]) = (arg0 + 832);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->macroblock_row) = (arg0 + 960);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_2E4) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_18C) = 0;
    fn_12_33364( (u32 *)(uptr)((arg0 + 400)), (u32 *)((uptr)&(*((struct fn_12_CCC4_lbl_12_bss_528C *)&lbl_12_bss_528C))), 16);
    fn_12_A774((void *)(arg0 + (uptr)&((struct MPVContext_u1 *)0)->error_info.callback));
    fn_12_8B4C((void *)arg0);
    v7 = (arg0 + 120);
    fn_12_5548((void *)v7);
    *(u32 *)((u8 *)v7 + 72) = (arg0 + 3264);
    *(u32 *)((u8 *)v7 + 44) = (arg0 + 1600);
    *(u32 *)((u8 *)v7 + 48) = (arg0 + 804);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.conditions[16]) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.height) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.macroblocks_per_row) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.macroblock_rows) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.frame_rate_code) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.temporal_reference) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.picture_type) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.drop_frame_flag) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.time_code_hours) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.time_code_minutes) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.time_code_seconds) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.time_code_pictures) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.group_count) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_34) = 3;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_38) = 1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_3C) = -1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_40) = -1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_44) = -1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_48) = 1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.decoder.picture.field_4C) = 1;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_12c0) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_12c4) = 0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->y_dc_size) = (u32)(uptr)lbl_12_bss_6918;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->chroma_dc_size) = (u32)(uptr)lbl_12_bss_6914;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_12d4) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->stc_code[0]) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->stc_code[1]) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->stc_code[2]) = 0;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->dc_mode) = 0;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->decode_intra_block) = (uptr)MPVABDEC_IntraBlock;
    *(uptr *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->decode_nonintra_block) = (uptr)MPVABDEC_NintraBlock;
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->field_12f4) = *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->condition_state.conditions[7]);
    v8 = 0;
    do {
    fn_12_CA98((void *)arg0, v8, 0, 0, 0);
    v8++;
    } while ((s32)v8 < 4);
    fn_12_CA84( (MovieObject *)(uptr)(arg0), 0, 0);
    *(u32 *)((u8 *)arg0 + (uptr)&((struct MPVContext_u1 *)0)->state) = 2;
    return arg0;
}
/* fzgx:end fn_12_CCC4 */

/* fzgx:begin fn_12_CF2C */
/* --- rel/movie_module/fn_12_CF2C.c --- */
typedef MPVContext_u1 MovieSlot;


static inline MovieSlot *movie_find_slot(void) {
    MovieSlot *slot;
    s32 n;

    slot = (MovieSlot *)lbl_12_bss_528C[22];
    for (n = lbl_12_bss_528C[21]; n > 0; n--) {
        if (slot->state == 1) {
            return slot;
        }
        slot = (MovieSlot *)((u8 *)slot + sizeof(MovieSlot));
    }
    return NULL;
}

static inline void movie_lc_clear(void *slot) {
    void *p;
    s32 off;
    u32 i;
    p = slot;

    if ((lbl_12_bss_528C[18] & 0x10000000) != 0) {
        off = 0;
        for (i = 32; i != 0; i--) {
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
            ppc_dcbi(p, off);
            ppc_dcbz_l(p, off);
            off += 32;
        }
    }
}

void *fn_12_CF2C(void) {
    MovieSlot *slot;

    slot = movie_find_slot();
    if (!slot) {
        return NULL;
    }
    movie_lc_clear(slot);
    slot = (MovieSlot *)fn_12_CCC4((uptr)slot);
    slot->field_1300 = ((u32)fn_12_2017C());
    return slot;
}
/* fzgx:end fn_12_CF2C */

/* fzgx:begin fn_12_D038 */
/* --- rel/movie_module/fn_12_D038.c --- */

void fn_12_D038(void) {
    u32 v0;
    s32 v1;
    void *buffer;

    fn_12_20184();
    buffer = (void *)lbl_12_bss_528C[20];
    if ((lbl_12_bss_528C[18] & 0x10000000) != 0) {
        v1 = 0;
        for (v0 = 13; v0 != 0; v0--) {
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
            ppc_dcbi(buffer, v1);
            v1 += 32;
        }
    }
}
/* fzgx:end fn_12_D038 */
