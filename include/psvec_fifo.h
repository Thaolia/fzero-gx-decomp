#ifndef PSVEC_FIFO_H
#define PSVEC_FIFO_H

#include "types.h"

/* GX FIFO upload kernels: the SDK's WriteMTXPS* and light-object copies. Kept out of psvec.h on
 * purpose: adding an inline function to an included header shifts MWCC's anonymous @N literal
 * numbering in every includer and breaks matched units' pool maps (see psvec_fill.h). Add a new
 * kernel to a new header once any unit that includes this one carries a `pool` map.
 *
 * Every pair is loaded before the first store, and each pair is written to offset 0 of the
 * write-gather port. Locals declared in load order give retail's descending f5..f0. Pass
 * `&GXWGFifo` as dest: the absolute object reuses the `lis` the header write materialized.
 *
 * Validated byte-exact 2026-11-07: GXLoadTexMtxImm (4x3, 4x2), fn_800356B8 (light object);
 * 2026-11-08: GXLoadPosMtxImm (4x3), GXLoadNrmMtxImm (3x3 from 3x4). */

#ifdef __MWERKS__
/* Copies twelve f32 from mtx to the FIFO. */
static inline void WriteMTXPS4x3(const register void *mtx, register volatile void *dest) {
    register f32 a, b, c, d, e, f;
    asm {
        psq_l a, 0(mtx), 0, 0
        psq_l b, 8(mtx), 0, 0
        psq_l c, 16(mtx), 0, 0
        psq_l d, 24(mtx), 0, 0
        psq_l e, 32(mtx), 0, 0
        psq_l f, 40(mtx), 0, 0
        psq_st a, 0(dest), 0, 0
        psq_st b, 0(dest), 0, 0
        psq_st c, 0(dest), 0, 0
        psq_st d, 0(dest), 0, 0
        psq_st e, 0(dest), 0, 0
        psq_st f, 0(dest), 0, 0
    }
}

/* Copies eight f32 from mtx to the FIFO. */
static inline void WriteMTXPS4x2(const register void *mtx, register volatile void *dest) {
    register f32 a, b, c, d;
    asm {
        psq_l a, 0(mtx), 0, 0
        psq_l b, 8(mtx), 0, 0
        psq_l c, 16(mtx), 0, 0
        psq_l d, 24(mtx), 0, 0
        psq_st a, 0(dest), 0, 0
        psq_st b, 0(dest), 0, 0
        psq_st c, 0(dest), 0, 0
        psq_st d, 0(dest), 0, 0
    }
}

/* Copies the 3x3 normal part of a 3x4 matrix (columns 0..2 of each row) to the FIFO:
 * a pair and a single per row (GXLoadNrmMtxImm). */
static inline void WriteMTXPS3x3from3x4(const register void *mtx, register volatile void *dest) {
    register f32 a, b, c, d, e, f;
    asm {
        psq_l a, 0(mtx), 0, 0
        lfs b, 8(mtx)
        psq_l c, 16(mtx), 0, 0
        lfs d, 24(mtx)
        psq_l e, 32(mtx), 0, 0
        lfs f, 40(mtx)
        psq_st a, 0(dest), 0, 0
        stfs b, 0(dest)
        psq_st c, 0(dest), 0, 0
        stfs d, 0(dest)
        psq_st e, 0(dest), 0, 0
        stfs f, 0(dest)
    }
}

/* Three zero words, the color word at +0xC, then twelve f32 from +0x10 to the FIFO. */
static inline void WriteLightObjPS(const register void *src, register volatile void *dest) {
    register u32 zero, color;
    register f32 a, b, c, d, e, f;
    asm {
        lwz color, 12(src)
        xor zero, zero, zero
        psq_l a, 16(src), 0, 0
        psq_l b, 24(src), 0, 0
        psq_l c, 32(src), 0, 0
        psq_l d, 40(src), 0, 0
        psq_l e, 48(src), 0, 0
        psq_l f, 56(src), 0, 0
        stw zero, 0(dest)
        stw zero, 0(dest)
        stw zero, 0(dest)
        stw color, 0(dest)
        psq_st a, 0(dest), 0, 0
        psq_st b, 0(dest), 0, 0
        psq_st c, 0(dest), 0, 0
        psq_st d, 0(dest), 0, 0
        psq_st e, 0(dest), 0, 0
        psq_st f, 0(dest), 0, 0
    }
}

#else
#include "dolphin/gx_wgpipe.h"

/* Portable C: the same sequence of 32-bit writes to offset 0 of dest. When dest is the write-gather
 * port, each word goes to the port's GX layer through GX_WRITE_F32/U32, as every other FIFO write
 * does; any other dest is written in memory. GQR0 is the f32 format, so each psq_st pair is two
 * plain f32 words, lane 0 first. Every source word is read before the first write, as the
 * kernels do. */
static inline void fzgx_fifo_f32(volatile void *dest, f32 v) {
    if (dest == (volatile void *)&GXWGFifo) {
        GX_WRITE_F32(v);
    } else {
        *(volatile f32 *)dest = v;
    }
}

static inline void fzgx_fifo_u32(volatile void *dest, u32 v) {
    if (dest == (volatile void *)&GXWGFifo) {
        GX_WRITE_U32(v);
    } else {
        *(volatile u32 *)dest = v;
    }
}

static inline void WriteMTXPS4x3(const void *mtx, volatile void *dest) {
    const f32 *m = (const f32 *)mtx;
    f32 v[12];
    int i;
    for (i = 0; i < 12; i++) {
        v[i] = m[i];
    }
    for (i = 0; i < 12; i++) {
        fzgx_fifo_f32(dest, v[i]);
    }
}

static inline void WriteMTXPS4x2(const void *mtx, volatile void *dest) {
    const f32 *m = (const f32 *)mtx;
    f32 v[8];
    int i;
    for (i = 0; i < 8; i++) {
        v[i] = m[i];
    }
    for (i = 0; i < 8; i++) {
        fzgx_fifo_f32(dest, v[i]);
    }
}

static inline void WriteMTXPS3x3from3x4(const void *mtx, volatile void *dest) {
    const f32 *m = (const f32 *)mtx;
    f32 v[9];
    int r;
    for (r = 0; r < 3; r++) {
        v[r * 3 + 0] = m[r * 4 + 0];
        v[r * 3 + 1] = m[r * 4 + 1];
        v[r * 3 + 2] = m[r * 4 + 2];
    }
    for (r = 0; r < 9; r++) {
        fzgx_fifo_f32(dest, v[r]);
    }
}

static inline void WriteLightObjPS(const void *src, volatile void *dest) {
    const u8 *s = (const u8 *)src;
    u32 color = *(const u32 *)(s + 12);
    const f32 *f = (const f32 *)(s + 16);
    f32 v[12];
    int i;
    for (i = 0; i < 12; i++) {
        v[i] = f[i];
    }
    fzgx_fifo_u32(dest, 0);
    fzgx_fifo_u32(dest, 0);
    fzgx_fifo_u32(dest, 0);
    fzgx_fifo_u32(dest, color);
    for (i = 0; i < 12; i++) {
        fzgx_fifo_f32(dest, v[i]);
    }
}
#endif /* __MWERKS__ */

#endif  // PSVEC_FIFO_H
