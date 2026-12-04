#include "types.h"
#include <types.h>
#include <dolphin/dvd.h>


/* --- dol/__DVDStoreErrorCode.c --- */

/* --- dol/dvdidutils.c --- */

/* --- dol/__DVDPrintFatalMessage.c --- */
extern uptr lbl_801A6908;

void __DVDPrintFatalMessage(void) {
    if (lbl_801A6908 != 0) {
        ((void (*)(void))lbl_801A6908)();
    }
}
