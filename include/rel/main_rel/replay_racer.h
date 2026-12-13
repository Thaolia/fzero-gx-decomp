#ifndef REL_MAIN_REL_REPLAY_RACER_H
#define REL_MAIN_REL_REPLAY_RACER_H

/* Hand-owned. fn_1_331EC keeps one byte per racer in the replay state (lbl_1_bss_7EFD8 + 0x38 and + 0x3C)
 * and in lbl_1_bss_D70, indexed by the racer's slot in the field (Racer::unk_4, s16, 0..29 in a Grand Prix),
 * although the arrays hold 4 (state, lbl_1_data_2B60) and 8 (D70) bytes. Retail never checks the index: a
 * slot of 12..15 lands in the padding after the 0x44-byte object, which is harmless there. The port's object is
 * 0x48 bytes and its bytes 0x40..0x47 are the 8-byte pointer to the replay buffer, so a store at +0x47 corrupted
 * its top byte (M-158: 1, then 3 = the racer's controller state) and fn_1_F2820 read through a bad pointer.
 * Outside MWCC an index past the array's retail length goes to a side table of the same shape (one row per
 * array, zero at start like retail's bss), so reads give back what was stored; MWCC keeps the plain expression. */

#ifdef __MWERKS__
#define REPLAY_RACER_BYTE(arr, limit, row, i) ((arr)[i])
#else
#include "types.h"

#define REPLAY_RACER_SLOTS 64

extern u8 fzgx_replay_racer_side[4][REPLAY_RACER_SLOTS];

#define REPLAY_RACER_BYTE(arr, limit, row, i) \
    (*((u32)(i) < (u32)(limit) ? &(arr)[(i)] : &fzgx_replay_racer_side[row][(u32)(i) % REPLAY_RACER_SLOTS]))
#endif

#endif
