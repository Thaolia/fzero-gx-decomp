#include "types.h"

/* WARNING: compiler-diff device, not original code. The object is 8 bytes; declared larger, MWCC
 * addresses it with lis/addi as retail does instead of through the small-data base. */
#ifdef __MWERKS__
extern u32 lbl_8017B5A0[3];
#else
extern u32 lbl_8017B5A0[2];
#endif

void fn_80047834(void) {
    lbl_8017B5A0[0]--;
}

u32 fn_8004784C(void) {
    u32 v0;
    v0 = lbl_8017B5A0[0];
    lbl_8017B5A0[0] = v0 + 1;
    return v0;
}
