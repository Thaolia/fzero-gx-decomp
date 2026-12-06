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
