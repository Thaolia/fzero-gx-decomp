#include "types.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfd_adxt.h"
typedef struct SfdTestWork SfdTestWork;

typedef struct SfdTestTime {
    union {
        unsigned char padding_extent[16];
        struct {
            long long value;
        } view_value;
        struct {
            unsigned char padding_scale[8];
            long long scale;
        } view_scale;
    } fields;
} SfdTestTime;

typedef struct fn_12_206B8_SfdHandle fn_12_206B8_SfdHandle;

typedef struct fn_12_20CE8_SfdHandle fn_12_20CE8_SfdHandle;

#include "adx/adxt.h"

#include "sofdec/sfd_timer_state.h"

struct fn_12_206B8_SfdHandle {
    unsigned char unknown_0000[0xCC0];
    fn_12_20CE8_SfdTimerState timer_state;
};

typedef struct fn_12_2105C_MovieModule_u1 fn_12_2105C_MovieModule_u1;

struct fn_12_2105C_MovieModule_u1 {
    u8 pad0000[0xcc0];
    fn_12_20CE8_SfdTimerState timer;
    u8 pad_timer_end[0x1b78 - 0xcc0 - sizeof(fn_12_20CE8_SfdTimerState)];
    int field1b78;
    int field1b7c;
    int field1b80;
};

typedef struct fn_12_202FC_SfdHandle fn_12_202FC_SfdHandle;

struct fn_12_202FC_SfdHandle {
    unsigned char unknown_0000[0xCC0];
    fn_12_20CE8_SfdTimerState timer_state;
};

typedef struct MovieModule_u3 {
    u8 pad_0[0x48];
    s32 unk_48;
    u8 pad_4C[0xcc0 - 0x4C];
    fn_12_20CE8_SfdTimerState timer;
} MovieModule_u3;

typedef struct Pair64 {
    s64 a;
    s64 b;
} Pair64;

struct fn_12_20CE8_SfdHandle {
    unsigned char unknown_0000[0xCC0];
    fn_12_20CE8_SfdTimerState timer_state;
};

#include "sofdec/sflib.h"
extern void SFTST_Create(SfdTestWork *work);
extern void fn_12_309D0(SfdTestWork *work, const SfdTestTime *value);
extern void fn_12_309E4(SfdTestWork *work, const SfdTestTime *value);
extern void fn_12_309F8(SfdTestWork *work, const SfdTestTime *value);
extern void fn_12_30A0C(SfdTestWork *work, const SfdTestTime *value);
extern void fn_12_30930(SfdTestWork *work, const SfdTestTime *elapsed);
extern void ADXT_InsertHdrSfa(ADXTHandle *decoder, int channels, int sample_rate, int sample_count);
extern void ADXT_SetTimeOfst(ADXTHandle *arg0, s32 arg1);
extern void fn_12_20A7C(SfdMovie *arg0, u8 *arg1, s32 arg2, s32 *arg3);
extern s32 fn_12_24A88(void *object, s32 error);
void SFTIM_GetTimeOneFrmVideo(fn_12_202FC_SfdHandle *handle, int *value, int *scale);
extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern void ADXT_Pause(ADXTHandle *handle, s32 paused);
extern s32 fn_8004C658(ADXTHandle *arg0);
extern s32 fn_8004C0B4(ADXTHandle *arg0);
extern s32 fn_8004BA40(ADXTHandle *handle, s32 samples);
extern void fn_12_309B8(void *, int);
extern void ADXT_Stop(ADXTHandle *handle);
extern u32 fn_12_2B348(void);
extern SfdLibraryWork lbl_12_bss_7C64;
extern void fn_8004CAC8(ADXTHandle *arg0);
extern s32 fn_12_2E44C(MovieModule_u3 *, s32 *, s32 *);
extern u32 lbl_12_bss_6988;
extern s64 fn_12_335B8(void);
extern u64 fn_12_335A4(void);
extern void fn_12_2FE60(void *, Pair64 *, Pair64 *, Pair64 *);
extern void fn_8004C164(ADXTHandle *handle, s32 *count, s32 *scale);
extern u32 fn_12_2D73C(u8 *base, int index);
extern void fn_12_33604(s32 movie_id);
extern void fn_12_309C0(void* self, s32 value);
extern void fn_12_30A20(u32 *dst, u32 value);
extern void fn_12_20F4C(SfdMovie *module, void *unused, int frames, int *result);
extern int fn_12_206B8(fn_12_206B8_SfdHandle *handle, SfdAdxtWork *work);
extern void fn_8004BE90(ADXTHandle *arg0, u32 arg1);
extern void fn_8004ED18(void *, int);
extern ADXTHandle *fn_8004CD70(s32 arg0, void *arg1, s32 arg2);
extern void *fn_80058498(void *buffer, u32 size, u32 extra_size);
extern void fn_8004C794(ADXTHandle *handle, SJ *input);
extern s32 fn_12_205BC(MovieModule_u3 *arg0, s32 *arg1, s32 *arg2);
extern void fn_12_2E41C(void *, void (*)(void), int);
extern void fn_12_2D7DC(u8 *base, int index, sptr value);
extern void fn_12_215CC(SfdMovie *movie, s32 channel, s32 pan);
extern s16 fn_12_215A4(SfdMovie *movie, s32 channel);
extern void fn_12_2157C(SfdMovie *movie, s32 volume);
extern void fn_12_21554(SfdMovie *movie);
extern void fn_12_214B0(SfdMovie *movie, int value);
extern int fn_12_23F34(void *module);
extern void fn_12_20B90(fn_12_20CE8_SfdHandle *handle, const unsigned char *data, int size, int *consumed);
extern s32 memcmp(uptr arg0, uptr arg1, u32 arg2);
extern u8 lbl_12_rodata_A50[20];
extern s32 ADXT_IsHeader(uptr arg0, s32 arg1, s32 *arg2);
extern s32 ADXT_IsEndcode(uptr arg0, u32 arg1, u32 *arg2);
extern void fn_12_20CE8(fn_12_20CE8_SfdHandle *handle, const unsigned char *data, int size, int *consumed);
extern void fn_12_2E9E4(fn_12_20CE8_SfdTimerState *state, u32 value1, u32 value2);
int fn_12_2E9F0(fn_12_20CE8_SfdTimerState *state, int sample_rate, int *using_time_unit);
extern int fn_12_2EA6C(fn_12_20CE8_SfdTimerState *state, int value);
extern s32 ADXT_InsertSilence(ADXTHandle *handle, s32 channels, s32 samples);
extern void *fn_12_57F0(void *dst, const void *src, u32 size);
extern uptr fn_800589BC(const SJCK *arg0, u32 arg1, SJCK *arg2, SJCK *arg3);
extern int fn_12_21D30(fn_12_2105C_MovieModule_u1 *, int);
extern int fn_12_22390(u8 *module, int index, SfdRingChunks *out);
extern int fn_12_22008(SfdMovie *handle, int buffer_index, int amount);
extern int fn_12_21D50(fn_12_2105C_MovieModule_u1 *, int);
extern void fn_12_21D60(fn_12_2105C_MovieModule_u1 *, int, int);
extern int lbl_12_bss_698C;
extern void fn_12_309B0(void *, int);
extern void fn_12_21D40(void *base, int index, int value);
extern int fn_12_23078(fn_12_2105C_MovieModule_u1 *, int, int);
extern s32 fn_8004BD9C(ADXTHandle *arg0);
extern s32 fn_8004C10C(ADXTHandle *arg0);
extern s32 fn_8004C05C(ADXTHandle *arg0);
extern void fn_8004BE98(ADXTHandle *arg0, s32 arg1);
extern int fn_12_2105C(fn_12_2105C_MovieModule_u1 *m);
extern void fn_80047834(void);
extern void ADXT_Finish(void);
extern void fn_800411F4(void);
extern u32 fn_8004784C(void);
extern void fn_12_33428(u32 *dst, u32 value, u32 count);
extern const f32 lbl_12_rodata_A68;
extern const f32 lbl_12_rodata_A64;
extern const f32 lbl_12_rodata_A6C;
extern f64 fn_80088558(f64 x);
extern void fn_8004BBC8(ADXTHandle *handle, s32 left, s32 right);
extern s32 fn_8004BED0(ADXTHandle *arg0);
extern void fn_8004BF0C(ADXTHandle *arg0, s32 arg1);
extern s16 fn_8004BF68(ADXTHandle *arg0, s32 arg1);
extern void ADXT_SetOutPan(ADXTHandle *handle, s32 channel, s32 pan);
extern u32 lbl_12_rodata_A78;
extern s32 strncmp(const char *s1, const char *s2, size_t n);

static inline SfdAdxtWork *sfadxt_GetWork(fn_12_20CE8_SfdHandle *handle) {
    return SFD_MOVIE_ADXT_WORK(handle);
}
#include "fzgx_layout.h"

/* fzgx:begin fn_12_2018C */
/* --- rel/movie_module/fn_12_2018C.c --- */
/* The module is the movie object (sfd_movie.h): its state is the ADXT work (context of transport 3) and
   its request the seek source, a pointer the retail words at 0x1B74 and 0x2908 cannot hold on the host. */
#if FZGX_RETAIL_LAYOUT
typedef struct MovieState {
    void *object;
    u8 unk_04[0x30];
    s32 active;
    u8 unk_38[4];
    void (*callback)(void *, u8 *, s32, s32 *);
    s32 count;
} MovieState;
#define MOVIE_STATE_OBJECT(state) ((state)->object)
#define MOVIE_STATE_ACTIVE(state) ((state)->active)
#define MOVIE_STATE_CALLBACK(state) ((state)->callback)
#define MOVIE_STATE_CALLBACK_VALUE(function) ((void (*)(void *, u8 *, s32, s32 *))(function))
#define MOVIE_STATE_COUNT(state) ((state)->count)
#else
typedef SfdAdxtWork MovieState;
#define MOVIE_STATE_OBJECT(state) ((state)->decoder)
#define MOVIE_STATE_ACTIVE(state) ((state)->header_inserted)
#define MOVIE_STATE_CALLBACK(state) ((state)->copy)
#define MOVIE_STATE_CALLBACK_VALUE(function) ((SfdAdxtCopyFn)(function))
#define MOVIE_STATE_COUNT(state) ((state)->seek_depth)
#endif

typedef struct MovieRequest {
    s32 ready;
    u8 unk_04[8];
    int arg1;
    int arg2;
    int arg3;
} MovieRequest;

#if FZGX_RETAIL_LAYOUT
typedef struct MovieModule {
    u8 unk_0000[0x1b74];
    MovieState *state;
    u8 unk_1b78[0xd90];
    MovieRequest *request;
} MovieModule;
#define MOVIE_MODULE_STATE(module) ((module)->state)
#define MOVIE_MODULE_REQUEST(module) ((module)->request)
#else
typedef SfdMovie MovieModule;
#define MOVIE_MODULE_STATE(module) SFD_MOVIE_ADXT_WORK(module)
#define MOVIE_MODULE_REQUEST(module) ((MovieRequest *)SFD_MOVIE_SEEK_SOURCE(module))
#endif


s32 fn_12_2018C(MovieModule *module) {
    MovieRequest *request;
    MovieState *state;
    MovieRequest *data;
    void *object;

    request = MOVIE_MODULE_REQUEST(module);
    state = MOVIE_MODULE_STATE(module);
    if (request == 0) {
        data = 0;
    } else if (MOVIE_STATE_COUNT(state) > 0) {
        data = 0;
    } else {
        data = (MovieRequest *)((u8 *)request + 0xcfc);
    }
    if (data == 0) {
        return 0;
    }
    object = MOVIE_STATE_OBJECT(state);
    if (MOVIE_STATE_ACTIVE(state) != 0) {
        return 0;
    }
    if (data->ready == 0) {
        return 0;
    }
    ADXT_InsertHdrSfa( (ADXTHandle *)(void *)(object), data->arg1, data->arg2, data->arg3);
    ADXT_SetTimeOfst( (ADXTHandle *)(void *)(object), 0);
    MOVIE_STATE_ACTIVE(state) = 1;
    MOVIE_STATE_CALLBACK(state) = MOVIE_STATE_CALLBACK_VALUE(fn_12_20A7C);
    return 0;
}
/* fzgx:end fn_12_2018C */

/* fzgx:begin fn_12_2025C */
/* --- rel/movie_module/fn_12_2025C.c --- */

void fn_12_2025C(void *arg0) {
    fn_12_24A88(arg0, 0xff000c03);
}
/* fzgx:end fn_12_2025C */

/* fzgx:begin fn_12_20284 */
void fn_12_20284(void *object) {
    fn_12_24A88(object, 0xFF000C03);
}
/* fzgx:end fn_12_20284 */

/* fzgx:begin fn_12_202AC */
void fn_12_202AC(void *arg0) {
    fn_12_24A88(arg0, 0xFF000C03);
}
/* fzgx:end fn_12_202AC */

/* fzgx:begin fn_12_202D4 */
void fn_12_202D4(void *arg) {
    fn_12_24A88(arg, 0xFF000C03);
}
/* fzgx:end fn_12_202D4 */

/* fzgx:begin fn_12_202FC */
static inline SfdAdxtWork *fn_12_202FC_sfadxt_GetWork(fn_12_202FC_SfdHandle *handle) {
    return SFD_MOVIE_ADXT_WORK(handle);
}

static inline SfdTestWork *fn_12_202FC_sfadxt_GetTestWork(fn_12_202FC_SfdHandle *handle) {
    return (SfdTestWork *)handle->timer_state.unknown_02A0;
}

int fn_12_202FC(fn_12_202FC_SfdHandle *handle, int state) {
    SfdAdxtWork *work = fn_12_202FC_sfadxt_GetWork(handle);
    ADXTHandle *decoder = work->decoder;
    switch (state) {
    case 0: {
        SfdTestWork *test_work = fn_12_202FC_sfadxt_GetTestWork(handle);
        ADXTHandle *decoder0;
        fn_12_202FC_sfadxt_GetWork(handle)->discarded_samples = 0;
        decoder0 = fn_12_202FC_sfadxt_GetWork(handle)->decoder;
        if (fn_12_202FC_sfadxt_GetWork(handle)->paused != 1) {
            ADXT_Pause( decoder0, 0);
            fn_12_309B8(test_work, 0);
        }
        break;
    }
    case 1:
        ADXT_Pause( decoder, 1);
        fn_12_309B8(fn_12_202FC_sfadxt_GetTestWork(handle), 1);
        break;
    case 2: {
        int status = fn_8004C658( decoder);
        int is_active;
        if (status == 0 || status == 1) {
            is_active = 0;
        } else {
            is_active = 1;
        }
        if (is_active) {
            int sample_rate = fn_8004C0B4( decoder);
            int scale;
            int value;
            int samples;
            int requested;
            SfdTestTime elapsed;
            SFTIM_GetTimeOneFrmVideo(handle, &value, &scale);
            samples = UTY_MulDiv(sample_rate, value, scale);
            requested = samples + work->discarded_samples;
            work->discarded_samples =
                requested - fn_8004BA40( decoder, requested);
            elapsed.fields.view_value.value = samples;
            elapsed.fields.view_scale.scale = sample_rate;
            fn_12_30930(fn_12_202FC_sfadxt_GetTestWork(handle), &elapsed);
        }
        break;
    }
    }
    return 0;
}
/* fzgx:end fn_12_202FC */

/* fzgx:begin fn_12_20448 */
int fn_12_20448(SfdMovie *arg0) {
    ADXT_Stop(SFD_MOVIE_ADXT_WORK(arg0)->decoder);
    return 0;
}
/* fzgx:end fn_12_20448 */

/* fzgx:begin fn_12_20474 */
typedef struct fn_12_20474_MovieModule_u1 {
    u8 pad_0000[0x50];
    int field_0050;
    u8 pad_0054[0xcc0 - 0x54];
    fn_12_20CE8_SfdTimerState timer;
} fn_12_20474_MovieModule_u1;

int fn_12_20474(fn_12_20474_MovieModule_u1 *arg0) {
    void *movie_module = arg0->timer.unknown_02A0;
    void *movie;
    SfdAdxtWork *movie_data;

    movie_data = SFD_MOVIE_ADXT_WORK(arg0);
    movie = movie_data->decoder;
    movie_data->paused = 0;
    if (arg0->field_0050 != 1) {
        ADXT_Pause( (ADXTHandle *)(movie), 0);
        fn_12_309B8( (void *)(SfdTestWork *)(movie_module), 0);
    }
    return 0;
}
/* fzgx:end fn_12_20474 */

/* fzgx:begin fn_12_204D4 */
int fn_12_204D4(void) {
    return 0;
}
/* fzgx:end fn_12_204D4 */

/* fzgx:begin fn_12_204DC */
int fn_12_204DC(SfdMovie *arg0) {
    SfdAdxtWork *movie_data;
    void *movie;
    SJ *movie_controller;
    int result;

    movie_data = SFD_MOVIE_ADXT_WORK(arg0);
    movie = movie_data->decoder;
    movie_controller = movie_data->stream_joint;
    if (movie == 0) {
        return 0;
    }

    *(SfdAdxtParameters *)lbl_12_bss_6990 = movie_data->para;

    result = fn_12_2B348();
    if (result != 1) {
        fn_8004CAC8( (ADXTHandle *)(void *)(movie));
        result = 0;
    } else {
        ADXT_Stop(SFD_MOVIE_ADXT_WORK(arg0)->decoder);
        lbl_12_bss_7C64.retained_adxt = movie;
        result = 0;
    }

    movie_controller->interface->destroy(movie_controller);
    return result;
}
/* fzgx:end fn_12_204DC */

/* fzgx:begin fn_12_205BC */
s32 fn_12_205BC(MovieModule_u3 *arg0, s32 *arg1, s32 *arg2) {
    Pair64 out;
    Pair64 scale;
    Pair64 in;
    s32 y;
    s32 x;
    s32 ra;
    s32 rb;
    SfdAdxtWork *md;
    void *movie;
    void *obj;

    obj = arg0->timer.unknown_02A0;
    md = SFD_MOVIE_ADXT_WORK(arg0);
    movie = md->decoder;

    if (fn_12_2E44C(arg0, arg1, arg2) == 0) {
        return 0;
    }
    if (arg0->unk_48 == 4) {
        lbl_12_bss_6988 = fn_8004C658( (ADXTHandle *)(movie));
        fn_8004C164( (ADXTHandle *)(void *)(movie), &x, &y);
        in.a = x;
        in.b = y;
        scale.a = fn_12_335B8();
        scale.b = ((s64)fn_12_335A4());
        fn_12_2FE60(obj, &in, &scale, &out);
        ra = (s32)out.a;
        rb = (s32)out.b;
        if (md->maximum_time_value < ra) {
            md->maximum_time_value = ra;
            md->maximum_time_scale = rb;
        }
    }
    *arg1 = md->maximum_time_value;
    *arg2 = md->maximum_time_scale;
    return 0;
}
/* fzgx:end fn_12_205BC */

/* fzgx:begin fn_12_206B8 */
static inline SfdTestWork *sfadxt_GetTestWork(fn_12_206B8_SfdHandle *handle) {
    return (SfdTestWork *)handle->timer_state.unknown_02A0;
}

int fn_12_206B8(fn_12_206B8_SfdHandle *handle, SfdAdxtWork *work) {
    SfdTestWork *test_work;
    SfdTestTime tolerance;
    SfdTestTime excess_error;
    SfdTestTime adjustment_start;
    SfdTestTime adjustment_offset;
    if (((SfdAdxtParameters *)lbl_12_bss_6990)->stream_buffer == 0 ||
        ((SfdAdxtParameters *)lbl_12_bss_6990)->decoder_buffer == 0) {
        return fn_12_24A88(handle, 0xFF000C06);
    }
    work->para = *(SfdAdxtParameters *)lbl_12_bss_6990;
    work->decoder = 0;
    work->stream_joint = 0;
    work->maximum_time_value = -1;
    work->maximum_time_scale = 1;
    work->paused = 0;
    work->discarded_samples = 0;
    work->header_inserted = 0;
    work->sample_offset = 0;
    work->copy = (SfdAdxtCopyFn)fn_12_20F4C;
    work->seek_depth = 0;
    work->server_frequency = -1;
    work->copied_bytes = 0;
    test_work = sfadxt_GetTestWork(handle);
    tolerance.fields.view_value.value = ((s32)fn_12_2D73C((u8 *)handle, 0x3F));
    tolerance.fields.view_scale.scale = 1000000;
    excess_error.fields.view_value.value = ((s32)fn_12_2D73C((u8 *)handle, 0x40));
    excess_error.fields.view_scale.scale = 1000000;
    adjustment_start.fields.view_value.value = ((s32)fn_12_2D73C((u8 *)handle, 0x41));
    adjustment_start.fields.view_scale.scale = 1000000;
    adjustment_offset.fields.view_value.value = ((s32)fn_12_2D73C((u8 *)handle, 0x42));
    adjustment_offset.fields.view_scale.scale = 1000000;
    SFTST_Create(test_work);
    fn_12_30A20((u32 *)test_work, ((s32)fn_12_2D73C((u8 *)handle, 0x48)));
    fn_12_30A0C(test_work, &tolerance);
    fn_12_309F8(test_work, &excess_error);
    fn_12_309E4(test_work, &adjustment_start);
    fn_12_309D0(test_work, &adjustment_offset);
    fn_12_309C0(test_work, ((s32)fn_12_2D73C((u8 *)handle, 0x3E)));
    fn_12_33604(((s32)fn_12_2D73C((u8 *)handle, 0x3D)));
    return 0;
}
/* fzgx:end fn_12_206B8 */

/* fzgx:begin fn_12_208C4 */
typedef ADXTHandle fn_12_208C4_Movie;

typedef struct fn_12_208C4_MovieModule {
    u8 pad_0000[0x50];
    int field_0050;
    u8 pad_0054[0xcc0 - 0x54];
    fn_12_20CE8_SfdTimerState timer;
} fn_12_208C4_MovieModule;

#pragma opt_propagation off

int fn_12_208C4(fn_12_208C4_MovieModule *arg0) {
    void **fzgx_value;
    struct { fn_12_208C4_Movie *value; } movie;
    struct { SfdAdxtWork *value; } movie_data;
    void *movie_handle;
    int result;

    if (((s32)fn_12_2D73C((u8 *)arg0, 6)) == 0) {
        return 0;
    }
    movie_data.value = &SFD_MOVIE_ADXT_WORK_STORE(arg0);
    SFD_TRANSPORT_CONTEXT(arg0, 3) = movie_data.value;
    result = fn_12_206B8((fn_12_206B8_SfdHandle *)arg0, movie_data.value);
    if (result != 0) {
        return result;
    }
    if ((int)fn_12_2B348() != 1) {
        movie.value = (fn_12_208C4_Movie *)fn_8004CD70(movie_data.value->para.maximum_channels,
                                     movie_data.value->para.decoder_buffer,
                                     movie_data.value->para.decoder_buffer_size);
    } else {
        movie.value = (fn_12_208C4_Movie *)lbl_12_bss_7C64.retained_adxt;
    }
    if (movie.value == 0) {
        movie.value = 0;
    } else {
        fn_8004BE90((ADXTHandle *)movie.value, 0);
        fn_8004ED18(movie.value, 1);
    }
    if (movie.value == 0) {
        return fn_12_24A88(arg0, 0xff000c04);
    }
    movie_handle = fn_80058498(movie_data.value->para.stream_buffer,
                               movie_data.value->para.stream_buffer_size,
                               movie_data.value->para.stream_buffer_extra_size);
    if (movie_handle == 0) {
        return fn_12_24A88(arg0, 0xff000c05);
    }
    movie_data.value->decoder = movie.value;
    movie_data.value->stream_joint = movie_handle;
    SFD_MOVIE_SET_ADXT_OPS(arg0);
    fzgx_value = &SFD_MOVIE_ADXT_TABLE(arg0)->rna;
    *fzgx_value = (void *)movie.value->rna;
    SFD_MOVIE_ADXT_TABLE(arg0)->op_04 = (void *)fn_12_215CC;
    SFD_MOVIE_ADXT_TABLE(arg0)->op_08 = (void *)fn_12_215A4;
    SFD_MOVIE_ADXT_TABLE(arg0)->op_0c = (void *)fn_12_2157C;
    SFD_MOVIE_ADXT_TABLE(arg0)->op_10 = (void *)fn_12_21554;
    SFD_MOVIE_ADXT_TABLE(arg0)->op_14 = (void *)fn_12_214B0;
    fn_8004C794((ADXTHandle *)movie.value, movie_handle);
    movie_data.value = SFD_MOVIE_ADXT_WORK(arg0);
    movie_handle = movie_data.value->decoder;
    movie_data.value->paused = 1;
    ADXT_Pause(movie_handle, 1);
    fn_12_309B8(arg0->timer.unknown_02A0, 1);
    fn_12_2E41C(arg0, (void (*)(void))fn_12_205BC, 2);
    fn_12_2D7DC((u8 *)arg0, 15, 2);
    return 0;
}
#pragma opt_propagation reset
/* fzgx:end fn_12_208C4 */

/* fzgx:begin fn_12_20A7C */
typedef struct MovieData_u1 {
    u8 pad_0000[0xcfc];
    void *field_0cfc;
} MovieData_u1;

void fn_12_20A7C(SfdMovie *arg0, u8 *arg1, s32 arg2, s32 *arg3) {
    SfdAdxtWork *movie;
    s32 i;
    u8 *buf;
    s32 count;
    SfdAdxtWork *m;
    MovieData_u1 *data;
    void *entry;
    s32 result;

    *arg3 = 0;
    movie = SFD_MOVIE_ADXT_WORK(arg0);
    if (fn_12_23F34(arg0) >= 0x6c) {
        movie->copy = (SfdAdxtCopyFn)fn_12_20B90;
        return;
    } else {
        buf = arg1;
        i = 0;
        while (i < arg2 - 0x12) {
            if (memcmp((uptr)buf, (uptr)lbl_12_rodata_A50, 0x12) != 0) {
                movie->copy = (SfdAdxtCopyFn)fn_12_20B90;
                break;
            }
            buf += 0x12;
            i += 0x12;
        }
        *arg3 = i;
    }

    data = SFD_MOVIE_SEEK_SOURCE(arg0);
    m = SFD_MOVIE_ADXT_WORK(arg0);
    if (data == 0) {
        entry = 0;
    } else if (m->seek_depth > 0) {
        entry = 0;
    } else {
        entry = (u8 *)&data->field_0cfc;
    }
    if (entry == 0) {
        result = -1;
    } else {
        count = *(s32 *)((u8 *)entry + 0xc);
        result = 0;
    }
    if (result == 0) {
        movie->sample_offset = movie->sample_offset
            + (i / (count * 0x12)) * 0x20;
    }
}
/* fzgx:end fn_12_20A7C */

/* fzgx:begin fn_12_20B90 */
/* sfadxt_ExcludeHdr, from the CC0 MK Deception decomp (sfd_adxt.c) */
/* GX's player handle predates MK Deception's layout; only the members used here are placed. */
static inline int sfadxt_SearchFrmTop(fn_12_20CE8_SfdHandle *handle, const unsigned char *data, int size) {
    const unsigned char *offset;
    const unsigned char *position;
    const unsigned char *end;
    const unsigned char *latest_offset;
    unsigned long latest_end_address;
    int found_end;
    const unsigned char *limit;
    found_end = 0;
    offset = data;
    latest_end_address = 0;
    end = data + size;
    latest_offset = 0;
    limit = data + 0x24;
    while (offset < limit) {
        position = offset;
        found_end = 0;
        while (position < end) {
            if ((signed char)*position < 0) {
                u32 end_size;
                found_end = 1;
                if (ADXT_IsEndcode((uptr)position, 0x12, &end_size) != 0 &&
                    latest_end_address < (uptr)position) {
                    latest_end_address = (uptr)position;
                    latest_offset = offset;
                }
                break;
            }
            position += 0x12;
        }
        if (found_end == 0) {
            break;
        }
        offset += 2;
    }
    if (found_end != 0) {
        if (latest_offset == 0) {
            fn_12_24A88(handle, 0xFF000C0A);
            offset = data;
        } else {
            offset = latest_offset;
        }
    }
    return (s32)(offset - data);
}

#pragma use_lmw_stmw on

void fn_12_20B90(fn_12_20CE8_SfdHandle *handle, const unsigned char *data, int size, int *consumed) {
    SfdAdxtWork *work;
    int excluded;
    s32 header_size;
    *consumed = 0;
    work = sfadxt_GetWork(handle);
    if (size < 0x120) {
        return;
    }
    if (ADXT_IsHeader((uptr)data, size, &header_size) != 0) {
        excluded = header_size;
    } else if (fn_12_23F34(handle) >= 108) {
        excluded = 0;
    } else {
        excluded = sfadxt_SearchFrmTop(handle, data, size);
    }
    work->copy = (SfdAdxtCopyFn)fn_12_20CE8;
    *consumed = excluded;
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_20B90 */

/* fzgx:begin fn_12_20CE8 */
/* sfadxt_AdjustSync, from the CC0 MK Deception decomp (sfd_adxt.c) */
/* GX's player handle predates MK Deception's layout; only the members used here are placed. */
typedef struct SfdAdxtSeekInfo {
    int ready;
    int byte_rate;
    int field_08;
    int channels;
    int sample_rate;
    int sample_count;
} SfdAdxtSeekInfo;

static inline SfdAdxtSeekInfo *sfadxt_GetSeekInfo(fn_12_20CE8_SfdHandle *handle, SfdAdxtWork *work) {
    if (SFD_MOVIE_SEEK_SOURCE(handle) == 0) {
        return 0;
    }
    if (work->seek_depth > 0) {
        return 0;
    }
    return (SfdAdxtSeekInfo *)((unsigned char *)SFD_MOVIE_SEEK_SOURCE(handle) + 0xCFC);
}

static inline int sfadxt_GetAudioInf(fn_12_20CE8_SfdHandle *handle, int *channels, int *sample_rate) {
    SfdAdxtSeekInfo *seek = sfadxt_GetSeekInfo(handle, sfadxt_GetWork(handle));
    if (seek == 0) {
        return -1;
    }
    *channels = seek->channels;
    *sample_rate = seek->sample_rate;
    return 0;
}

static inline int sfadxt_SearchEndcode(const unsigned char *data, int limit, int *found_end) {
    const unsigned char *position;
    int scanned;
    u32 end_size;
    position = data;
    *found_end = 0;
    for (scanned = 0; scanned < limit; scanned += 0x12) {
        if (ADXT_IsEndcode((uptr)position, 0x12, &end_size) != 0) {
            *found_end = 1;
            break;
        }
        position += 0x12;
    }
    return scanned;
}

#pragma use_lmw_stmw on

void fn_12_20CE8(fn_12_20CE8_SfdHandle *handle, const unsigned char *data, int size, int *consumed) {
    int block_size;
    int bytes_per_frame;
    int excluded;
    int bytes_remaining;
    int channels;
    int found_end;
    fn_12_20CE8_SfdTimerState *timer;
    int video_start;
    int audio_start;
    int sample_rate;
    int scan_bytes;
    int available;
    u32 end_size;
    int using_time_unit;
    int difference;
    SfdAdxtWork *work;
    int inserted;
    int samples_remaining;
    *consumed = 0;
    timer = &handle->timer_state;
    work = sfadxt_GetWork(handle);
    if (sfadxt_GetAudioInf(handle, &channels, &sample_rate) != 0) {
        work->copy = (SfdAdxtCopyFn)fn_12_20F4C;
        return;
    }
    audio_start = ((unsigned int)fn_12_2EA6C(timer, sample_rate));
    if (audio_start < 0) {
        return;
    }
    if (((s32)fn_12_2D73C((u8 *)handle, 5)) == 0) {
        fn_12_2E9E4(timer, audio_start, sample_rate);
        work->copy = (SfdAdxtCopyFn)fn_12_20F4C;
        return;
    }
    video_start = fn_12_2E9F0(timer, sample_rate, &using_time_unit);
    if (video_start < 0) {
        return;
    }
    fn_12_2E9E4(timer, video_start, sample_rate);
    excluded = 0;
    difference = (video_start - audio_start) - work->sample_offset;
    if (difference >= 0) {
        found_end = 0;
        bytes_remaining = difference / 0x20 * channels * 0x12;
        if (bytes_remaining > 0) {
            bytes_per_frame = channels * 0x12;
            block_size = bytes_remaining;
            available = size / bytes_per_frame * channels * 0x12;
            if (available < bytes_remaining) {
                block_size = available;
            }
            scan_bytes = sfadxt_SearchEndcode(data, block_size, &found_end);
            work->sample_offset = work->sample_offset + scan_bytes / bytes_per_frame * 0x20;
            excluded = scan_bytes;
            bytes_remaining -= block_size;
        }
        if (bytes_remaining <= 0 && using_time_unit != 0) {
            work->copy = (SfdAdxtCopyFn)fn_12_20F4C;
            found_end = ADXT_IsEndcode((uptr)data, size, &end_size);
        }
        if (found_end != 0) {
            fn_12_2D7DC((u8 *)handle, 6, 0);
        }
    } else {
        if (using_time_unit != 0) {
            samples_remaining = (-difference) / 0x20 * 0x20;
            if (samples_remaining > 0) {
                inserted =
                    ADXT_InsertSilence(sfadxt_GetWork(handle)->decoder, channels, samples_remaining);
                samples_remaining -= inserted;
                work->sample_offset -= inserted;
            }
            if (samples_remaining <= 0) {
                work->copy = (SfdAdxtCopyFn)fn_12_20F4C;
            }
        }
    }
    *consumed = excluded;
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_20CE8 */

/* fzgx:begin fn_12_20F4C */
void fn_12_20F4C(SfdMovie *module, void *unused, int frames, int *result) {
#if FZGX_RETAIL_LAYOUT
    int local8;
#else
    SJCK local8; /* the callee stores a whole chunk */
#endif
    union {
        f64 align;
        struct { void *ptr; s32 duration; } chunk;
    } local10;
    int frame_count = frames;
    SfdAdxtWork *state = SFD_MOVIE_ADXT_WORK(module);
    SJ *movie = state->stream_joint;
    int duration;
    void *value;

    movie->interface->get_chunk(movie, 0, state->para.stream_buffer_size, (SJCK *)&local10);
    value = local10.chunk.ptr;
    duration = local10.chunk.duration;
    if (frame_count < duration) {
        duration = frame_count;
    }
    frame_count = 0x19000;
    if (duration < frame_count) {
        frame_count = duration;
    }

    fn_12_57F0(value, unused, frame_count);
    if (frame_count == 0) {
        movie->interface->unget_chunk(movie, 0, (SJCK *)&local10);
    } else {
        fn_800589BC((SJCK *)&local10, frame_count, (SJCK *)&local10, (SJCK *)&local8);
        movie->interface->put_chunk(movie, 1, (SJCK *)&local10);
        movie->interface->unget_chunk(movie, 0, (SJCK *)&local8);
    }
    state->copied_bytes += frame_count;
    *result = frame_count;
}
/* fzgx:end fn_12_20F4C */

/* fzgx:begin fn_12_2105C */
typedef struct fn_12_2105C_MovieInfo {
    int field0;
    int field4;
    int field8;
    int fieldC;
    int field10;
    int field14;
} fn_12_2105C_MovieInfo;

static inline int fn_12_2105C_step1(fn_12_2105C_MovieModule_u1 *m, int *out) {
    SfdAdxtWork *s = SFD_MOVIE_ADXT_WORK(m);
    SfdRingChunks pair;
    int loc8;
    int r;
    const unsigned char *src;
    int a;
    int b;

    *out = 0;
    r = fn_12_22390( (u8 *)(fn_12_2105C_MovieModule_u1 *)(m), m->field1b7c, &pair);
    src = pair.data0;
    b = pair.len0;
    if (r != 0) {
        return r;
    }
    *out = b;
    s->copy(m, src, b, &loc8);
    r = fn_12_22008( (SfdMovie *)(fn_12_2105C_MovieModule_u1 *)(m), m->field1b7c, loc8);
    a = 0;
    if (r != 0) {
        a = r;
    }
    if (a != 0) {
        return a;
    }
    return a;
}

static inline int fn_12_2105C_isThree(fn_12_2105C_MovieModule_u1 *m) {
    return fn_8004C658(SFD_MOVIE_ADXT_WORK(m)->decoder) == 3;
}

static inline void fn_12_2105C_step2(fn_12_2105C_MovieModule_u1 *m) {
    int b;
    int a;

    a = m->field1b80;
    b = m->field1b7c;
    if (fn_12_21D50(m, a) != 1 && fn_12_21D50(m, b) == 1) {
        int three = fn_12_2105C_isThree(m);
        if (three) {
            fn_12_21D60(m, a, 1);
        }
    }
}

static inline void fn_12_2105C_step3(fn_12_2105C_MovieModule_u1 *m, int flag) {
    SfdAdxtWork *s = SFD_MOVIE_ADXT_WORK(m);
    void *movie = s->decoder;
    int st;
    int err;
    void *obj = ((SfdTimerHandle *)m)->timer.unknown_02A0;

    st = fn_8004C658( (ADXTHandle *)(void *)(movie));
    err = fn_8004BD9C( (ADXTHandle *)(void *)(movie));
    (void) err;  /* fzgx: keeps the web at its definition */
    if (err != 0) {
        lbl_12_bss_698C = err;
    }
    if (((s32)fn_12_2D73C((u8 *)m, 0x1a)) == 0) {
        err = 0;
    }
    switch (err) {
    case -1:
        fn_12_24A88(m, 0xFF000C08);
        break;
    case -2:
        fn_12_24A88(m, 0xFF000C09);
        break;
    case 0:
        break;
    default:
        fn_12_24A88(m, 0xFF000C07);
        break;
    }
    if (st == 4 || st == 5) {
        fn_12_309B0(obj, 0);
    }
    if (st == 5 || err != 0) {
        fn_12_21D40( (void *)(fn_12_2105C_MovieModule_u1 *)(m), m->field1b80, 1);
    }
    if (fn_12_21D30(m, m->field1b7c) == 1 && flag == 0 && s->copied_bytes == 0) {
        fn_12_21D40( (void *)(fn_12_2105C_MovieModule_u1 *)(m), m->field1b80, 1);
    }
}

static inline fn_12_2105C_MovieInfo *fn_12_2105C_getInfo(fn_12_2105C_MovieModule_u1 *m, SfdAdxtWork *s) {
    if (SFD_MOVIE_SEEK_SOURCE(m) == 0) {
        return 0;
    }
    if (s->seek_depth > 0) {
        return 0;
    }
    return (fn_12_2105C_MovieInfo *)((u8 *)SFD_MOVIE_SEEK_SOURCE(m) + 0xcfc);
}

static inline int fn_12_2105C_isPlaying(void *movie) {
    int t = fn_8004C658( (ADXTHandle *)(void *)(movie));
    if (t == 0 || t == 1) {
        return 0;
    }
    return 1;
}

static inline void fn_12_2105C_step4(fn_12_2105C_MovieModule_u1 *m) {
    SfdAdxtWork *s = SFD_MOVIE_ADXT_WORK(m);
    fn_12_2105C_MovieInfo *p = fn_12_2105C_getInfo(m, s);

    if (p != 0 && p->field0 == 0) {
        void *movie = s->decoder;
        if (fn_12_2105C_isPlaying(movie)) {
            p->field10 = fn_8004C0B4( (ADXTHandle *)(void *)(movie));
            p->field14 = fn_8004C10C( (ADXTHandle *)(void *)(movie));
            p->fieldC = fn_8004C05C( (ADXTHandle *)(void *)(movie));
            p->field4 = p->field10 * p->fieldC * 9 / 16;
            p->field8 = 1;
            p->field0 = 1;
        }
    }
}

static inline void fn_12_2105C_step5(fn_12_2105C_MovieModule_u1 *m) {
    SfdAdxtWork *s = SFD_MOVIE_ADXT_WORK(m);
    void *movie = s->decoder;
    int v = ((s32)fn_12_2D73C((u8 *)m, 0x1b));

    if (s->server_frequency != v) {
        s->server_frequency = v;
        fn_8004BE98( (ADXTHandle *)(void *)(movie), v);
    }
}

static inline void fn_12_2105C_step6(fn_12_2105C_MovieModule_u1 *m) {
    void *movie = SFD_MOVIE_ADXT_WORK(m)->decoder;

    if (m->timer.window_head == m->timer.window_tail) {
        int h = fn_8004C10C( (ADXTHandle *)(void *)(movie));
        int w = fn_8004C0B4( (ADXTHandle *)(void *)(movie));
        if (h > 0 && w > 0) {
            fn_12_23078(m, h, w);
        }
    }
}

#pragma opt_common_subs off

int fn_12_2105C(m)
fn_12_2105C_MovieModule_u1 *m;

{
    int flag;
    int result;

    if (((s32)fn_12_2D73C((u8 *)m, 6)) == 0) {
        return 0;
    }
    if (fn_12_21D30(m, m->field1b80) == 1) {
        return 0;
    }
    result = fn_12_2105C_step1(m, &flag);
    if (result != 0) {
    }
    fn_12_2105C_step2(m);
    fn_12_2105C_step3(m, flag);
    fn_12_2105C_step4(m);
    fn_12_2105C_step5(m);
    fn_12_2105C_step6(m);
    return result;
}
#pragma opt_common_subs reset
/* fzgx:end fn_12_2105C */

/* fzgx:begin fn_12_213D8 */
void fn_12_213D8(fn_12_2105C_MovieModule_u1 *m) {
    fn_12_2105C(m);
}
/* fzgx:end fn_12_213D8 */

/* fzgx:begin fn_12_213F8 */
int fn_12_213F8(void) {
    fn_80047834();
    ADXT_Finish();
    return 0;
}
/* fzgx:end fn_12_213F8 */

/* fzgx:begin fn_12_21420 */
int fn_12_21420(void) {
    fn_800411F4();
    fn_8004784C();
    fn_12_33428(lbl_12_bss_6990, 0, sizeof(SfdAdxtParameters) / 4);
    return 0;
}
/* fzgx:end fn_12_21420 */

/* fzgx:begin fn_12_2145C */
uptr fn_12_2145C(SfdAdxtParameters *params) {
    ((SfdAdxtParameters *)lbl_12_bss_6990)->stream_buffer_size = params->stream_buffer_size;
    ((SfdAdxtParameters *)lbl_12_bss_6990)->stream_buffer_extra_size = params->stream_buffer_extra_size;
    ((SfdAdxtParameters *)lbl_12_bss_6990)->stream_buffer = (void *)(((uptr)params->stream_buffer + 31) & ~0x1F);
    ((SfdAdxtParameters *)lbl_12_bss_6990)->maximum_channels = params->maximum_channels;
    ((SfdAdxtParameters *)lbl_12_bss_6990)->decoder_work_size = params->decoder_work_size;
    ((SfdAdxtParameters *)lbl_12_bss_6990)->decoder_buffer_size = params->decoder_buffer_size;
    ((SfdAdxtParameters *)lbl_12_bss_6990)->decoder_buffer = (void *)(((uptr)params->decoder_buffer + 31) & ~0x1F);
    return (uptr)params->decoder_buffer;
}
/* fzgx:end fn_12_2145C */

/* fzgx:begin fn_12_214B0 */
void fn_12_214B0(SfdMovie *movie, int value) {
    f32 elapsed;
    f32 scaled;
    int minutes;
    int seconds;

    elapsed = (f32)fn_80088558((f64)value);
    scaled = elapsed - lbl_12_rodata_A68;
    scaled = lbl_12_rodata_A64 * scaled;
    minutes = (int)(lbl_12_rodata_A6C * scaled);
    seconds = (int)scaled - minutes * 100;
    fn_8004BBC8(SFD_MOVIE_ADXT_WORK(movie)->decoder, minutes, seconds);
}
/* fzgx:end fn_12_214B0 */

/* fzgx:begin fn_12_21554 */
void fn_12_21554(SfdMovie *movie) {
    fn_8004BED0(SFD_MOVIE_ADXT_WORK(movie)->decoder);
}
/* fzgx:end fn_12_21554 */

/* fzgx:begin fn_12_2157C */
void fn_12_2157C(SfdMovie *movie, s32 volume) {
    fn_8004BF0C(SFD_MOVIE_ADXT_WORK(movie)->decoder, volume);
}
/* fzgx:end fn_12_2157C */

/* fzgx:begin fn_12_215A4 */
s16 fn_12_215A4(SfdMovie *movie, s32 channel) {
    return fn_8004BF68(SFD_MOVIE_ADXT_WORK(movie)->decoder, channel);
}
/* fzgx:end fn_12_215A4 */

/* fzgx:begin fn_12_215CC */
void fn_12_215CC(SfdMovie *movie, s32 channel, s32 pan) {
    ADXT_SetOutPan(SFD_MOVIE_ADXT_WORK(movie)->decoder, channel, pan);
}
/* fzgx:end fn_12_215CC */

/* fzgx:begin fn_12_215F4 */
struct fn_12_215F4_Arg2 {
    u32 unk_0;
};

u32 fn_12_215F4(uptr arg0, u32 arg1, struct fn_12_215F4_Arg2 *arg2) {
    u32 v0;
    u32 t0;
    arg2->unk_0 = 288;
    if ((s32)arg1 < 288) {
    v0 = 0;
    } else {
    if (*(u8 *)((u8 *)arg0 + 0) != 128) {
    v0 = 0;
    } else {
    if (*(u8 *)((u8 *)arg0 + 1) != 0) {
    v0 = 0;
    } else {
    t0 = ((u32)strncmp( (const char *)((u8 *)arg0 + 282), (const char *)(void *)(&lbl_12_rodata_A78), 6));
    v0 = t0;
    v0 = ((u32)__cntlzw(v0) >> 5);
    }
    }
    }
    return v0;
}
/* fzgx:end fn_12_215F4 */
