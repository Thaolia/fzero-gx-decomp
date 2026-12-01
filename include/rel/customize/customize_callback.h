#ifndef REL_CUSTOMIZE_CUSTOMIZE_CALLBACK_H
#define REL_CUSTOMIZE_CUSTOMIZE_CALLBACK_H

#include "types.h"

struct Fn3AF8Arg;

/* Hand-owned: lbl_3_bss_24370 (.bss 0xC). +0 is the counter toolkit_b.c clamps and prints;
 * _prolog.c's menus (fn_3_48E0, fn_3_5500, fn_3_8A90, fn_3_A12C) install a cursor callback at +4
 * (fn_3_AF8, fn_3_B30, fn_3_B68) and its argument at +8, a pointer into lbl_3_bss_F0, which
 * fn_3_39F0 calls and clears. Under MWCC the object is the data unit's 12-byte array and every
 * block binds its private copies of +4 and +8 to it (the pool mapping). Elsewhere it is one
 * CustomizeCallback and the shared name of +4 is its member. The layout checks are in
 * data/lbl_3_bss_24370.c. */
typedef struct CustomizeCallback {
    s32 unk_0;
    s32 (*func)(struct Fn3AF8Arg *);
    void *arg;
} CustomizeCallback;

#ifndef __MWERKS__
extern CustomizeCallback lbl_3_bss_24370;
#define lbl_3_bss_24370__fzgx_offset_4 (lbl_3_bss_24370.func)
#endif

#endif  // REL_CUSTOMIZE_CUSTOMIZE_CALLBACK_H
