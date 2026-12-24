/* JP (GFZJ01) ctype helpers: the JP runtime is built at optimisation level 0, so the static inline helpers of the header are functions. */
#include "types.h"

extern u8 lbl_8015B300[];

int toupper(int c) {
    return c == -1 ? -1 : (int)lbl_8015B300[(u8)c];
}
