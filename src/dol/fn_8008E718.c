#include "types.h"


/* --- dol/MWTRACE.c --- */
void MWTRACE(int level, char *format, ...);

/* --- dol/fn_8008E718.c --- */
/* --- dol/fn_8008E718.c --- */
extern u32 OSRestoreInterrupts(u32);

struct fn_8008E718_Arg0 {
    u32 unk_0;
};

void fn_8008E718(struct fn_8008E718_Arg0 *arg0) {
    OSRestoreInterrupts(arg0->unk_0);
}

/* --- dol/fn_8008E73C.c --- */
extern BOOL OSDisableInterrupts(void);

void fn_8008E73C(uptr arg0) {
    u32 t0;
    t0 = OSDisableInterrupts();
    *(u32 *)((u8 *)arg0 + 0) = t0;
}

/* --- dol/fn_8008E76C.c --- */
// fn_8008E76C: empty in retail (single blr).
void fn_8008E76C(void *cs) {
}
