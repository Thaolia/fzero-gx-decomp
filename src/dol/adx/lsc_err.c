#include "types.h"
#include "mmu_addr.h"
#include "runtime/va_list.h"

extern u32 lbl_80188970[];
extern u32 lbl_80188974[65];
extern int fn_8008077C(char *, const char *, __va_list);

#pragma opt_propagation off
void fn_800565FC(const char *fmt, ...) {
    u32 *p = lbl_80188970;
    void (*cb)(void *, const char *);
    __va_list ap;

    fzgx_va_start(ap, fmt);
    fn_8008077C((char *)(p + 2), fmt, ap);
    cb = (void (*)(void *, const char *))FZGX_MMU_ADDR(p[0]);
    if (cb != 0) {
        cb((void *)FZGX_MMU_ADDR(p[1]), (char *)(p + 2));
    }
    fzgx_va_end(ap);
}
#pragma opt_propagation reset

void fn_800566BC(void (*arg0)(void *, const char *), void *arg1) {
    if (arg0 == 0) {
        lbl_80188970[0] = 0;
        lbl_80188974[0] = 0;
    } else {
        lbl_80188970[0] = FZGX_MMU_HANDLE(arg0);
        lbl_80188974[0] = FZGX_MMU_HANDLE(arg1);
    }
}
