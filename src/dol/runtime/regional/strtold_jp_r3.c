/* JP (GFZJ01) fabs as a function of its own: the JP runtime is built at optimisation level 0. */
#include "types.h"

f64 fn_800842A4(f64 x) {
#ifdef __MWERKS__
    return __fabs(x);
#else
    return __builtin_fabs(x);
#endif
}
