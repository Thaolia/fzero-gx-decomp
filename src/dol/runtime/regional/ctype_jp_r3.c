/* JP (GFZJ01) ctype helpers: the JP runtime is built at optimisation level 0, so the static inline helpers of the header are functions. */
#include "types.h"

extern u8 lbl_8015B100[];

int isxdigit(int c) {
    return (int)(lbl_8015B100[(u8)c] & 0x20);
}

int isupper(int c) {
    return (int)(lbl_8015B100[(u8)c] & 0x80);
}

int isspace(int c) {
    return (int)(lbl_8015B100[(u8)c] & (0x02 | 0x04));
}

int isdigit(int c) {
    return (int)(lbl_8015B100[(u8)c] & 0x10);
}

int isalpha(int c) {
    return (int)(lbl_8015B100[(u8)c] & (0x40 | 0x80));
}
