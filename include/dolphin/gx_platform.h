#ifndef DOLPHIN_GX_PLATFORM_H
#define DOLPHIN_GX_PLATFORM_H

#include "dolphin/types.h"

/* GX addresses of host memory. The GPU takes physical addresses, which retail derives by masking
   the cached/uncached segment bits off a pointer. A 64-bit host pointer cannot be masked into one,
   so outside MWCC the port maps it (platform boundary). FZGX_GX_ADDRESS is retail's masked form;
   FZGX_GX_POINTER is the unmasked cast GXCallDisplayList writes (the GPU ignores the high bits). */
#ifdef __MWERKS__
#define FZGX_GX_ADDRESS(p) ((uptr)(p) & 0x3FFFFFFF)
#define FZGX_GX_POINTER(p) ((uptr)(p))
/* The reverse: the cached CPU pointer of a GX (physical) address read back from the hardware. */
#define FZGX_GX_CPU_POINTER(phys) ((void *)(uptr)(0x80000000 + (phys)))
#else
u32 fzgx_platform_gx_address(const void *p);
#define FZGX_GX_ADDRESS(p) fzgx_platform_gx_address((const void *)(p))
#define FZGX_GX_POINTER(p) fzgx_platform_gx_address((const void *)(p))
void *fzgx_platform_gx_pointer(u32 phys);
#define FZGX_GX_CPU_POINTER(phys) fzgx_platform_gx_pointer(phys)

/* GXInit's hardware setup outside MWCC: the port points __cpReg, __piReg, __peReg and __memReg at
   its own register storage (retail stores the uncached 0xCC00xxxx bases), and replaces the
   write-gather setup (WPAR = the FIFO port, HID2 write-gather enable). */
void fzgx_platform_gx_map_registers(void);
void fzgx_platform_gx_init_write_gather(void);
#endif

#endif
