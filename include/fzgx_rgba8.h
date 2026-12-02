#ifndef FZGX_RGBA8_H
#define FZGX_RGBA8_H

#include "types.h"

/* 4-byte colour passed by value (one integer register on AArch64) to the dol colour setters; the declaring TUs
 * need a complete type that is not a pointer. */
typedef struct FzgxRgba8 {
    u8 r, g, b, a;
} FzgxRgba8;

#endif
