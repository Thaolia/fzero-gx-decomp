#ifndef DOLPHIN_GX_GXFIFO_H
#define DOLPHIN_GX_GXFIFO_H
/* The GX FIFO object (SDK layout: 128 bytes with 32-bit pointers), for the GX library and the
 * objects its callers define. */
#include <types.h>

typedef struct _GXFifoObj {
    void *base;
    void *end;
    u32 size;
    u32 high_wtrmark;
    u32 low_wtrmark;
    void *read_ptr;
    void *write_ptr;
    s32 rw_dst;
    u8 fifo_wrap;
    u8 cpu_fifo_ready;
    u8 gp_fifo_ready;
    u8 field_0x23[93];
} GXFifoObj;

#endif
