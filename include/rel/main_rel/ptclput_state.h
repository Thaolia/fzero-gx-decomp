#ifndef REL_MAIN_REL_PTCLPUT_STATE_H
#define REL_MAIN_REL_PTCLPUT_STATE_H

#include "types.h"

/* Hand-owned: ptclput.c's particle queues, .bss 0x6EA88-0x6EA98 (lbl_1_bss_6EA88, 6EA90, 6EA94,
 * 6EA96). fn_1_9F7DC allocates the three buffers, fn_1_9F914 and fn_1_9F9A4 queue records,
 * fn_1_9FA18 draws and empties both queues; they address the run off one base. Under MWCC the
 * retail objects keep their definitions (ptclput.c, data/lbl_1_bss_6EA90.c) and PTCLPUT_STATE views
 * lbl_1_bss_6EA88. Elsewhere the run is one PtclPutState, since the buffers widen on LP64, and
 * the retail names of the counters and the third buffer name its members. The layout checks are
 * in data/lbl_1_bss_6EA90.c.
 *
 * Members are named by their retail offset from lbl_1_bss_6EA88. */
typedef struct PtclPutState {
    uptr unk_0;  /* lbl_1_bss_6EA88: 0x100 0x40-byte records (fn_1_9F914's first source) */
    uptr unk_4;  /* 0x100 0x40-byte records (its second source) */
    uptr unk_8;  /* lbl_1_bss_6EA90: 0x100 0x18-byte entries (fn_1_9F9A4) */
    u16 unk_C;   /* lbl_1_bss_6EA94: records queued */
    u16 unk_E;   /* lbl_1_bss_6EA96: entries queued */
} PtclPutState;

#ifdef __MWERKS__
#define PTCLPUT_STATE (*(PtclPutState *)&lbl_1_bss_6EA88)
#define PTCLPUT_BUFFERS (&lbl_1_bss_6EA88) /* the two buffer pointers, without the cast MWCC folds differently */
#else
extern PtclPutState ptclput_state;
#define PTCLPUT_STATE ptclput_state
#define PTCLPUT_BUFFERS ((Obj_1_bss_6EA88 *)&ptclput_state)
#define lbl_1_bss_6EA90 (ptclput_state.unk_8)
#define lbl_1_bss_6EA94 (ptclput_state.unk_C)
#define lbl_1_bss_6EA96 (ptclput_state.unk_E)
#endif

#endif  // REL_MAIN_REL_PTCLPUT_STATE_H
