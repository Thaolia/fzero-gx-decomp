#include "types.h"

/* --- dol/fn_8005A588.c --- */
extern u32 lbl_80190178[];
extern u32 lbl_8019017C[];

void fn_8005A588(uptr arg0, uptr arg1);

/* --- dol/fn_8005A59C.c --- */
void fn_8005A59C(void);

/* --- dol/fn_8005A5A8.c --- */
/* --- dol/fn_8005A5A8.c --- */
// The retail code performs this read even though its value is discarded.
extern volatile u32 lbl_80092528[36];
extern u8 lbl_801324F0[104];

u8 *fn_8005A5A8(void);

/* --- dol/fn_8005A5BC.c --- */
typedef void (*RnaErrFunc)(void *object, const char *message);

/* The error callback, then its object and message buffer (one 264-byte record in retail). */
typedef struct RnaErrRecord {
    void *object;
    char message[256];
} RnaErrRecord;

extern RnaErrFunc lbl_80190B70[];
extern RnaErrRecord lbl_80190B74;
extern char *strncpy(char *, const char *, size_t);

void fn_8005A5BC(const char *message) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    u8 *base = (u8 *)lbl_80190B70;

    strncpy((char *)(base + 8), message, 255);
    if (*(RnaErrFunc *)base != 0) {
        (*(RnaErrFunc *)base)(*(void **)(base + 4), (char *)(base + 8));
    }
#else
    strncpy(lbl_80190B74.message, message, 255);
    if (lbl_80190B70[0] != 0) {
        lbl_80190B70[0](lbl_80190B74.object, lbl_80190B74.message);
    }
#endif
}

/* --- dol/fn_8005A614.c --- */
void fn_8005A614(RnaErrFunc func, void *object) {
    lbl_80190B70[0] = func;
    lbl_80190B74.object = object;
}
