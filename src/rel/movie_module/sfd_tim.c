#include "types.h"
#include "sofdec/sfd.h"
#include "sofdec/sflib.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfd_timer_state.h"

typedef struct MovieModule_u2 MovieModule_u2;

typedef void (*fn_12_2DABC_MovieCallback)(MovieModule_u2 *, int *, int *);

struct MovieModule_u2 {
    u8 pad_0[0x94c];
    int field_94c;
    u8 pad_950[0xcc0 - 0x950];
    fn_12_20CE8_SfdTimerState timer;
};

typedef SfdTimerHandle fn_12_2E714_MovieModuleState;

typedef s32 (*fn_12_2E714_MovieCallback)(fn_12_2E714_MovieModuleState *, s32 *, s32 *);


typedef SfdTimerHandle fn_12_2E7C8_MovieModuleState;

typedef s32 (*fn_12_2E7C8_MovieCallback)(fn_12_2E7C8_MovieModuleState *, s32 *, s32 *);


typedef SfdTimerHandle fn_12_2E8C8_MovieModuleState;

typedef s32 (*fn_12_2E8C8_MovieCallback)(fn_12_2E8C8_MovieModuleState *, s32 *, s32 *);


typedef struct fn_12_2EAC4_MovieObject {
    u8 pad_0000[0xcc0];
    fn_12_20CE8_SfdTimerState timer;
} fn_12_2EAC4_MovieObject;

typedef struct fn_12_2EBAC_MovieObject fn_12_2EBAC_MovieObject;

typedef s32 (*fn_12_2EBAC_MovieCallback)(fn_12_2EBAC_MovieObject *, s32 *, s32 *);

struct fn_12_2EBAC_MovieObject {
    u8 pad_000[0x44];
    s32 field_044;
    s32 field_048;
    s32 field_04c;
    s32 field_050;
    u8 pad_054[0x910];
    s32 field_964;
    u8 pad_968[0xcc0 - 0x968];
    fn_12_20CE8_SfdTimerState timer;
};

typedef struct fn_12_2DBD4_MovieModule fn_12_2DBD4_MovieModule;

typedef void (*fn_12_2DBD4_MovieCallback)(fn_12_2DBD4_MovieModule *, int *, int *);

struct fn_12_2DBD4_MovieModule {
    u8 pad_0[0x920];
    int field_920;
    u8 pad_924[0x9dc - 0x924];
    int field_9dc;
    u8 pad_9e0[0xa58 - 0x9e0];
    int field_a58;
    u8 pad_a5c[0xcc0 - 0xa5c];
    fn_12_20CE8_SfdTimerState timer;
};

typedef struct fn_12_2E6AC_MovieModuleState {
    u8 padding[0x48];
    s32 state;
} fn_12_2E6AC_MovieModuleState;

typedef struct fn_12_2DEB0_MovieModule {
    u8 pad_0[0x9d8];
    s32 state;
    u8 pad_9dc[0x74];
    s32 movie;
} fn_12_2DEB0_MovieModule;

struct fn_12_2E63C_Arg0 {
    u8 pad_0[0x48];
    u32 unk_48;
    u8 pad_4c[0xcc0 - 0x4c];
    fn_12_20CE8_SfdTimerState timer;
};

struct fn_12_2E63C_Arg1 {
    u32 unk_0;
};

struct fn_12_2E63C_Arg2 {
    u32 unk_0;
};

struct fn_12_2E5E4_Arg0 {
    u8 pad_0[0x48];
    u32 unk_48;
};

struct fn_12_2E5E4_Arg1 {
    u32 unk_0;
};

struct fn_12_2E5E4_Arg2 {
    u32 unk_0;
};

typedef s32 (*MovieModuleCb)(void *self, u32 *out1, u32 *out2);

typedef struct MovieModuleEntry_u1 {
    u8 pad_0[0x48];
    s32 value;
    u8 pad_4c[4];
    s32 unk_50;
    u8 pad_54[0x910];
    s32 unk_964;
    u8 pad_968[0xcc0 - 0x968];
    fn_12_20CE8_SfdTimerState timer;
} MovieModuleEntry_u1;

/* retail emits a fresh load of the previous sample instead of reusing the value compared against -5, and
 * loads the running total in source order before the subtract, matching retail register order */
#define FN_12_2E490_PREVIOUS(arg0) (*(volatile s32 *)&(arg0)->timer.field_0294) // fzgx-allow: S2 retail reloads the previous sample (register order)
#define FN_12_2E490_TOTAL(arg0) (*(volatile s32 *)&(arg0)->timer.field_0298) // fzgx-allow: S2 retail loads the running total in source order

struct fn_12_2E490_Arg1 {
    u32 unk_0;
};

struct fn_12_2E490_Arg2 {
    u32 unk_0;
};

extern void fn_12_24970(void *work);
extern s32 fn_12_2D73C(void *, s32);
extern s32 fn_12_2E6AC(fn_12_2E6AC_MovieModuleState *movie, s32 *result, s32 *flag);
extern void fn_12_24950(void *work);
extern int fn_12_332DC(int a, int b, int c, int d);
extern SfdLibraryWork lbl_12_bss_7C64;
extern void fn_12_2DBD4(fn_12_2DBD4_MovieModule *module, int arg1, int arg2, int *out, int arg4);
extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern s32 fn_12_24990(uptr arg0);
extern u32 fn_12_24A88(uptr, u32);
extern s32 fn_12_2DEB0(fn_12_2DEB0_MovieModule *module, int arg1, int arg2);
extern const int lbl_12_rodata_E10[9];
extern u32 lbl_12_bss_1B730;
extern u32 lbl_12_bss_1B734;
extern u32 lbl_12_bss_1B73C;
extern u32 lbl_12_bss_1B738;
#ifdef __MWERKS__
extern u32 lbl_12_rodata_E34;
#else
#include "rel/movie_module/data/lbl_12_rodata_E34.h"
#endif
extern s32 fn_12_2E63C(struct fn_12_2E63C_Arg0 *arg0, struct fn_12_2E63C_Arg1 *arg1, struct fn_12_2E63C_Arg2 *arg2, u32 arg3);
extern s32 fn_12_2E5E4(struct fn_12_2E5E4_Arg0 *arg0, struct fn_12_2E5E4_Arg1 *arg1, struct fn_12_2E5E4_Arg2 *arg2);
extern s32 fn_12_2E490(MovieModuleEntry_u1 *arg0, struct fn_12_2E490_Arg1 *arg1, struct fn_12_2E490_Arg2 *arg2);
extern const f32 lbl_12_rodata_E8C;

/* fzgx:begin fn_12_2DAB4 */
/* --- rel/movie_module/fn_12_2DAB4.c --- */
typedef struct MovieModule_u1 {
    u8 pad_0[0xcc0];
    fn_12_20CE8_SfdTimerState timer;
} MovieModule_u1;

int fn_12_2DAB4(MovieModule_u1 *module) {
    return module->timer.field_0268;
}
/* fzgx:end fn_12_2DAB4 */

/* fzgx:begin fn_12_2DABC */
/* --- rel/movie_module/fn_12_2DABC.c --- */
int fn_12_2DABC(MovieModule_u2 *module) {
    int work[3];
    int state;
    int time;
    int index;
    struct { fn_12_2DABC_MovieCallback value; } callback;

    state = module->timer.time_0238.value;
    time = module->timer.time_0238.scale;
    if (module->field_94c == 0) {
        return 1;
    }
    if (state == -5) {
        return 0;
    }
    if (module->timer.current_time.value == -5) {
        fn_12_24970(&work[0]);
        index = fn_12_2D73C(module, 15);
        callback.value = SFD_MOVIE_TIME_FUNCTION(module, fn_12_2DABC_MovieCallback, index);
        if (callback.value == 0) {
            callback.value = (fn_12_2DABC_MovieCallback)fn_12_2E6AC;
        }
        callback.value(module, &work[2], &work[1]);
        fn_12_24950(&work[0]);
    } else {
        work[2] = module->timer.current_time.value;
        work[1] = module->timer.current_time.scale;
    }
    state += (time * 2000) / 59940;
    if (fn_12_332DC(state, time, work[2], work[1]) != 0) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_12_2DABC */

/* fzgx:begin fn_12_2DBD4 */
#pragma use_lmw_stmw on
extern const struct fn_12_2DBD4_lbl_12_rodata_E88_pool {
    f32 unk_0;
} lbl_12_rodata_E88;

static inline int fn_12_2DBD4_is_ntsc(fn_12_2DBD4_MovieModule *module) {
    int flag = 0;
    if (lbl_12_bss_7C64.timer_work.fields[2] == 59940 && module->field_920 <= 2 &&
        module->timer.field_0268 == 1000) {
        flag = 1;
    }
    return flag != 0;
}

static inline fn_12_2DBD4_MovieCallback fn_12_2DBD4_array_read(fn_12_2DBD4_MovieModule *module, s32 index) { return SFD_MOVIE_TIME_FUNCTION(module, fn_12_2DBD4_MovieCallback, index); }
#pragma opt_common_subs off
void fn_12_2DBD4(fn_12_2DBD4_MovieModule *module, int arg1, int arg2, int *out, int arg4) {
    struct { SfdLibraryWork *value; } gs;
    int work[3];
#define g gs.value
    struct { fn_12_2DBD4_MovieCallback value; } callback;
    f32 x;
    f32 tol;
    f32 y;
    int count;

    g = &lbl_12_bss_7C64;
    if (module->timer.current_time.value == -5) {
        fn_12_24970(&work[0]);
        callback.value = fn_12_2DBD4_array_read(module, fn_12_2D73C(module, 15));
        if (callback.value == 0) {
            callback.value = (fn_12_2DBD4_MovieCallback)fn_12_2E6AC;
        }
        callback.value(module, &work[2], &work[1]);
        fn_12_24950(&work[0]);
    } else {
        work[2] = module->timer.current_time.value;
        work[1] = module->timer.current_time.scale;
    }
    if (work[1] == 1) {
        if (work[2] == -2) {
            *out = 1;
        } else if (*(volatile int *)&module->timer.field_0288 < 0) { /* volatile preserves the separate status read before the call's reload. */
            module->timer.field_0288 = 0;
            *out = 1;
        } else if (fn_12_332DC(arg1, arg2, module->timer.field_0288, g->timer_work.fields[2]) != 0) {
            *out = 1;
        } else {
            *out = 0;
        }
        return;
    }
    work[2] += (work[1] * arg4) / g->timer_work.fields[2];
    x = lbl_12_rodata_E88.unk_0 * (f32)arg1 / (f32)arg2;
    y = lbl_12_rodata_E88.unk_0 * (f32)work[2] / (f32)work[1];
    if (module->field_9dc != 1) {
        tol = (f32)module->field_a58;
        if (y + tol < x) {
            *out = 0;
        } else if (y - tol >= x) {
            *out = 1;
            if (module->timer.field_0284 != x && module->timer.field_027C != x) {
                module->timer.field_027C = x;
                module->timer.field_0278++;
            }
        } else {
            count = module->timer.field_0278;
            if (count <= fn_12_2DBD4_is_ntsc(module)) {
                *out = module->timer.field_0280;
            } else if (y < x) {
                *out = 0;
            } else {
                *out = 1;
            }
            module->timer.field_0278 = 0;
            module->timer.field_0280 = *out;
            module->timer.field_0284 = x;
        }
    } else if (x <= y) {
        *out = 1;
    } else {
        *out = 0;
    }
}

#pragma opt_common_subs reset
#undef g
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_2DBD4 */

/* fzgx:begin fn_12_2DEB0 */
s32 fn_12_2DEB0(fn_12_2DEB0_MovieModule *module, int arg1, int arg2) {
    int result;

    if (module->state != 0) {
        return 1;
    }
    fn_12_2DBD4( (fn_12_2DBD4_MovieModule *)(fn_12_2DEB0_MovieModule *)(module), arg1, arg2, &result, module->movie);
    return result;
}
/* fzgx:end fn_12_2DEB0 */

/* fzgx:begin fn_12_2DEF0 */
/* --- rel/movie_module/fn_12_2DEF0.c --- */
typedef struct MovieEntry {
    u8 pad_0[0x14];
    s32 value_14;
    s32 value_18;
} MovieEntry;


int fn_12_2DEF0(void *arg0, MovieEntry *entry) {
    if (entry == 0) {
        return 0;
    }
    return fn_12_2DEB0(arg0, entry->value_14, entry->value_18);
}
/* fzgx:end fn_12_2DEF0 */

/* fzgx:begin fn_12_2DF28 */
/* --- rel/movie_module/fn_12_2DF28.c --- */

struct fn_12_2DF28_Arg1 {
    u32 unk_0;
};

s32 fn_12_2DF28(uptr arg0, struct fn_12_2DF28_Arg1 *arg1) {
    u32 v0;
    u32 v1;
    u32 t0, t1;
    arg1->unk_0 = -1;
    t0 = ((u32)fn_12_24990((uptr)arg0));
    v0 = t0;
    if ((s32)t0 != 0) {
    v0 = 0;
    t1 = fn_12_24A88(v0, (0xFF000000 + 283));
    v0 = t1;
    } else {
    v1 = *(u32 *)((u8 *)arg0 + 2336);
    if ((s32)v1 == 0) {
    v0 = 0;
    } else {
    v0 = 0;
    *(u32 *)((u8 *)(uptr)arg1 + 0) = *(u32 *)((u8 *)&(*((u32 *)&lbl_12_rodata_E10)) + (v1 << 2));
    }
    }
    return v0;
}
/* fzgx:end fn_12_2DF28 */

/* fzgx:begin SFTIM_GetTimeOneFrmVideo */
void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, int *value, int *scale) {
    int code = handle->playback_settings.frame_rate_code;
    if (code == 0) {
        *value = 0;
        *scale = 29970;
    } else {
        *value = 1000;
        *scale = lbl_12_rodata_E10[code];
    }
}
/* fzgx:end SFTIM_GetTimeOneFrmVideo */

/* fzgx:begin fn_12_2DFF0 */
/* --- rel/movie_module/fn_12_2DFF0.c --- */
typedef struct fn_12_2DFF0_MovieModule {
    u8 pad_0[0x920];
    s32 movie_index;
    u8 pad_924[0xcc0 - 0x924];
    fn_12_20CE8_SfdTimerState timer;
} fn_12_2DFF0_MovieModule;


void fn_12_2DFF0(fn_12_2DFF0_MovieModule *module, s32 mode) {
    s32 value;
    s32 duration;
    s32 result;

    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        if (module->movie_index == 0) {
            value = 0;
            duration = 0x7512;
        } else {
            value = 0x3e8;
            duration = (((u32 *)&(*((u32 *)&lbl_12_rodata_E10))))[module->movie_index];
        }

        result = ((s32)UTY_MulDiv(lbl_12_bss_7C64.timer_work.fields[2], value, duration));
        module->timer.field_0264 += result;
        module->timer.field_0288 += result;
        result = ((s32)UTY_MulDiv(module->timer.field_029C, value, duration));
        module->timer.field_0298 += result;
        break;
    }
}
/* fzgx:end fn_12_2DFF0 */

/* fzgx:begin fn_12_2E0B0 */
/* --- rel/movie_module/fn_12_2E0B0.c --- */
typedef struct MovieTimeCode {
    u8 pad_0[8];
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 frames;
    s32 extra_frames;
} MovieTimeCode;

void fn_12_2E0B0(s32 scale, MovieTimeCode *time, s32 *result, s32 *out_scale) {
    *result = (time->hours * 215892 + time->minutes * 3598 + time->minutes / 10 * 2 + time->seconds * 60 +
               (time->frames + time->extra_frames)) * 1000;
    *out_scale = scale;
}
/* fzgx:end fn_12_2E0B0 */

/* fzgx:begin fn_12_2E128 */
/* --- rel/movie_module/fn_12_2E128.c --- */
void fn_12_2E128(s32 scale, MovieTimeCode *time, s32 *result, s32 *out_scale) {
    *result = (time->hours * 107892 + time->minutes * 1798 + time->minutes / 10 * 2 + time->seconds * 30 +
               (time->frames + time->extra_frames)) * 1000;
    *out_scale = scale;
}
/* fzgx:end fn_12_2E128 */

/* fzgx:begin fn_12_2E1A0 */
/* --- rel/movie_module/fn_12_2E1A0.c --- */
void fn_12_2E1A0(s32 scale, MovieTimeCode *time, s32 *result, s32 *out_scale) {
    *result = (time->hours * 86292 + time->minutes * 1438 + time->minutes / 10 * 2 + time->seconds * 24 +
               (time->frames + time->extra_frames)) * 1000;
    *out_scale = scale;
}
/* fzgx:end fn_12_2E1A0 */

/* fzgx:begin fn_12_2E218 */
/* --- rel/movie_module/fn_12_2E218.c --- */
typedef struct FnEntry {
    u8 padding[8];
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
} FnEntry;

void fn_12_2E218(s32 value, FnEntry *entry, s32 *result, s32 *out) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    a = entry->field_0c * 3600000;
    b = entry->field_08 * 216000000;
    c = entry->field_10 * 60000;
    d = (entry->field_14 + entry->field_18) * 1000;
    *result = a + b + c + d;
    *out = 60000;
    *out = value;
}
/* fzgx:end fn_12_2E218 */

/* fzgx:begin fn_12_2E284 */
/* --- rel/movie_module/fn_12_2E284.c --- */
void fn_12_2E284(s32 value, FnEntry *entry, s32 *result, s32 *out) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    a = entry->field_0c * 1800000;
    b = entry->field_08 * 108000000;
    c = entry->field_10 * 30000;
    d = (entry->field_14 + entry->field_18) * 1000;
    *result = a + b + c + d;
    *out = 30000;
    *out = value;
}
/* fzgx:end fn_12_2E284 */

/* fzgx:begin fn_12_2E2DC */
/* --- rel/movie_module/fn_12_2E2DC.c --- */
void fn_12_2E2DC(s32 value, FnEntry *entry, s32 *result, s32 *out) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    a = entry->field_0c * 1440000;
    b = entry->field_08 * 86400000;
    c = entry->field_10 * 24000;
    d = (entry->field_14 + entry->field_18) * 1000;
    *result = a + b + c + d;
    *out = 24000;
    *out = value;
}
/* fzgx:end fn_12_2E2DC */

/* fzgx:begin fn_12_2E334 */
/* --- rel/movie_module/fn_12_2E334.c --- */
typedef struct MovieTime {
    u8 padding0[8];
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 milliseconds;
    s32 extra;
} MovieTime;

void fn_12_2E334(s32 value, MovieTime *time, s32 *result, s32 *out_value) {
    s32 ms;
    s32 total;

    ms = (time->milliseconds + time->extra) * 0x3e8;
    total = time->minutes * 0x3c + time->hours * 0xe10 + time->seconds;
    *result = total * value + ms;
    *out_value = value;
}
/* fzgx:end fn_12_2E334 */

/* fzgx:begin fn_12_2E374 */
/* --- rel/movie_module/fn_12_2E374.c --- */
/* --- rel/movie_module/fn_12_2E374.c --- */
typedef u32 (*fn_12_2E374_Fn0)(u32, uptr, uptr, uptr);
/* Slot i of row v1/8 of the [9][2] handler table lbl_12_rodata_E34. */
#ifdef __MWERKS__
#define FN_12_2E374_SLOT(v1, i) ((u8 *)((u8 *)&lbl_12_rodata_E34 + (v1)) + ((i) << 2))
#else
#define FN_12_2E374_SLOT(v1, i) ((u8 *)((void (**)(void))&lbl_12_rodata_E34 + ((v1) >> 2) + (i)))
#endif


void fn_12_2E374(uptr arg0, uptr arg1, uptr arg2) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 t1;
    v0 = *(u32 *)((u8 *)arg0 + 0);
    v1 = (v0 << 3);
    v2 = (v0 << 2);
    v3 = *(u32 *)((u8 *)&(*((u32 *)&lbl_12_rodata_E10)) + v2);
    if (*(uptr *)FN_12_2E374_SLOT(v1, *(u32 *)((u8 *)arg0 + 4)) == 0) {
    v3 = 0;
    fn_12_24A88( (uptr)(v3), (0xFF000000 + 545));
    v3 = 0;
    *(u32 *)((u8 *)arg1 + 0) = v3;
    *(u32 *)((u8 *)arg2 + 0) = 1;
    } else {
    t1 = ((fn_12_2E374_Fn0)*(uptr *)FN_12_2E374_SLOT(v1, *(u32 *)((u8 *)arg0 + 4)))(v3, arg0, arg1, arg2);
    v3 = t1;
    }
}
/* fzgx:end fn_12_2E374 */

/* fzgx:begin fn_12_2E41C */
/* --- rel/movie_module/fn_12_2E41C.c --- */
void fn_12_2E41C(void *base, SfdTimeFunction value, s32 index) {
    SFD_MOVIE_SET_TIME_FUNCTION(base, index, value);
}
/* fzgx:end fn_12_2E41C */

/* fzgx:begin fn_12_2E42C */
/* --- rel/movie_module/fn_12_2E42C.c --- */

int fn_12_2E42C(int a, int b, int c, int d) {
    return fn_12_332DC(a, b, c, d);
}
/* fzgx:end fn_12_2E42C */

/* fzgx:begin fn_12_2E44C */
/* --- rel/movie_module/fn_12_2E44C.c --- */
struct fn_12_2E44C_Arg0 {
    u8 pad_0[0x48];
    u32 unk_48;
};
struct fn_12_2E44C_Arg1 {
    u32 unk_0;
};
struct fn_12_2E44C_Arg2 {
    u32 unk_0;
};

s32 fn_12_2E44C(struct fn_12_2E44C_Arg0 *arg0, struct fn_12_2E44C_Arg1 *arg1, struct fn_12_2E44C_Arg2 *arg2) {
    u32 v0;
    s32 v1;
    v0 = arg0->unk_48;
    if ((s32)v0 != 4) {
    if ((s32)v0 != -4) {
    if ((s32)v0 != 6) {
    if ((s32)v0 != -6) {
    v1 = -1;
    arg1->unk_0 = v1;
    v1 = 0;
    arg2->unk_0 = 1;
    return v1;
    }
    }
    }
    }
    v1 = 1;
    return v1;
}
/* fzgx:end fn_12_2E44C */

/* fzgx:begin fn_12_2E490 */
/* --- rel/movie_module/fn_12_2E490.c --- */
/* --- rel/movie_module/fn_12_2E490.c --- */


s32 fn_12_2E490(MovieModuleEntry_u1 *arg0, struct fn_12_2E490_Arg1 *arg1, struct fn_12_2E490_Arg2 *arg2) {
    u32 o2;
    u32 o1;
    s32 v;
    s32 w;
    s32 ret;
    if ((s32)arg0->value != 4 && (s32)arg0->value != -4 && (s32)arg0->value != 6 && (s32)arg0->value != -6) {
        arg1->unk_0 = -1;
        arg2->unk_0 = 1;
        v = 0;
    } else {
        v = 1;
    }
    if (v == 0) {
        return 0;
    }
    if (arg0->timer.external_clock_slot == 0) {
        arg1->unk_0 = -2;
        arg2->unk_0 = 1;
        return 0;
    }
    ret = ((MovieModuleCb)(uptr)arg0->timer.external_clock_slot)(arg0, &o2, &o1);
    if ((s32)arg0->value != 4) {
        w = 0;
    } else if (arg0->unk_50 != 0) {
        w = 0;
    } else if (arg0->unk_964 != 0) {
        w = 0;
    } else {
        w = 1;
    }
    if (w != 0) {
        if (FN_12_2E490_PREVIOUS(arg0) != -5) {
            FN_12_2E490_TOTAL(arg0) = FN_12_2E490_TOTAL(arg0) + (o2 - FN_12_2E490_PREVIOUS(arg0));
        }
    }
    FN_12_2E490_PREVIOUS(arg0) = o2;
    arg0->timer.field_029C = o1;
    arg1->unk_0 = FN_12_2E490_TOTAL(arg0);
    arg2->unk_0 = arg0->timer.field_029C;
    return ret;
}
/* fzgx:end fn_12_2E490 */

/* fzgx:begin fn_12_2E5E4 */
/* --- rel/movie_module/fn_12_2E5E4.c --- */


s32 fn_12_2E5E4(struct fn_12_2E5E4_Arg0 *arg0, struct fn_12_2E5E4_Arg1 *arg1, struct fn_12_2E5E4_Arg2 *arg2) {
    u32 v0;
    s32 v1;
    v0 = arg0->unk_48;
    if ((s32)v0 != 4 && (s32)v0 != -4 && (s32)v0 != 6 && (s32)v0 != -6) {
    v1 = -1;
    arg1->unk_0 = v1;
    v1 = 0;
    arg2->unk_0 = 1;
    } else {
    v1 = 1;
    }
    if (v1 == 0) {
    v1 = 0;
    return v1;
    }
    v1 = 0;
    return v1;
}
/* fzgx:end fn_12_2E5E4 */

/* fzgx:begin fn_12_2E63C */
/* --- rel/movie_module/fn_12_2E63C.c --- */


s32 fn_12_2E63C(struct fn_12_2E63C_Arg0 *arg0, struct fn_12_2E63C_Arg1 *arg1, struct fn_12_2E63C_Arg2 *arg2, u32 arg3) {
    u32 v0;
    s32 v1;
    s32 v2;
    v0 = arg0->unk_48;
    v1 = arg3;
    if ((s32)v0 != 4 && (s32)v0 != -4 && (s32)v0 != 6 && (s32)v0 != -6) {
    v1 = -1;
    arg1->unk_0 = v1;
    v1 = 0;
    arg2->unk_0 = 1;
    } else {
    v1 = 1;
    }
    if (v1 == 0) {
    v2 = 0;
    return v2;
    }
    arg1->unk_0 = arg0->timer.field_0264;
    arg2->unk_0 = lbl_12_bss_7C64.timer_work.fields[2];
    return 0;
}
/* fzgx:end fn_12_2E63C */

/* fzgx:begin fn_12_2E6AC */
/* --- rel/movie_module/fn_12_2E6AC.c --- */

s32 fn_12_2E6AC(fn_12_2E6AC_MovieModuleState *movie, s32 *result, s32 *flag) {
    s32 valid;
    s32 state = movie->state;

    if (state != 4 && state != -4 && state != 6 && state != -6) {
        *result = -1;
        valid = 0;
        *flag = 1;
    } else {
        valid = 1;
    }

    if (valid == 0) {
        return 0;
    }

    *result = -2;
    valid = 0;
    *flag = 1;
    return valid;
}
/* fzgx:end fn_12_2E6AC */

/* fzgx:begin fn_12_2E714 */
s32 fn_12_2E714(fn_12_2E714_MovieModuleState *movie, s32 *result, s32 *flag) {
    s32 local;
    s32 state;
    s32 index;
    struct { fn_12_2E714_MovieCallback value; } callback;

    state = movie->timer.current_time.value;
    if (state == -5) {
        fn_12_24970(&local);
        index = fn_12_2D73C(movie, 15);
        callback.value = SFD_MOVIE_TIME_FUNCTION(movie, fn_12_2E714_MovieCallback, index);
        if (callback.value == 0) {
            callback.value = (fn_12_2E714_MovieCallback)fn_12_2E6AC;
        }
        state = callback.value(movie, result, flag);
        fn_12_24950(&local);
        return state;
    }

    *result = state;
    *flag = movie->timer.current_time.scale;
    return 0;
}
/* fzgx:end fn_12_2E714 */

/* fzgx:begin fn_12_2E7C8 */
/* the unit's own flag is -O2: level 2 without the instruction scheduler */
#pragma optimization_level 2
#pragma scheduling off
#pragma use_lmw_stmw on

s32 fn_12_2E7C8(fn_12_2E7C8_MovieModuleState *movie, s32 *time, s32 *unit) {
    s32 local;
    s32 state;
    s32 result;
    s32 index;
    struct { fn_12_2E7C8_MovieCallback value; } callback;
    fn_12_20CE8_SfdTimerState *timer = &movie->timer;
    SfdTimerUnit *snapshot = &timer->video_start;

    state = timer->current_time.value;
    if (state == -5) {
        fn_12_24970(&local);
        index = fn_12_2D73C(movie, 15);
        callback.value = SFD_MOVIE_TIME_FUNCTION(movie, fn_12_2E7C8_MovieCallback, index);
        if (callback.value == 0) {
            callback.value = (fn_12_2E7C8_MovieCallback)fn_12_2E6AC;
        }
        result = callback.value(movie, time, unit);
        fn_12_24950(&local);
    } else {
        *time = state;
        result = 0;
        *unit = timer->current_time.scale;
    }
    if (*unit == 1) {
        return result;
    }
    if (*unit == timer->start_time_scale) {
        *time += timer->start_time_value;
    } else if (snapshot->active != 0) {
        *time += UTY_MulDiv(snapshot->value, *unit, snapshot->scale);
    }
    return result;
}
#pragma use_lmw_stmw reset
#pragma scheduling reset
#pragma optimization_level reset
/* fzgx:end fn_12_2E7C8 */

/* fzgx:begin fn_12_2E8C8 */
#pragma use_lmw_stmw on

/* the body of fn_12_2E7C8, which retail inlines here */
static inline s32 fn_12_2E7C8_inline(fn_12_2E8C8_MovieModuleState *movie, s32 *time, s32 *unit) {
    s32 local;
    s32 state;
    s32 result;
    s32 index;
    struct { fn_12_2E8C8_MovieCallback value; } callback;
    fn_12_20CE8_SfdTimerState *timer = &movie->timer;
    SfdTimerUnit *snapshot = &timer->video_start;

    state = timer->current_time.value;
    if (state == -5) {
        fn_12_24970(&local);
        index = fn_12_2D73C(movie, 15);
        callback.value = SFD_MOVIE_TIME_FUNCTION(movie, fn_12_2E8C8_MovieCallback, index);
        if (callback.value == 0) {
            callback.value = (fn_12_2E8C8_MovieCallback)fn_12_2E6AC;
        }
        result = callback.value(movie, time, unit);
        fn_12_24950(&local);
    } else {
        *time = state;
        result = 0;
        *unit = timer->current_time.scale;
    }
    if (*unit == 1) {
        return result;
    }
    if (*unit == timer->start_time_scale) {
        *time += timer->start_time_value;
    } else if (snapshot->active != 0) {
        *time += UTY_MulDiv(snapshot->value, *unit, snapshot->scale);
    }
    return result;
}

s32 fn_12_2E8C8(fn_12_2E8C8_MovieModuleState *movie, s32 *time, s32 *unit) {
    if (fn_12_24990((uptr)movie) != 0) {
        return fn_12_24A88(0, 0xff000121);
    }
    return fn_12_2E7C8_inline(movie, time, unit);
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_2E8C8 */

/* fzgx:begin fn_12_2E9E4 */
/* --- rel/movie_module/fn_12_2E9E4.c --- */
/* --- rel/movie_module/fn_12_2E9E4.c --- */
/* --- rel/movie_module/fn_12_2E9E4.c --- */
void fn_12_2E9E4(fn_12_20CE8_SfdTimerState *state, u32 value1, u32 value2) {
    state->start_time_value = value1;
    state->start_time_scale = value2;
}
/* fzgx:end fn_12_2E9E4 */

/* fzgx:begin fn_12_2E9F0 */
/* --- rel/movie_module/fn_12_2E9F0.c --- */
struct fn_12_2E9F0_Arg2 {
    u32 unk_0;
};


u32 fn_12_2E9F0(fn_12_20CE8_SfdTimerState *arg0, u32 arg1, struct fn_12_2E9F0_Arg2 *arg2) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 t0;
    arg2->unk_0 = arg0->video_start.active;
    if ((s32)arg2->unk_0 != 0) {
    v0 = arg0->video_start.value;
    v1 = arg0->video_start.scale;
    } else {
    v3 = arg0->audio_start.value;
    if ((s32)v3 >= 0) {
    v1 = arg0->audio_start.scale;
    v0 = v3;
    } else {
    v2 = -1;
    return v2;
    }
    }
    v2 = v0;
    t0 = ((u32)UTY_MulDiv(v2, arg1, v1));
    v2 = t0;
    lbl_12_bss_1B734 = v0;
    lbl_12_bss_1B730 = v2;
    return v2;
}
/* fzgx:end fn_12_2E9F0 */

/* fzgx:begin fn_12_2EA6C */
/* --- rel/movie_module/fn_12_2EA6C.c --- */
int fn_12_2EA6C(fn_12_20CE8_SfdTimerState *state, int value) {
    int result;

    if (state->elapsed_time < 0) {
        return -1;
    }

    result = ((u32)UTY_MulDiv(state->elapsed_time, value, 0x57e4));
    lbl_12_bss_1B73C = state->elapsed_time;
    lbl_12_bss_1B738 = result;
    return result;
}
/* fzgx:end fn_12_2EA6C */

/* fzgx:begin fn_12_2EAC4 */
/* --- rel/movie_module/fn_12_2EAC4.c --- */


#pragma opt_propagation off
int fn_12_2EAC4(fn_12_2EAC4_MovieObject *obj) {
    u32 *table;
    int result;
    int num;
    int den;
    int flag;

    if (!fn_12_2D73C( (void *)(fn_12_2EAC4_MovieObject *)(obj), 6)) {
        flag = 0;
    } else {
        result = fn_12_2D73C( (void *)(fn_12_2EAC4_MovieObject *)(obj), 0x33);
        if (!result) {
            flag = 0;
        } else {
            table = (u32 *)lbl_12_bss_7C64.timer_work.fields;

            if (fn_12_2D73C( (void *)(fn_12_2EAC4_MovieObject *)(obj), 0x47) == 1) {
                num = obj->timer.field_0264 - obj->timer.field_028C;
                den = ((table)[2]);
            } else {
                s32 a = obj->timer.field_0298;
                s32 b = obj->timer.field_028C;
                num = a - b;
                den = obj->timer.field_029C;
            }

            num = num / den;

            if (num > result) {
                flag = 1;
            } else {
                flag = 0;
            }
        }
    }

    if (flag) {
        fn_12_24A88( (uptr)(fn_12_2EAC4_MovieObject *)(obj), 0xff000222);
        return 1;
    }

    return 0;
}
#pragma opt_propagation reset
/* fzgx:end fn_12_2EAC4 */

/* fzgx:begin fn_12_2EBAC */
void fn_12_2EBAC(void) {
    fn_12_2EBAC_MovieObject **table = (fn_12_2EBAC_MovieObject **)lbl_12_bss_7C64.handles;
    s32 i;
    s32 flag;
    fn_12_2EBAC_MovieObject *obj;
    s32 w2;
    s32 w1;
    s32 w0;
    s32 index;
    struct { fn_12_2EBAC_MovieCallback value; } callback;

    lbl_12_bss_7C64.timer_work.fields[0]++;

    for (i = 0; i < 8; i++) {
        obj = table[i];
        if (obj != 0) {
            if (obj->field_048 != 4) {
                flag = 0;
            } else if (obj->field_050 != 0) {
                flag = 0;
            } else if (obj->field_964 != 0) {
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag) {
                obj->timer.field_0264 = obj->timer.field_0264 + obj->timer.field_0268;
            }
            if (obj->timer.field_0288 == -1) {
                flag = 0;
            } else if (obj->field_04c != 4) {
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag) {
                obj->timer.field_0288 = obj->timer.field_0288 + obj->timer.field_0268;
            }
            if (fn_12_2D73C(obj, 0x47) == 1) {
                fn_12_24970(&w0);
                index = fn_12_2D73C(obj, 15);
                callback.value = SFD_MOVIE_TIME_FUNCTION_FOLDED(obj, fn_12_2EBAC_MovieCallback, index);
                if (callback.value == 0) {
                    callback.value = (fn_12_2EBAC_MovieCallback)fn_12_2E6AC;
                }
                callback.value(obj, &w1, &w2);
                fn_12_24950(&w0);
                if (obj->timer.current_time.value != w1 || obj->timer.current_time.scale != w2) {
                    if (fn_12_2D73C(obj, 0x47) == 1) {
                        obj->timer.field_028C = obj->timer.field_0264;
                    } else {
                        obj->timer.field_028C = obj->timer.field_0298;
                    }
                    obj->timer.current_time.value = w1;
                    obj->timer.current_time.scale = w2;
                }
                obj->field_044 = 1;
            }
        }
    }
}
/* fzgx:end fn_12_2EBAC */

/* fzgx:begin fn_12_2ED74 */
s32 fn_12_2ED74(fn_12_20CE8_SfdTimerState *state, s32 value) {
    s32 first = state->interval_time_last;
    s32 second = state->interval_time_estimate;
    s32 third = state->interval_time_max;
    s32 first_sum;
    s32 second_sum;

    first_sum = first + second;
    second_sum = first + third;
    if (value < first_sum) {
        return first_sum;
    }
    if (value < second_sum) {
        return second_sum;
    }
    return 0x7fffffff;
}
/* fzgx:end fn_12_2ED74 */

/* fzgx:begin fn_12_2EDAC */
#pragma opt_propagation off

/* --- rel/movie_module/fn_12_2EDAC.c --- */
void fn_12_2EDAC(fn_12_20CE8_SfdTimerState *state, int value) {
    int difference;
    int result;
    int current;

    if (state->interval_time_last == -5) {
        state->interval_time_last = value;
        return;
    }

    difference = value - state->interval_time_last;
    if (difference == 0) {
        return;
    }

    state->interval_time_last = value;

    result = difference;
    current = state->interval_time_max;
    if (current > difference) {
        result = current;
    }
    state->interval_time_max = result;

    result = difference;
    current = state->interval_time_min;
    if (current < difference) {
        result = current;
    }
    state->interval_time_min = result;

    current = state->interval_time_estimate;
    if (current == 0x7fffffff) {
        state->interval_time_estimate = difference;
        return;
    }

    if (current <= difference) {
        state->interval_time_estimate = difference;
        return;
    }

    result = (current - difference) / 8;
    if (result != 0) {
        state->interval_time_estimate = current - result;
        return;
    }

    state->interval_time_estimate = difference;
}
/* fzgx:end fn_12_2EDAC */

/* fzgx:begin fn_12_2EE48 */
/* --- rel/movie_module/fn_12_2EE48.c --- */
/* --- rel/movie_module/fn_12_2EE48.c --- */
void fn_12_2EE48(SfdTimerUnit *state, int value) {
    state->active = 0;
    state->fields_04[0] = 0;
    state->fields_04[1] = 0;
    state->fields_04[2] = 0;
    state->fields_04[3] = 0;
    state->fields_04[4] = 0;
    state->fields_04[5] = 0;
    state->fields_04[6] = 0;
    state->value = value;
    state->scale = 1;
}
/* fzgx:end fn_12_2EE48 */

/* fzgx:begin fn_12_2EE7C */
/* --- rel/movie_module/fn_12_2EE7C.c --- */
struct fn_12_2EE7C_Arg0 { u8 pad_0[0xCC0]; };
void fn_12_2EE7C(struct fn_12_2EE7C_Arg0 *arg0, fn_12_20CE8_SfdTimerState *arg1) {
int i;
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 0, (SfdTimeFunction)fn_12_2E6AC);
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 1, (SfdTimeFunction)fn_12_2E63C);
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 2, 0);
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 3, (SfdTimeFunction)fn_12_2E5E4);
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 4, 0);
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 5, (SfdTimeFunction)fn_12_2E490);
arg1->time_function_slots[6] = 0;
#if !FZGX_RETAIL_LAYOUT
SFD_MOVIE_SET_TIME_FUNCTION(arg0, 6, 0); /* the video time callback (sfd_mpv.c check_time), retail's word above */
#endif
arg1->unit_0094.active = 0;
arg1->unit_0094.fields_04[0] = 0;
arg1->unit_0094.fields_04[1] = 0;
arg1->unit_0094.fields_04[2] = 0;
arg1->unit_0094.fields_04[3] = 0;
arg1->unit_0094.fields_04[4] = 0;
arg1->unit_0094.fields_04[5] = 0;
arg1->unit_0094.fields_04[6] = 0;
arg1->unit_0094.value = 0;
arg1->unit_0094.scale = 1;
arg1->unit_001C.active = 0;
arg1->unit_001C.fields_04[0] = 0;
arg1->unit_001C.fields_04[1] = 0;
arg1->unit_001C.fields_04[2] = 0;
arg1->unit_001C.fields_04[3] = 0;
arg1->unit_001C.fields_04[4] = 0;
arg1->unit_001C.fields_04[5] = 0;
arg1->unit_001C.fields_04[6] = 0;
arg1->unit_001C.value = 0x7fffffff;
arg1->unit_001C.scale = 1;
arg1->unit_0044.active = 0;
arg1->unit_0044.fields_04[0] = 0;
arg1->unit_0044.fields_04[1] = 0;
arg1->unit_0044.fields_04[2] = 0;
arg1->unit_0044.fields_04[3] = 0;
arg1->unit_0044.fields_04[4] = 0;
arg1->unit_0044.fields_04[5] = 0;
arg1->unit_0044.fields_04[6] = 0;
arg1->unit_0044.value = -1;
arg1->unit_0044.scale = 1;
arg1->stream_time.active = 0;
arg1->stream_time.fields_04[0] = 0;
arg1->stream_time.fields_04[1] = 0;
arg1->stream_time.fields_04[2] = 0;
arg1->stream_time.fields_04[3] = 0;
arg1->stream_time.fields_04[4] = 0;
arg1->stream_time.fields_04[5] = 0;
arg1->stream_time.fields_04[6] = 0;
arg1->stream_time.value = -1;
arg1->stream_time.scale = 1;
arg1->audio_start.active = 0;
arg1->audio_start.fields_04[0] = 0;
arg1->audio_start.fields_04[1] = 0;
arg1->audio_start.fields_04[2] = 0;
arg1->audio_start.fields_04[3] = 0;
arg1->audio_start.fields_04[4] = 0;
arg1->audio_start.fields_04[5] = 0;
arg1->audio_start.fields_04[6] = 0;
arg1->audio_start.value = -1;
arg1->audio_start.scale = 1;
arg1->video_start.active = 0;
arg1->video_start.fields_04[0] = 0;
arg1->video_start.fields_04[1] = 0;
arg1->video_start.fields_04[2] = 0;
arg1->video_start.fields_04[3] = 0;
arg1->video_start.fields_04[4] = 0;
arg1->video_start.fields_04[5] = 0;
arg1->video_start.fields_04[6] = 0;
arg1->video_start.value = 0x7fffffff;
arg1->video_start.scale = 1;
arg1->start_time_value = 0;
arg1->start_time_scale = 0;
arg1->field_0114 = -1;
arg1->elapsed_time = -1;
arg1->field_011C = 0;
arg1->sample_total = 0;
arg1->sample_index = 0;
i = 0;
if (i < 32) {
arg1->sample_history[0] = 0;
arg1->sample_history[1] = 0;
arg1->sample_history[2] = 0;
arg1->sample_history[3] = 0;
arg1->sample_history[4] = 0;
arg1->sample_history[5] = 0;
arg1->sample_history[6] = 0;
arg1->sample_history[7] = 0;
arg1->sample_history[8] = 0;
arg1->sample_history[9] = 0;
arg1->sample_history[10] = 0;
arg1->sample_history[11] = 0;
arg1->sample_history[12] = 0;
arg1->sample_history[13] = 0;
arg1->sample_history[14] = 0;
arg1->sample_history[15] = 0;
arg1->sample_history[16] = 0;
arg1->sample_history[17] = 0;
arg1->sample_history[18] = 0;
arg1->sample_history[19] = 0;
arg1->sample_history[20] = 0;
arg1->sample_history[21] = 0;
arg1->sample_history[22] = 0;
arg1->sample_history[23] = 0;
arg1->sample_history[24] = 0;
arg1->sample_history[25] = 0;
arg1->sample_history[26] = 0;
arg1->sample_history[27] = 0;
arg1->sample_history[28] = 0;
arg1->sample_history[29] = 0;
arg1->sample_history[30] = 0;
arg1->sample_history[31] = 0;
}
arg1->window_value = 1;
arg1->field_01AC = 0;
arg1->window_head = 0;
arg1->window_tail = 0;
i = 0;
if (i < 32) {
arg1->window_samples[0] = 0;
arg1->window_samples[1] = 0;
arg1->window_samples[2] = 0;
arg1->window_samples[3] = 0;
arg1->window_samples[4] = 0;
arg1->window_samples[5] = 0;
arg1->window_samples[6] = 0;
arg1->window_samples[7] = 0;
arg1->window_samples[8] = 0;
arg1->window_samples[9] = 0;
arg1->window_samples[10] = 0;
arg1->window_samples[11] = 0;
arg1->window_samples[12] = 0;
arg1->window_samples[13] = 0;
arg1->window_samples[14] = 0;
arg1->window_samples[15] = 0;
arg1->window_samples[16] = 0;
arg1->window_samples[17] = 0;
arg1->window_samples[18] = 0;
arg1->window_samples[19] = 0;
arg1->window_samples[20] = 0;
arg1->window_samples[21] = 0;
arg1->window_samples[22] = 0;
arg1->window_samples[23] = 0;
arg1->window_samples[24] = 0;
arg1->window_samples[25] = 0;
arg1->window_samples[26] = 0;
arg1->window_samples[27] = 0;
arg1->window_samples[28] = 0;
arg1->window_samples[29] = 0;
arg1->window_samples[30] = 0;
arg1->window_samples[31] = 0;
}
arg1->time_0238.value = -5;
arg1->time_0238.scale = 1;
arg1->time_0240.value = -5;
arg1->time_0240.scale = 1;
arg1->current_time.value = -5;
arg1->current_time.scale = 1;
arg1->interval_time_last = -5;
arg1->interval_time_estimate = 0x7fffffff;
arg1->interval_time_max = 0;
arg1->interval_time_min = 0x7fffffff;
arg1->field_0260 = 0;
arg1->field_0264 = 0;
arg1->field_0268 = 1000;
arg1->field_026C = 0;
arg1->field_0270 = 0;
arg1->field_0274 = 1;
arg1->field_0278 = 100;
arg1->field_027C = lbl_12_rodata_E8C;
arg1->field_0280 = 0;
arg1->field_0284 = lbl_12_rodata_E8C;
arg1->field_0288 = -1;
arg1->field_028C = arg1->field_0264;
arg1->external_clock_slot = 0;
arg1->field_0294 = -5;
arg1->field_0298 = 0;
arg1->field_029C = 1;
}
/* fzgx:end fn_12_2EE7C */

/* fzgx:begin fn_12_2F19C */
/* --- rel/movie_module/fn_12_2F19C.c --- */
// fn_12_2F19C: empty in retail (single blr).
void fn_12_2F19C(SfdTimerLibraryWork *work) {
}
/* fzgx:end fn_12_2F19C */

/* fzgx:begin fn_12_2F1A0 */
/* --- rel/movie_module/fn_12_2F1A0.c --- */
typedef struct MovieModuleState_u2 {
    int field_0;
    int field_4;
    int field_8;
} MovieModuleState_u2;

void fn_12_2F1A0(MovieModuleState_u2 *state, int value) {
    state->field_0 = 0;
    state->field_4 = 0;
    state->field_8 = value;
}
/* fzgx:end fn_12_2F1A0 */
