#ifndef SOFDEC_SFD_TIMER_STATE_H
#define SOFDEC_SFD_TIMER_STATE_H

#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the SFD timer state at 0xCC0 of the movie object (retail 0x5E0 bytes; the time sources and
 * the external clock callback are pointers, so elsewhere it is larger). One definition for sfd_adxt.c
 * (the ADXT clock) and sfd_tim.c (the timer functions), which used to read it at PowerPC offsets.
 * Needs fn_12_20CE8_SfdHandle declared by the includer. */

typedef int (*SfdTimeSourceFn)(fn_12_20CE8_SfdHandle *handle, int *value, int *scale);

typedef int (*SfdUserIsSkipFn)(fn_12_20CE8_SfdHandle *handle, int picture_type, int value, int scale);

typedef struct SfdTimerSkipState {
    SfdUserIsSkipFn callback;
    int fields_04[7];
    unsigned short field_20;
    unsigned short field_22;
} SfdTimerSkipState;

typedef struct SfdTimerTimeUnit {
    int active;
    int fields_04[7];
    unsigned int field_20;
    int value;
    int scale;
} SfdTimerTimeUnit;

typedef struct SfdTimerStreamTimeUnit {
    int active;
    int field_04;
    int file_size;
    int total_time_value;
    int total_time_scale;
    int byte_rate;
    int seek_position;
    int field_1C;
    unsigned short field_20;
    unsigned short field_22;
    int value;
    int scale;
} SfdTimerStreamTimeUnit;

typedef struct SfdTimerSampleHistory {
    int fields_00[3];
    int samples[32];
} SfdTimerSampleHistory;

typedef struct SfdTimerSampleWindow {
    int enabled;
    int fields_04[3];
    int samples[32];
} SfdTimerSampleWindow;

typedef void *SfdCallbackObject;

typedef int (*SfdExternalClockFn)(SfdCallbackObject object, int *value, int *scale);

typedef struct SfdTimerTestTime {
    long long value;
    long long scale;
} SfdTimerTestTime;

typedef struct SfdTimerTestWork {
    int test_enabled;
    int paused;
    int reset_history;
    int adjust_enabled;
    int average_count;
    int average_index;
    int errors[60];
    SfdTimerTestTime input_time;
    SfdTimerTestTime sample_time;
    SfdTimerTestTime output_time;
    SfdTimerTestTime tolerance;
    SfdTimerTestTime excess_error;
    SfdTimerTestTime adjustment_start;
    SfdTimerTestTime adjustment_offset;
    long long previous_sample;
    long long adjusted_time;
    long long maximum_time;
    int adjustment_count;
    int positive_adjustments;
    int negative_adjustments;
    int history_resets;
    int excess_resets;
    int average;
    int adjusted_average;
    int front_max;
    int front_min;
    int rear_max;
    int rear_min;
    int field_0x1BC;
} SfdTimerTestWork;

typedef struct SfdPtsManager {
    void *field_00;
    int field_04;
    int field_08;
} SfdPtsManager;

typedef struct fn_12_20CE8_SfdTimerState {
    SfdTimeSourceFn time_sources[6];
    SfdTimerSkipState skip_state;
    SfdTimerTimeUnit field_003C;
    SfdTimerTimeUnit field_0068;
    SfdTimerStreamTimeUnit stream_time;
    SfdTimerTimeUnit field_00C0;
    SfdTimerTimeUnit video_start_time;
    SfdTimerTimeUnit elapsed_time;
    int start_time_value;
    int start_time_scale;
    int field_014C;
    long long field_0150;
    long long audio_start_pts;
    SfdTimerSampleHistory sample_history;
    SfdTimerSampleWindow sample_window;
    int video_end_time_value;
    int video_end_time_scale;
    int field_0284;
    int field_0288;
    int current_time_value;
    int current_time_scale;
    int interval_time_last;
    int interval_time_estimate;
    int interval_time_max;
    int interval_time_min;
    int field_02A4;
    int video_clock_sample;
    int speed;
    int field_02B0;
    int field_02B4;
    int field_02B8;
    int frame_time_repeat_count;
    float previous_frame_time;
    int previous_frame_ready;
    float last_frame_time;
    volatile int field_02CC; // fzgx-allow: S2 SDK state shared with the decoder/interrupt context
    int previous_clock_sample;
    SfdExternalClockFn external_clock_callback;
    int previous_external_sample;
    int current_clock_sample;
    int clock_sample_scale;
    int external_clock_wrap;
    SfdCallbackObject external_clock_object;
    int field_02EC;
    SfdTimerTestWork test_work;
    unsigned char unknown_04B0[0x100];
    SfdPtsManager video_pts;
    unsigned char unknown_05BC[0x24];
} fn_12_20CE8_SfdTimerState;

#if FZGX_RETAIL_LAYOUT
CHECK_OFFSET(fn_12_20CE8_SfdTimerState, field_00C0, 0xC0);
CHECK_OFFSET(fn_12_20CE8_SfdTimerState, video_start_time, 0xEC);
CHECK_OFFSET(fn_12_20CE8_SfdTimerState, elapsed_time, 0x118);
CHECK_SIZE(SfdTimerTimeUnit, 0x2C);
#endif

#endif
