#ifndef MMU_H
#define MMU_H

#include "types.h"

/* The game's virtual-memory layer (src/dol/av/mmu.c): page tables built around SDR1/segment/BAT
   assembly. The port replaces these with its own MMU windows (see mmu_addr.h). mmu.c keeps its
   own definitions (the buffer as uptr, fn_800075AC void): spelling them as below there changes
   MWCC's schedule of fn_800074C4; a pointer and a uptr take the same register on every target. */

/* Builds the page table below the arena top and enables translation. */
void fn_800071B8(void);
/* Maps size bytes of data at virtual address va, page by page, with the given PTE bits. */
void fn_800074C4(u32 va, u8 *data, u32 size, u32 arg3, u32 arg4, u32 arg5);
/* Sets the caching of the pages covering addr..addr+size. Retail returns nothing (game.c's
   fn_1_3FCF8 returns whatever r3 holds afterwards); the port returns 0. */
u32 fn_800075AC(uptr addr, u32 size, u32 cached);

#endif
