#include "types.h"


/* --- dol/fn_8004ECF4.c --- */
extern u32 fn_800474E4(uptr, u32);

void fn_8004ECF4(u32 arg0, u32 arg1);

/* --- dol/fn_8004ED18.c --- */
extern void fn_8004ED3C(void *, u32);

struct fn_8004ED18_Arg0 {
    s8 pad_0[4];
    void *decoder;
    void *stream;
    void *rna;
};

void fn_8004ED18(struct fn_8004ED18_Arg0 *arg0, u32 flag) {
    fn_8004ED3C(arg0->rna, flag);
}
