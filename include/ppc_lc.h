#ifndef PPC_LC_H
#define PPC_LC_H

#include "types.h"

/* Locked-cache line zeroing (dcbz_l base, offset) as an inline-assembly helper; MWCC has
 * no intrinsic for it. Kept out of include/ppc_ops.h so that header's includers keep their
 * literal numbering. Validated 2026-11-09 on movie_module fn_12_CF2C: thirty-two iterations
 * of eight `dcbi rB, rO; dcbz_l rB, rO; addi rO, rO, 0x20` (with ppc_dcbi from ppc_ops.h). */
#ifdef __MWERKS__
static inline void ppc_dcbz_l(register void *base, register s32 offset) {
    asm { dcbz_l base, offset }
}
#else
/* Portable C: the data effect of dcbz_l, the 32-byte block containing base + offset set to zero.
 * Locking the line into the cache has no host equivalent; the block is ordinary memory here. */
static inline void ppc_dcbz_l(void *base, s32 offset) {
    u32 *line = (u32 *)(((uptr)base + (uptr)(sptr)offset) & ~(uptr)31);
    int i;
    for (i = 0; i < 8; i++) {
        line[i] = 0;
    }
}
#endif /* __MWERKS__ */

#endif  // PPC_LC_H
