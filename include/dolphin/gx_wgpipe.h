#ifndef DOLPHIN_GX_WGPIPE_H
#define DOLPHIN_GX_WGPIPE_H

#include "dolphin/types.h"
#include "dolphin/hw_regs.h"

/* The GX write-gather pipe: one memory-mapped port at GX_FIFO_BASE (0xCC008000), written through
   the member whose width the command needs. Declared as an MWCC absolute object: every store is
   emitted in order (volatile), addressed by literal (`lis rX, 0xCC01; stb rY, -0x8000(rX)`) with no
   relocation, and the named object cannot alias the `gx` context, which keeps retail's schedule.
   Proven by GXSetViewportJitter (fn_80038DE8) and GXSetFog (fn_800377F8). */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;
typedef PPCWGPipe WGPipe;

#ifdef __MWERKS__
volatile PPCWGPipe GXWGFifo : GX_FIFO_BASE; /* volatile: hardware port */

#define GX_WRITE_U8(v) (GXWGFifo.u8 = (u8)(v))
#define GX_WRITE_U16(v) (GXWGFifo.u16 = (u16)(v))
#define GX_WRITE_U32(v) (GXWGFifo.u32 = (u32)(v))
#define GX_WRITE_F32(v) (GXWGFifo.f32 = (f32)(v))
#define GX_WRITE_S8(v) (GXWGFifo.s8 = (s8)(v))
#define GX_WRITE_S32(v) (GXWGFifo.s32 = (s32)(v))
#else
/* Platform boundary: a store to a variable cannot carry a command stream, so every write goes to the
   port's GX layer, which appends the value big-endian to its command buffer. GXWGFifo stays declared
   for code that only takes its address. */
extern volatile PPCWGPipe GXWGFifo;
void fzgx_platform_gx_write_u8(u8 v);
void fzgx_platform_gx_write_u16(u16 v);
void fzgx_platform_gx_write_u32(u32 v);
void fzgx_platform_gx_write_f32(f32 v);

#define GX_WRITE_U8(v) fzgx_platform_gx_write_u8((u8)(v))
#define GX_WRITE_U16(v) fzgx_platform_gx_write_u16((u16)(v))
#define GX_WRITE_U32(v) fzgx_platform_gx_write_u32((u32)(v))
#define GX_WRITE_F32(v) fzgx_platform_gx_write_f32((f32)(v))
#define GX_WRITE_S8(v) fzgx_platform_gx_write_u8((u8)(s8)(v))
#define GX_WRITE_S32(v) fzgx_platform_gx_write_u32((u32)(s32)(v))
#endif

/* BP (raster) register write: command byte 0x61 followed by the register word. */
#define GX_WRITE_RAS_REG(value)  \
    do {                         \
        GX_WRITE_U8(0x61);       \
        GX_WRITE_U32(value);     \
    } while (0)

/* XF register write: command byte 0x10, then (count - 1) << 16 | address, then the data words. */
#define GX_WRITE_XF_REG_HDR(addr, count) \
    do {                                  \
        GX_WRITE_U8(0x10);                \
        GX_WRITE_U32((((count) - 1) << 16) | (addr)); \
    } while (0)

#endif
