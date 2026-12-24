/* JP (GFZJ01) UART initialisation of the console writer: a function of its own at optimisation level 0. */
#include "types.h"

extern s32 InitializeUART(u32 arg);
extern s32 rgn_lbl_801A6668;

int fn_80084CD4(void) {
    s32 result = 0;

    if (rgn_lbl_801A6668 == 0) {
        result = InitializeUART(0xE100);
        if (result == 0) {
            rgn_lbl_801A6668 = 1;
        }
    }
    return result;
}
