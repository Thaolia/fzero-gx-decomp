#ifndef MMU_ADDR_H
#define MMU_ADDR_H

#include "types.h"

/* An address inside a window the game maps through the MMU (fn_800074C4, src/dol/av/mmu.c): the
   car data table lives at virtual 0x23800000 (fn_1_95C maps the decompressed game/cardata.lz
   buffer there). Under MWCC the address is the literal retail computes with. Elsewhere there is no
   such mapping, so the port's MMU layer translates the virtual address to the buffer it mapped.
   It returns any other address unchanged. */
/* FZGX_MMU_HANDLE(p) is the 32-bit value a host pointer takes where the game stores it in a 32-bit
   word that FZGX_MMU_ADDR later reads (the custom machine's name in a car descriptor): the address
   itself under MWCC, elsewhere a value fzgx_platform_mmu_address maps back to p. */
#ifdef __MWERKS__
#define FZGX_MMU_ADDR(va) (va)
#define FZGX_MMU_HANDLE(p) ((u32)(p))
#else
void *fzgx_platform_mmu_address(uptr va);
u32 fzgx_platform_mmu_handle(const void *p);
#define FZGX_MMU_ADDR(va) ((uptr)fzgx_platform_mmu_address((uptr)(va)))
#define FZGX_MMU_HANDLE(p) fzgx_platform_mmu_handle(p)
#endif

#endif
