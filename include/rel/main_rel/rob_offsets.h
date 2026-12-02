#ifndef REL_MAIN_REL_ROB_OFFSETS_H
#define REL_MAIN_REL_ROB_OFFSETS_H

#include "fzgx_layout.h"

/* Hand-owned: where the members of Fn8E7D0Car / Fn8E7D0Part / MotaSkel (rob_car.h) lie on LP64, for files that view
 * the Rob object with their own structs and cannot include rob_car.h (its headers declare globals those
 * files declare with other types). A view pads up to a member with ROB_VIEW_OFF(retail offset, member):
 * the retail constant where pointers are 4 bytes, the host offset elsewhere. rob.c asserts every row. */
#if FZGX_RETAIL_LAYOUT
#define ROB_VIEW_OFF(ppc, m) (ppc)
#else
#define ROB_VIEW_OFF(ppc, m) ROB_HOST_##m
#define ROB_HOST_unk_18 24
#define ROB_HOST_unk_1C 32
#define ROB_HOST_unk_88 148
#define ROB_HOST_unk_8C 152
#define ROB_HOST_unk_98 164
#define ROB_HOST_unk_A8 180
#define ROB_HOST_unk_B8 196
#define ROB_HOST_unk_BC 200
#define ROB_HOST_unk_148 464
#define ROB_HOST_unk_4B8 1776
#define ROB_HOST_unk_4BC 1780
#define ROB_HOST_part_unk_8 16
#define ROB_HOST_skel_motion 40
#define ROB_HOST_skel_anim 80
#endif

#endif  // REL_MAIN_REL_ROB_OFFSETS_H
