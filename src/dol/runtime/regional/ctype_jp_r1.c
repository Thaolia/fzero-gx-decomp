/* JP (GFZJ01) copy of dol/fn_8007ED90.c (tolower): the JP runtime is built at optimisation level 0. */
#include "types.h"

extern u8 lbl_8015B200[256];

s32 fn_8007ED90(s32 value) {
    return value == -1 ? -1 : lbl_8015B200[(u8)value];
}
