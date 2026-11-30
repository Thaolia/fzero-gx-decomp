#include "types.h"

typedef void (*fn_12_24A88_MovieCallback)(void *, s32);

/* SFLIB_libwork's types, shared with fn_12_24C48's block, which repeats them for its own unit */
#define FZGX_SFD_LIB_TYPES
typedef struct SfdHandle SfdHandle;

typedef struct SfdTransportRegistry {
    unsigned int entries[15];
} SfdTransportRegistry;

typedef void (*SfdErrorCallback)(void *object, int error);

typedef struct SfdErrorInfo {
    SfdErrorCallback callback;
    void *callback_object;
    int first_error;
    int field_0C;
    int field_10;
} SfdErrorInfo;

typedef struct SfdTimerLibraryWork {
    int fields[3];
} SfdTimerLibraryWork;

typedef struct SfdLibraryWork {
    int default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    int timer_source;
    int field_0198;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    int buffer_work;
    SfdTransportRegistry transport_registry;
    int reset_in_progress;
    int retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;

typedef struct fn_12_24A88_MovieObject {
    u8 pad_0000[0x48];
    s32 state;
    u8 pad_004c[0x940];
    fn_12_24A88_MovieCallback callback;
    void *callback_context;
    s32 callback_data;
} fn_12_24A88_MovieObject;
extern void fn_8004EBB4(void);
extern void fn_8004EBD4(void);
extern u32 lbl_12_bss_7C5C;
extern SfdLibraryWork lbl_12_bss_7C64;
extern void fn_80058680(void);
extern void fn_12_24924(void);
extern void fn_12_2F1A0(SfdTimerLibraryWork *work, int source);
extern void fn_12_22FB8();
extern int fn_12_2F7AC(SfdTransportRegistry *registry, const SfdTransportRegistry *source);
extern void fn_12_2CD8C(void);
extern void fn_12_33428(void *destination, unsigned int value, unsigned int count);
extern void *fn_12_57F0(void *destination, const void *source, unsigned long size);
extern const char lbl_12_rodata_B00[];
extern const int lbl_12_rodata_C78[100];
extern int fn_12_24D78(void);
extern s32 fn_12_24A88(fn_12_24A88_MovieObject *object, s32 value);
extern void fn_12_24D80(void *arg0);
extern int fn_12_2B6B0(uptr arg0);
extern void fn_12_2F19C();
extern void fn_12_22FB4();
extern int fn_12_2F730(void *);
extern void fn_12_24904(void);
extern void fn_80058630(void);

/* fzgx:begin fn_12_24950 */

/* --- rel/movie_module/fn_12_24950.c --- */

void fn_12_24950(void *work) {
    fn_8004EBB4();
}
/* fzgx:end fn_12_24950 */

/* fzgx:begin fn_12_24970 */

/* --- rel/movie_module/fn_12_24970.c --- */

void fn_12_24970(void *work) {
    fn_8004EBD4();
}
/* fzgx:end fn_12_24970 */

/* fzgx:begin fn_12_24990 */

/* --- rel/movie_module/fn_12_24990.c --- */

s32 fn_12_24990(u32 arg0) {
    uptr v0;
    lbl_12_bss_7C5C = arg0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = -1;
    return v0;
    }
    v0 = (-((__cntlzw(*(u32 *)((u8 *)v0 + 72)) >> 5) & 0x1));
    return v0;
}
/* fzgx:end fn_12_24990 */

/* fzgx:begin fn_12_249BC */
typedef struct fn_12_249BC_MovieObject {
    u8 pad48[0x48];
    s32 field48;
    u8 pad98c[0x940];
    void *field98c;
    void *field990;
} fn_12_249BC_MovieObject;

s32 fn_12_249BC(fn_12_249BC_MovieObject *obj, void *arg0, void *arg1) {
    s32 result;

    if (obj == 0) {
        lbl_12_bss_7C64.error_info.callback = (SfdErrorCallback)arg0;
        lbl_12_bss_7C64.error_info.callback_object = arg1;
    } else {
        (((u32 *)&lbl_12_bss_7C5C))[0] = (uptr)obj;
        if (obj == 0) {
            result = -1;
        } else if (obj->field48 == 0) {
            result = -1;
        } else {
            result = 0;
        }
        if ((s32)result != 0) {
            if (lbl_12_bss_7C64.error_info.first_error == 0) {
                lbl_12_bss_7C64.error_info.first_error = 0xff000101;
            }
            if (lbl_12_bss_7C64.error_info.callback != 0) {
                lbl_12_bss_7C64.error_info.callback(lbl_12_bss_7C64.error_info.callback_object, 0xff000101);
            }
            return 0xff000101;
        }
        obj->field98c = arg0;
        obj->field990 = arg1;
    }
    return 0;
}
/* fzgx:end fn_12_249BC */

/* fzgx:begin fn_12_24A88 */
typedef void (*fn_12_24A88_MovieCallback)(void *, s32);



/* --- rel/movie_module/fn_12_24A88.c --- */

s32 fn_12_24A88(fn_12_24A88_MovieObject *object, s32 value) {
    if (value == 0) {
        return 0;
    }

    if (object == 0) {
        if (lbl_12_bss_7C64.error_info.first_error == 0) {
            lbl_12_bss_7C64.error_info.first_error = value;
        }
        if (value != 0 && lbl_12_bss_7C64.error_info.callback != 0) {
            lbl_12_bss_7C64.error_info.callback(lbl_12_bss_7C64.error_info.callback_object, value);
        }
    } else {
        if (object->callback_data == 0) {
            object->callback_data = value;
        }
        if (value != 0 && object->callback != 0) {
            object->callback(object->callback_context, value);
        }
        if (object->state > 0) {
            object->state = -object->state;
        }
    }

    return value;
}
/* fzgx:end fn_12_24A88 */

/* fzgx:begin fn_12_24B64 */
/* --- rel/movie_module/fn_12_24B64.c --- */
void fn_12_24B64(int *value) {
    value[0] = 0;
    value[1] = 0;
    value[2] = 0;
    value[3] = 0;
    value[4] = 0;
}
/* fzgx:end fn_12_24B64 */

/* fzgx:begin fn_12_24B80 */
int fn_12_24B80(void) {
    SfdHandle **entry;
    int result;
    int final_result;
    int i;
    int rv;

    entry = &lbl_12_bss_7C64.handles[0];
    result = 0;
    i = 0;
    for (; i < 8; i++) {
        if (*entry != 0) {
            result = fn_12_2B6B0( (uptr)(*entry));
        }
        entry++;
    }
    fn_12_2F19C(&lbl_12_bss_7C64.timer_work);
    fn_12_22FB4(&lbl_12_bss_7C64.buffer_work);
    final_result = fn_12_2F730(&lbl_12_bss_7C64.transport_registry);
    fn_12_24904();
    fn_80058630();
    if (final_result != 0) {
        return final_result;
    }
    rv = 0;
    if (result != 0) {
        rv = result;
    }
    return rv;
}
/* fzgx:end fn_12_24B80 */

/* fzgx:begin fn_12_24C48 noprologue */
#include "types.h"

/* --- rel/movie_module/fn_12_24C48.c --- */
/* SFD_Init (sfd_lib.c, CRI Sofdec) */

#ifndef FZGX_SFD_LIB_TYPES
typedef struct SfdHandle SfdHandle;

typedef struct SfdTransportRegistry {
    unsigned int entries[15];
} SfdTransportRegistry;

typedef void (*SfdErrorCallback)(void *object, int error);

typedef struct SfdErrorInfo {
    SfdErrorCallback callback;
    void *callback_object;
    int first_error;
    int field_0C;
    int field_10;
} SfdErrorInfo;

typedef struct SfdTimerLibraryWork {
    int fields[3];
} SfdTimerLibraryWork;

typedef struct SfdLibraryWork {
    int default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    int timer_source;
    int field_0198;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    int buffer_work;
    SfdTransportRegistry transport_registry;
    int reset_in_progress;
    int retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;
#endif

typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int timer_source;
} SfdLibraryConfig;

extern void fn_80058680(void);
extern void fn_12_24924(void);
extern void fn_12_2F1A0(SfdTimerLibraryWork *work, int source);
extern void fn_12_22FB8(int *work);
extern int fn_12_2F7AC(SfdTransportRegistry *registry, const SfdTransportRegistry *source);
extern void fn_12_2CD8C(void);
extern void fn_12_33428(void *destination, unsigned int value, unsigned int count);
extern void *fn_12_57F0(void *destination, const void *source, unsigned long size);
extern const char lbl_12_rodata_B00[];
extern const int lbl_12_rodata_C78[100];

/* Inside the whole TU the prologue already declares the shared objects extern. */
#ifdef FZGX_SFD_LIB_TYPES
#define FZGX_SFD_LIB_SHARED
#else
#define FZGX_SFD_LIB_SHARED static
#endif
static int lbl_12_bss_7C58;                       /* sflib_sizeof_sfdhn */
FZGX_SFD_LIB_SHARED u32 lbl_12_bss_7C5C;
static const char *fn_12_24C48__lbl_12_bss_7C5C__fzgx_offset_4; /* cri_verstr_ptr */
FZGX_SFD_LIB_SHARED SfdLibraryWork lbl_12_bss_7C64; /* SFLIB_libwork */

#pragma section code_type ".fzgxpool"
static void sfd_lib_layout(void) {
    const void *volatile object; /* fzgx-allow: S2 bss object first-access order */
    object = &lbl_12_bss_7C58;
    object = &lbl_12_bss_7C5C;
    object = &fn_12_24C48__lbl_12_bss_7C5C__fzgx_offset_4;
    object = &lbl_12_bss_7C64;
}
#pragma section code_type ".text"

static inline void SFLIB_InitErrInf(SfdErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->first_error = 0;
    info->field_0C = 0;
    info->field_10 = 0;
}

static inline int sflib_CheckResult(int result) {
    int error = 0;
    if (result != 0) {
        error = result;
    }
    return error;
}

int fn_12_24C48(SfdLibraryConfig *config) {
    int timer_source;
    const SfdTransportRegistry *registry_source;
    int error;
    int i;

    lbl_12_bss_7C58 = 0x29D8; /* sizeof(SfdHandle) */
    fn_12_24C48__lbl_12_bss_7C5C__fzgx_offset_4 = lbl_12_rodata_B00;
    fn_80058680();
    fn_12_33428(&lbl_12_bss_7C64, 0, sizeof(lbl_12_bss_7C64) / sizeof(unsigned int));
    fn_12_57F0(lbl_12_bss_7C64.default_conditions, lbl_12_rodata_C78,
               sizeof(lbl_12_bss_7C64.default_conditions));
    timer_source = config->timer_source;
    registry_source = config->transport_registry;
    lbl_12_bss_7C64.transport_registry_source = registry_source;
    lbl_12_bss_7C64.timer_source = timer_source;
    lbl_12_bss_7C64.field_0198 = 0;
    SFLIB_InitErrInf(&lbl_12_bss_7C64.error_info);
    fn_12_2F1A0(&lbl_12_bss_7C64.timer_work, timer_source);
    fn_12_22FB8(&lbl_12_bss_7C64.buffer_work);
    lbl_12_bss_7C64.reset_in_progress = 0;
    lbl_12_bss_7C64.retained_adxt = 0;
    for (i = 0; i < 8; i++) {
        lbl_12_bss_7C64.handles[i] = 0;
    }
    error = sflib_CheckResult(fn_12_2F7AC(&lbl_12_bss_7C64.transport_registry, config->transport_registry));
    if (error != 0) {
        return error;
    }
    fn_12_2CD8C();
    fn_12_24924();
    return 0;
}
/* fzgx:end fn_12_24C48 */

/* fzgx:begin fn_12_24D68 noprologue */
/* --- rel/movie_module/fn_12_24D68.c --- */
/* --- rel/movie_module/fn_12_24D68.c --- */
int fn_12_24D68(const char *version, int value) {
    return value == 0x29d8;
}

/* --- rel/movie_module/fn_12_24D78.c --- */
// fn_12_24D78: returns a constant.
int fn_12_24D78(void);

/* --- rel/movie_module/fn_12_24D80.c --- */
void fn_12_24D80(void *arg0);
/* fzgx:end fn_12_24D68 */
