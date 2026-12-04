#include "types.h"

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

extern u32 lbl_80095678[];
extern void MWTRACE(int level, char *format, ...);
extern s32 fn_8008D398(const void *, u32);

s32 fn_80088B00(TRKBuffer *arg0) {
    u32 t0;
    t0 = fn_8008D398(arg0->data, arg0->length);
    MWTRACE(1, (char *)lbl_80095678, t0);
    return 0;
}
