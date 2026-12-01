#ifndef REL_PROFILE_PROFILE_STATE_H
#define REL_PROFILE_PROFILE_STATE_H

#include "types.h"
#include "rel/main_rel/car_panel.h"

/* Hand-owned: the profile module's state, .bss 0x0-0x21C (lbl_16_bss_0 .. the end of lbl_16_bss_154).
 * Retail defines five objects there (src/rel/profile/data/lbl_16_bss_0.c), but profile.c's
 * functions address the run off one base: _prolog fills it through its own copies, _epilog frees
 * the task pools and the panels through a view of &lbl_16_bss_0. Under MWCC the retail objects keep
 * their own definitions and PROFILE_STATE is a view of lbl_16_bss_0 (the includer declares it).
 * Elsewhere the run is one ProfileState: every retail name, and profile.c's per-function copies,
 * name its members, since the pointers below widen on LP64. The layout checks are in
 * data/lbl_16_bss_0.c.
 *
 * Members are named by their retail offset from lbl_16_bss_0. */

/* One pilot's machine description: [2][6][0x40], read by fn_16_3BCC per language. */
typedef struct ProfileMachineText {
    char unk_0[6][0x40];
    char unk_180[6][0x40];
} ProfileMachineText;

typedef struct ProfileState {
    uptr unk_0;                       /* lbl_16_bss_0: light work buffer (_prolog), freed by _epilog */
    char *unk_4[41];                  /* each pilot's biography text */
    ProfileMachineText *unk_A8[41];   /* lbl_16_bss_A8: each pilot's machine text */
    uptr unk_14C;                     /* lbl_16_bss_14C: draw-order task pool (fn_1_3CF0) */
    uptr unk_150;                     /* lbl_16_bss_150: light task pool */
    CarPanel unk_154[2];              /* lbl_16_bss_154: the two player panels (fn_1_8CED0) */
} ProfileState;

#ifdef __MWERKS__
#define PROFILE_STATE (*(ProfileState *)&lbl_16_bss_0)
#else
extern ProfileState profile_state;
#define PROFILE_STATE profile_state
#define lbl_16_bss_0 (profile_state.unk_0)
#define lbl_16_bss_A8 (profile_state.unk_A8)
#define lbl_16_bss_14C (profile_state.unk_14C)
#define lbl_16_bss_150 (profile_state.unk_150)
#define lbl_16_bss_154 (profile_state.unk_154)
#endif

#endif  // REL_PROFILE_PROFILE_STATE_H
