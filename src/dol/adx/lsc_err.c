#include "types.h"
#include "mmu_addr.h"
#include "runtime/va_list.h"

#ifdef __MWERKS__
extern u32 lbl_80188970[];
extern u32 lbl_80188974[65];
#define LSC_ERR_STATE() lbl_80188970
typedef u32 *LscErrRef;
#define LSC_ERR_CALLBACK(p) ((void (*)(void *, const char *))FZGX_MMU_ADDR((p)[0]))
#define LSC_ERR_OBJECT(p) ((void *)FZGX_MMU_ADDR((p)[1]))
#define LSC_ERR_MESSAGE(p) ((char *)((p) + 2))
#else
#include "sofdec/lsc_err_state.h"
typedef LscErrState *LscErrRef;
#define LSC_ERR_STATE() (&lbl_80188970)
#define LSC_ERR_CALLBACK(p) ((p)->callback)
#define LSC_ERR_OBJECT(p) ((p)->object)
#define LSC_ERR_MESSAGE(p) ((p)->message)
#endif
extern int fn_8008077C(char *, const char *, __va_list);

#pragma opt_propagation off
void fn_800565FC(const char *fmt, ...) {
    LscErrRef p = LSC_ERR_STATE();
    void (*cb)(void *, const char *);
    __va_list ap;

    fzgx_va_start(ap, fmt);
    fn_8008077C(LSC_ERR_MESSAGE(p), fmt, ap);
    cb = LSC_ERR_CALLBACK(p);
    if (cb != 0) {
        cb(LSC_ERR_OBJECT(p), LSC_ERR_MESSAGE(p));
    }
    fzgx_va_end(ap);
}
#pragma opt_propagation reset

void fn_800566BC(void (*arg0)(void *, const char *), void *arg1) {
#ifdef __MWERKS__
    if (arg0 == 0) {
        lbl_80188970[0] = 0;
        lbl_80188974[0] = 0;
    } else {
        lbl_80188970[0] = FZGX_MMU_HANDLE(arg0);
        lbl_80188974[0] = FZGX_MMU_HANDLE(arg1);
    }
#else
    if (arg0 == 0) {
        lbl_80188970.callback = 0;
        lbl_80188970.object = 0;
    } else {
        lbl_80188970.callback = arg0;
        lbl_80188970.object = arg1;
    }
#endif
}
