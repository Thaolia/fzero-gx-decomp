#ifndef SOFDEC_SFD_TIMER_STATE_H
#define SOFDEC_SFD_TIMER_STATE_H

#include "types.h"
#include "layout_check.h"

/* Hand-owned: the SFD timer state at 0xCC0 of the movie object (SfdHandle). Every offset below is the
 * retail one, on every target: the state holds no pointer (the time function table at its start is the
 * movie's host.time_functions outside MWCC, and the external clock callback slot at 0x290 is never
 * written), so the typed members and the raw readers of the movie body (mpv, ply, see, con, pl2)
 * agree. Offsets are those written by fn_12_2EE7C (the initialiser) and read by the functions of
 * sfd_tim.c; the CHECK_OFFSETs below keep them. */

/* A time unit: a flag, seven words, then a value and the scale it is measured in. */
typedef struct SfdTimerUnit {
    s32 active;
    s32 fields_04[7];
    s32 value;
    s32 scale;
} SfdTimerUnit;

typedef struct SfdTimerPair {
    s32 value;
    s32 scale;
} SfdTimerPair;

typedef struct fn_12_20CE8_SfdTimerState {
    u32 time_function_slots[7]; /* retail's time function table; host.time_functions elsewhere */
    SfdTimerUnit unit_001C;
    SfdTimerUnit unit_0044;
    SfdTimerUnit stream_time;
    SfdTimerUnit unit_0094;
    SfdTimerUnit audio_start;
    SfdTimerUnit video_start;
    s32 start_time_value;
    s32 start_time_scale;
    s32 field_0114;
    s32 elapsed_time;
    s32 field_011C;
    s32 sample_total;
    s32 sample_index;
    s32 sample_history[32];
    s32 window_value;
    s32 field_01AC;
    s32 window_head;
    s32 window_tail;
    s32 window_samples[32];
    SfdTimerPair time_0238;
    SfdTimerPair time_0240;
    SfdTimerPair current_time;
    s32 interval_time_last;
    s32 interval_time_estimate;
    s32 interval_time_max;
    s32 interval_time_min;
    s32 field_0260;
    s32 field_0264;
    s32 field_0268;
    s32 field_026C;
    s32 field_0270;
    s32 field_0274;
    s32 field_0278;
    float field_027C;
    s32 field_0280;
    float field_0284;
    s32 field_0288;
    s32 field_028C;
    u32 external_clock_slot; /* a callback in retail; the game never installs one (always 0) */
    s32 field_0294;
    s32 field_0298;
    s32 field_029C;
    unsigned char unknown_02A0[0x2FC];
} fn_12_20CE8_SfdTimerState;

/* The movie object up to and including its timer state, for the readers that get the whole movie. */
typedef struct SfdTimerHandle {
    unsigned char pad_0000[0xCC0];
    fn_12_20CE8_SfdTimerState timer;
} SfdTimerHandle;

CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, unit_001C, 0x1C);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, stream_time, 0x6C);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, audio_start, 0xBC);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, video_start, 0xE4);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, start_time_value, 0x10C);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, sample_history, 0x128);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, window_samples, 0x1B8);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, current_time, 0x248);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, interval_time_last, 0x250);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, field_027C, 0x27C);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, external_clock_slot, 0x290);
CHECK_OFFSET_FIXED(fn_12_20CE8_SfdTimerState, unknown_02A0, 0x2A0);
CHECK_SIZE_FIXED(SfdTimerUnit, 0x28);

#endif
