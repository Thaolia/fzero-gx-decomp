#include "types.h"
#include "sofdec/sfx_handle.h"

#include "sofdec/mws_player.h"
#include "sofdec/sfd_media_info.h"
#include "fzgx_interior.h"
#include "fzgx_run.h"
#include "rel/movie/movie_frame.h"

/* The frame the caller hands in (retail: data at 0, format, width, height at 4..0xC, the colour
 * adjustment at 0x30). On the host the first word is a flag and the pointer is MOVIE_FRAME_BUFFER
 * (movie_frame.h). */
typedef struct MovieData {
#if FZGX_RETAIL_LAYOUT
    void *data;
#else
    u32 data;
#endif
    s32 format;
    s32 width;
    s32 height;
    u8 reserved_10[0x20];
    s32 color_adjustment;
} MovieData;
CHECK_OFFSET(MovieData, color_adjustment, 0x30);

/* What fn_12_35B08 builds for the converters: the frame block and, past it, its last word (retail
 * 0x7C bytes; the callers keep a larger buffer, MWS_FRAME_LOCAL). */
typedef struct MwsFrameBlock {
    SFXFrameInfo info;
    s32 field_78;
} MwsFrameBlock;
#define MWS_FRAME_LOCAL(name, size) union { MwsFrameBlock block; u8 raw[size]; } name

typedef struct Sig_fn_12_339B4_MovieOutput {
    void *field_00;
    void *field_04;
    void *field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} Sig_fn_12_339B4_MovieOutput;

struct Sig_fn_12_7E8_fn_12_7E8_Arg1 { u8 *tag_src; };

struct Sig_fn_12_7E8_fn_12_7E8_Arg2 { s32 size; };

extern void fn_12_49EC(SfxHandle *self, u8 *value_58, s32 value_5c);
extern void fn_12_758(void *self, u32 *value_c, u32 *value_10, u32 *value_8);
extern void fn_12_77C(void *self, u32 value4, u32 value5, u32 value8);
extern void fn_12_7A0(void *self, f32 *out0, f32 *out1);
extern void fn_12_7C4(void *self, f32 farg0, f32 farg1);
extern unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);
void *memcpy(void *destination, const void *source, unsigned long size);
extern int fn_12_2FA90(SfdHandle *module, int index, void *arg1, void *arg2);
extern const char lbl_12_rodata_17C0[8];
extern const char lbl_12_rodata_17C8[8];
extern void mwsftag_GetAinfFromSj(MwsPlayer *player);
extern void fn_12_818(void *resource, uptr value0, u32 value1);
extern const f64 lbl_12_rodata_1778;
extern u8 lbl_12_rodata_1780[64];
extern const char lbl_12_rodata_17D0[252];
extern void *fn_80058498(void *buffer, u32 size, u32 extra_size);
extern void MWSFSVM_Error(const char *format, ...);
extern void mwSfdDestroy(MwsPlayer *player);
extern s32 fn_12_3A36C(void *object);
extern char lbl_12_rodata_18CC[51];
extern void fn_12_8B4(void *movie, void *arg1, void *arg2);
extern char lbl_12_rodata_1900[51];
extern void fn_12_8C8(void *movie, u32 value_08, u32 value_0c);
extern void fn_12_750(void *movie, u32 value);
extern u32 fn_12_8D4(void *movie);
extern char lbl_12_rodata_1934[252];
extern void fn_12_8DC(void *module, s32 value);
extern u8 lbl_12_rodata_15D0[];
extern void fn_12_35B08(MwsPlayer *, MovieData *, void *);
extern void fn_12_D38(SfxHandle *arg0, void *arg1, void *arg2);
extern char lbl_12_rodata_1A30[47];
extern char lbl_12_rodata_1A60[46];
extern char lbl_12_rodata_1A90[47];
extern u8 lbl_12_rodata_1AC0[256];
extern void fn_12_D60(SfxHandle *arg0, void *arg1, void *arg2);
extern char lbl_12_rodata_1BC0[49];
extern char lbl_12_rodata_1BF4[49];
extern void fn_12_D88(SfxHandle *movie_data, void *out, u8 *arg2, u32 *arg3);
extern char lbl_12_rodata_1C28[49];
extern char lbl_12_rodata_1C5C[48];
extern void fn_12_147C(SfxHandle *value, void *arg, void *extra);
extern char lbl_12_rodata_1C8C[51];
extern u8 lbl_12_rodata_1CC0[200];
extern void fn_12_3054(SfxHandle *state, void *data, void *arg);
extern void fn_12_339B4(void *, int, int, Sig_fn_12_339B4_MovieOutput *);
extern uptr fn_12_7E8(SfxHandle *, struct Sig_fn_12_7E8_fn_12_7E8_Arg1 *, struct Sig_fn_12_7E8_fn_12_7E8_Arg2 *);
extern void fn_12_30E8(SfxHandle *movie);
extern SfxHandle *fn_12_3148(uptr arg0, s32 arg1); /* the SFX handle */
extern void fn_12_33D0(void);
extern void fn_12_33BC(SfxErrorCallback a, void *b);
extern void fn_12_341C(void);
extern u32 *fn_12_38DBC(void);
extern void* fn_12_35E34(void* arg0, void* arg1, void* arg2);
extern char lbl_12_rodata_1E18[40];
extern char lbl_12_rodata_1E40[41];
extern void * memset(void *, int, u32);
extern void fn_12_23E0C(void *, s32, SfdMediaInfo *);
extern void fn_12_336CC(const void *data, u32 size, void *out);
void fn_12_35E84(uptr arg0, s32 arg1, void *arg2);

/* fzgx:begin fn_12_35060 */
#pragma dont_inline on

/* --- rel/movie_module/fn_12_35060.c --- */
/* --- rel/movie_module/fn_12_35060.c --- */


void fn_12_35060(MwsPlayer *self, u8 *value_58, s32 value_5c) {
    fn_12_49EC(self->sfx, value_58, value_5c);
}
/* fzgx:end fn_12_35060 */

/* fzgx:begin fn_12_35084 */
/* --- rel/movie_module/fn_12_35084.c --- */

void fn_12_35084(MwsPlayer *self, int *out_a, int *out_b, int *out_c) {
    int value_a;
    int value_b;
    int value_c;

    fn_12_758(self->sfx, (u32 *)&value_a, (u32 *)&value_b, (u32 *)&value_c);
    if (value_c == 1) {
        *out_c = 1;
    } else {
        *out_c = 0;
    }
    *out_a = value_a;
    *out_b = value_b;
}
/* fzgx:end fn_12_35084 */

/* fzgx:begin fn_12_35108 */
/* --- rel/movie_module/fn_12_35108.c --- */


void fn_12_35108(MwsPlayer *arg0, u32 arg1, u32 arg2, u32 arg3) {
    fn_12_77C(arg0->sfx, arg1, arg2, ((u32)__cntlzw((1 - arg3)) >> 5));
}
/* fzgx:end fn_12_35108 */

/* fzgx:begin fn_12_35138 */
/* --- rel/movie_module/fn_12_35138.c --- */

void fn_12_35138(MwsPlayer *self, f32 *out0, f32 *out1) {
    fn_12_7A0(self->sfx, out0, out1);
}
/* fzgx:end fn_12_35138 */

/* fzgx:begin fn_12_3515C */
/* --- rel/movie_module/fn_12_3515C.c --- */
/* --- rel/movie_module/fn_12_3515C.c --- */


void fn_12_3515C(MwsPlayer *module, f32 farg0, f32 farg1) {
    fn_12_7C4(module->sfx, farg0, farg1);
}
/* fzgx:end fn_12_3515C */

/* fzgx:begin mwsftag_GetAinfFromSj */
/* --- rel/movie_module/mwsftag_GetAinfFromSj.c --- */









void mwsftag_GetAinfFromSj(MwsPlayer *player) {
    SJCK source;
    SJCK result;
    SJCK consumed;
    SJ *sj = player->additional_info_sj;
    int num_data;
    int stopped;
    num_data = sj->interface->get_num_data(sj, 1);
    if (num_data == 0) {
        player->tag_data = 0;
        player->tag_size = 0;
        player->tag_state = 1;
        return;
    }
    source.data = player->additional_info_buffer;
    source.len = num_data;
    if (SJ_SearchTag(&source, lbl_12_rodata_17C0, lbl_12_rodata_17C8, &result) == 0) {
        player->tag_data = 0;
        player->tag_size = 0;
        player->tag_state = 1;
        return;
    }
    if (player->additional_info_copy != 0) {
        memcpy(player->additional_info_copy, result.data, result.len);
        player->tag_data = player->additional_info_copy;
        player->tag_size = result.len;
        player->tag_state = 1;
        sj->interface->get_chunk(sj, 1, 0x7FFFFFFF, &consumed);
        sj->interface->put_chunk(sj, 0, &consumed);
        sj->interface->reset(sj);
        return;
    }
    player->tag_data = result.data;
    player->tag_size = result.len;
    player->tag_state = 1;
    if (player->create.file_type == 2) {
        stopped = 1;
    } else {
        stopped = 0;
    }
    if (stopped != 1 && player->additional_info_sj != 0) {
        fn_12_2FA90(player->sfd, 2, (void *)(SJ *)(0), 0);
    }
}
/* fzgx:end mwsftag_GetAinfFromSj */

/* fzgx:begin fn_12_3530C */
/* --- rel/movie_module/fn_12_3530C.c --- */
void fn_12_3530C(MwsPlayer *self) {
    SJCK output;
    SJCK input;
    void *resource;

    if (self->additional_info_sj != 0) {
        mwsftag_GetAinfFromSj(self);
        resource = self->sfx;
        if (self->tag_data == 0) {
            fn_12_818(resource, 0, 0);
        } else {
            input.data = self->tag_data;
            input.len = self->tag_size;
            if (((void *)SJ_SearchTag( (const SJCK *)(&input), (const char *)(const f64 *)(&lbl_12_rodata_1778), (const char *)(u8 *)(lbl_12_rodata_1780), (SJCK *)(&output))) == 0) {
                fn_12_818(resource, 0, 0);
            } else {
                fn_12_818(resource, (uptr)output.data, output.len);
            }
        }
    }
}
/* fzgx:end fn_12_3530C */

/* fzgx:begin fn_12_353C4 */
/* --- rel/movie_module/fn_12_353C4.c --- */
void fn_12_353C4(MwsPlayer *self) {
    SJ *movie = self->additional_info_sj;

    if (movie != 0) {
        movie->interface->reset(movie);
    }
}
/* fzgx:end fn_12_353C4 */

/* fzgx:begin fn_12_353FC */
/* --- rel/movie_module/fn_12_353FC.c --- */
void fn_12_353FC(MwsPlayer *self) {
    self->tag_state = 0;
    self->tag_data = 0;
    self->tag_size = 0;
    self->previous_tag_number = -1;
}
/* fzgx:end fn_12_353FC */

/* fzgx:begin fn_12_35418 */
/* --- rel/movie_module/fn_12_35418.c --- */
s32 fn_12_35418(MwsPlayer *self) {
    s32 status_eq;

    status_eq = self->create.file_type == 2;
    if (status_eq == 1) {
        return 0;
    }

    if (self->additional_info_sj == 0) {
        return 0;
    }

    return fn_12_2FA90(self->sfd, 2, self->additional_info_sj, 0) ? -1 : 0;
}
/* fzgx:end fn_12_35418 */

/* fzgx:begin fn_12_35484 */
/* --- rel/movie_module/fn_12_35484.c --- */
void fn_12_35484(MwsPlayer *self) {
    SJ *movie = self->additional_info_sj;

    if (movie != 0) {
        movie->interface->destroy(movie);
    }
}
/* fzgx:end fn_12_35484 */

/* fzgx:begin fn_12_354BC */
/* --- rel/movie_module/fn_12_354BC.c --- */


void *fn_12_354BC(MwsPlayer *self) {
    s32 valid;
    void *sj;

    if (self->create.composition_mode == 0 || self->create.composition_mode == 0x101) {
        valid = 1;
    } else {
        valid = 0;
    }

    if (valid == 0) {
        return 0;
    }

    sj = fn_80058498(self->additional_info_buffer, self->additional_info_buffer_size, 0);
    if (sj == 0) {
        MWSFSVM_Error(lbl_12_rodata_17D0);
        mwSfdDestroy(self);
        return 0;
    }
    return sj;
}
/* fzgx:end fn_12_354BC */

/* fzgx:begin fn_12_35548 */
/* --- rel/movie_module/fn_12_35548.c --- */
u32 fn_12_35548(MwsCreateParams *params) {
    if (params->composition_mode == 0 || params->composition_mode == 0x101) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_12_35548 */

/* fzgx:begin fn_12_3556C */
/* --- rel/movie_module/fn_12_3556C.c --- */


void fn_12_3556C(MwsPlayer *self, void *arg1, void *arg2) {
    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(lbl_12_rodata_18CC);
    } else {
        fn_12_8B4(self->sfx, arg1, arg2);
    }
}
/* fzgx:end fn_12_3556C */

/* fzgx:begin fn_12_355DC */
/* --- rel/movie_module/fn_12_355DC.c --- */

void fn_12_355DC(MwsPlayer *self, u32 arg1, u32 arg2) {
    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1900);
    } else {
        fn_12_8C8(self->sfx, arg1, arg2);
    }
}
/* fzgx:end fn_12_355DC */

/* fzgx:begin fn_12_3564C */
/* --- rel/movie_module/fn_12_3564C.c --- */

void fn_12_3564C(MwsPlayer *self, u32 value) {
    fn_12_750(self->sfx, value);
}
/* fzgx:end fn_12_3564C */

/* fzgx:begin fn_12_35670 */
/* --- rel/movie_module/fn_12_35670.c --- */
void fn_12_35670(MwsPlayer *self, u32 value) {
    fn_12_750(self->sfx, value);
}
#pragma dont_inline reset
/* fzgx:end fn_12_35670 */

/* fzgx:begin fn_12_35694 */
/* --- rel/movie_module/fn_12_35694.c --- */
u32 fn_12_35694(uptr arg0) {
    if (fn_12_3A36C((void *)arg0) == 0) {
        MWSFSVM_Error((const char *)lbl_12_rodata_1934);
        return 0;
    }
    return fn_12_8D4(((MwsPlayer *)arg0)->sfx);
}
/* fzgx:end fn_12_35694 */

/* fzgx:begin fn_12_356E8 */
/* --- rel/movie_module/fn_12_356E8.c --- */
void fn_12_356E8(MwsPlayer *self, int mode) {
    fn_12_8DC(self->sfx, mode);
}
/* fzgx:end fn_12_356E8 */

/* fzgx:begin fn_12_3570C */
void fn_12_3570C(MwsPlayer *self, int mode) {
    const u8 *text = lbl_12_rodata_15D0;

    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(FZGX_RUN_ADDR((const char *)(text + 0x398), (const char *)&lbl_12_rodata_1934 + 0x34));
    } else if (self->additional_info_sj == 0 && mode == 0x101) {
        MWSFSVM_Error(FZGX_RUN_ADDR((const char *)(text + 0x3cc), (const char *)&lbl_12_rodata_1934 + 0x68));
    } else if (self->additional_info_sj == 0 && mode == 0) {
        MWSFSVM_Error(FZGX_RUN_ADDR((const char *)(text + 0x414), (const char *)&lbl_12_rodata_1934 + 0xb0));
    } else {
        fn_12_8DC(self->sfx, mode);
    }
}
/* fzgx:end fn_12_3570C */

/* fzgx:begin fn_12_357BC */


void fn_12_357BC(MwsPlayer *self, void *arg, void *value) {
    MWS_FRAME_LOCAL(local, 0x88);
    SfxHandle *movie;

    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1A30);
    } else if (MOVIE_FRAME_BUFFER(arg) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1A60);
    } else {
        movie = self->sfx;
        fn_12_35B08(self, (MovieData*)(void *)(arg), &local.block);
        fn_12_D38(movie, &local.block, value);
    }
}
/* fzgx:end fn_12_357BC */

/* fzgx:begin fn_12_35868 */


void fn_12_35868(MwsPlayer *self, void *movie, void *arg) {
    MWS_FRAME_LOCAL(result, 0x80);

    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1A90);
    } else if (MOVIE_FRAME_BUFFER(movie) == 0) {
        MWSFSVM_Error((const char *)lbl_12_rodata_1AC0);
    } else {
        SfxHandle *value = self->sfx;
        fn_12_35B08(self, (MovieData*)(void *)(movie), &result.block);
        fn_12_D60(value, &result.block, arg);
    }
}
/* fzgx:end fn_12_35868 */

/* fzgx:begin fn_12_35914 */
typedef struct fn_12_35914_Movie {
    void *value;
} fn_12_35914_Movie;



void fn_12_35914(MwsPlayer *self, fn_12_35914_Movie *movie, u8 *arg2, u32 *arg3) {
    SfxHandle *movie_data;
    MWS_FRAME_LOCAL(local, 0x90);

    if (!fn_12_3A36C(self)) {
        MWSFSVM_Error(lbl_12_rodata_1BC0);
    } else if (MOVIE_FRAME_BUFFER(movie) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1BF4);
    } else {
        movie_data = self->sfx;
        fn_12_35B08(self, (MovieData*)(fn_12_35914_Movie *)(movie), &local.block);
        fn_12_D88(movie_data, &local.block, arg2, arg3);
    }
}
/* fzgx:end fn_12_35914 */

/* fzgx:begin fn_12_359B0 */


void fn_12_359B0(MwsPlayer *self, void *arg, void *extra) {
    MWS_FRAME_LOCAL(local, 0x80);
    SfxHandle *value_a8;

    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1C28);
    } else if (MOVIE_FRAME_BUFFER(arg) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1C5C);
    } else {
        value_a8 = self->sfx;
        fn_12_35B08(self, (MovieData*)(void *)(arg), &local.block);
        fn_12_147C(value_a8, &local.block, extra);
    }
}
/* fzgx:end fn_12_359B0 */

/* fzgx:begin fn_12_35A5C */



void fn_12_35A5C(MwsPlayer *context, MovieData* data, void* arg) {
    MWS_FRAME_LOCAL(local, 0x88);
    SfxHandle *movie;

    if (fn_12_3A36C(context) == 0) {
        MWSFSVM_Error(lbl_12_rodata_1C8C);
    } else if (MOVIE_FRAME_BUFFER(data) == 0) {
        MWSFSVM_Error((const char*)lbl_12_rodata_1CC0);
    } else {
        movie = context->sfx;
        fn_12_35B08(context, data, &local.block);
        fn_12_3054(movie, &local.block, arg);
    }
}
/* fzgx:end fn_12_35A5C */

/* fzgx:begin fn_12_35B08 */
/* --- rel/movie_module/fn_12_35B08.c --- */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
static const char fn_12_35B08__lbl_12_rodata_15D0[424] = "E211054: MWSFD_CnvFrmLowHalfARGB8888: handle is invalid.\000\000\000\000E211055: MWSFD_CnvFrmLow"
    "HalfARGB8888: getfrm is failed.\000E211052: MWSFD_CnvFrmLowHalfARGB8888: handle is invalid.\000"
    "\000\000\000E211053: MWSFD_CnvFrmLowHalfARGB8888: getfrm is failed.\000E202285: MWSFD_MakeTblZ32"
    ": handle is invalid.\000\000\000E202286: MWSFD_MakeTblZ32: getfrm is failed.\000\000\000\000E202"
    "283: MWSFD_MakeTblZ16: handle is invalid.\000\000\000E202284: MWSFD_MakeTblZ16: getfrm is failed"
    ".\000\000\000\000";
static const char fn_12_35B08__lbl_12_rodata_1778[8] = "SFXINFS\000";
static const char fn_12_35B08__lbl_12_rodata_1780[64] = "SFXINFE\000W2121001 : mwPlyAttachAddInfBuf(): bufsize is short.\000\000\000\000";
static const char fn_12_35B08__lbl_12_rodata_17C0[8] = "CRITAGS\000";
static const char fn_12_35B08__lbl_12_rodata_17C8[8] = "CRITAGE\000";
static const char fn_12_35B08__lbl_12_rodata_17D0[252] = "E201211 mwPlyCreate: can't create AddInfSJ\000\000E2011921: mwPlyFxGetOutZoffset: handle is inva"
    "lid.\000\000E2011920: mwPlyFxSetOutZoffset: handle is invalid.\000\000E2011919: mwPlyFxGetOutZsc"
    "ale: handle is invalid.\000\000\000E2011918: mwPlyFxSetOutZscale: handle is invalid.\000\000\000";
static const char fn_12_35B08__lbl_12_rodata_18CC[51] = "E2011917: mwPlyFxGetOutBufSize: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1900[51] = "E2011916: mwPlyFxSetOutBufSize: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1934[252] = "E2011915: mwPlyFxGetCompoMode: handle is invalid.\000\000\000E201214: mwPlyFxSetCompoMode: handl"
    "e is invalid.\000\000\000\000E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creati"
    "on.\000\000E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.\000\000\000";
static const char fn_12_35B08__lbl_12_rodata_1A30[47] = "E2011913: mwPlyFxCnvFrmZ32: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1A60[46] = "E2011914: mwPlyFxCnvFrmZ32: getfrm is failed.\000";
static const char fn_12_35B08__lbl_12_rodata_1A90[47] = "E2011911: mwPlyFxCnvFrmZ16: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1AC0[256] = "E2011912: mwPlyFxCnvFrmZ16: getfrm is failed.\000\000\000E301284: mwPlyFxCnvFrmRGB888: handle is"
    " invalid.\000\000\000\000E301285: mwPlyFxCnvFrmRGB888: getfrm is failed.\000E212176: mwPlyFxCnvF"
    "rmMbARGB8888: handle is invalid.\000\000\000\000E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is fail"
    "ed.\000";
static const char fn_12_35B08__lbl_12_rodata_1BC0[49] = "E201199: mwPlyFxCnvFrmYUV422: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1BF4[49] = "E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed.\000";
static const char fn_12_35B08__lbl_12_rodata_1C28[49] = "E201197: mwPlyFxCnvFrmYUV422: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1C5C[48] = "E201198: mwPlyFxCnvFrmYUV422: getfrm is failed.\000";
static const char fn_12_35B08__lbl_12_rodata_1C8C[51] = "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1CC0[52] = "E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed.\000\000\000";
static const char fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_34[32] = "E301274 : chromapos is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_54[36] = "E301273 : chroma_format is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_78[40] = "E301272 : picture_structure is invalid.\000";
static const char fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_A0[40] = "E201184 : MwsfdBufFmt value is invalid.\000";
#pragma section code_type ".fzgxpool"
static void fn_12_35B08__movie_format_literal_layout(void) {
    const void * volatile object; /* fzgx-allow: S2 byte-proven readonly object first-access order */
    object = fn_12_35B08__lbl_12_rodata_15D0;
    object = fn_12_35B08__lbl_12_rodata_1778;
    object = fn_12_35B08__lbl_12_rodata_1780;
    object = fn_12_35B08__lbl_12_rodata_17C0;
    object = fn_12_35B08__lbl_12_rodata_17C8;
    object = fn_12_35B08__lbl_12_rodata_17D0;
    object = fn_12_35B08__lbl_12_rodata_18CC;
    object = fn_12_35B08__lbl_12_rodata_1900;
    object = fn_12_35B08__lbl_12_rodata_1934;
    object = fn_12_35B08__lbl_12_rodata_1A30;
    object = fn_12_35B08__lbl_12_rodata_1A60;
    object = fn_12_35B08__lbl_12_rodata_1A90;
    object = fn_12_35B08__lbl_12_rodata_1AC0;
    object = fn_12_35B08__lbl_12_rodata_1BC0;
    object = fn_12_35B08__lbl_12_rodata_1BF4;
    object = fn_12_35B08__lbl_12_rodata_1C28;
    object = fn_12_35B08__lbl_12_rodata_1C5C;
    object = fn_12_35B08__lbl_12_rodata_1C8C;
    object = fn_12_35B08__lbl_12_rodata_1CC0;
    object = fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_34;
    object = fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_54;
    object = fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_78;
    object = fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_A0;
}
#pragma section code_type ".text"
#else
/* The scaffolding above only fixes the rodata order under MWCC; elsewhere the strings are the retail
 * object's interior. */
FZGX_OWNER(lbl_12_rodata_1CC0);
#define fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_34 ((const char *)(lbl_12_rodata_1CC0__fzgx_owner + 0x34))
#define fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_54 ((const char *)(lbl_12_rodata_1CC0__fzgx_owner + 0x54))
#define fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_78 ((const char *)(lbl_12_rodata_1CC0__fzgx_owner + 0x78))
#define fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_A0 ((const char *)(lbl_12_rodata_1CC0__fzgx_owner + 0xA0))
#endif

#pragma opt_propagation off
static inline s32 movie_buffer_format(s32 value) {
    s32 result;
    switch (value) {
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = 3; break;
    default:
        MWSFSVM_Error(fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_A0);
        result = 3;
        break;
    }
    return result;
}

static inline s32 movie_picture_structure(s32 value) {
    s32 result = 3;
    switch (value) {
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = 3; break;
    default: MWSFSVM_Error(fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_78); break;
    }
    return result;
}

static inline s32 movie_chroma_format(s32 value) {
    s32 result = 1;
    switch (value) {
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = 3; break;
    default: MWSFSVM_Error(fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_54); break;
    }
    return result;
}

static inline s32 movie_chroma_position(s32 value) {
    s32 result = 1;
    switch (value) {
    case 0: result = 0; break;
    case 1: result = 1; break;
    default: MWSFSVM_Error(fn_12_35B08__lbl_12_rodata_1CC0__fzgx_offset_34); break;
    }
    return result;
}

void fn_12_35B08(MwsPlayer *input0, MovieData *arg1, void *input2) {
    MwsFrameBlock *arg2 = (MwsFrameBlock *)input2;
    SFXFrameTail *tail = &arg2->info.tail;
    uptr v0;
    u32 width;
    u32 height;
    s32 mode;
    Sig_fn_12_339B4_MovieOutput planes;
    struct Sig_fn_12_7E8_fn_12_7E8_Arg2 b;
    struct Sig_fn_12_7E8_fn_12_7E8_Arg1 a;
    v0 = movie_buffer_format(arg1->format);
    arg2->info.format = (s32)v0;
    width = arg1->width;
    height = arg1->height;
    arg2->info.field_44 = width;
    arg2->info.field_48 = height;
    if (arg1->format != 3) {
    arg2->info.y.pixels = MOVIE_FRAME_BUFFER(arg1);
    arg2->info.y.width = width;
    arg2->info.y.height = height;
    } else {
    fn_12_339B4(MOVIE_FRAME_BUFFER(arg1), width, height, &planes);
    width = planes.field_0C;
    arg2->info.y.pixels = planes.field_00;
    arg2->info.y.width = width;
    arg2->info.y.height = height;
    v0 = (uptr)planes.field_04;
    width = planes.field_10;
    arg2->info.cb.pixels = (void *)v0;
    arg2->info.cb.width = width;
    arg2->info.cb.height = height;
    width = planes.field_14;
    arg2->info.cr.pixels = planes.field_08;
    arg2->info.cr.width = width;
    arg2->info.cr.height = height;
    }
    arg2->info.color_adjustment = arg1->color_adjustment;
    fn_12_7E8(input0->sfx, &a, &b);
    tail->tag_src = a.tag_src;
    tail->tag_src_size = b.size;
    tail->word_2 = 0;
    tail->word_3 = 0;
    mode = movie_picture_structure(input0->picture_structure);
    tail->picture_structure = mode;
    mode = movie_chroma_format(input0->chroma_format);
    tail->chroma_format = mode;
    tail->word_6 = input0->field_090;
    tail->word_7 = input0->field_094;
    tail->word_8 = input0->field_098;
    mode = movie_chroma_position(input0->chroma_position_0);
    arg2->info.field_74 = mode;
    mode = movie_chroma_position(input0->chroma_position_1);
    arg2->field_78 = mode;
}
/* fzgx:end fn_12_35B08 */

/* fzgx:begin fn_12_35D74 */
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_35D74.c --- */
/* --- rel/movie_module/fn_12_35D74.c --- */
/* --- rel/movie_module/fn_12_35D74.c --- */
void fn_12_35D74(SfxHandle *sfx) {
    fn_12_30E8(sfx);
}
/* fzgx:end fn_12_35D74 */

/* fzgx:begin fn_12_35D94 */
/* --- rel/movie_module/fn_12_35D94.c --- */
SfxHandle *fn_12_35D94(void *work, int work_size, int width, int height) {
    return fn_12_3148((uptr)work, work_size);
}
/* fzgx:end fn_12_35D94 */

/* fzgx:begin fn_12_35DB4 */
/* --- rel/movie_module/fn_12_35DB4.c --- */
// fn_12_35DB4: returns a constant.
int fn_12_35DB4(int width, int height) {
    return 12319;
}
/* fzgx:end fn_12_35DB4 */

/* fzgx:begin fn_12_35DBC */
/* --- rel/movie_module/fn_12_35DBC.c --- */
void fn_12_35DBC(void) {
    fn_12_33D0();
}
/* fzgx:end fn_12_35DBC */

/* fzgx:begin fn_12_35DDC */
/* --- rel/movie_module/fn_12_35DDC.c --- */

void fn_12_35DDC(void* arg0, void* arg1) {
    MWSFSVM_Error(arg1);
}
/* fzgx:end fn_12_35DDC */

/* fzgx:begin fn_12_35E04 */
/* --- rel/movie_module/fn_12_35E04.c --- */
/* --- rel/movie_module/fn_12_35E04.c --- */
void fn_12_35E04(void) {
    fn_12_341C();
    fn_12_33BC(fn_12_35DDC, 0);
}

/* fzgx:end fn_12_35E04 */
