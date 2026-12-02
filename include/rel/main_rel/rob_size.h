#ifndef REL_MAIN_REL_ROB_SIZE_H
#define REL_MAIN_REL_ROB_SIZE_H

#include "fzgx_layout.h"

/* Hand-owned: sizeof(Fn8E7D0Car) (rob_car.h) for files that cannot include that header; rob.c
 * asserts the value. Arrays of Rob objects step by this, never by the PowerPC 0x4E0. */
#if FZGX_RETAIL_LAYOUT
#define FZGX_ROB_SIZE 0x4E0
#else
#define FZGX_ROB_SIZE 0x718
#endif

#endif  // REL_MAIN_REL_ROB_SIZE_H
