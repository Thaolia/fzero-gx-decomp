#include "types.h"
#include "sofdec/sfd.h"
#include "sofdec/sflib.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfd_timer_state.h"

typedef struct MovieModule_u2 MovieModule_u2;

typedef void (*fn_12_2DABC_MovieCallback)(MovieModule_u2 *, int *, int *);

struct MovieModule_u2 {
    u8 pad_0[0x94c];
    int field_94c;
    u8 pad_950[0xcc0 - 0x950];
    fn_12_20CE8_SfdTimerState timer;
};

typedef SfdTimerHandle fn_12_2E714_MovieModuleState;

typedef s32 (*fn_12_2E714_MovieCallback)(fn_12_2E714_MovieModuleState *, s32 *, s32 *);


typedef SfdTimerHandle fn_12_2E7C8_MovieModuleState;

typedef s32 (*fn_12_2E7C8_MovieCallback)(fn_12_2E7C8_MovieModuleState *, s32 *, s32 *);


typedef SfdTimerHandle fn_12_2E8C8_MovieModuleState;

typedef s32 (*fn_12_2E8C8_MovieCallback)(fn_12_2E8C8_MovieModuleState *, s32 *, s32 *);


typedef struct fn_12_2EAC4_MovieObject {
    u8 pad_0000[0xcc0];
    fn_12_20CE8_SfdTimerState timer;
} fn_12_2EAC4_MovieObject;

typedef struct fn_12_2EBAC_MovieObject fn_12_2EBAC_MovieObject;

typedef s32 (*fn_12_2EBAC_MovieCallback)(fn_12_2EBAC_MovieObject *, s32 *, s32 *);

struct fn_12_2EBAC_MovieObject {
    u8 pad_000[0x44];
    s32 field_044;
    s32 field_048;
    s32 field_04c;
    s32 field_050;
    u8 pad_054[0x910];
    s32 field_964;
    u8 pad_968[0xcc0 - 0x968];
    fn_12_20CE8_SfdTimerState timer;
};

typedef struct fn_12_2DBD4_MovieModule fn_12_2DBD4_MovieModule;

typedef void (*fn_12_2DBD4_MovieCallback)(fn_12_2DBD4_MovieModule *, int *, int *);

struct fn_12_2DBD4_MovieModule {
    u8 pad_0[0x920];
    int field_920;
    u8 pad_924[0x9dc - 0x924];
    int field_9dc;
    u8 pad_9e0[0xa58 - 0x9e0];
    int field_a58;
    u8 pad_a5c[0xcc0 - 0xa5c];
    fn_12_20CE8_SfdTimerState timer;
};

typedef struct fn_12_2E6AC_MovieModuleState {
    u8 padding[0x48];
    s32 state;
} fn_12_2E6AC_MovieModuleState;

typedef struct fn_12_2DEB0_MovieModule {
    u8 pad_0[0x9d8];
    s32 state;
    u8 pad_9dc[0x74];
    s32 movie;
} fn_12_2DEB0_MovieModule;

struct fn_12_2E63C_Arg0 {
    u8 pad_0[0x48];
    u32 unk_48;
    u8 pad_4c[0xcc0 - 0x4c];
    fn_12_20CE8_SfdTimerState timer;
};

struct fn_12_2E63C_Arg1 {
    u32 unk_0;
};

struct fn_12_2E63C_Arg2 {
    u32 unk_0;
};

struct fn_12_2E5E4_Arg0 {
    u8 pad_0[0x48];
    u32 unk_48;
};

struct fn_12_2E5E4_Arg1 {
    u32 unk_0;
};

struct fn_12_2E5E4_Arg2 {
    u32 unk_0;
};

typedef s32 (*MovieModuleCb)(void *self, u32 *out1, u32 *out2);

typedef struct MovieModuleEntry_u1 {
    u8 pad_0[0x48];
    s32 value;
    u8 pad_4c[4];
    s32 unk_50;
    u8 pad_54[0x910];
    s32 unk_964;
    u8 pad_968[0xcc0 - 0x968];
    fn_12_20CE8_SfdTimerState timer;
} MovieModuleEntry_u1;

/* retail emits a fresh load of the previous sample instead of reusing the value compared against -5, and
 * loads the running total in source order before the subtract, matching retail register order */
#define FN_12_2E490_PREVIOUS(arg0) (*(volatile s32 *)&(arg0)->timer.field_0294) // fzgx-allow: S2 retail reloads the previous sample (register order)
#define FN_12_2E490_TOTAL(arg0) (*(volatile s32 *)&(arg0)->timer.field_0298) // fzgx-allow: S2 retail loads the running total in source order

struct fn_12_2E490_Arg1 {
    u32 unk_0;
};

struct fn_12_2E490_Arg2 {
    u32 unk_0;
};

extern void fn_12_24970(void *work);
extern s32 fn_12_2D73C(void *, s32);
extern s32 fn_12_2E6AC(fn_12_2E6AC_MovieModuleState *movie, s32 *result, s32 *flag);
extern void fn_12_24950(void *work);
extern int fn_12_332DC(int a, int b, int c, int d);
extern SfdLibraryWork lbl_12_bss_7C64;
extern void fn_12_2DBD4(fn_12_2DBD4_MovieModule *module, int arg1, int arg2, int *out, int arg4);
extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern s32 fn_12_24990(uptr arg0);
extern u32 fn_12_24A88(uptr, u32);
extern s32 fn_12_2DEB0(fn_12_2DEB0_MovieModule *module, int arg1, int arg2);
extern const int lbl_12_rodata_E10[9];
extern u32 lbl_12_bss_1B730;
extern u32 lbl_12_bss_1B734;
extern u32 lbl_12_bss_1B73C;
extern u32 lbl_12_bss_1B738;
#ifdef __MWERKS__
extern u32 lbl_12_rodata_E34;
#else
#include "rel/movie_module/data/lbl_12_rodata_E34.h"
#endif
extern s32 fn_12_2E63C(struct fn_12_2E63C_Arg0 *arg0, struct fn_12_2E63C_Arg1 *arg1, struct fn_12_2E63C_Arg2 *arg2, u32 arg3);
extern s32 fn_12_2E5E4(struct fn_12_2E5E4_Arg0 *arg0, struct fn_12_2E5E4_Arg1 *arg1, struct fn_12_2E5E4_Arg2 *arg2);
extern s32 fn_12_2E490(MovieModuleEntry_u1 *arg0, struct fn_12_2E490_Arg1 *arg1, struct fn_12_2E490_Arg2 *arg2);
extern const f32 lbl_12_rodata_E8C;


/* fzgx:begin fn_12_2ED74 */
s32 fn_12_2ED74(fn_12_20CE8_SfdTimerState *state, s32 value) {
    s32 first = state->interval_time_last;
    s32 second = state->interval_time_estimate;
    s32 third = state->interval_time_max;
    s32 first_sum;
    s32 second_sum;

    first_sum = first + second;
    second_sum = first + third;
    if (value < first_sum) {
        return first_sum;
    }
    if (value < second_sum) {
        return second_sum;
    }
    return 0x7fffffff;
}
/* fzgx:end fn_12_2ED74 */
