/* JP (GFZJ01) copy of dol/exit.c: at optimisation level 0 exit ends in a call to __exit. */
#include "types.h"

typedef void (*ExitFunction)(void);

void __begin_critical_region(int region);
void __end_critical_region(int region);
void __kill_critical_regions(void);
extern void __destroy_global_chain(void);
extern void _ExitProcess(void);
extern ExitFunction _dtors[];
extern ExitFunction lbl_801A2AE0[];
extern ExitFunction lbl_801A6654;
extern ExitFunction __stdio_exit;
extern int rgn_lbl_801A664C;
extern int __aborting;

void __exit(int status);

void __exit(int status) {
    __begin_critical_region(0);
    while (rgn_lbl_801A664C > 0) {
        lbl_801A2AE0[--rgn_lbl_801A664C]();
    }
    __end_critical_region(0);
    __kill_critical_regions();
    if (lbl_801A6654 != 0) {
        lbl_801A6654();
        lbl_801A6654 = 0;
    }
    _ExitProcess();
}

void exit(int status) {
    ExitFunction *destructor;

    if (!__aborting) {
        __begin_critical_region(0);
        __end_critical_region(0);
        __destroy_global_chain();
        destructor = _dtors;
        while (*destructor != 0) {
            (*destructor)();
            ++destructor;
        }
        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }
    __exit(status);
}
