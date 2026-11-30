#ifndef DOLPHIN_AXFX_H
#define DOLPHIN_AXFX_H

/* Dolphin SDK AX effects library (axfx.a). */

#include "types.h"

typedef void *(*AXFXAllocFunc)(u32 size);
typedef void (*AXFXFreeFunc)(void *ptr);

/* Retail symbol of AXFXSetHooks. */
void fn_80025D50(AXFXAllocFunc alloc, AXFXFreeFunc free);
#define AXFXSetHooks fn_80025D50

#endif
