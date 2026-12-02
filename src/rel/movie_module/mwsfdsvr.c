#include "types.h"
#include "sofdec/mwsfdlib_state.h"
#include "layout_check.h"

/* The player's runs of bytes the TU never names: the pointers cre's MwsPlayer holds there widen on LP64
 * (mwsfdcre.c's layout; MWS_PLAYER_SIZE in mwsfdlib_state.h is its size). */
#if FZGX_RETAIL_LAYOUT
#define MWS_PLAYER_HEAD_PAD 0x34
#define MWS_PLAYER_BODY_PAD 157
#define MWS_PLAYER_SUPPLY_PAD 0xC0
#define MWS_PLAYER_TAIL_PAD 0x24
#else
#define MWS_PLAYER_HEAD_PAD 0x3C
#define MWS_PLAYER_BODY_PAD 197
#define MWS_PLAYER_SUPPLY_PAD 0x168
#define MWS_PLAYER_TAIL_PAD 0x28
#endif

typedef struct MwsSupply MwsSupply;

typedef struct MwsSupplyInterface {
    void *reserved[5];
    void (*start)(MwsSupply *supply);
} MwsSupplyInterface;

struct MwsSupply {
    const MwsSupplyInterface *interface;
};

typedef void (*SJErrorCallback)(void *object, int error);

typedef void (*MwsServerBorderCallback)(void *object);

typedef struct SfdHandle SfdHandle;

typedef struct ADXStream ADXStream;

typedef struct LSC LSC;

typedef struct fn_12_3A888_SJ fn_12_3A888_SJ;

typedef struct fn_12_3A888_SJCK {
    unsigned char *data;
    long len;
} fn_12_3A888_SJCK;

typedef struct fn_12_3A888_SJInterface fn_12_3A888_SJInterface;

struct fn_12_3A888_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_12_3A888_SJ *sj);
    const void *(*get_uuid)(fn_12_3A888_SJ *sj);
    void (*reset)(fn_12_3A888_SJ *sj);
    void (*get_chunk)(fn_12_3A888_SJ *sj, long channel, long max_size, fn_12_3A888_SJCK *chunk);
    void (*unget_chunk)(fn_12_3A888_SJ *sj, int channel, fn_12_3A888_SJCK *chunk);
    void (*put_chunk)(fn_12_3A888_SJ *sj, int channel, fn_12_3A888_SJCK *chunk);
    int (*get_num_data)(fn_12_3A888_SJ *sj, int channel);
    int (*is_get_chunk)(fn_12_3A888_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_12_3A888_SJ *sj, SJErrorCallback callback, void *object);
};

struct fn_12_3A888_SJ {
    const fn_12_3A888_SJInterface *interface;
};

typedef struct fn_12_3A888_MwsStHandle {
    int active;
    unsigned char reserved_004[8];
    fn_12_3A888_SJ *stream;
    int element_id;
    void *backend;
} fn_12_3A888_MwsStHandle;

typedef struct fn_12_3A888_MwsPlayer fn_12_3A888_MwsPlayer;

struct fn_12_3A888_MwsPlayer {
    const void *interface;
    int active;
    int status;
    unsigned char reserved_00C[MWS_PLAYER_HEAD_PAD];
    SfdHandle *sfd;
    ADXStream *stream;
    void *transport;
    LSC *loader;
    unsigned char reserved_050[12];
    int sleeping_server;
    int in_mwply_server;
    int in_sfd_server;
    int decoder_server_active;
    unsigned char reserved_070[0x04];
    signed char concat_play;
    signed char terminating_supply;
    signed char paused;
    unsigned char reserved_073[MWS_PLAYER_BODY_PAD];
    const char *filename;
    int filename_capacity;
    int start_requested;
    int file_offset;
    int file_length;
    int file_end_position;
    MwsSupply *supply;
    unsigned char reserved_1D4[MWS_PLAYER_SUPPLY_PAD];
    fn_12_3A888_MwsStHandle sound;
    unsigned char reserved_204[MWS_PLAYER_TAIL_PAD];
};
typedef char fn_12_3A888_player_size_check[sizeof(fn_12_3A888_MwsPlayer) == MWS_PLAYER_SIZE ? 1 : -1];

/* The enter/leave server border callbacks. Retail keeps them in the work's header at 0x40; the LP64 header
 * (mwsfdlib_state.h) has no room for pointers there, so they sit at MWS_WORK_BORDERS_OFFSET. */
typedef struct MwsServerBorders {
    MwsServerBorderCallback enter_server;
    void *enter_server_object;
    MwsServerBorderCallback leave_server;
    void *leave_server_object;
} MwsServerBorders;

#ifdef __MWERKS__
#define MWS_WORK_BORDERS MwsServerBorders borders;
#define MWS_BORDERS(work) (&(work)->borders)
#else
#define MWS_WORK_BORDERS unsigned char reserved_04C[0x10];
#define MWS_BORDERS(work) ((MwsServerBorders *)((u8 *)(work) + MWS_WORK_BORDERS_OFFSET))
#endif

typedef struct MwsLibraryWork {
    int reserved_000;
    float frame_rate;
    int max_width;
    int decoder_count;
    int server_mode;
    unsigned char reserved_014[0x10];
    int sleeping_server;
    unsigned char reserved_028[MWS_WORD_USE_PICTURE_USER_DATA * 4 - 0x28];
    int use_picture_user_data;
    int pause_border;
    MWS_WORK_BORDERS
    int reserved_050;
    s32 server_flag;
    s32 server_lock;
    unsigned char reserved_05C[0x08];
    int error_code;
    MWS_WORK_TAIL_PAD
    fn_12_3A888_MwsPlayer players[8];
} MwsLibraryWork;
typedef char mwssvr_players_check[LAYOUT_OFFSETOF(MwsLibraryWork, players) == MWS_WORK_HEADER ? 1 : -1];
typedef char mwssvr_error_check[LAYOUT_OFFSETOF(MwsLibraryWork, error_code) == MWS_WORD_ERROR_CODE * 4 ? 1 : -1];
typedef char mwssvr_pic_check[LAYOUT_OFFSETOF(MwsLibraryWork, use_picture_user_data) == MWS_WORD_USE_PICTURE_USER_DATA * 4 ? 1 : -1];

typedef struct fn_12_3AC70_MovieObject fn_12_3AC70_MovieObject;
typedef struct fn_12_3ACD0_MovieObject fn_12_3ACD0_MovieObject;
typedef struct fn_12_3ADC4_MovieObject fn_12_3ADC4_MovieObject;
typedef struct Sig_fn_12_2CC24_MovieModuleState {
    u8 _pad_0[0x44];
    u32 field_44;
} Sig_fn_12_2CC24_MovieModuleState;

typedef struct Sig_fn_12_2CD44_MovieModuleState {
    u8 _pad_0[0x44];
    u32 field_44;
    u32 field_48;
} Sig_fn_12_2CD44_MovieModuleState;

/* The TU's string pool from lbl_12_rodata_2D28. The messages read here all lie in
   lbl_12_rodata_2D5C, 0x34 bytes in: outside MWCC the view starts at that object, so it does not
   rely on the link keeping 2D5C after 2D28. */
#ifdef __MWERKS__
#define MWSFDSVR_POOL_SKIP 0
#else
#define MWSFDSVR_POOL_SKIP 0x34
#endif
struct mwsfdsvr____rodata_0 {
    unsigned char padding_0[92 - MWSFDSVR_POOL_SKIP];
    const char start_failed[41];
    unsigned char padding_133[3];
    const char link_failed[42];
    unsigned char padding_178[2];
    const char terminate_failed[46];
};

typedef struct fn_12_3ABE0_2_MovieObject fn_12_3ABE0_2_MovieObject;
typedef struct fn_12_3ACD0_2_MovieObject fn_12_3ACD0_2_MovieObject;
typedef struct SJ SJ;

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJInterface SJInterface;

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

typedef struct MwsStHandle MwsStHandle;

struct MwsStHandle {
    int active;
    unsigned char reserved_004[0x08];
    SJ *stream;
    int element_id;
    void *backend;
};

typedef struct MwsPlayer MwsPlayer;

struct MwsPlayer {
    const void *interface;
    int active;
    int status;
    unsigned char reserved_00C[MWS_PLAYER_HEAD_PAD];
    SfdHandle *sfd;
    void *stream;
    void *transport;
    LSC *loader;
    unsigned char reserved_050[12];
    int sleeping_server;
    int in_mwply_server;
    int in_sfd_server;
    int decoder_server_active;
    unsigned char reserved_070[0x04];
    signed char concat_play;
    signed char terminating_supply;
    signed char paused;
    unsigned char reserved_073[MWS_PLAYER_BODY_PAD];
    const char *filename;
    int filename_capacity;
    int start_requested;
    int file_offset;
    int file_length;
    int file_end_position;
    MwsSupply *supply;
    unsigned char reserved_1D4[MWS_PLAYER_SUPPLY_PAD];
    MwsStHandle sound;
    unsigned char reserved_204[MWS_PLAYER_TAIL_PAD];
};
typedef char mwssvr_player_size_check[sizeof(MwsPlayer) == MWS_PLAYER_SIZE ? 1 : -1];
typedef MwsPlayer Sig_fn_12_3A9A0_MovieObject;
typedef MwsPlayer fn_12_3AA58_MovieObject;
#ifdef __MWERKS__
extern s32 lbl_12_bss_1B9DC[52];
#define MWSFD_INIT_FLAG (lbl_12_bss_1B9DC[0])
#else
#include "sofdec/mwsfdlib_state.h"
#define MWSFD_INIT_FLAG (lbl_12_bss_1B9DC.fields.mwsfd_init_flag)
#endif
extern u32 *fn_12_38DBC(void);
extern s32 fn_12_34C44(s32 *state);
extern u32 fn_12_3AA58(fn_12_3AA58_MovieObject *self);
extern int SFD_IsSvrWait(void);
extern u32 lbl_12_bss_1CC58;
extern u32 lbl_12_bss_1CC5C;
extern void fn_12_2CD6C(void);
extern u32 fn_8004E580(void);
extern u32 fn_12_3AB00(void *);
extern int fn_12_34CC8(void);
extern void fn_12_34CA8(int state);
#ifdef __MWERKS__
extern struct mwsfdsvr____rodata_0 lbl_12_rodata_2D28;
#else
#define lbl_12_rodata_2D28 (*(struct mwsfdsvr____rodata_0 *)lbl_12_rodata_2D5C)
#endif
extern int fn_12_34C84(void);
extern void fn_12_34C64(int lock);
extern int fn_80056BE0(LSC *loader);
extern s32 fn_12_38A0C(s32 arg);
extern void fn_12_3858C(MwsPlayer *player);
extern void fn_12_3500C(MwsPlayer *player);
extern int fn_12_342B8(LSC *loader);
extern void MWSFSVM_Error(const char *message, ...);
extern int MWSST_GetStat(MwsStHandle *handle);
extern void MWSST_Pause(MwsStHandle *handle, int paused);
extern s32 fn_12_34E90(void *stream);
extern s32 fn_12_34FD0(void *stream);
extern s32 fn_12_34EE4(void *stream);
extern void fn_12_34F04(void *stream, const char *filename, void *directory, int offset,
                        int end_position);
extern int fn_12_2DA6C(SfdHandle *handle);
extern int fn_12_23280(void *arg0);
extern int fn_12_2B2E4(SfdHandle *handle);
extern void fn_12_39A18(MwsPlayer *player);
extern void mwSfdPause(MwsPlayer *player, int paused);
extern void fn_8004EC14(void);
extern void fn_12_34B64(void);
extern void fn_12_341BC(void);
extern void fn_12_341C0(void);
extern int fn_12_2CC24(Sig_fn_12_2CC24_MovieModuleState *);
extern u32 fn_12_2CD44(Sig_fn_12_2CD44_MovieModuleState *);
extern int fn_12_3AE84(MwsPlayer *player);
extern uptr lbl_12_bss_1CC60;
extern u8 lbl_12_rodata_2D5C[180];
extern u32 fn_12_3A9A0(Sig_fn_12_3A9A0_MovieObject * arg0);

/* fzgx:begin fn_12_3A888 */
/* --- rel/movie_module/fn_12_3A888.c --- */









static inline void mwsfd_SetSleepBdr(fn_12_3A888_MwsPlayer *player, int value) {
    MwsLibraryWork *work = ((MwsLibraryWork *)fn_12_38DBC());
    player->sleeping_server = value;
    work->sleeping_server = value;
}

static inline void mwsfd_ClrSleepBdr(fn_12_3A888_MwsPlayer *player) { mwsfd_SetSleepBdr(player, 0); }

static inline void mwsfd_SleepLoop(fn_12_3A888_MwsPlayer *player) {
    int i;
    for (i = 0; i < 10; i++) {
        mwsfd_SetSleepBdr(player, 1);
        fn_8004EC14();
        mwsfd_ClrSleepBdr(player);
        if (player->in_mwply_server == 0)
            break;
    }
}

void fn_12_3A888(fn_12_3A888_MwsPlayer *player) {
    fn_12_341C0();
    mwsfd_SetSleepBdr(player, 1);
    fn_12_34B64();
    mwsfd_ClrSleepBdr(player);
    fn_12_341BC();
    if (player->in_mwply_server == 1)
        mwsfd_SleepLoop(player);
}
/* fzgx:end fn_12_3A888 */

/* fzgx:begin fn_12_3A92C */
/* --- rel/movie_module/fn_12_3A92C.c --- */


s32 fn_12_3A92C(void) {
    MwsLibraryWork *object = ((MwsLibraryWork *)fn_12_38DBC());
    return object->server_flag != 1;
}
/* fzgx:end fn_12_3A92C */

/* fzgx:begin fn_12_3A960 */
/* --- rel/movie_module/fn_12_3A960.c --- */
void fn_12_3A960(MwsPlayer *object, u32 value) {
    object->in_sfd_server = value;
}
/* fzgx:end fn_12_3A960 */

/* fzgx:begin fn_12_3A968 */
/* --- rel/movie_module/fn_12_3A968.c --- */
/* --- rel/movie_module/fn_12_3A968.c --- */
void fn_12_3A968(MwsPlayer *self, s32 value) {
    self->in_mwply_server = value;
}
/* fzgx:end fn_12_3A968 */

/* fzgx:begin fn_12_3A970 */
/* --- rel/movie_module/fn_12_3A970.c --- */

void fn_12_3A970(u32 arg0) {
    uptr t0;
    t0 = ((uptr)fn_12_38DBC());
    ((MwsLibraryWork *)t0)->server_flag = arg0;
}
/* fzgx:end fn_12_3A970 */

/* fzgx:begin fn_12_3A9A0 */
/* --- rel/movie_module/fn_12_3A9A0.c --- */


#pragma opt_dead_assignments off
#pragma opt_lifetimes off
u32 fn_12_3A9A0(Sig_fn_12_3A9A0_MovieObject * arg0) {
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: one register carries both the pointer and the
   32-bit value here; split apart (the #else) MWCC swaps r30/r31. */
    uptr v0;
    uptr v1;
    int t0;
    u32 t1;
    u32 t2;
    v0 = (uptr)((MwsPlayer *)arg0)->sfd;
    arg0->in_mwply_server = 1;
    v1 = (uptr)(arg0);
    if (arg0->active != 1) {
    v1 = 0;
    arg0->in_mwply_server = 0;
    } else {
    v1 = v0;
    lbl_12_bss_1CC60 = (uptr)(arg0);
    arg0->in_sfd_server = 1;
    t0 = fn_12_2CC24((Sig_fn_12_2CC24_MovieModuleState *)v1);
    v1 = t0;
    v1 = 0;
    arg0->in_sfd_server = v1;
    if ((s32)arg0->status == 0) {
    arg0->decoder_server_active = v1;
    } else {
    v1 = (uptr)(arg0);
    arg0->decoder_server_active = 1;
    t1 = ((u32)fn_12_3AE84( (MwsPlayer *)v1));
    v1 = t1;
    }
    v1 = v0;
    arg0->in_mwply_server = 0;
    t2 = fn_12_2CD44((Sig_fn_12_2CD44_MovieModuleState *)v1);
    v1 = t2;
    v1 = ((u32)((1 - v1) | (v1 - 1)) >> 31);
    }
#else
    uptr v0;
    u32 v1;
    int t0;
    u32 t1;
    u32 t2;
    v0 = (uptr)((MwsPlayer *)arg0)->sfd;
    arg0->in_mwply_server = 1;
    if (arg0->active != 1) {
    v1 = 0;
    arg0->in_mwply_server = 0;
    } else {
    lbl_12_bss_1CC60 = (uptr)(arg0);
    arg0->in_sfd_server = 1;
    t0 = fn_12_2CC24((Sig_fn_12_2CC24_MovieModuleState *)v0);
    v1 = t0;
    v1 = 0;
    arg0->in_sfd_server = v1;
    if ((s32)arg0->status == 0) {
    arg0->decoder_server_active = v1;
    } else {
    arg0->decoder_server_active = 1;
    t1 = ((u32)fn_12_3AE84( (MwsPlayer *)arg0));
    v1 = t1;
    }
    arg0->in_mwply_server = 0;
    t2 = fn_12_2CD44((Sig_fn_12_2CD44_MovieModuleState *)v0);
    v1 = t2;
    v1 = ((u32)((1 - v1) | (v1 - 1)) >> 31);
    }
#endif
    return v1;
}
#pragma opt_lifetimes reset

#pragma opt_dead_assignments reset
/* fzgx:end fn_12_3A9A0 */

/* fzgx:begin fn_12_3AA58 */
u32 fn_12_3AA58(fn_12_3AA58_MovieObject *self) {
    if (MWSFD_INIT_FLAG != 1) {
        return 0;
    }
    if (self == 0) {
        MWSFSVM_Error((const char *)lbl_12_rodata_2D5C);
        return 0;
    }
    if (self->active != 1) {
        return 0;
    }
    if (self->in_mwply_server == 1) {
        return 0;
    }
    if (((MwsLibraryWork *)fn_12_38DBC())->sleeping_server == 1) {
        return 0;
    }
    return fn_12_3A9A0( (Sig_fn_12_3A9A0_MovieObject *)(fn_12_3AA58_MovieObject *)(self));
}
/* fzgx:end fn_12_3AA58 */

/* fzgx:begin fn_12_3AB00 */
typedef struct fn_12_3AB00_MovieObject {
    u8 pad[0x68];
} fn_12_3AB00_MovieObject;



#pragma opt_lifetimes off
u32 fn_12_3AB00(void *unused) {
    MwsLibraryWork *manager;
    MwsLibraryWork *manager2;
    fn_12_3AB00_MovieObject *movie;
    register s32 result;
    void (*callback)(void *);
    void *arg;

    if (MWSFD_INIT_FLAG != 1) {
        return 0;
    }

    manager = ((MwsLibraryWork *)fn_12_38DBC());
    if (fn_12_34C44(&manager->server_flag) == 0) {
        return 0;
    }

    manager2 = ((MwsLibraryWork *)fn_12_38DBC());
    callback = MWS_BORDERS(manager2)->enter_server;
    arg = MWS_BORDERS(manager2)->enter_server_object;
    if (callback != 0) {
        callback(arg);
    }

    result = 0;
    movie = (fn_12_3AB00_MovieObject *)manager;
    do {
        if ((u8 *)movie + MWS_WORK_HEADER != 0) {
            fn_12_3AA58( (fn_12_3AA58_MovieObject *)((fn_12_3AB00_MovieObject *)((u8 *)movie + MWS_WORK_HEADER)));
        }
        result++;
        movie = (fn_12_3AB00_MovieObject *)((u8 *)movie + MWS_PLAYER_SIZE);
    } while (result < 8);

    manager2 = ((MwsLibraryWork *)fn_12_38DBC());
    manager2->server_flag = 0;
    {
        u32 raw = SFD_IsSvrWait();
        result = ((1 - raw) | (raw - 1)) >> 31;
    }
    manager2 = ((MwsLibraryWork *)fn_12_38DBC());
    callback = MWS_BORDERS(manager2)->leave_server;
    arg = MWS_BORDERS(manager2)->leave_server_object;
    if (callback != 0) {
        callback(arg);
    }
    return result;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_12_3AB00 */

/* fzgx:begin fn_12_3ABE0 */


void fn_12_3ABE0(void) {
    MwsLibraryWork *movie;

    lbl_12_bss_1CC58++;
    lbl_12_bss_1CC5C++;

    if (MWSFD_INIT_FLAG == 1) {
        movie = ((MwsLibraryWork *)fn_12_38DBC());
        if (fn_12_34C44(&movie->server_lock)) {
            if (MWSFD_INIT_FLAG == 1) {
                fn_12_2CD6C();
            }
            movie->server_lock = 0;
        }
    }
}
/* fzgx:end fn_12_3ABE0 */

/* fzgx:begin fn_12_3AC70 */
s32 fn_12_3AC70(fn_12_3AC70_MovieObject *self) {
    s32 result = 0;

    if (((s32)fn_8004E580()) == 1) {
        if (((MwsLibraryWork *)fn_12_38DBC())->server_mode != 1) {
            result = ((s32)fn_12_3AB00(self));
        }
    }

    return result;
}
/* fzgx:end fn_12_3AC70 */

/* fzgx:begin fn_12_3ACD0 */


#pragma opt_lifetimes off
s32 fn_12_3ACD0(fn_12_3ACD0_2_MovieObject *self) {
    register s32 result;

    result = 0;
    if (((s32)fn_8004E580()) == 1) {
        if (((MwsLibraryWork *)fn_12_38DBC())->server_mode == 1) {
            result = ((s32)fn_12_3AB00(self));
        }
    } else {
        MwsLibraryWork *movie;
        result = fn_12_34CC8();
        lbl_12_bss_1CC58++;
        lbl_12_bss_1CC5C++;

        if (MWSFD_INIT_FLAG == 1) {
            MwsLibraryWork *movie;
            movie = ((MwsLibraryWork *)fn_12_38DBC());
            if (fn_12_34C44(&movie->server_lock)) {
                if (MWSFD_INIT_FLAG == 1) {
                    fn_12_2CD6C();
                }
                movie->server_lock = 0;
            }
        }

        fn_12_34CA8(result);
        result = ((s32)fn_12_3AB00(self));
    }

    return result;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_12_3ACD0 */

/* fzgx:begin fn_12_3ADC4 */
/* --- rel/movie_module/fn_12_3ADC4.c --- */
s32 fn_12_3ADC4(fn_12_3ADC4_MovieObject *self) {
    int state;
    MwsLibraryWork *manager;

    if ((s32)fn_8004E580() == 1) {
        state = fn_12_34CC8();
        lbl_12_bss_1CC58++;
        lbl_12_bss_1CC5C++;
        if (MWSFD_INIT_FLAG == 1) {
            manager = (MwsLibraryWork *)fn_12_38DBC();
            if (fn_12_34C44(&manager->server_lock)) {
                if (MWSFD_INIT_FLAG == 1) {
                    fn_12_2CD6C();
                }
                manager->server_lock = 0;
            }
        }
        fn_12_34CA8(state);
        return 0;
    }

    return 0;
}
/* fzgx:end fn_12_3ADC4 */

/* fzgx:begin fn_12_3AE84 */
/* --- rel/movie_module/fn_12_3AE84.c --- */
int fn_12_3AE84(MwsPlayer *player) {
    const char * fzgx_live;
    struct mwsfdsvr____rodata_0 *data = &lbl_12_rodata_2D28;

    struct { int value; } callback_result;
    SfdHandle *sfd;
    switch ((*(int volatile *)&(player->status)) /* Retail reloads this field. */) {
    case 1: {
        int stream_result;
        sfd = player->sfd;
        if (player->start_requested == 1) {
            callback_result.value = fn_12_34C84();
            if (fn_12_34E90(player->stream) == 2) {
                stream_result = -1;
            } else {
                if (player->supply != 0) {
                    player->supply->interface->start(player->supply);
                }
                fn_12_34F04(player->stream, player->filename, (void *)(uptr)player->file_offset,
                            player->file_length, player->file_end_position);
                if (fn_12_34EE4(player->stream) == -1) {
                    player->status = 4;
                    fn_12_38A0C(-0x66);
                    MWSFSVM_Error((data->start_failed), player->filename);
                    player->start_requested = 0;
                    stream_result = -1;
                } else {
                    fn_12_3858C(player);
                    stream_result = 1;
                }
            }
            if (stream_result == 1)
                player->start_requested = 0;
            fn_12_34C64(callback_result.value);
        }
        if (player->sound.active == 1) {
            MwsStHandle *sound = &player->sound;
            int sfd_status = fn_12_2DA6C(player->sfd);
            int sound_status = MWSST_GetStat(sound);
            if (sfd_status == 3 && sound_status == 2) {
                fn_12_39A18(player);
                if (player->paused == 0)
                    mwSfdPause(player, 0);
                if (player->concat_play == 1 && fn_12_23280(player->sfd) != 0) {
                    fzgx_live = data->link_failed;
                    MWSFSVM_Error((fzgx_live));
                }
                if (player->paused == 0)
                    MWSST_Pause(sound, 0);
            }
        } else if (fn_12_2DA6C((player->sfd)) == 3) {
            fn_12_39A18(player);
            if (player->paused == 0)
                mwSfdPause(player, 0);
            if (player->concat_play == 1 && fn_12_23280(player->sfd) != 0) {
                fzgx_live = data->link_failed;
                MWSFSVM_Error((fzgx_live));
            }
        }
        {
            int sfd_status = fn_12_2DA6C(sfd);
            if (sfd_status == 4 || sfd_status == 6) {
                player->status = 2;
            }
        }
        break;
    }
    case 2:
        sfd = player->sfd;
        if (player->terminating_supply == 1) {
            if (fn_80056BE0(player->loader) == 0) {
                if (fn_12_2B2E4(sfd) != 0) {
                    MWSFSVM_Error((data->terminate_failed));
                }
                player->terminating_supply = 0;
            }
        }
        if (fn_12_2DA6C(sfd) == 6)
            player->status = 3;
        break;
    case 0:
    case 3:
        break;
    }
    if (player->stream != 0 && fn_12_34FD0(player->stream) != 0) {
        player->status = 4;
    }
    if (player->loader != 0 && fn_12_342B8(player->loader) == 1) {
        player->status = 4;
    }
    fn_12_3500C(player);
    return 0;
}
/* fzgx:end fn_12_3AE84 */
