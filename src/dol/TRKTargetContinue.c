#include "types.h"


/* --- dol/TRKTargetContinue.c --- */
extern void ReserveEXI2Port(void);
extern void TRKSwapAndGo(void);
extern void TRKTargetSetStopped(u32);
extern void UnreserveEXI2Port(void);

s32 TRKTargetContinue(void) {
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
