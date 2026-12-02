#include "types.h"
#include "ppc_ops.h"
#include "dolphin/hw_regs.h"
extern s32 lbl_12_bss_1B770[4];
#ifdef __MWERKS__
extern s64 lbl_12_bss_1B778;
#define UTY_TMR_TICKS() lbl_12_bss_1B778
#else
/* The 64-bit tick word at +8 is stored as two big-endian words (high word first). */
#define UTY_TMR_TICKS() ((s64)(((u64)(u32)lbl_12_bss_1B770[2] << 32) | (u32)lbl_12_bss_1B770[3]))
#endif

/* fzgx:begin fn_12_335A4 */
/* --- rel/movie_module/fn_12_335A4.c --- */

u64 fn_12_335A4(void) {
    return (u64)UTY_TMR_TICKS();
}
/* fzgx:end fn_12_335A4 */

/* fzgx:begin fn_12_335B8 */
/* --- rel/movie_module/fn_12_335B8.c --- */

s64 fn_12_335B8(void) {
    if (UTY_TMR_TICKS() == 1) {
        return 0;
    }
    return ppc_get_time_base();
}
/* fzgx:end fn_12_335B8 */

/* fzgx:begin fn_12_33604 */
/* --- rel/movie_module/fn_12_33604.c --- */

void fn_12_33604(s32 movie_id) {
    s32 *state = lbl_12_bss_1B770;
    s32 zero;
    u32 clock;

    if (state[1] != 0 && state[0] == movie_id) {
        return;
    }

    state[1] = 1;
    state[0] = movie_id;
    if (movie_id == -1) {
        state[3] = 1;
        state[2] = 0;
        return;
    } else {
        zero = 0;
        state[3] = OS_BUS_CLOCK >> 2;
        state[2] = zero;
    }
}
/* fzgx:end fn_12_33604 */
