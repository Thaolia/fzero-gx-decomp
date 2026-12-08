#include "types.h"
#include "sofdec/mwsfdlib_state.h"
#include "sofdec/mws_library_work.h"
#pragma readonly_strings on
typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdHandle SfdHandle;

extern void MWSFSVM_Error(const char *format, ...);
extern void *memset(void *, int, unsigned long);
extern int sprintf(char *s, const char *format, ...);
extern void mwSfdDestroy(void *);
extern void fn_12_34DB4(void);
extern void fn_12_34CEC(void);
extern void fn_12_34D50(void);
extern void fn_12_35DBC(void);
extern void fn_80057378(void);
extern int fn_12_24B80(void);
extern void ADXT_Finish(void);
extern int fn_12_34FFC(void);
extern void fn_8005870C(void);
extern void fn_80057CC4(void);
extern void fn_80058630(void);
extern void fn_12_34E2C(void);

extern const SfdTransportInterface lbl_12_rodata_B58; /* SFD_tr_in_mem */
extern const SfdTransportInterface lbl_12_rodata_B90; /* SFD_tr_sd_mps */
extern const SfdTransportInterface lbl_12_rodata_BD8; /* SFD_tr_vd_mpv */
extern const SfdTransportInterface lbl_12_rodata_EC8; /* SFD_tr_vo_manu */
extern const SfdTransportInterface lbl_12_rodata_A18; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface lbl_12_rodata_A80; /* SFD_tr_ao_auto_p */
extern const SfdTransportInterface lbl_12_rodata_E90; /* SFD_tr_uo */

typedef struct SfdTransportRegistry {
    const SfdTransportInterface *entries[15];
} SfdTransportRegistry;
typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int timer_source;
} SfdLibraryConfig;
/* The objects of this TU, in retail order. */
static const char lbl_12_rodata_2270[0x54] = "\nMWSFD/GC Ver.2.73 Build:May  9 2003 15:17:37\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";
static const SfdTransportRegistry lbl_12_rodata_22C4 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_EC8,
    &lbl_12_rodata_A18, &lbl_12_rodata_A80, &lbl_12_rodata_E90,
    0, 0, 0, 0, 0, 0, 0, 0
}};
static const SfdLibraryConfig lbl_12_rodata_2300 = {&lbl_12_rodata_22C4, 0xEA24};
static const int lbl_12_rodata_2308[1] = {0x228};
#ifdef __MWERKS__
int lbl_12_bss_1B9D8 = 0;
int lbl_12_bss_1B9DC = 0;
SfdHandle *lbl_12_bss_1B9E0 = 0;
void *lbl_12_bss_1B9E4 = 0;
char lbl_12_bss_1B9E8[128];
int lbl_12_bss_1BA68;
int lbl_12_bss_1BA6C[16];
MwsLibraryWork lbl_12_bss_1BAAC;
const char *lbl_12_bss_1CC54;
#define MWSFDLIB_LIBWORK lbl_12_bss_1BAAC
#define MWSFDLIB_INIT_FLAG lbl_12_bss_1B9DC
#define MWSFDLIB_WORDS ((u32 *)&lbl_12_bss_1BAAC)
#else
/* The port links each definition alone: the error state is one MwsfdLibBss (mwsfdsvr.c reads its first word)
 * and the library work one array with the version string pointer in its last aligned slot. */
int lbl_12_bss_1B9D8;
MwsfdLibBss lbl_12_bss_1B9DC;
u32 lbl_12_bss_1BAAC[MWSFDLIB_WORK_WORDS] __attribute__((aligned(16)));
#define lbl_12_bss_1B9E0 (lbl_12_bss_1B9DC.fields.view_sdk_mwsfd_err_sfdhn.mwsfd_err_sfdhn)
#define lbl_12_bss_1B9E4 (lbl_12_bss_1B9DC.fields.view_sdk_mwsfd_err_mwsfdhn.mwsfd_err_mwsfdhn)
#define lbl_12_bss_1B9E8 (lbl_12_bss_1B9DC.fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr)
#define lbl_12_bss_1BA68 (lbl_12_bss_1B9DC.fields.view_sdk_mwg_sfd_errcnt.mwg_sfd_errcnt)
#define lbl_12_bss_1BA6C (lbl_12_bss_1B9DC.fields.view_sdk_mwg_sfd_errcode.mwg_sfd_errcode)
#define lbl_12_bss_1CC54 (*(const char **)((u8 *)lbl_12_bss_1BAAC + MWSFDLIB_WORK_VERSTR_OFFSET))
#define MWSFDLIB_LIBWORK (*(MwsLibraryWork *)lbl_12_bss_1BAAC)
#define MWSFDLIB_WORDS lbl_12_bss_1BAAC
#define MWSFDLIB_INIT_FLAG (lbl_12_bss_1B9DC.fields.mwsfd_init_flag)
#endif

/* Invented helper (inlined into fn_12_388C4): its definition reaches the error string before the counter and
 * the code array, which is the order retail's .bss has; see docs/TU_COLLAPSE.md (r710). */
static void fn_12_388C4_format(int error, const char *format) {
    sprintf(lbl_12_bss_1B9E8, format, error);
}

/* fzgx:begin fn_12_388C4 */
/* --- rel/movie_module/fn_12_388C4.c --- */
typedef void *SfdCallbackObject;

extern SfdHandle *fn_12_3A7D8(void *player);

void fn_12_388C4(SfdCallbackObject object, int error) {
    void *player = (void *)object;
    if (player != 0) {
        SfdHandle *sfd = fn_12_3A7D8(player);
        lbl_12_bss_1B9E4 = player;
        lbl_12_bss_1B9E0 = sfd;
    } else {
        lbl_12_bss_1B9E4 = 0;
        lbl_12_bss_1B9E0 = 0;
    }
    if (error != 0) {
        int count = lbl_12_bss_1BA68;
        lbl_12_bss_1BA6C[count] = error;
        if (count < 15) {
            lbl_12_bss_1BA68 = count + 1;
        }
    }
    switch (error) {
    case 0xFFFFFFFD:
    case 0xFFFFFFFE:
        fn_12_388C4_format(error, "DATA ERROR(%08X)");
        break;
    case 0xFF000F17:
    case 0xFF000F18:
        fn_12_388C4_format(error, "SFD ERROR(%08X): width, height of cprm is short.");
        break;
    case 0xFF000F1C:
        fn_12_388C4_format(error, "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of creation parameter.");
        break;
    default:
        fn_12_388C4_format(error, "SFD ERROR(%08X)");
        break;
    }
    MWSFSVM_Error(lbl_12_bss_1B9E8);
}
/* fzgx:end fn_12_388C4 */

/* fzgx:begin fn_12_38A0C */
/* --- rel/movie_module/fn_12_38A0C.c --- */

s32 fn_12_38A0C(s32 arg) {
    MWSFDLIB_WORDS[MWS_WORD_ERROR_CODE] = arg;
    return arg & ~(-(s32)(arg == 0));
}
/* fzgx:end fn_12_38A0C */

/* fzgx:begin fn_12_38A2C */
/* --- rel/movie_module/fn_12_38A2C.c --- */
typedef struct MoviePlayer {
    void *interface;
    s32 active;
} MoviePlayer;

typedef struct Movie {
    u8 pad[MWS_WORK_HEADER];
    MoviePlayer player;
    u8 tail[MWS_PLAYER_SIZE - MWS_WORK_HEADER - sizeof(MoviePlayer)];
} Movie;

void fn_12_38A2C(void) {
    Movie *movie = (Movie *)MWSFDLIB_WORDS;
    int i;

    if (--lbl_12_bss_1B9D8 == 0) {
        for (i = 0; i < 8; i++) {
            MoviePlayer *player = &movie[i].player;
            if (player->active == 1) {
                mwSfdDestroy(player);
            }
        }
        fn_12_34DB4();
        fn_12_34CEC();
        fn_12_34D50();
        fn_12_35DBC();
        fn_80057378();
        fn_12_24B80();
        ADXT_Finish();
        fn_12_34FFC();
        fn_8005870C();
        fn_80057CC4();
        fn_80058630();
        fn_12_34E2C();
    }
}
/* fzgx:end fn_12_38A2C */

/* fzgx:begin fn_12_38AD0 */
/* --- rel/movie_module/fn_12_38AD0.c --- */
u32 fn_12_38AD0(void) {
    return MWSFDLIB_WORDS[MWS_WORD_PAUSE_BORDER];
}
/* fzgx:end fn_12_38AD0 */

/* fzgx:begin fn_12_38AE0 */
/* --- rel/movie_module/fn_12_38AE0.c --- */
u32 fn_12_38AE0(void) {
    return MWSFDLIB_WORDS[MWS_WORD_USE_PICTURE_USER_DATA];
}
/* fzgx:end fn_12_38AE0 */

/* fzgx:begin fn_12_38AF0 noprologue */
#include "types.h"
#include "sofdec/mwsfdlib_state.h"
#include "sofdec/mws_library_work.h"

/* mwPlyInitSfdFx (mwsfdlib.c, CRI Sofdec middleware), GX version. The TU's objects
 * are defined under their retail names; donor names are in the comments. */

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct MwsInitParam {
    float frame_rate;
    int max_width;
    int decoder_count;
    int field_0C;
} MwsInitParam;

extern int lbl_12_bss_1CC5C; /* mwg_vcnt */

extern void MWSFSVM_Error(const char *message, ...);
extern void fn_12_34E4C(void);               /* MWSFSVM_Init */
extern void fn_800411F4(void);               /* ADXT_Init */
extern void fn_80058680(void);               /* SJRBF_Init */
extern void fn_80057D0C(void);               /* SJMEM_Init */
extern void fn_80058754(void);               /* SJUNI_Init */
extern int fn_12_35004(void);                /* MWSTM_InitStatic */
extern void *memset(void *, int, unsigned long);
extern void fn_12_3A970(int enabled);        /* MWSFSVR_SetMwsfdSvrFlg */
extern int fn_12_24D68(const char *version, int handle_size); /* SFD_IsVersionCompatible */
extern int fn_12_24C48(SfdLibraryConfig *config);            /* SFD_Init */
extern void fn_12_388C4(void *object, int error);              /* MWSFLIB_SfdErrFunc */
extern int fn_12_249BC(void *handle, void (*callback)(void *, int), void *object); /* SFD_SetErrFn */
extern void fn_12_3A3CC(void *player, int condition, int value); /* MWSFD_SetCond */
extern void fn_8005741C(void);               /* LSC_Init */
extern void fn_12_38D94(void *arg0, void *arg1); /* mwsflib_LscErrFunc */
extern void fn_800566BC(void (*callback)(void *, void *), void *object); /* LSC_EntryErrFunc */
extern void fn_12_35E04(void);               /* MWSFSFX_Init */
extern int fn_12_3ADC4(void *object);        /* MWSFSVR_VsyncThrdProc */
extern int fn_12_3ACD0(void *object);        /* MWSFSVR_MainThrdProc */
extern int fn_12_3AC70(void *object);        /* MWSFSVR_IdleThrdProc */
extern void fn_12_34DE4(int id, int (*function)(void *), void *object); /* MWSFSVM_EntryIdVfunc */
extern void fn_12_34D1C(int (*function)(void *), void *object);          /* MWSFSVM_EntryMainFunc */
extern void fn_12_34D80(int (*function)(void *), void *object);          /* MWSFSVM_EntryIdleFunc */

static inline int MWSFLIB_SetErrCode(int error) {
    MWSFDLIB_LIBWORK.error_code = error;
    if (error == 0) {
        return 0;
    }
    return error;
}

static int mwPlySfdInit(int timer_source) {
    SfdLibraryConfig sfd_parameters;
    int result;

    sfd_parameters = lbl_12_rodata_2300;
    sfd_parameters.timer_source = timer_source;
    if (fn_12_24D68("1.852", 0x29D8) != 1) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        result = -1;
    } else if (fn_12_24C48(&sfd_parameters) != 0) {
        result = MWSFLIB_SetErrCode(-0x12D);
    } else if (fn_12_249BC(0, fn_12_388C4, 0) != 0) {
        result = MWSFLIB_SetErrCode(-0x12F);
    } else {
        result = 0;
    }
    return result;
}

static void mwsflib_SetLibPrm(void *library, MwsInitParam *parameter) {
    MwsLibraryWork *work = (MwsLibraryWork *)library;
    if (parameter != 0) {
        work->frame_rate = parameter->frame_rate;
        work->max_width = parameter->max_width;
        work->decoder_count = parameter->decoder_count;
        work->server_mode = parameter->field_0C;
    } else {
        work->frame_rate = 59.94f;
        work->max_width = 1;
        work->decoder_count = 1;
        work->server_mode = 0;
    }
}

static inline void mwsflib_InitLibWork(MwsInitParam *parameter) {
    MwsLibraryWork *work;

    work = &MWSFDLIB_LIBWORK;
    memset(work, 0, sizeof(MWSFDLIB_LIBWORK));
    fn_12_3A970(0);
    work->server_lock = 0;
    mwsflib_SetLibPrm(work, parameter);
    work->use_picture_user_data = 1;
    work->pause_border = 1;
}

void fn_12_38AF0(MwsInitParam *parameter) {
    if (parameter == 0) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    lbl_12_bss_1CC54 = lbl_12_rodata_2270;
    fn_12_34E4C();
    parameter->decoder_count -= 2;
    if (parameter->decoder_count < 0) {
        parameter->decoder_count = 0;
    }
    if (lbl_12_bss_1B9D8 == 0) {
        fn_800411F4();
        fn_80058680();
        fn_80057D0C();
        fn_80058754();
        if (fn_12_35004() != 0) {
            MWSFLIB_SetErrCode(-0x65);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can't init GSC");
        }
        mwsflib_InitLibWork(parameter);
        lbl_12_bss_1CC5C = 0;
        if (mwPlySfdInit((int)(0.5 + parameter->frame_rate * 1000.0f)) != 0) {
            MWSFSVM_Error("ERR20010421A : mwPlyInitSfdFx");
        }
        MWSFDLIB_INIT_FLAG = 1;
        fn_12_3A3CC(0, 0x1B, parameter->frame_rate);
        fn_12_3A3CC(0, 7, 1);
        fn_8005741C();
        fn_800566BC(fn_12_38D94, 0);
        fn_12_35E04();
        fn_12_34DE4(2, fn_12_3ADC4, 0);
        fn_12_34D1C(fn_12_3ACD0, 0);
        fn_12_34D80(fn_12_3AC70, 0);
    }
    lbl_12_bss_1B9D8++;
}
/* fzgx:end fn_12_38AF0 */

/* fzgx:begin fn_12_38D94 */
/* --- rel/movie_module/fn_12_38D94.c --- */
/* --- rel/movie_module/fn_12_38D94.c --- */

void fn_12_38D94(void *arg0, void *arg1) {
    MWSFSVM_Error(arg1);
}
/* fzgx:end fn_12_38D94 */

/* fzgx:begin fn_12_38DBC */
/* --- rel/movie_module/fn_12_38DBC.c --- */

u32 *fn_12_38DBC(void) {
    return MWSFDLIB_WORDS;
}
/* fzgx:end fn_12_38DBC */
