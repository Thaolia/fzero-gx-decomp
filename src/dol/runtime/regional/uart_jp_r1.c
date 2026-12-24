/* JP (GFZJ01) copy of dol/fn_8008580C.c: at optimisation level 0 the UART initialisation stays a function of its own. */
#include "types.h"

extern u32 OSGetConsoleType(void);
extern s32 InitializeUART(u32 arg);
extern s32 WriteUARTN(void *arg0, u32 arg1);
extern int fn_8008DC10(u32 handle, u8 *buffer, size_t *count, void (*idle)(void));
int fn_80084CD4(void);

int fn_8008580C(u32 handle) {
    return 0;
}

int fn_80085814(u32 handle, u8 *buffer, size_t *count, void (*idle)(void)) {
    if ((OSGetConsoleType() & 0x20000000) == 0) {
        if (fn_80084CD4() != 0) {
            return 1;
        }
        if (WriteUARTN(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }

    fn_8008DC10(handle, buffer, count, idle);
    return 0;
}
