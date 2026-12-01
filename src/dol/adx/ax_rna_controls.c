#include "types.h"


extern u32 lbl_80190178[];
extern u32 lbl_8019017C[];

void fn_8005A588(uptr arg0, uptr arg1);

void fn_8005A59C(void);

// The retail code performs this read even though its value is discarded.
extern volatile u32 lbl_80092528[36];
extern u8 lbl_801324F0[104];

u8 *fn_8005A5A8(void);

void fn_8005A5BC(const char *message);

void fn_8005A614(void (*func)(void *object, const char *message), void *object);

extern void fn_800576DC(void);

void fn_8005A628(void) {
    fn_800576DC();
}

extern u32 fn_80057728(void);

void fn_8005A648(void) {
    fn_80057728();
}
