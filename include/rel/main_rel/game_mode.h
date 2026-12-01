#ifndef REL_MAIN_REL_GAME_MODE_H
#define REL_MAIN_REL_GAME_MODE_H

#include "types.h"

/* Hand-owned: main_rel's game-mode state (.bss 0x960-0x970). fn_1_E9C initialises it, fn_1_ECC
 * switches to the requested mode (an entry of lbl_1_data_460) or submode (an entry of
 * lbl_1_data_7C0); -1 means none. Under MWCC the seven retail objects keep their own definitions
 * (data/lbl_1_bss_960.c, data/lbl_1_bss_968.c). Elsewhere they are the members of one object, so
 * the requests the game writes are the ones fn_1_ECC reads: every retail name, and fn_1_ECC's
 * per-function copies, name the member. The layout checks are in data/lbl_1_bss_960.c: some
 * includers define their own CHECK_* macros. */
typedef struct GameModeState {
    s16 mode;          /* lbl_1_bss_960 */
    s16 submode;       /* lbl_1_bss_962 */
    s16 prev_mode;     /* lbl_1_bss_964 */
    s16 prev_submode;  /* lbl_1_bss_966 */
    s16 next_mode;     /* lbl_1_bss_968 */
    s16 next_submode;  /* lbl_1_bss_96A */
    s32 unk_C;         /* lbl_1_bss_96C: 0 after a mode change; fn_1_1280 sets it */
} GameModeState;

#ifndef __MWERKS__
extern GameModeState game_mode_state;
#define lbl_1_bss_960 (game_mode_state.mode)
#define lbl_1_bss_962 (game_mode_state.submode)
#define lbl_1_bss_964 (game_mode_state.prev_mode)
#define lbl_1_bss_966 (game_mode_state.prev_submode)
#define lbl_1_bss_968 (game_mode_state.next_mode)
#define lbl_1_bss_96A (game_mode_state.next_submode)
#define lbl_1_bss_96C (game_mode_state.unk_C)
#endif

#endif  // REL_MAIN_REL_GAME_MODE_H
