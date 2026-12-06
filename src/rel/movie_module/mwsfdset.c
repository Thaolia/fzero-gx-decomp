#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its private rodata copies; the whole file reaches the module objects declared below */
#define MWSFDSET_C_PROLOGUE
#include "sofdec/mws_player.h"

typedef struct Fn12_3A600_Result {
    u8 _pad0[0x04];
    s32 start;
    u8 _pad8[0x08];
    s32 end;
    u8 _pad14[0x2c];
} Fn12_3A600_Result;

#ifndef FZGX_TYPEDEF_Fn12_39A68_Result
#define FZGX_TYPEDEF_Fn12_39A68_Result
typedef struct Fn12_39A68_Result {
    u8 _pad0[4];
    s32 f04;
    u8 _pad8[8];
    s32 f10;
    u8 _pad14[8];
    s32 f1c;
    u8 _pad20[0x20];
} Fn12_39A68_Result;
#endif

typedef struct Fn12_39DA0_Result {
    u8 _pad[0x10];
    u32 value;
    u8 _tail[0x2c];
} Fn12_39DA0_Result;



typedef struct Fn12_3A400_Result {
    u8 _pad0[0x28];
    s32 value;
    u8 _pad2c[0x14];  /* fn_12_2D664 stores a 64-byte MovieData */
} Fn12_3A400_Result;

typedef struct Fn12_3A4CC_Result {
    u8 _pad0[0x24];
    s32 value;
    u8 _pad28[0x20];
} Fn12_3A4CC_Result;

extern void MWSFSVM_Error(const char *format, ...);
extern s32 fn_12_2D58C(void *data, void *result);
extern u32 fn_12_33874(uptr arg0);
extern char lbl_12_rodata_2CC4[45];
extern char lbl_12_rodata_28B0[46];
extern char lbl_12_rodata_28E0[52];
extern char lbl_12_rodata_2718[304];
extern int fn_12_2D888(u8 *base, int index, int value);
extern char lbl_12_rodata_287C[52];
extern char lbl_12_rodata_2914[44];
extern s32 fn_12_3412C(MwsPlayer *object, void *arg);
extern char lbl_12_rodata_2940[44];
extern void fn_12_34150(void *object, void *arg0, void *arg1);
extern char lbl_12_rodata_296C[44];
extern s32 fn_12_34174(void *object);
extern char lbl_12_rodata_2998[44];
extern void fn_12_34198(void *object, void *arg);
extern char lbl_12_rodata_29C4[42];
extern s32 fn_12_2E8C8(void *movie, s32 *time, s32 *unit);
extern s32 fn_12_38A0C(s32 arg);
extern char lbl_12_rodata_29F0[35];
extern char lbl_12_rodata_2A14[50];
extern char lbl_12_rodata_2A48[49];
extern int fn_12_2A55C(void *arg0, int *arg1);
extern char lbl_12_rodata_2A7C[28];
extern char lbl_12_rodata_2A98[47];
extern u32 fn_12_2D74C(u8 *base, int index, u32 *out);
extern char lbl_12_rodata_2AC8[45];
extern const char lbl_12_rodata_2AF8[47];
extern const char lbl_12_rodata_2B28[38];
extern s32 fn_12_2DA6C(void *module);
extern char lbl_12_rodata_2B50[48];
#ifdef __MWERKS__
extern void fn_12_34FA8(void *arg);
#else
extern void fn_12_34FA8(void *arg, s32 minimum_size, s32 read_size);
#endif
extern void fn_12_3428C(MwsPlayer *object, u32 value);
extern char lbl_12_rodata_2B80[48];
extern int fn_12_2D664(u8 *base, u8 *out);
extern char lbl_12_rodata_2BB0[45];
extern char lbl_12_rodata_2BE0[41];
extern int fn_12_2ACA8(void *module, s32 video_id);
extern char lbl_12_rodata_2C0C[48];
extern char lbl_12_rodata_2C3C[45];
extern int fn_12_2AD10(void *module, int argument);
extern char lbl_12_rodata_2C6C[40];
extern char lbl_12_rodata_2C94[47];
extern char lbl_12_rodata_2848[49];
extern char lbl_12_rodata_2CF4[45];

/* fzgx:begin fn_12_39CA4 */
/* --- rel/movie_module/fn_12_39CA4.c --- */
/* --- rel/movie_module/fn_12_39CA4.c --- */


void *fn_12_39CA4(MwsPlayer *object) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_28B0);
        return 0;
    }

    return object->input_sj;
}
/* fzgx:end fn_12_39CA4 */

/* fzgx:begin fn_12_39CF8 */
/* --- rel/movie_module/fn_12_39CF8.c --- */


s32 fn_12_39CF8(MwsPlayer *object, s32 mode) {
    s32 state;
    uptr resource;

    if (object == 0) {
        state = 0;
    } else {
        state = object->active;
    }

    if (state == 0) {
        MWSFSVM_Error(lbl_12_rodata_28E0);
#ifdef __MWERKS__
        /* Retail returns whatever the void MWSFSVM_Error left in r3; any value adds an li. */
        return;
#else
        return 0;
#endif
    }

    if (object == 0) {
        state = 0;
    } else {
        state = object->active;
    }

    if (state == 0) {
        MWSFSVM_Error(lbl_12_rodata_2718);
        resource = 0;
    } else {
        resource = (uptr)object->sfd;
    }

    return fn_12_2D888( (u8 *)(uptr)(resource), 7, mode != 1);
}
/* fzgx:end fn_12_39CF8 */

/* fzgx:begin fn_12_39DA0 */
/* --- rel/movie_module/fn_12_39DA0.c --- */



u32 fn_12_39DA0(MwsPlayer *object) {
    s32 valid;
    Fn12_39DA0_Result result;

    if (object == 0) {
        valid = 0;
    } else {
        valid = object->active;
    }
    if (valid == 0) {
        MWSFSVM_Error(lbl_12_rodata_287C);
        return 0;
    }
    fn_12_2D58C((void *)(object->sfd), &result);
    return result.value;
}
/* fzgx:end fn_12_39DA0 */

/* fzgx:begin fn_12_39E00 */
/* --- rel/movie_module/fn_12_39E00.c --- */
/* --- rel/movie_module/fn_12_39E00.c --- */


s32 fn_12_39E00(MwsPlayer *object, void *arg) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2914);
        return 0;
    } else {
        return fn_12_3412C(object, arg);
    }
}
/* fzgx:end fn_12_39E00 */

/* fzgx:begin fn_12_39E54 */
/* --- rel/movie_module/fn_12_39E54.c --- */


void fn_12_39E54(MwsPlayer *object, void *arg0, void *arg1) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2940);
    } else {
        fn_12_34150(object, arg0, arg1);
    }
}
/* fzgx:end fn_12_39E54 */

/* fzgx:begin fn_12_39EA4 */
/* --- rel/movie_module/fn_12_39EA4.c --- */


s32 fn_12_39EA4(MwsPlayer *object) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_296C);
        return 0;
    } else {
        return fn_12_34174(object);
    }
}
/* fzgx:end fn_12_39EA4 */

/* fzgx:begin fn_12_39EF8 */
/* --- rel/movie_module/fn_12_39EF8.c --- */


void fn_12_39EF8(MwsPlayer *object, void *arg) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2998);
    } else {
        fn_12_34198(object, arg);
    }
}
/* fzgx:end fn_12_39EF8 */

/* fzgx:begin fn_12_39F48 */
/* --- rel/movie_module/fn_12_39F48.c --- */


void fn_12_39F48(MwsPlayer *object, s32 *result, s32 *status) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_29C4);
        *result = 0;
        *status = 1;
        return;
    }

    if (fn_12_2E8C8(object->sfd, result, status) != 0) {
        fn_12_38A0C(-0x135);
        MWSFSVM_Error(lbl_12_rodata_29F0);
        *result = 0;
        *status = 1;
    }
    if (*result < 0) {
        *result = 0;
        *status = 1;
    }
}
/* fzgx:end fn_12_39F48 */

/* fzgx:begin fn_12_3A018 */


u32 fn_12_3A018(MwsPlayer *object) {
    s32 value;
    u8 local[0x40];

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2A14);
        return 0;
    }
    fn_12_2D58C((void *)object->sfd, local);
    return *(u32 *)local;
}
/* fzgx:end fn_12_3A018 */

/* fzgx:begin fn_12_3A078 */
/* --- rel/movie_module/fn_12_3A078.c --- */
/* --- rel/movie_module/fn_12_3A078.c --- */


u32 fn_12_3A078(MwsPlayer *object) {
    s32 value;
    u32 result;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2A48);
        return 0;
    }

    if (fn_12_2A55C( (void *)(uptr)(object->sfd), (int *)(u32 *)(&result)) != 0) {
        MWSFSVM_Error(lbl_12_rodata_2A7C);
    }
    return result;
}
/* fzgx:end fn_12_3A078 */

/* fzgx:begin fn_12_3A0F0 */
/* --- rel/movie_module/fn_12_3A0F0.c --- */


s32 fn_12_3A0F0(MwsPlayer *object) {
    s32 value;
    s32 result;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2A98);
        return -1;
    }

    fn_12_2D74C( (u8 *)(uptr)(object->sfd), 15, (u32 *)(s32 *)(&result));
    switch (result) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        MWSFSVM_Error(lbl_12_rodata_2AC8);
        return -1;
    }
}
/* fzgx:end fn_12_3A0F0 */

/* fzgx:begin fn_12_3A1A4 */
/* --- rel/movie_module/fn_12_3A1A4.c --- */


void fn_12_3A1A4(MwsPlayer *object, s32 mode) {
    s32 state;
    uptr resource;

    if (object == 0) {
        state = 0;
    } else {
        state = object->active;
    }

    if (state == 0) {
        MWSFSVM_Error(lbl_12_rodata_2AF8);
        return;
    }

    resource = (uptr)object->sfd;
    if (mode == 0) {
        fn_12_2D888( (u8 *)(uptr)(resource), 15, 0);
        return;
    }

    if (mode == 1) {
        fn_12_2D888( (u8 *)(uptr)(resource), 15, 1);
        return;
    }

    if (mode == 2) {
        if (object->create.file_type == 1) {
            fn_12_2D888( (u8 *)(uptr)(resource), 15, 2);
        } else {
            fn_12_2D888( (u8 *)(uptr)(resource), 15, 1);
        }
    }
}
/* fzgx:end fn_12_3A1A4 */

/* fzgx:begin fn_12_3A264 */
/* --- rel/movie_module/fn_12_3A264.c --- */


s32 fn_12_3A264(MwsPlayer *object) {
    s32 state;

    if (object == 0) {
        state = 0;
    } else {
        state = object->active;
    }

    if (state == 0) {
        fn_12_38A0C(-12);
        MWSFSVM_Error(lbl_12_rodata_2B28);
        return 0;
    }

    if (object->status == 2) {
        state = fn_12_2DA6C(object->sfd);
        if (state == 4 || state == 6) {
            return 2;
        }
        if (state < 0) {
            return 4;
        }
        return 1;
    }

    return object->status;
}
/* fzgx:end fn_12_3A264 */

/* fzgx:begin fn_12_3A300 */
/* --- rel/movie_module/fn_12_3A300.c --- */
/* --- rel/movie_module/fn_12_3A300.c --- */


void fn_12_3A300(MwsPlayer *object, u32 value) {
    int state;
    u32 duration;
    uptr resource;

    if (object == 0) {
        state = 0;
    } else {
        state = object->active;
    }

    if (state == 0) {
        MWSFSVM_Error(lbl_12_rodata_2B50);
    } else {
        duration = value * 1000;
        if (object) {
            resource = (uptr)object->sfd;
        } else {
            resource = 0;
        }
        fn_12_2D888( (u8 *)(uptr)(resource), 54, duration);
    }
}
/* fzgx:end fn_12_3A300 */

/* fzgx:begin fn_12_3A36C */
/* --- rel/movie_module/fn_12_3A36C.c --- */

s32 fn_12_3A36C(MwsPlayer *object) {
    if (object == 0) {
        return 0;
    }
    return object->active;
}
/* fzgx:end fn_12_3A36C */

/* fzgx:begin fn_12_3A384 */
/* --- rel/movie_module/fn_12_3A384.c --- */


/* `unused` is the stream's read size: retail's fn_12_34FA8 reads it from r5, still the caller's. */
#ifdef __MWERKS__
#define MWSSET_STREAM_BUFFER_ARGS
#else
#define MWSSET_STREAM_BUFFER_ARGS , value, unused
#endif
void fn_12_3A384(MwsPlayer *object, u32 value, u32 unused) {
    fn_12_34FA8( (void *)(uptr)(object->stream) MWSSET_STREAM_BUFFER_ARGS);
    fn_12_3428C(object, value);
}
/* fzgx:end fn_12_3A384 */

/* fzgx:begin fn_12_3A3CC */
/* --- rel/movie_module/fn_12_3A3CC.c --- */


u32 fn_12_3A3CC(MwsPlayer *object, int condition, int value) {
    uptr sfd;

    if (object != 0) {
        sfd = (uptr)object->sfd;
    } else {
        sfd = 0;
    }
    return ((u32)fn_12_2D888((u8 *)sfd, condition, value));
}
/* fzgx:end fn_12_3A3CC */

/* fzgx:begin fn_12_3A400 */
/* --- rel/movie_module/fn_12_3A400.c --- */



s32 fn_12_3A400(MwsPlayer *object) {
    Fn12_3A400_Result result;
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2B80);
        return -1;
    }
    fn_12_2D664( (u8 *)(void *)(object->sfd), (u8 *)(Fn12_3A400_Result *)(&result));
    return result.value;
}
/* fzgx:end fn_12_3A400 */

/* fzgx:begin fn_12_3A460 */
/* --- rel/movie_module/fn_12_3A460.c --- */


void fn_12_3A460(MwsPlayer *object, s32 video_id) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2BB0);
    } else if (fn_12_2ACA8(object->sfd, video_id) != 0) {
        MWSFSVM_Error(lbl_12_rodata_2BE0);
    }
}
/* fzgx:end fn_12_3A460 */

/* fzgx:begin fn_12_3A4CC */
/* --- rel/movie_module/fn_12_3A4CC.c --- */
/* --- rel/movie_module/fn_12_3A4CC.c --- */



s32 fn_12_3A4CC(MwsPlayer *object) {
    s32 value;
    Fn12_3A4CC_Result result;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2C0C);
        return -1;
    }

    fn_12_2D664( (u8 *)(void *)(object->sfd), (u8 *)(Fn12_3A4CC_Result *)(&result));
    return result.value;
}
/* fzgx:end fn_12_3A4CC */

/* fzgx:begin fn_12_3A52C */
/* --- rel/movie_module/fn_12_3A52C.c --- */


void fn_12_3A52C(MwsPlayer *object, int argument) {
    int value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2C3C);
    } else if (fn_12_2AD10(object->sfd, argument) != 0) {
        MWSFSVM_Error(lbl_12_rodata_2C6C);
    }
}
/* fzgx:end fn_12_3A52C */

/* fzgx:begin fn_12_3A598 */
/* --- rel/movie_module/fn_12_3A598.c --- */


#pragma opt_propagation off
void fn_12_3A598(MwsPlayer *object, s32 value) {
    int status;
    uptr resource;

    if (object == 0) {
        status = 0;
    } else {
        status = object->active;
    }
    if (status == 0) {
        MWSFSVM_Error(lbl_12_rodata_2C94);
    } else {
        resource = (uptr)object->sfd;
        fn_12_2D888( (u8 *)(uptr)(resource), 4, value != 1);
    }
}
/* fzgx:end fn_12_3A598 */

/* fzgx:begin fn_12_3A600 */
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_3A600.c --- */



s32 fn_12_3A600(MwsPlayer *object) {
    s32 value;
    Fn12_3A600_Result result;
    void *data;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2848);
        return 0;
    }

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2718);
        data = 0;
    } else {
        data = object->sfd;
    }

    fn_12_2D58C((void *)(data), &result);
    return result.start - result.end;
}
/* fzgx:end fn_12_3A600 */

/* fzgx:begin fn_12_3A69C noprologue */
#include "types.h"
#include "sofdec/mws_player.h"

/* --- rel/movie_module/fn_12_3A69C.c --- */

#ifndef FZGX_TYPEDEF_Fn12_39A68_Result
#define FZGX_TYPEDEF_Fn12_39A68_Result
typedef struct Fn12_39A68_Result {
    u8 _pad0[4];
    s32 f04;
    u8 _pad8[8];
    s32 f10;
    u8 _pad14[8];
    s32 f1c;
    u8 _pad20[0x20];
} Fn12_39A68_Result;
#endif

/* Private copies the matching build binds to the retail rodata; other compilers use the module's object. */
#if defined(__MWERKS__) && !defined(MWSFDSET_C_PROLOGUE)
static const char lbl_12_rodata_2718[212] = { 69, 49, 49, 50, 50, 54, 52, 48, 58, 32, 109, 119, 80, 108, 121, 71, 101, 116, 83, 102, 100, 72, 110, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0, 69, 50, 48, 57, 51, 48, 48, 49, 32, 109, 119, 80, 108, 121, 65, 116, 116, 97, 99, 104, 77, 50, 118, 58, 32, 119, 111, 114, 107, 115, 105, 122, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0, 0, 0, 69, 50, 49, 49, 48, 53, 49, 58, 32, 109, 119, 80, 108, 121, 83, 101, 116, 70, 108, 111, 97, 116, 83, 112, 101, 101, 100, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0, 0, 0, 0, 0, 63, -32, 0, 0, 0, 0, 0, 0, 68, 122, 0, 0, 0, 0, 0, 0, 67, 48, 0, 0, -128, 0, 0, 0, 69, 51, 48, 50, 50, 53, 49, 58, 32, 109, 119, 80, 108, 121, 83, 101, 116, 83, 112, 101, 101, 100, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0, 0 };
#endif
#if defined(__MWERKS__) && !defined(MWSFDSET_C_PROLOGUE)
static const char fn_12_3A69C__lbl_12_rodata_2718__fzgx_offset_D4[44] = { 69, 50, 48, 50, 49, 57, 49, 58, 32, 109, 119, 80, 108, 121, 71, 101, 116, 80, 108, 121, 73, 110, 102, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0 };
static const char fn_12_3A69C__lbl_12_rodata_2718__fzgx_offset_100[48] = { 69, 50, 48, 50, 50, 51, 50, 58, 32, 109, 119, 80, 108, 121, 71, 101, 116, 78, 117, 109, 68, 114, 111, 112, 70, 114, 109, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0 };
#else
#define fn_12_3A69C__lbl_12_rodata_2718__fzgx_offset_D4 (lbl_12_rodata_2718 + 0xD4)
#define fn_12_3A69C__lbl_12_rodata_2718__fzgx_offset_100 (lbl_12_rodata_2718 + 0x100)
#endif
#if defined(__MWERKS__) && !defined(MWSFDSET_C_PROLOGUE)
static const char lbl_12_rodata_2848[49] = { 69, 49, 49, 50, 50, 54, 49, 57, 58, 32, 109, 119, 80, 108, 121, 71, 101, 116, 78, 117, 109, 83, 107, 105, 112, 68, 101, 99, 58, 32, 104, 97, 110, 100, 108, 101, 32, 105, 115, 32, 105, 110, 118, 97, 108, 105, 100, 46, 0 };
#endif
extern void MWSFSVM_Error(const char *format, ...);
extern s32 fn_12_2D58C(void *data, void *result);
extern u32 fn_12_33874(uptr arg0);

static inline s32 ply_is_valid(MwsPlayer *object) {
    if (object == 0) return 0;
    return object->active;
}

static inline void *ply_get_stream(MwsPlayer *object) {
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_2718);
        return 0;
    }
    return (void *)object->sfd;
}

static inline s32 ply_get_skip_dec(MwsPlayer *object) {
    Fn12_39A68_Result result;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_2848);
        return 0;
    }
    fn_12_2D58C(ply_get_stream(object), &result);
    return result.f04 - result.f10;
}

s32 fn_12_3A69C(MwsPlayer *object) {
    s32 skipped;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(fn_12_3A69C__lbl_12_rodata_2718__fzgx_offset_100);
        return 0;
    }
    skipped = ply_get_skip_dec(object);
    return skipped + fn_12_33874((uptr)object);
}
/* fzgx:end fn_12_3A69C */

/* fzgx:begin fn_12_3A784 noprologue */
/* --- rel/movie_module/fn_12_3A784.c --- */

extern char lbl_12_rodata_2CC4[45];

void *fn_12_3A784(MwsPlayer *object) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }

    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2CC4);
        return 0;
    }

    return object->transport;
}
/* fzgx:end fn_12_3A784 */

/* fzgx:begin fn_12_3A7D8 */
/* --- rel/movie_module/fn_12_3A7D8.c --- */
/* --- rel/movie_module/fn_12_3A7D8.c --- */


void *fn_12_3A7D8(MwsPlayer *object) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error((const char *)((u8 *)&lbl_12_rodata_2718));
        return 0;
    }
    return object->sfd;
}
/* fzgx:end fn_12_3A7D8 */

/* fzgx:begin fn_12_3A82C */
/* --- rel/movie_module/fn_12_3A82C.c --- */


void fn_12_3A82C(MwsPlayer *object, int argument) {
    s32 value;

    if (object == 0) {
        value = 0;
    } else {
        value = object->active;
    }
    if (value == 0) {
        MWSFSVM_Error(lbl_12_rodata_2CF4);
    } else {
        fn_12_2D888( (u8 *)(void *)(object->sfd), 6, argument);
    }
}
/* fzgx:end fn_12_3A82C */
