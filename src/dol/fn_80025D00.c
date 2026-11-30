#include "types.h"
#include "dolphin/axfx.h"


/* --- dol/fn_80025D00.c --- */
/* --- dol/fn_80025D00.c --- */
extern void *fn_80008E34(int, u32);
extern u32 lbl_801A6410;

void *fn_80025D00(u32 arg0) {
    return fn_80008E34(lbl_801A6410, arg0);
}

/* --- dol/fn_80025D28.c --- */
extern void fn_80008E5C(int, void *);

void fn_80025D28(void *arg) {
    fn_80008E5C(lbl_801A6410, arg);
}

/* --- dol/fn_80025D50.c --- */
/* --- dol/fn_80025D50.c --- */
extern AXFXAllocFunc lbl_801A64F8;
extern AXFXFreeFunc lbl_801A64FC;

void fn_80025D50(AXFXAllocFunc arg0, AXFXFreeFunc arg1) {
    lbl_801A64F8 = arg0;
    lbl_801A64FC = arg1;
}
