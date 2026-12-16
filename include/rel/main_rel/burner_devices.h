#ifndef REL_MAIN_REL_BURNER_DEVICES_H
#define REL_MAIN_REL_BURNER_DEVICES_H

#include "types.h"

/* Hand-owned: the two devices of fn_1_9BBE4, defined once for the USA unit (background.c) and the PAL unit
 * (background_pal_regional.c), which compile the same body (each is its own unit and would otherwise carry its own copy). */

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail fn_1_9BBE4 loads *(u32 *)arg0 into r3 for its call,
 * but the definition takes no parameter; the other callers pass nothing */
extern s32 fn_1_9D230();
#define FN_1_9D230_ARG(arg) fn_1_9D230(arg)
#else
extern s32 fn_1_9D230(void);
#define FN_1_9D230_ARG(arg) fn_1_9D230()
#endif

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
#define BURNER_POOL_F64(p) (*(f64 *)(((u8 *)(p))))
#else
/* the f64 literal is stored as a big-endian u32 word pair: a native f64 read would swap the halves */
static inline f64 fzgx_burner_pool_f64(const u32 *w) {
    union { u64 u; f64 d; } c;
    c.u = ((u64)w[0] << 32) | w[1];
    return c.d;
}
#define BURNER_POOL_F64(p) fzgx_burner_pool_f64((const u32 *)(p))
#endif

#endif
