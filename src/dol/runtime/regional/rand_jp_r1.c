/* JP (GFZJ01) copy of dol/runtime/rand.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

extern u32 lbl_801A6638;

int rand(void);

int rand(void) {
    lbl_801A6638 = lbl_801A6638 * 1103515245 + 12345;
    return (lbl_801A6638 >> 16) & 0x7FFF;
}
