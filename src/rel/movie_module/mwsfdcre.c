#include "types.h"
#include "sofdec/mwsst.h"
#include "sofdec/sfd_adxt.h"
#include "fzgx_interior.h"
#include "sofdec/mwsfdlib_state.h"

typedef void *SfdCallbackObject;

typedef void (*SfdErrorCallback)(SfdCallbackObject object, int error);

typedef struct MwsPictureUserConfig {
    void *buffer;
    int buffer_size;
    int element_size;
} MwsPictureUserConfig;

typedef u32 (*FnAlloc)(void *, s32);

typedef void (*FnFree)(void *, u32);

typedef struct AllocCtx {
    u8 pad_0[0x28];
    FnAlloc alloc;
    FnFree free_fn;
    void *data;
} AllocCtx;

typedef struct SfdHandle SfdHandle;

typedef struct ADXStream ADXStream;

typedef struct LSC LSC;

typedef struct SFXHandle SFXHandle;

typedef struct Sig_fn_12_23E0C_MovieState {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[0x06];
    void *unk_08;
    void *unk_0c;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Sig_fn_12_23E0C_MovieState;

struct mwsfdcre____rodata_0 {
    unsigned char padding_0[580];
    const char picture_user_internal_error[54];
    unsigned char padding_670[2];
    const char create_picture_short_message[58];
    unsigned char padding_730[162];
    const char reset_stop_failed[49];
    unsigned char padding_937[3];
    const char reset_error_callback_failed[53];
};

typedef struct MovieState {
    u8 pad_20[0x20];
    s32 state;
} MovieState;

typedef struct fn_12_36208_MovieModule {
    u8 pad_0[0x14];
    u32 field_14;
    u32 field_18;
    u8 pad_1c[0x90];
    u32 field_ac;
    u32 field_b0;
    u8 pad_b4[0x38];
    u32 field_ec;
    u32 field_f0;
    u8 pad_f4[0x64];
    u32 field_158;
    u32 field_15c;
    u32 field_160;
    u32 field_164;
    s32 count;
    u32 arr[32];
} fn_12_36208_MovieModule;

typedef struct SfdMpvParameters {
    s32 chroma_width;
    s32 chroma_height;
    s32 width;
    s32 height;
    s32 reference_buffer;
    s32 maximum_width;
    int maximum_height;
    s32 frame_count;
    s32 frame_buffer;
} SfdMpvParameters;


typedef struct MovieRequest {
    u32 flags;
    void* movie;
    u32 data;
    u32 data_size;
    u32 data_type;
    u32 data_flags;
} MovieRequest;

typedef void (*MwsFreeFn)(void *object, void *memory);

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportSetup {
    const SfdTransportInterface *entries[9];
} SfdTransportSetup;

typedef struct MwsCreateParams {
    int file_type;
    int maximum_bps;
    int width;
    int height;
    int frame_count;
    int decoder_count;
    void *work;
    int work_size;
    int composition_mode;
    int buffer_format;
    int field_28;
    int field_2C;
} MwsCreateParams;

typedef struct MwsPlayerInterface {
    void *reserved[3];
} MwsPlayerInterface;

typedef struct MW_PLY_OBJ {
    struct MwsPlayerInterface *interface;
} MW_PLY_OBJ;

typedef void *(*MwsMallocFn)(void *object, long size);

typedef MW_PLY_OBJ *MWPLY;

/* mwsfcre.c player work (0x228 bytes) and library work. */
typedef struct MwsPlayer {
    const void *interface;
    int active;
    int status;
    MwsCreateParams create;
    int playback_mode;
    SfdHandle *sfd;
    ADXStream *stream;
    void *transport;
    LSC *loader;
    int field_050;
    int field_054;
    int flow_limit;
    int field_05C;
    unsigned char reserved_060[8];
    int field_068;
    int field_06C;
    signed char concat_play;
    signed char concat_stopped;
    signed char paused;
    unsigned char field_073;
    int entry_count;
    unsigned char reserved_078[12];
    int field_084;
    unsigned char reserved_088[0x20];
    SFXHandle *sfx;
    void *composition_work;
    int composition_work_size;
    unsigned char reserved_0B4[8];
    MwsPictureUserConfig internal_picture_user;
    unsigned char reserved_0C8[12];
    MwsPictureUserConfig *picture_user;
    void *picture_user_work;
    int picture_user_header_size;
    int picture_user_write;
    int picture_user_read;
    SJ *additional_info_sj;
    void *additional_info_buffer;
    int additional_info_buffer_size;
    unsigned char reserved_0F4[0x1C];
    char *filename;
    int filename_capacity;
    int start_requested;
    int file_offset;
    int file_length;
    int file_end_position;
    SJ *supply_sj;
    SJ *input_sj;
    void *input_buffer;
    int input_buffer_size;
    int input_buffer_extra_size;
    int supply_mode;
    void *supply_buffer;
    int supply_buffer_size;
    int supply_buffer_extra_size;
    SJ *memory_sj;
    void *memory_buffer;
    int memory_buffer_size;
    void *arena;
    unsigned int arena_size;
    unsigned char *arena_cursor;
    unsigned int arena_used;
    int allocation_count;
    void *allocations[32];
    MwsStHandle sound;
    unsigned char reserved_204[0x20];
    int sound_state;
} MwsPlayer;

typedef struct MwsLibraryWork {
    int field_00;
    float frame_rate;
    int video_frequency;
    int frame_pool;
    int field_10;
    unsigned char reserved_014[0x14];
    MwsMallocFn malloc_fn;
    MwsFreeFn free_fn;
    void *allocator_object;
    unsigned char reserved_034[0x34];
    MwsPlayer players[8];
} MwsLibraryWork;
#ifndef __MWERKS__
/* mwsfdlib.c's work view (include/sofdec/mwsfdlib_state.h) takes these as its LP64 layout */
typedef char mwscre_player_size_check[sizeof(MwsPlayer) == MWS_PLAYER_SIZE ? 1 : -1];
typedef char mwscre_players_check[__builtin_offsetof(MwsLibraryWork, players) == MWS_WORK_HEADER ? 1 : -1];
typedef char mwscre_reserved_check[__builtin_offsetof(MwsLibraryWork, reserved_034) + 0x4 == MWS_WORD_USE_PICTURE_USER_DATA * 4 ? 1 : -1];
#endif

typedef struct MwsPlayerInterfaceTable {
    void *reserved[3];
    void (*functions[14])(void);
} MwsPlayerInterfaceTable;

typedef struct SfdBufferCreateConfig {
    const SfdTransportSetup *transport_setup;
    unsigned char *memory;
    int buffer_sizes[7];
    int field_24;
    int ring_alignment;
} SfdBufferCreateConfig;

typedef struct SfdCreateConfig {
    SfdBufferCreateConfig buffer;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    unsigned char *handle_memory;
    int handle_memory_size;
} SfdCreateConfig;

typedef struct MwsReferenceBuffers {
    void *buffers[2];
} MwsReferenceBuffers;

typedef struct MwsPictureUserWork {
    unsigned char header[0x40];
    unsigned char element_buffer[0x7C0];
} MwsPictureUserWork;

typedef struct MovieModule {
    u8 pad_0x00[0x40];
    void* player;
    u8 pad_0x44[0xE4];
    void* movie;
    void* movie_data_alt;
    u32 movie_data_alt_1;
    u32 movie_data_alt_2;
    u32 movie_data_alt_3;
    u32 movie_data_1;
    u32 movie_data_2;
    u32 movie_data_3;
    u32 movie_data_4;
    void* movie_data;
    u32 movie_data_5;
    u32 movie_data_6;
} MovieModule;

extern void MWSFSVM_Error(const char *format, ...);
extern MwsLibraryWork *fn_12_38DBC(void);
extern s32 fn_12_38A0C(s32 arg);
extern void fn_12_390E4(MwsPlayer *player);
extern void fn_12_35484(MwsPlayer *player);
extern void fn_12_35D74(SFXHandle *sfx);
extern void fn_80057114(uptr arg0);
extern void fn_12_34F64(ADXStream *stream);
extern int fn_12_2B6B0(uptr arg0);
extern void fn_12_3B15C(MwsStHandle *handle);
extern void *memset(void *, int, unsigned long);
extern u32 fn_12_38AE0(void);
extern int fn_12_2A434(SfdHandle *sfd, void *buffer, int count, int stride);
extern int fn_12_2D888(u8 *base, int index, int value);
extern int fn_12_2A5C8(MovieModule *arg0, int arg1, int arg2);
extern SJ *fn_80058498(void *buffer, int size, int extra_size);
extern SJ *fn_80057B9C(void *buffer, int size);
extern int fn_12_2D500(SfdHandle *sfd, int index, void **value);
extern void fn_12_3A968(MwsPlayer *player, int value);
extern void fn_12_3A960(MwsPlayer *player, int value);
extern ADXStream *fn_12_34F84(SJ *sj);
extern void fn_12_38DC8(MwsPlayer *player);
extern LSC *fn_800571EC(SJ *sj);
extern void fn_8005710C(LSC *loader, ADXStream *stream);
extern s32 fn_12_36208(fn_12_36208_MovieModule *m);
extern SFXHandle *fn_12_35D94(void *work, int work_size, int width, int height);
extern void fn_12_356E8(MwsPlayer *player, int mode);
extern SJ *fn_12_354BC(MwsPlayer *player);
extern int fn_12_35418(MwsPlayer *player);
extern void fn_12_353FC(MwsPlayer *player);
extern MwsPlayerInterfaceTable lbl_12_data_D38;
extern void fn_12_3ABE0(void);
extern void fn_12_3AA58(void);
extern void mwSfdDestroy(MwsPlayer *player);
extern void fn_12_39930(void *object, void *argument);
extern void fn_12_3901C(void *module);
extern s32 fn_12_3A264(void *object);
extern void fn_12_39F48(void *object, s32 *result, s32 *status);
extern void mwSfdPause(MwsPlayer *player, int paused);
extern void fn_12_39EF8(void *object, void *arg);
extern s32 fn_12_39EA4(void *object);
extern void fn_12_39E54(void *object, void *arg0, void *arg1);
extern s32 fn_12_39E00(void *object, void *arg);
extern void fn_12_3916C(void *player, void *arg1);
extern void fn_12_393F0(void *module, void *arg0, int arg1);
extern int fn_12_38340(MwsPlayer *player, MwsCreateParams *params, MwsReferenceBuffers *references);
extern SfdHandle *fn_12_3763C(MwsPlayer *player, MwsCreateParams *params);
extern void fn_12_2A6FC(SfdMpvParameters *, uptr *, uptr *);
extern void fn_12_2145C(SfdAdxtParameters *);
extern SfdHandle *fn_12_2BCF4(SfdCreateConfig *config, int arg);
extern int fn_12_249BC(SfdHandle *handle, SfdErrorCallback callback, SfdCallbackObject object);
extern void fn_12_388C4(SfdCallbackObject object, int error);
extern const SfdTransportInterface lbl_12_rodata_A18;
extern const SfdTransportInterface lbl_12_rodata_A80;
extern const SfdTransportInterface lbl_12_rodata_B58;
extern const SfdTransportInterface lbl_12_rodata_B90;
extern const SfdTransportInterface lbl_12_rodata_BD8;
extern const SfdTransportInterface lbl_12_rodata_E90;
extern const SfdTransportInterface lbl_12_rodata_EC8;
extern char lbl_12_rodata_1DF4[33];
extern s32 fn_12_2B188(void *, void *);
extern char lbl_12_rodata_221C[33];
extern char lbl_12_rodata_2240[45];
extern int fn_12_38704(MwsCreateParams *params);
extern int fn_12_35DB4(int width, int height);
extern s32 fn_12_35548(void *);
extern char lbl_12_rodata_1E18[40];
extern char lbl_12_rodata_1E40[41];
extern void fn_12_23E0C(void *, void *, Sig_fn_12_23E0C_MovieState *);
extern void fn_12_336CC(const void *data, u32 size, void *out);
extern const char lbl_12_rodata_1E6C[0x20];
extern const char lbl_12_rodata_1E8C[];
extern char lbl_12_rodata_1D88[];
extern s32 fn_12_2B358(uptr arg0);
extern const char lbl_12_rodata_2184[];

static inline void mwsfcre_FreeAll(MwsPlayer *player) {
    MwsLibraryWork *work;
    int index;
    void *memory;
    for (index = 0; index < 32; index++) {
        int reverse_index = 31 - index;
        memory = player->allocations[reverse_index];
        if (memory != 0) {
            if (player->arena == 0) {
                work = fn_12_38DBC();
                work->free_fn(work->allocator_object, memory);
            }
            player->allocation_count--;
            player->allocations[reverse_index] = 0;
        }
    }
}

static inline int mwsfcre_CalcFrameSize(int source_width, int source_height) {
    int height;
    int width;
    int luma_size;
    int chroma_size;

    width = (source_width + 15) / 16 * 16;
    height = (source_height + 15) / 16 * 16;
    luma_size = height * ((width + 31) / 32 * 32);
    chroma_size = (height / 2) * ((width / 2 + 31) / 32 * 32);
    return luma_size + chroma_size * 2 + 0x20;
}

/* fzgx:begin fn_12_35E34 */
/* --- rel/movie_module/fn_12_35DDC.c --- */

/* --- rel/movie_module/fn_12_35E34.c --- */

MwsLibraryWork *fn_12_35E34(MwsMallocFn malloc_fn, MwsFreeFn free_fn, void *object) {
    MwsLibraryWork *work;

    work = fn_12_38DBC();
    work->malloc_fn = malloc_fn;
    work->free_fn = free_fn;
    work->allocator_object = object;
    return work;
}
/* fzgx:end fn_12_35E34 */

/* fzgx:begin fn_12_35E84 */
/* --- rel/movie_module/fn_12_35E84.c --- */

typedef struct OutBlock {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
    s32 f7;
} OutBlock;


void fn_12_35E84(uptr arg0, sptr arg1, void *arg2) {
    u32 x;
    OutBlock loc_8;
    u8 loc_28[0x48];
    s32 flag;
    s32 valid;

    x = arg0;
    if (x == 0 || arg2 == 0) {
        MWSFSVM_Error(lbl_12_rodata_1E18);
    } else if (arg1 <= 0) {
        MWSFSVM_Error(lbl_12_rodata_1E40);
    } else {
        memset(&loc_8, 0, sizeof(loc_8));
        fn_12_23E0C((void *)arg0, (void *)arg1, (Sig_fn_12_23E0C_MovieState *)loc_28);
        if ((s8)loc_28[0x00] == 0 || (s8)loc_28[0x01] == 0) {
            *(OutBlock *)arg2 = loc_8;
            ((OutBlock *)arg2)->f0 = 0;
        } else {
            flag = 0;
            if (*(u32 *)(loc_28 + 0x04) == 0) {
                if (*(u32 *)(loc_28 + 0x08) != 0) {
                    if (*(u32 *)(loc_28 + 0x0c) == 0) {
                        flag = 2;
                    }
                }
            } else {
                if (*(u32 *)(loc_28 + 0x0c) == 0) {
                    flag = 3;
                } else {
                    flag = 1;
                }
            }
            loc_8.f1 = flag;
            loc_8.f2 = *(s32 *)(loc_28 + 0x14);
            loc_8.f3 = *(s32 *)(loc_28 + 0x18);
            loc_8.f4 = *(s32 *)(loc_28 + 0x20);
            loc_8.f5 = *(s32 *)(loc_28 + 0x2c);
            loc_8.f6 = (s8)loc_28[0x28];
            fn_12_336CC((const void *)arg0, arg1, &loc_8);
            if (loc_8.f1 == 0) {
                valid = 0;
            } else {
                if (loc_8.f2 * loc_8.f3 > 0x65400) {
                    valid = 0;
                } else {
                    valid = 1;
                }
            }
            loc_8.f0 = valid;
            *(OutBlock *)arg2 = loc_8;
        }
    }
}
/* fzgx:end fn_12_35E84 */

/* fzgx:begin mwSfdDestroy */
void mwSfdDestroy(MwsPlayer *player) {
    if (player != 0) {
        fn_12_390E4(player);
        player->active = 0;
        fn_12_35484(player);
        if (player->sfx != 0)
            fn_12_35D74(player->sfx);
        if (player->loader != 0)
            fn_80057114((uptr)player->loader);
        if (player->stream != 0)
            fn_12_34F64(player->stream);
        if (player->input_sj != 0)
            player->input_sj->interface->destroy(player->input_sj);
        if (player->memory_sj != 0)
            player->memory_sj->interface->destroy(player->memory_sj);
        if (player->sfd != 0 && fn_12_2B6B0((uptr)player->sfd) != 0) {
            fn_12_38A0C(-0x132);
            MWSFSVM_Error(lbl_12_rodata_1E6C);
        }
        fn_12_3B15C(&player->sound);
        mwsfcre_FreeAll(player);
        if (player->allocation_count != 0)
            MWSFSVM_Error(lbl_12_rodata_1E8C);
        memset(player, 0, sizeof(*player));
        player->active = 0;
        player->interface = &lbl_12_data_D38;
    }
}
/* fzgx:end mwSfdDestroy */

/* fzgx:begin fn_12_36208 */
typedef struct { fn_12_36208_MovieModule *value; } ModRef;
typedef struct { const char *value; } MsgRef;


static inline FnFree fn_12_36208_read_pointer(AllocCtx * owner) { return owner->free_fn; }
#pragma opt_dead_assignments off
s32 fn_12_36208(fn_12_36208_MovieModule *m) {
    FnAlloc fzgx_live_;
    void * fzgx_live;
    MovieState *st;
    u32 p = 0;
    AllocCtx *ctx;
    u32 *slot_2;
    u32 *slot;
    u32 ptr2;
    u32 ptr;
    s32 off;
    s32 i = 0;
    const char *base = lbl_12_rodata_1D88;
    MsgRef msg;
    ModRef mm;
    const char * lab_t0;

    msg.value = base;
    mm.value = m;
    st = (MovieState *)((u8 *)mm.value + 0xc);

    off = fn_12_35DB4(mm.value->field_14, mm.value->field_18);

    if (mm.value->count >= 32) {
        lab_t0 = msg.value + 0x6c;
        MWSFSVM_Error(lab_t0);
        ptr = 0;
    } else if (off < 0) {
        ptr = 0;
    } else {
        if (mm.value->field_158 != 0) {
            if (mm.value->field_164 + off > mm.value->field_15c) {
                ptr = 0;
            } else {
                ptr = mm.value->field_160;
                mm.value->field_160 = ptr + off;
                mm.value->field_164 = mm.value->field_164 + off;
            }
        } else {
            ctx = ((AllocCtx *)fn_12_38DBC());
            fzgx_live_ = ctx->alloc;
            ptr = fzgx_live_((ctx->data), off);
        }
        if (ptr != 0) {
            mm.value->arr[mm.value->count] = ptr;
            mm.value->count++;
        }
    }

    if (ptr == 0) {
        lab_t0 = msg.value + 0x11c;
        MWSFSVM_Error(lab_t0);
        for (i = 0; i < 32; i++) {
            slot = &mm.value->arr[31 - i];
            p = *slot;
            if (((0) != (p))) {
                if (mm.value->field_158 == 0) {
                    ctx = ((AllocCtx *)fn_12_38DBC());
                    fzgx_live = ctx->data;
                    fn_12_36208_read_pointer(ctx)(fzgx_live, p);
                }
                mm.value->count--;
                *slot = 0;
            }
        }
        return -1;
    }

    mm.value->field_ac = ptr;
    mm.value->field_b0 = off;

    if (fn_12_35548( (void *)(MovieState *)(st)) == 1) {
        if (mm.value->count >= 32) {
            lab_t0 = msg.value + 0x6c;
            MWSFSVM_Error(lab_t0);
            ptr2 = 0;
        } else {
            if (mm.value->field_158 != 0) {
                if (mm.value->field_164 + 0x20000 > mm.value->field_15c) {
                    ptr2 = 0;
                } else {
                    ptr2 = mm.value->field_160;
                    mm.value->field_160 = ptr2 + 0x20000;
                    mm.value->field_164 = mm.value->field_164 + 0x20000;
                }
            } else {
                ctx = ((AllocCtx *)fn_12_38DBC());
                fzgx_live = ctx->data;
                fzgx_live_ = ctx->alloc;
                ptr2 = fzgx_live_(fzgx_live, 0x20000);
            }
            if (ptr2 != 0) {
                mm.value->arr[mm.value->count] = ptr2;
                mm.value->count++;
            }
        }

        if (ptr2 == 0) {
            lab_t0 = msg.value + 0x140;
            MWSFSVM_Error(lab_t0);
            for (i = 0; i < 32; i++) {
                slot_2 = &mm.value->arr[31 - i];
                p = *slot_2;
                if (((0) != (p))) {
                    if (mm.value->field_158 == 0) {
                        ctx = ((AllocCtx *)fn_12_38DBC());
                        fzgx_live = ctx->data;
                        fn_12_36208_read_pointer(ctx)(fzgx_live, p);
                    }
                    mm.value->count--;
                    *slot_2 = 0;
                }
            }
            return -1;
        }

        mm.value->field_ec = ptr2;
        mm.value->field_f0 = 0x20000;
    } else {
        mm.value->field_ec = 0;
        mm.value->field_f0 = 0;
    }

    return 0;
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_12_36208 */

/* fzgx:begin fn_12_364CC */
#pragma readonly_strings on

static const SfdTransportSetup fn_12_364CC__fn_12_364CC_lbl_12_rodata_1D88 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_A18,
    0, 0, &lbl_12_rodata_EC8, &lbl_12_rodata_A80, &lbl_12_rodata_E90}};
static const SfdTransportSetup fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DAC = {{
    &lbl_12_rodata_B58, 0, &lbl_12_rodata_BD8, 0, 0, 0, &lbl_12_rodata_EC8, 0, 0}};
static const SfdTransportSetup fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DD0 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, 0, 0, 0,
    &lbl_12_rodata_EC8, 0, &lbl_12_rodata_E90}};
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DF4[] = "E2053001 MWSFD_Malloc: cnt over.";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E18[0x28] = "E204161: mwPlyGetHdrInf(): NULL pointer";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E40[] = "E204162: mwPlyGetHdrInf(): bufsize error";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E6C[0x20] = "E20010703E MWSFCRE_DestroySfd: ";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C[] = "E2053005: forgot free.";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_18[0x24] = "E2053003: not enough work: sfx_wk";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_3C[0x28] = "E2053004: not enough work: ainfsj_buf";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_64[0x24] = "E3012102: Buffer format is invalid.";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_88[] = "E1122612 mwPlyCreateSofdec : cprm is NULL.";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_B4[] = "W2000 mwPlyCreateSofdec:can't create handle";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_E0[] = "E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_11C[] = "E2012 mwPlyCreate:can't create SFD";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_140[] = "E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().";
static const char fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_178[] = "E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.";

#pragma section code_type ".fzgxpool"
static void fn_12_364CC_mwsfdcre_layout(void) {
    const void *volatile object; /* fzgx-allow: S2 readonly object first-access order */
    object = &fn_12_364CC__fn_12_364CC_lbl_12_rodata_1D88;
    object = &fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DAC;
    object = &fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DD0;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1DF4;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E18;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E40;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E6C;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_18;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_3C;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_64;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_88;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_B4;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_E0;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_11C;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_140;
    object = fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_178;
}
#pragma section code_type ".text"

static inline void fn_12_364CC_MWSFCRE_DestroySfd(MwsPlayer *player) {
    if (player->loader != 0) fn_80057114((uptr)player->loader);
    if (player->stream != 0) fn_12_34F64(player->stream);
    if (player->input_sj != 0)
        player->input_sj->interface->destroy(player->input_sj);
    if (player->memory_sj != 0)
        player->memory_sj->interface->destroy(player->memory_sj);
    if (player->sfd != 0) {
        if (fn_12_2B6B0((uptr)player->sfd) != 0) {
            fn_12_38A0C(-0x132);
            MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E6C);
        }
    }
    fn_12_3B15C(&player->sound);
    mwsfcre_FreeAll(player);
    if (player->allocation_count != 0) MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C);
    memset(player, 0, sizeof(*player));
    player->active = 0;
    player->interface = &lbl_12_data_D38;
}

static inline void fn_12_364CC_mwSfdDestroy(MWPLY handle) {
    MwsPlayer *player = (MwsPlayer *)handle;
    if (player == 0) {
        return;
    }
    fn_12_390E4(player);
    player->active = 0;
    fn_12_35484(player);
    if (player->sfx != 0) fn_12_35D74(player->sfx);
    fn_12_364CC_MWSFCRE_DestroySfd(player);
}

static inline int mwsfcre_IsValidBufFmt(const MwsCreateParams *params) {
    int valid = 1;
    if (params->buffer_format != 0 && params->buffer_format != 3) {
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_64);
        valid = 0;
    }
    return valid;
}

static inline int mwsfcre_ChkMallocFn(const MwsCreateParams *params) {
    MwsLibraryWork *work = fn_12_38DBC();
    int result = 0;
    if (params->work == 0) {
        if (work->malloc_fn == 0) result = -1;
        if (work->free_fn == 0) result = -1;
    }
    return result;
}

static inline void mwsfcre_InitCompoWork(MwsPlayer *player, const MwsCreateParams *params) {
    long index;
    player->arena = params->work;
    player->arena_size = params->work_size;
    player->arena_cursor = params->work;
    player->arena_used = 0;
    player->allocation_count = 0;
    for (index = 0; index < 32; index++) {
        player->allocations[index] = 0;
    }
}

static inline void mwsfcre_AttachPictureUser(MwsPlayer *player, const char *short_error) {
    MwsPictureUserConfig *config = player->picture_user;
    void *buffer;
    int element_size;
    int skip_count;
    if (config == 0) {
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_140);
    } else {
        skip_count = player->create.frame_count;
        element_size = config->element_size;
        buffer = config->buffer;
        if (config->buffer_size < (skip_count + 3) * element_size) {
            MWSFSVM_Error(short_error);
        } else if ((int)fn_12_38AE0() == 1) {
            fn_12_2A434(player->sfd, buffer, skip_count + 3, element_size);
        }
    }
}

static inline void mwsfcre_SetSfdCond(MwsPlayer *player, MwsLibraryWork *work) {
    double frame_time;
    int frames;
    int pool;
    int frequency;
    void *sfd;

    sfd = player->sfd;
    pool = work->frame_pool;
    frequency = work->video_frequency;
    fn_12_2D888(sfd, 8, 0);
    fn_12_2D888(sfd, 1, 1);
    fn_12_2D888(sfd, 0, 0);
    fn_12_2D888(sfd, 0x17, 4);
    frame_time = 0.5 + (double)(frequency * pool * 1000);
    if ((double)(int)frame_time > frame_time) frames = (int)frame_time - 1;
    else frames = (int)frame_time;
    fn_12_2D888(sfd, 0x2D, frames);
    fn_12_2D888(sfd, 0x2C, frames);
    fn_12_2D888(sfd, 0x2A, frames);
    fn_12_2D888(sfd, 0xF, 2);
    fn_12_2D888(sfd, 0x33, 0);
    fn_12_2D888(sfd, 0xE, 0);
    fn_12_2D888(sfd, 0x1C, 0);
    fn_12_2A5C8(sfd, 5, 0);
}

MwsPlayer *fn_12_364CC(MwsCreateParams *params) {
    MwsLibraryWork *work;
    MwsPlayer *player;
    SfdHandle *sfd;
    SFXHandle *sfx;
    int flow_limit;
    int index;
    int sector_count;
    int maximum_bps;
    int file_type;

    if (params == 0) {
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_88);
        return 0;
    }
    if (mwsfcre_IsValidBufFmt(params) != 1) {
        return 0;
    }
    work = fn_12_38DBC();
    for (index = 0; index < 8; index++) {
        player = &work->players[index];
        if (player->active == 0) break;
    }
    if (index == 8) {
        fn_12_38A0C(-0xB);
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_B4);
        return 0;
    }
    if (mwsfcre_ChkMallocFn(params) == -1) {
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_E0);
        return 0;
    }

    if (player != 0) memset(player, 0, sizeof(*player));
    mwsfcre_InitCompoWork(player, params);

    sfd = fn_12_3763C(player, params);
    player->sfd = sfd;
    if (player->sfd == 0) {
        MWSFSVM_Error(fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_11C);
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    mwsfcre_AttachPictureUser(player, fn_12_364CC__fn_12_364CC_lbl_12_rodata_1E8C__fzgx_offset_178);

    sector_count = params->decoder_count;
    file_type = params->file_type;
    maximum_bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    } else if (file_type == 3) {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    } else {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    }
    mwsfcre_SetSfdCond(player, work);

    player->input_sj = fn_80058498(player->input_buffer, player->input_buffer_size,
                                   player->input_buffer_extra_size);
    if (player->input_sj == 0) {
        MWSFSVM_Error("E2013 mwPlyCreate:can't create SJ");
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    player->memory_sj = fn_80057B9C(0, 0);
    if (player->memory_sj == 0) {
        MWSFSVM_Error("E2020 mwPlyCreate:can't create SJ");
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    player->interface = &lbl_12_data_D38;
    player->flow_limit = flow_limit;
    player->create = *params;
    player->playback_mode = 1;
    player->field_068 = 0;
    player->status = 0;
    player->field_050 = params->composition_mode;
    if (fn_12_2D500(sfd, 3, &player->transport) != 0) player->transport = 0;
    player->field_06C = 1;
    player->concat_play = 0;
    player->concat_stopped = 0;
    player->paused = 0;
    player->field_073 = 0;
    player->field_05C = 0;
    fn_12_3A968(player, 0);
    fn_12_3A960(player, 0);
    player->field_054 = 0;
    player->field_084 = 0;

    player->stream = fn_12_34F84(player->input_sj);
    if (player->stream == 0) {
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    fn_12_38DC8(player);
    player->loader = fn_800571EC(player->input_sj);
    player->entry_count = 0;
    fn_8005710C(player->loader, player->stream);
    if (fn_12_36208((fn_12_36208_MovieModule *)player) == -1) {
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    sfx = fn_12_35D94(player->composition_work, player->composition_work_size,
                      params->width, params->height);
    if (sfx == 0) {
        MWSFSVM_Error("E201185: can't create SfxHn");
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    player->sfx = sfx;
    fn_12_356E8(player, player->create.composition_mode);
    player->additional_info_sj = fn_12_354BC(player);
    if (fn_12_35418(player) != 0) {
        MWSFSVM_Error("E201212 mwPlyCreate: can't set AddInfSJ");
        fn_12_364CC_mwSfdDestroy((MWPLY)player);
        return 0;
    }
    fn_12_353FC(player);
    player->active = 1;
    return player;
}
#pragma readonly_strings reset
/* fzgx:end fn_12_364CC */

/* fzgx:begin MWSFCRE_ResetSfdHn */
int MWSFCRE_ResetSfdHn(MwsPlayer *player) {
    struct mwsfdcre____rodata_0 *data = &(*((struct mwsfdcre____rodata_0 *)&lbl_12_rodata_1D88));

    MwsPictureUserConfig *config;
    int frame_count;
    int element_size;
    void *buffer;
    SfdHandle *sfd;
    sfd = player->sfd;
    if (fn_12_2B358((uptr)sfd) != 0) {
        MWSFSVM_Error((data->reset_stop_failed));
        return -1;
    }
    if (fn_12_249BC(sfd, fn_12_388C4, player) != 0) {
        fn_12_38A0C(-0x12F);
        MWSFSVM_Error((data->reset_error_callback_failed));
        return -1;
    }
    config = player->picture_user;
    if (config == 0) {
        MWSFSVM_Error((data->picture_user_internal_error));
    } else {
        frame_count = player->create.frame_count;
        element_size = config->element_size;
        buffer = config->buffer;
        if (config->buffer_size < (frame_count + 3) * element_size) {
            MWSFSVM_Error((data->create_picture_short_message));
        } else if (((int)fn_12_38AE0()) == 1) {
            fn_12_2A434(player->sfd, buffer, frame_count + 3, element_size);
        }
    }
    return 0;
}
/* fzgx:end MWSFCRE_ResetSfdHn */

/* fzgx:begin fn_12_3763C */
#pragma readonly_strings on

static const SfdTransportSetup fn_12_3763C__fn_12_3763C_lbl_12_rodata_1D88 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_A18,
    0, 0, &lbl_12_rodata_EC8, &lbl_12_rodata_A80, &lbl_12_rodata_E90}};
static const SfdTransportSetup fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DAC = {{
    &lbl_12_rodata_B58, 0, &lbl_12_rodata_BD8, 0, 0, 0, &lbl_12_rodata_EC8, 0, 0}};
static const SfdTransportSetup fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DD0 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, 0, 0, 0,
    &lbl_12_rodata_EC8, 0, &lbl_12_rodata_E90}};
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DF4[] = "E2053001 MWSFD_Malloc: cnt over.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E18[0x28] = "E204161: mwPlyGetHdrInf(): NULL pointer";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E40[] = "E204162: mwPlyGetHdrInf(): bufsize error";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E6C[0x20] = "E20010703E MWSFCRE_DestroySfd: ";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C[] = "E2053005: forgot free.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_18[0x24] = "E2053003: not enough work: sfx_wk";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_3C[0x28] = "E2053004: not enough work: ainfsj_buf";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_64[0x24] = "E3012102: Buffer format is invalid.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_88[] = "E1122612 mwPlyCreateSofdec : cprm is NULL.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_B4[] = "W2000 mwPlyCreateSofdec:can't create handle";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_E0[] = "E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_11C[] = "E2012 mwPlyCreate:can't create SFD";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_140[] = "E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_178[] = "E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.";


static MwsPlayerInterfaceTable fn_12_3763C__fn_12_3763C_lbl_12_data_D38 = {
    {0, 0, 0},
    {fn_12_3ABE0, fn_12_3AA58, (void (*)(void))mwSfdDestroy, (void (*)(void))fn_12_39930, (void (*)(void))fn_12_3901C,
     (void (*)(void))fn_12_3A264, (void (*)(void))fn_12_39F48, (void (*)(void))mwSfdPause, (void (*)(void))fn_12_39EF8,
     (void (*)(void))fn_12_39EA4, (void (*)(void))fn_12_39E54, (void (*)(void))fn_12_39E00, (void (*)(void))fn_12_3916C,
     (void (*)(void))fn_12_393F0}};
static SfdCreateConfig fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_44 = {
    {&fn_12_3763C__fn_12_3763C_lbl_12_rodata_1D88, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800},
    3, 0x2D0, 0x240, 3, 0, 0};
static SfdCreateConfig fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_88 = {
    {&fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DAC, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800},
    3, 0x2D0, 0x240, 3, 0, 0};
static SfdCreateConfig fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_CC = {
    {&fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DD0, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800},
    3, 0x2D0, 0x240, 3, 0, 0};
static SfdMpvParameters fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110 = {0xC0, 0xF0, 0x160, 0x1E0, 0, 0x160, 0x1E0, 4, 0};
static SfdAdxtParameters fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134 = {0x5DCC, 0x120, 0, 2, 0xBB80, 0xC1C0, 0};
static long fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_150 = 0x800;

static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0;
#ifdef __MWERKS__
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4;
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_8;
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_C;
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10;
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14;
#else
FZGX_OWNER(lbl_12_bss_1B9B0);
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4 (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0x4))
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_8 (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0x8))
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_C (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0xC))
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10 (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0x10))
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14 (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0x14))
#endif
static long fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18;
#ifdef __MWERKS__
static int fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C;
#else
FZGX_OWNER(lbl_12_bss_1B9B0);
#define fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C (*(int *)(lbl_12_bss_1B9B0__fzgx_owner + 0x1C))
#endif
static unsigned char *fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20;

static const u32 fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1B4[2] = {0x3FE00000, 0}; /* 0.5 */
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1BC[] = "E2013 mwPlyCreate:can't create SJ";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1E0[] = "E2020 mwPlyCreate:can't create SJ";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_204[] = "E201185: can't create SfxHn";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_220[] = "E201212 mwPlyCreate: can't set AddInfSJ";
static const u32 fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_248[3] = {0, 0x43300000, 0x80000000}; /* pad + int-to-double bias */
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_254[] = "E0203261: MWSFCRE_ResetSfdHn: SFD_Stop() failed.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_288[] = "E0203262: MWSFCRE_ResetSfdHn: SFD_SetErrFn() failed.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_2C0[0x38] = "E02120503: mwPlyAttachPicUsrBuf(): bufsize is short.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184[0x28] = "E206011: MwsfdCrePrm: illigal buffmt.";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_28[0x1C] = "E2053002: not enough work";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_44[0x2C] = "E20010703C mwPlyCreateSofdec: create error";
static const char fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_70[0x28] = "E20010703D mwPlyCreateSofdec: set errcb";

#pragma section code_type ".fzgxpool"
static void fn_12_3763C_mwsfdcre_layout(void) {
    const void *volatile object; /* fzgx-allow: S2 readonly object first-access order */
    object = &fn_12_3763C__fn_12_3763C_lbl_12_rodata_1D88;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DAC;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DD0;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DF4;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E18;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E40;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E6C;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_18;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_3C;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_64;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_88;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_B4;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_E0;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_11C;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_140;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_178;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1B4;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1BC;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_1E0;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_204;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_220;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_248;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_254;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_288;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_1E8C__fzgx_offset_2C0;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_28;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_44;
    object = fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_70;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_8;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_C;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_44;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_88;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_CC;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134;
    object = &fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_150;
}
#pragma section code_type ".text"

static inline void *mwsfcre_Alloc(MwsPlayer *player, long size) {
    MwsLibraryWork *work;
    void *memory;
    if (player->allocation_count >= 32) {
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_1DF4);
        return 0;
    }
    if (size < 0) return 0;
    if (player->arena != 0) {
        if (player->arena_used + size > player->arena_size) {
            memory = 0;
        } else {
            memory = player->arena_cursor;
            player->arena_cursor += size;
            player->arena_used += size;
        }
    } else {
        work = fn_12_38DBC();
        memory = work->malloc_fn(work->allocator_object, size);
    }
    if (memory != 0) {
        player->allocations[player->allocation_count] = memory;
        player->allocation_count++;
    }
    return memory;
}

static inline int mwsfcre_CnvBufFmt(int format) {
    int result;
    switch (format) {
    case 0: result = 3; break;
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = 3; break;
    default:
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184);
        result = 3;
        break;
    }
    return result;
}

static inline int mwsfcre_MallocFrmTbl(MwsPlayer *player, const MwsCreateParams *params, void **frame_buffers) {
    int result = 0;
    int frame_count = params->frame_count;
    int frame_size;
    int index;
    int width;
    int height;

    width = params->width;
    height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0)
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184);
    frame_size = mwsfcre_CalcFrameSize(width, height);
    for (index = 0; index < frame_count; index++) {
        frame_buffers[index] = mwsfcre_Alloc(player, frame_size);
        if (frame_buffers[index] == 0) result = -1;
    }
    return result;
}

static inline void *mwsfcre_MallocWk(MwsPlayer *player, long work_size) {
    long size = work_size;
    return mwsfcre_Alloc(player, size);
}

static inline void *mwsfcre_MallocX(MwsPlayer *player, int size) {
    return mwsfcre_Alloc(player, size);
}

#pragma opt_dead_assignments off
SfdHandle *fn_12_3763C(MwsPlayer *player, MwsCreateParams *params) {
    int frame_height;
    int frame_width;
    int table_frames;
    void *shared_work;
    void *stream_work;
    int frame_result;
    MwsPictureUserWork *picture_user_work;
    void *decoder_work;
    void *video_work;
    void *filename_work;
    int file_type;
    void *audio_stream_buffer;
    void *audio_decoder_work;
    int frame_count;
    int width;
    int height;
    MwsReferenceBuffers references;
    void *frame_buffers[16];
    SfdCreateConfig create;
    SfdHandle *sfd;
    int frame_size;
    int rfb_result;
    int output_format;
    int allocation_size;
    MwsPictureUserConfig *picture_user;
    int current_height;
    int current_width;
    int sector_count;
    int bps;

    file_type = params->file_type;
    frame_count = params->frame_count;
    width = params->width;
    height = params->height;
    sector_count = params->decoder_count;

    bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4 = 0;
    } else if (file_type == 3) {
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14 = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4 = 0;
    } else {
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14 = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 = 0;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10 = 0x5DCC;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0 = 0x5F0C;
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4 = 0xC1C0;
    }

    table_frames = params->frame_count;
    frame_width = params->width;
    frame_height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0) {
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184);
    }
    frame_size = mwsfcre_CalcFrameSize(frame_width, frame_height);
    fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_C = frame_size * 2;
    fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_8 = table_frames * frame_size;

    allocation_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 + fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14 + fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10 + 0x20;
    shared_work = mwsfcre_Alloc(player, allocation_size);
    allocation_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C + 0x40;
    stream_work = mwsfcre_Alloc(player, allocation_size);
    rfb_result = fn_12_38340(player, params, &references);
    frame_result = mwsfcre_MallocFrmTbl(player, params, frame_buffers);

    allocation_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0;
    audio_stream_buffer = mwsfcre_Alloc(player, allocation_size);
    allocation_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_4;
    audio_decoder_work = mwsfcre_Alloc(player, allocation_size);
    picture_user_work = mwsfcre_MallocX(player, sizeof(*picture_user_work));
    decoder_work = mwsfcre_MallocWk(player, 0x4000);
    video_work = mwsfcre_MallocWk(player, 0x700);
    filename_work = mwsfcre_MallocX(player, 0x100);
    if (shared_work == 0 || stream_work == 0 || rfb_result != 0 ||
        frame_result != 0 || audio_stream_buffer == 0 || audio_decoder_work == 0 ||
        picture_user_work == 0 || decoder_work == 0 ||
        filename_work == 0 || video_work == 0) {
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_28);
        mwsfcre_FreeAll(player);
        return 0;
    }

    fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20 = (unsigned char *)(((uptr)stream_work + 0x3F) & ~(uptr)0x3F);
    current_width = params->width;
    current_height = params->height;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.chroma_width = (((current_width / 2) + 31) / 32) * 32;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.chroma_height = current_height / 2;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.width = current_width;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.height = current_height;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.reference_buffer = 0;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.maximum_width = current_width;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.maximum_height = current_height;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.frame_count = frame_count;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110.frame_buffer = 0;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134.stream_buffer = audio_stream_buffer;
    fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134.decoder_buffer = audio_decoder_work;

    switch (file_type) {
    case 1:
        create = fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_44;
        player->input_buffer = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20;
        player->input_buffer_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    case 2:
        create = fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_88;
        player->input_buffer = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20;
        player->input_buffer_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    case 3:
        create = fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_CC;
        player->input_buffer = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20;
        player->input_buffer_size = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_1C - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    }
    create.buffer.ring_alignment = fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_150;
    if (fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 != 0) {
        fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 - fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18 % fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_150;
    }

    output_format = mwsfcre_CnvBufFmt(params->buffer_format);
    create.buffer.memory = shared_work;
    create.buffer.buffer_sizes[0] = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_18;
    create.buffer.buffer_sizes[1] = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_14;
    create.buffer.buffer_sizes[2] = fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_10;
    create.picture_user_buffer_minimum = frame_count;
    create.maximum_width = width;
    create.maximum_height = height;
    create.video_output_format = output_format;
    create.handle_memory = decoder_work;
    create.handle_memory_size = 0x4000;
    fn_12_2A6FC(&fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110, (uptr *)references.buffers, (uptr *)frame_buffers);
    switch (file_type) {
    case 1:
        fn_12_2145C(&fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134);
        break;
    case 2:
    case 3:
        break;
    }
    sfd = fn_12_2BCF4(&create, 0);
    if (sfd == 0) {
        fn_12_38A0C(-0x131);
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_44);
        return 0;
    }
    if (fn_12_249BC(sfd, fn_12_388C4, player) != 0) {
        fn_12_38A0C(-0x12F);
        MWSFSVM_Error(fn_12_3763C__fn_12_3763C_lbl_12_rodata_2184__fzgx_offset_70);
        return 0;
    }
    player->filename = filename_work;
    player->filename_capacity = 0x100;
    player->picture_user_work = picture_user_work;
    player->picture_user_header_size = sizeof(picture_user_work->header);
    player->picture_user_write = 0;
    player->picture_user_read = 0;
    picture_user = &player->internal_picture_user;
    picture_user->buffer = picture_user_work->element_buffer;
    picture_user->buffer_size = sizeof(picture_user_work->element_buffer);
    picture_user->element_size = 0x40;
    player->picture_user = picture_user;
    return sfd;
}
#pragma opt_dead_assignments reset
#pragma readonly_strings reset
/* fzgx:end fn_12_3763C */

/* fzgx:begin fn_12_38340 */
static inline void *fn_12_38340_mwsfcre_Alloc(MwsPlayer *player, long size) {
    MwsLibraryWork *work;
    void *memory;
    if (player->allocation_count >= 32) {
        MWSFSVM_Error(lbl_12_rodata_1DF4);
        return 0;
    }
    if (size < 0) return 0;
    if (player->arena != 0) {
        if (player->arena_used + size > player->arena_size) {
            memory = 0;
        } else {
            memory = player->arena_cursor;
            player->arena_cursor += size;
            player->arena_used += size;
        }
    } else {
        work = fn_12_38DBC();
        memory = work->malloc_fn(work->allocator_object, size);
    }
    if (memory != 0) {
        player->allocations[player->allocation_count] = memory;
        player->allocation_count++;
    }
    return memory;
}

int fn_12_38340(MwsPlayer *player, MwsCreateParams *params, MwsReferenceBuffers *references) {
    int result = 0;
    int frame_size;

    frame_size = mwsfcre_CalcFrameSize(params->width, params->height);
    references->buffers[0] = fn_12_38340_mwsfcre_Alloc(player, frame_size);
    references->buffers[1] = fn_12_38340_mwsfcre_Alloc(player, frame_size);
    if (references->buffers[0] == 0 || references->buffers[1] == 0) result = -1;
    return result;
}
/* fzgx:end fn_12_38340 */

/* fzgx:begin fn_12_3858C */
/* --- rel/movie_module/fn_12_3858C.c --- */



void fn_12_3858C(MovieModule* module) {
    void* movie;
    void* player;
    MovieRequest request;

    movie = module->movie;
    player = module->player;
    if (movie != NULL) {
        if (movie == module->movie_data) {
            request.flags = 1;
            request.movie = movie;
            request.data = module->movie_data_5;
            request.data_size = module->movie_data_6;
            request.data_type = 0;
            request.data_flags = 0;
        } else if (movie == module->movie_data_alt) {
            request.flags = 0;
            request.movie = movie;
            request.data = module->movie_data_alt_1;
            request.data_size = module->movie_data_alt_2;
            request.data_type = module->movie_data_alt_3;
            request.data_flags = 0;
        } else {
            request.flags = module->movie_data_1;
            request.movie = movie;
            request.data = module->movie_data_2;
            request.data_size = module->movie_data_3;
            request.data_type = module->movie_data_4;
            request.data_flags = 0;
        }
        if (fn_12_2B188(player, &request) != 0) {
            fn_12_38A0C(-0x138);
            MWSFSVM_Error(lbl_12_rodata_221C);
        }
    }
}
/* fzgx:end fn_12_3858C */

/* fzgx:begin fn_12_38680 */
/* --- rel/movie_module/fn_12_38680.c --- */

typedef struct MovieResource {
    u8 pad[8];
    u32 field_8;
    u32 field_c;
} MovieResource;

static inline u32 resource_offset(MovieResource *movie) {
    u32 offset;

    offset = ((u32)fn_12_35DB4(movie->field_8, movie->field_c));
    if (fn_12_35548(movie) == 1) {
        offset += 0x20000;
    }
    return offset;
}

u32 fn_12_38680(MovieResource *movie) {
    u32 base;

    if (movie == 0) {
        MWSFSVM_Error(lbl_12_rodata_2240);
        return 0;
    }

    base = ((u32)fn_12_38704((MwsCreateParams *)movie));
    return base + resource_offset(movie);
}
/* fzgx:end fn_12_38680 */

/* fzgx:begin fn_12_38704 */


#pragma use_lmw_stmw on
#pragma opt_propagation off

/* Adds up the sizes fn_12_3763C allocates for these parameters; work_<off> are the sizes fn_12_3763C keeps at
 * lbl_12_bss_1B9B0+<off>. MWCC folds a sum's constants only within one type, so the int, long and u32 terms keep
 * retail's three separate constants (0x20, 0x840, 0x4800). */
int fn_12_38704(params)
MwsCreateParams *params;
{
    int frame_count;
    long work_1C;
    int work_18;
    int work_10;
    u32 work_00;
    u32 work_04;
    int height;
    int width;
    int work_14;
    int bps;
    int file_type;
    int sector_count;
    int frame_size;
    int work_08;
    int work_0C;

    sector_count = params->decoder_count;
    file_type = params->file_type;
    bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        work_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        work_18 = 0;
        work_14 = 0;
        work_10 = 0;
        work_00 = 0;
        work_04 = 0;
    } else if (file_type == 3) {
        work_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        work_14 = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        work_18 = 0;
        work_10 = 0;
        work_00 = 0;
        work_04 = 0;
    } else {
        work_1C = sector_count * (bps / 8 / 0x800 * 0x800);
        work_14 = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        work_18 = 0;
        work_10 = 0x5DCC;
        work_00 = 0x5F0C;
        work_04 = 0xC1C0;
    }

    frame_count = params->frame_count;
    width = params->width;
    height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0) {
        MWSFSVM_Error(lbl_12_rodata_2184);
    }
    frame_size = mwsfcre_CalcFrameSize(width, height);
    work_0C = frame_size * 2;
    work_08 = frame_count * frame_size;
    return work_18 + work_14 + work_10 + 0x20 + work_1C + 0x40 + 0x800 + work_0C + work_08 + work_00 + work_04 + 0x4000 +
           0x700 + 0x100;
}
#pragma opt_propagation reset
/* fzgx:end fn_12_38704 */
