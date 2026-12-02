#include "types.h"
#include "fzgx_interior.h"
#include "sofdec/mwsfdlib_state.h"
typedef struct SfdTransportInterface SfdTransportInterface;

/* The TU's string pool from lbl_12_rodata_2270. The messages read here all lie in the text words
   of lbl_12_rodata_22C4 from 0x48 on (0x9C bytes in): outside MWCC the view starts at that text, so it
   does not rely on the link keeping 22C4 after 2270, nor on 22C4's pointer members being 4 bytes. */
#ifdef __MWERKS__
#define MWSFDLIB_POOL_SKIP 0
#else
#include "sofdec/mwsfdlib_rodata.h"
#define MWSFDLIB_POOL_SKIP 0x9C
#endif
struct mwsfdlib____rodata_0 {
    union {
        unsigned char padding_extent[429 - MWSFDLIB_POOL_SKIP];
        struct {
            unsigned char padding_sdk_data_error[156 - MWSFDLIB_POOL_SKIP];
            const char data_error[17];
        } view_sdk_data_error;
        struct {
            unsigned char padding_sdk_creation_small[176 - MWSFDLIB_POOL_SKIP];
            const char creation_small[94];
        } view_sdk_creation_small;
        struct {
            unsigned char padding_sdk_read_buffer_small[228 - MWSFDLIB_POOL_SKIP];
            const char read_buffer_small[81];
        } view_sdk_read_buffer_small;
        struct {
            unsigned char padding_sdk_frame_pool_invalid[320 - MWSFDLIB_POOL_SKIP];
            const char frame_pool_invalid[109];
        } view_sdk_frame_pool_invalid;
    } fields;
};

typedef struct SfdHandle SfdHandle;

extern void MWSFSVM_Error(const char *format, ...);
extern void *memset(void *, int, unsigned long);
#ifdef __MWERKS__
extern struct mwsfdlib____rodata_0 lbl_12_rodata_2270;
#else
#define lbl_12_rodata_2270 (*(struct mwsfdlib____rodata_0 *)lbl_12_rodata_22C4.text)
#endif
extern u32 lbl_12_bss_1B9D8;
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_12_bss_1BAAC[MWSFDLIB_WORK_WORDS];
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

/* fzgx:begin fn_12_388C4 */
/* --- rel/movie_module/fn_12_388C4.c --- */
typedef void *SfdCallbackObject;




extern SfdHandle *fn_12_3A7D8(void *player);


void fn_12_388C4(SfdCallbackObject object, int error) {
    struct mwsfdlib____rodata_0 *data = &lbl_12_rodata_2270;

    MwsfdLibBss *bss = MWSFDLIB_BSS;

    void *player = (void *)object;
    if (player != 0) {
        SfdHandle *sfd = fn_12_3A7D8(player);
        (bss->fields.view_sdk_mwsfd_err_mwsfdhn.mwsfd_err_mwsfdhn) = player;
        (bss->fields.view_sdk_mwsfd_err_sfdhn.mwsfd_err_sfdhn) = sfd;
    } else {
        (bss->fields.view_sdk_mwsfd_err_mwsfdhn.mwsfd_err_mwsfdhn) = 0;
        (bss->fields.view_sdk_mwsfd_err_sfdhn.mwsfd_err_sfdhn) = 0;
    }
    if (error != 0) {
        int *errcode = bss->fields.view_sdk_mwg_sfd_errcode.mwg_sfd_errcode;
        int count = bss->fields.view_sdk_mwg_sfd_errcnt.mwg_sfd_errcnt;
        errcode += count;
        *errcode = error;
        if (count < 15) {
            bss->fields.view_sdk_mwg_sfd_errcnt.mwg_sfd_errcnt = count + 1;
        }
    }
    switch (error) {
    case 0xFFFFFFFD:
    case 0xFFFFFFFE:
        sprintf((bss->fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr),
                (data->fields.view_sdk_data_error.data_error), error);
        break;
    case 0xFF000F17:
    case 0xFF000F18:
        sprintf((bss->fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr),
                (data->fields.view_sdk_creation_small.creation_small), error);
        break;
    case 0xFF000F1C:
        sprintf((bss->fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr),
                (data->fields.view_sdk_read_buffer_small.read_buffer_small), error);
        break;
    default:
        sprintf((bss->fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr),
                (data->fields.view_sdk_frame_pool_invalid.frame_pool_invalid), error);
        break;
    }
    MWSFSVM_Error((bss->fields.view_sdk_mwg_sfd_errstr.mwg_sfd_errstr));
}
/* fzgx:end fn_12_388C4 */

/* fzgx:begin fn_12_38A0C */
/* --- rel/movie_module/fn_12_38A0C.c --- */

s32 fn_12_38A0C(s32 arg) {
    lbl_12_bss_1BAAC[MWS_WORD_ERROR_CODE] = arg;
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
    Movie *movie = (Movie *)lbl_12_bss_1BAAC;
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
    return lbl_12_bss_1BAAC[MWS_WORD_PAUSE_BORDER];
}
/* fzgx:end fn_12_38AD0 */

/* fzgx:begin fn_12_38AE0 */
/* --- rel/movie_module/fn_12_38AE0.c --- */
u32 fn_12_38AE0(void) {
    return lbl_12_bss_1BAAC[MWS_WORD_USE_PICTURE_USER_DATA];
}
/* fzgx:end fn_12_38AE0 */

/* fzgx:begin fn_12_38AF0 noprologue */
#include "types.h"
#include "sofdec/mwsfdlib_state.h"
#pragma readonly_strings on

/* mwPlyInitSfdFx (mwsfdlib.c, CRI Sofdec middleware), GX version. The TU's objects
 * are defined under their retail names; donor names are in the comments. */

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportRegistry {
    const SfdTransportInterface *entries[15];
} SfdTransportRegistry;

typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int timer_source;
} SfdLibraryConfig;

typedef struct MwsInitParam {
    float frame_rate;
    int max_width;
    int decoder_count;
    int field_0C;
} MwsInitParam;

typedef struct MwsLibraryWork {
    int field_00;
    float frame_rate;
    int max_width;
    int decoder_count;
    int field_10;
    unsigned char reserved_014[MWS_WORK_RESERVED_014];
    int use_picture_user_data;
    int pause_border;
    unsigned char reserved_040[0x18];
    int field_58;
    unsigned char reserved_05C[0x08];
    int error_code;
    MWS_WORK_TAIL_PAD
    unsigned char players[8][MWS_PLAYER_SIZE];
} MwsLibraryWork;
#ifndef __MWERKS__
typedef char mwslibwork_players_check[__builtin_offsetof(MwsLibraryWork, players) == MWS_WORK_HEADER ? 1 : -1];
typedef char mwslibwork_error_check[__builtin_offsetof(MwsLibraryWork, error_code) == MWS_WORD_ERROR_CODE * 4 ? 1 : -1];
typedef char mwslibwork_pic_check[__builtin_offsetof(MwsLibraryWork, use_picture_user_data) == MWS_WORD_USE_PICTURE_USER_DATA * 4 ? 1 : -1];
typedef char mwslibwork_pause_check[__builtin_offsetof(MwsLibraryWork, pause_border) == MWS_WORD_PAUSE_BORDER * 4 ? 1 : -1];
#endif

extern const SfdTransportInterface lbl_12_rodata_B58; /* SFD_tr_in_mem */
extern const SfdTransportInterface lbl_12_rodata_B90; /* SFD_tr_sd_mps */
extern const SfdTransportInterface lbl_12_rodata_BD8; /* SFD_tr_vd_mpv */
extern const SfdTransportInterface lbl_12_rodata_EC8; /* SFD_tr_vo_manu */
extern const SfdTransportInterface lbl_12_rodata_A18; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface lbl_12_rodata_A80; /* SFD_tr_ao_auto_p */
extern const SfdTransportInterface lbl_12_rodata_E90; /* SFD_tr_uo */

#ifdef __MWERKS__
/* mwsfd_ver_str */
static const char fn_12_38AF0__lbl_12_rodata_2270[0x54] =
    "\nMWSFD/GC Ver.2.73 Build:May  9 2003 15:17:37\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";
/* mwsfd_trentry */
static const SfdTransportRegistry fn_12_38AF0__lbl_12_rodata_22C4 = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_EC8,
    &lbl_12_rodata_A18, &lbl_12_rodata_A80, &lbl_12_rodata_E90,
    0, 0, 0, 0, 0, 0, 0, 0
}};
/* mwsfd_initsfdpara */
static const SfdLibraryConfig fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_3C = {&fn_12_38AF0__lbl_12_rodata_22C4, 0xEA24};
/* mwsfd_siz_mwplyhn */
static const int fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_44[1] = {0x228};
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_48[] = "DATA ERROR(%08X)";
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_5C[] = "SFD ERROR(%08X): width, height of cprm is short.";
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_90[] =
    "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of creation parameter.";
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_EC[] = "SFD ERROR(%08X)";
/* compatible_version */
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_FC[] = "1.852";
/* incompatible_version */
static const char fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_104[] = "E011081 mwPlySfdInit: Not compatible SFD Version.";
#else
/* The data unit owns these objects; the per-function names alias them. */
FZGX_OWNER(lbl_12_rodata_2270);
#define fn_12_38AF0__lbl_12_rodata_2270 ((const char *)lbl_12_rodata_2270__fzgx_owner)
#define fn_12_38AF0__lbl_12_rodata_22C4 (*(const SfdTransportRegistry *)lbl_12_rodata_22C4.registry)
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_3C (*(const SfdLibraryConfig *)&lbl_12_rodata_22C4.config)
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_44 (&lbl_12_rodata_22C4.siz_mwplyhn)
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_48 (lbl_12_rodata_22C4.text + (0x48 - 0x48))
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_5C (lbl_12_rodata_22C4.text + (0x5C - 0x48))
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_90 (lbl_12_rodata_22C4.text + (0x90 - 0x48))
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_EC (lbl_12_rodata_22C4.text + (0xEC - 0x48))
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_FC (lbl_12_rodata_22C4.text + (0xFC - 0x48))
#define fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_104 (lbl_12_rodata_22C4.text + (0x104 - 0x48))
#endif

#ifdef __MWERKS__
static int fn_12_38AF0__lbl_12_bss_1B9D8;                       /* mwsfd_init_cnt */
static int fn_12_38AF0__lbl_12_bss_1B9DC;                       /* mwsfd_init_flag */
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_12_bss_1B9D8);
#define fn_12_38AF0__lbl_12_bss_1B9D8 (*(int *)(lbl_12_bss_1B9D8__fzgx_owner + 0x0))
#define fn_12_38AF0__lbl_12_bss_1B9DC (lbl_12_bss_1B9DC.fields.mwsfd_init_flag)
#endif
#ifdef __MWERKS__
static unsigned char fn_12_38AF0__lbl_12_bss_1B9DC__fzgx_offset_4[0xCC];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_12_bss_1B9DC);
#define fn_12_38AF0__lbl_12_bss_1B9DC__fzgx_offset_4 (*(unsigned char (*)[204])(lbl_12_bss_1B9DC__fzgx_owner + 0x4))
#endif
#ifdef __MWERKS__
static MwsLibraryWork fn_12_38AF0__lbl_12_bss_1BAAC;            /* mwsfd_libwork */
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_12_bss_1BAAC);
#define fn_12_38AF0__lbl_12_bss_1BAAC (*(MwsLibraryWork *)(lbl_12_bss_1BAAC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
static const char *fn_12_38AF0__lbl_12_bss_1BAAC__fzgx_offset_11A8; /* cri_verstr_ptr */
#else
#define fn_12_38AF0__lbl_12_bss_1BAAC__fzgx_offset_11A8 (*(const char **)(lbl_12_bss_1BAAC__fzgx_owner + MWSFDLIB_WORK_VERSTR_OFFSET))
#endif

extern int lbl_12_bss_1CC5C; /* mwg_vcnt */

#pragma section code_type ".fzgxpool"
static void mwsfdlib_layout(void) {
    const void *volatile object; /* fzgx-allow: S2 TU object first-access order */
    volatile float f; /* fzgx-allow: S2 TU literal first-use order */
    volatile double d; /* fzgx-allow: S2 TU literal first-use order */
    object = &fn_12_38AF0__lbl_12_bss_1B9D8;
    object = &fn_12_38AF0__lbl_12_bss_1B9DC;
    object = fn_12_38AF0__lbl_12_bss_1B9DC__fzgx_offset_4;
    object = &fn_12_38AF0__lbl_12_bss_1BAAC;
    object = &fn_12_38AF0__lbl_12_bss_1BAAC__fzgx_offset_11A8;
    object = fn_12_38AF0__lbl_12_rodata_2270;
    object = &fn_12_38AF0__lbl_12_rodata_22C4;
    object = &fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_3C;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_44;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_48;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_5C;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_90;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_EC;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_FC;
    object = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_104;
    f = 59.94f;
    object = "E1122611 mwPlyInitSfdFx: iprm is NULL.";
    object = "E2005 mwPlyInitSfdFx: can't init GSC";
    d = 0.5;
    f = 1000.0f;
    object = "ERR20010421A : mwPlyInitSfdFx";
}
#pragma section code_type ".text"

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
    fn_12_38AF0__lbl_12_bss_1BAAC.error_code = error;
    if (error == 0) {
        return 0;
    }
    return error;
}

static inline void mwsflib_SetLibPrm(void *library, MwsInitParam *parameter) {
    MwsLibraryWork *work = (MwsLibraryWork *)library;
    if (parameter != 0) {
        work->frame_rate = parameter->frame_rate;
        work->max_width = parameter->max_width;
        work->decoder_count = parameter->decoder_count;
        work->field_10 = parameter->field_0C;
    } else {
        work->frame_rate = 59.94f;
        work->max_width = 1;
        work->decoder_count = 1;
        work->field_10 = 0;
    }
}

static inline void mwsflib_InitLibWork(MwsInitParam *parameter) {
    MwsLibraryWork *work;

    work = &fn_12_38AF0__lbl_12_bss_1BAAC;
    memset(work, 0, sizeof(fn_12_38AF0__lbl_12_bss_1BAAC));
    fn_12_3A970(0);
    work->field_58 = 0;
    mwsflib_SetLibPrm(work, parameter);
    work->use_picture_user_data = 1;
    work->pause_border = 1;
}

static inline int mwPlySfdInit(int timer_source) {
    SfdLibraryConfig sfd_parameters;
    int result;

    sfd_parameters = fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_3C;
    sfd_parameters.timer_source = timer_source;
    if (fn_12_24D68(fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_FC, 0x29D8) != 1) {
        MWSFSVM_Error(fn_12_38AF0__lbl_12_rodata_22C4__fzgx_offset_104);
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

void fn_12_38AF0(MwsInitParam *parameter) {
    if (parameter == 0) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    fn_12_38AF0__lbl_12_bss_1BAAC__fzgx_offset_11A8 = fn_12_38AF0__lbl_12_rodata_2270;
    fn_12_34E4C();
    parameter->decoder_count -= 2;
    if (parameter->decoder_count < 0) {
        parameter->decoder_count = 0;
    }
    if (fn_12_38AF0__lbl_12_bss_1B9D8 == 0) {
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
        fn_12_38AF0__lbl_12_bss_1B9DC = 1;
        fn_12_3A3CC(0, 0x1B, parameter->frame_rate);
        fn_12_3A3CC(0, 7, 1);
        fn_8005741C();
        fn_800566BC(fn_12_38D94, 0);
        fn_12_35E04();
        fn_12_34DE4(2, fn_12_3ADC4, 0);
        fn_12_34D1C(fn_12_3ACD0, 0);
        fn_12_34D80(fn_12_3AC70, 0);
    }
    fn_12_38AF0__lbl_12_bss_1B9D8++;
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
    return lbl_12_bss_1BAAC;
}
/* fzgx:end fn_12_38DBC */
