#ifndef MMU_ADDR_H
#define MMU_ADDR_H

#include "types.h"

/* An address inside a window the game maps through the MMU (fn_800074C4, src/dol/av/mmu.c): the
   car data table lives at virtual 0x23800000 (fn_1_95C maps the decompressed game/cardata.lz
   buffer there). Under MWCC the address is the literal retail computes with. Elsewhere there is no
   such mapping, so the port's MMU layer translates the virtual address to the buffer it mapped. */
#ifdef __MWERKS__
#define FZGX_MMU_ADDR(va) (va)
#else
void *fzgx_platform_mmu_address(uptr va);
#define FZGX_MMU_ADDR(va) ((uptr)fzgx_platform_mmu_address((uptr)(va)))
#endif

#endif
