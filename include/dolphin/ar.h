#ifndef DOLPHIN_AR_H
#define DOLPHIN_AR_H

/* ARAM allocator and DMA (AR), Dolphin SDK names. ARAM addresses are 32-bit offsets on every
 * target; main-memory addresses are host pointers. */

#include "types.h"

#define ARAM_DIR_MRAM_TO_ARAM 0
#define ARAM_DIR_ARAM_TO_MRAM 1

u32 ARInit(u32 *stack_index_addr, u32 num_entries);
u32 ARAlloc(u32 length);
u32 ARFree(u32 *length);
u32 ARGetDMAStatus(void);
void ARStartDMA(u32 type, uptr mainmem_addr, u32 aram_addr, u32 length);

#endif
