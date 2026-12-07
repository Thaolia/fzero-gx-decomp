#include "types.h"
#include "sofdec/mws_player.h"

/* The objects of this TU in retail order: .rodata 0x2718..0x2D28. No function of retail's text references 2744..27C0
 * (the messages of mwPlyAttachM2v, mwPlySetFloatSpeed, mwPlySetSpeed and the constants between them): they are data here,
 * which MWCC keeps in definition order. */
static const char lbl_12_rodata_2718[0x2C] = "E1122640: mwPlyGetSfdHn: handle is invalid.";
static const char lbl_12_rodata_2744[0x30] = "E2093001 mwPlyAttachM2v: worksize is invalid.";
static const char lbl_12_rodata_2774[0x30] = "E211051: mwPlySetFloatSpeed: handle is invalid.";
static const double lbl_12_rodata_27A8[1] = {0.5};
static const float lbl_12_rodata_27B0[1] = {1000.0f};
static const double lbl_12_rodata_27B8[1] = {4503601774854144.0}; /* int-to-double bias 0x4330000080000000 */
static const char lbl_12_rodata_27C0[0x2C] = "E302251: mwPlySetSpeed: handle is invalid.";
static const char lbl_12_rodata_27EC[0x2C] = "E202191: mwPlyGetPlyInf: handle is invalid.";
static const char lbl_12_rodata_2818[0x30] = "E202232: mwPlyGetNumDropFrm: handle is invalid.";
static const char lbl_12_rodata_2848[0x34] = "E1122619: mwPlyGetNumSkipDec: handle is invalid.";
static const char lbl_12_rodata_287C[0x34] = "E1122623: mwPlyGetNumSkipEmptyB: handle is invalid.";
static const char lbl_12_rodata_28B0[0x30] = "E1122624: mwPlyGetInputSj: handle is invalid.";
static const char lbl_12_rodata_28E0[0x34] = "E1122627: mwPlySetEmptyBpicSkip: handle is invalid.";
static const char lbl_12_rodata_2914[0x2C] = "E1122608 mwSfdGetOutPan: handle is invalid.";
static const char lbl_12_rodata_2940[0x2C] = "E1122607 mwSfdSetOutPan: handle is invalid.";
static const char lbl_12_rodata_296C[0x2C] = "E1122606 mwSfdGetOutVol: handle is invalid.";
static const char lbl_12_rodata_2998[0x2C] = "E1122605 mwSfdSetOutVol: handle is invalid.";
static const char lbl_12_rodata_29C4[0x2C] = "E1122603 mwSfdGetTime; handle is invalid.";
static const char lbl_12_rodata_29F0[0x24] = "E2006 mwSfdGetTime; can't get time";
static const char lbl_12_rodata_2A14[0x34] = "E1122620: mwPlyGetNumTotalDec: handle is invalid.";
static const char lbl_12_rodata_2A48[0x34] = "E1122621: mwPlyGetNumDecPool: handle is invalid.";
static const char lbl_12_rodata_2A7C[0x1C] = "E1121601 mwPlyGetNumDecPool";
static const char lbl_12_rodata_2A98[0x30] = "E2010802: mwPlyGetSyncMode: handle is invalid.";
static const char lbl_12_rodata_2AC8[0x30] = "E2010803: mwPlyGetSyncMode: mode is invalid.";
static const char lbl_12_rodata_2AF8[0x30] = "E1122626: mwPlySetSyncMode: handle is invalid.";
static const char lbl_12_rodata_2B28[0x28] = "W2004 mwSfdGetStat: handle is invalid";
static const char lbl_12_rodata_2B50[0x30] = "E1122625: mwPlySetLimitTime: handle is invalid.";
static const char lbl_12_rodata_2B80[0x30] = "E2080802 mwPlyGetNumVideoCh: handle is invalid.";
static const char lbl_12_rodata_2BB0[0x30] = "E2080601 mwPlySetVideoCh: handle is invalid.";
static const char lbl_12_rodata_2BE0[0x2C] = "E2080602 mwPlySetVideoCh: Invalid ch no.";
static const char lbl_12_rodata_2C0C[0x30] = "E2080801 mwPlyGetNumAudioCh: handle is invalid.";
static const char lbl_12_rodata_2C3C[0x30] = "E1122616 mwPlySetAudioCh: handle is invalid.";
static const char lbl_12_rodata_2C6C[0x28] = "E10911A mwPlySetAudioCh: Invalid ch no.";
static const char lbl_12_rodata_2C94[0x30] = "E1122628: mwPlySetBpicSkip: handle is invalid.";
static const char lbl_12_rodata_2CC4[0x30] = "E1122639: mwPlyGetAdxtHn: handle is invalid.";
static const char lbl_12_rodata_2CF4[0x30] = "E1122617 mwPlySetAudioSw: handle is invalid.";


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
extern int fn_12_2D888(u8 *base, int index, int value);
extern s32 fn_12_3412C(MwsPlayer *object, void *arg);
extern void fn_12_34150(void *object, void *arg0, void *arg1);
extern s32 fn_12_34174(void *object);
extern void fn_12_34198(void *object, void *arg);
extern s32 fn_12_2E8C8(void *movie, s32 *time, s32 *unit);
extern s32 fn_12_38A0C(s32 arg);
extern int fn_12_2A55C(void *arg0, int *arg1);
extern u32 fn_12_2D74C(u8 *base, int index, u32 *out);
extern s32 fn_12_2DA6C(void *module);
#ifdef __MWERKS__
extern void fn_12_34FA8(void *arg);
#else
extern void fn_12_34FA8(void *arg, s32 minimum_size, s32 read_size);
#endif
extern void fn_12_3428C(MwsPlayer *object, u32 value);
extern int fn_12_2D664(u8 *base, u8 *out);
extern int fn_12_2ACA8(void *module, s32 video_id);
extern int fn_12_2AD10(void *module, int argument);

/* fzgx:begin fn_12_39A68 */
#pragma use_lmw_stmw on
typedef struct Fn12_39A68_Out {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Fn12_39A68_Out;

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

static inline s32 ply_get_drop_count(MwsPlayer *object) {
    s32 skipped;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_2818);
        return 0;
    }
    skipped = ply_get_skip_dec(object);
    return skipped + fn_12_33874((uptr)object);
}

static inline s32 ply_get_empty_b(MwsPlayer *object) {
    Fn12_39A68_Result result;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_287C);
        return 0;
    }
    fn_12_2D58C((void *)object->sfd, &result);
    return result.f10;
}

void fn_12_39A68(MwsPlayer *object, Fn12_39A68_Out *out) {
    Fn12_39A68_Result result;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_27EC);
        return;
    }
    fn_12_2D58C(ply_get_stream(object), &result);
    out->unk0 = ply_get_drop_count(object);
    out->unk4 = ply_get_skip_dec(object);
    out->unk8 = fn_12_33874((uptr)object);
    out->unkC = ply_get_empty_b(object);
    out->unk10 = result.f1c;
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_39A68 */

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

extern void MWSFSVM_Error(const char *format, ...);
extern s32 fn_12_2D58C(void *data, void *result);
extern u32 fn_12_33874(uptr arg0);

s32 fn_12_3A69C(MwsPlayer *object) {
    s32 skipped;
    if (!ply_is_valid(object)) {
        MWSFSVM_Error(lbl_12_rodata_2818);
        return 0;
    }
    skipped = ply_get_skip_dec(object);
    return skipped + fn_12_33874((uptr)object);
}
/* fzgx:end fn_12_3A69C */

/* fzgx:begin fn_12_3A784 noprologue */
/* --- rel/movie_module/fn_12_3A784.c --- */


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
#pragma use_lmw_stmw on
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
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_3A82C */
