/* PAL (GFZP01) sub-range fragment of dol/gx/GXTransform.c: the USA source without the functions PAL compiles differently or that need a device (GXSetProjection, GXSetProjectionv, GXGetProjectionv, GXLoadPosMtxImm, GXLoadNrmMtxImm, GXSetCurrentMtx, GXLoadTexMtxImm, fn_80038DE8, fn_80038EEC, fn_80038F10, GXSetScissor, GXSetScissorBoxOffset, GXSetClipMode, __GXSetMatrixIndex). USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "psvec_fifo.h"
#include "dolphin/hw_regs.h"

void GXSetProjection(const Mtx44 proj, GXProjectionType type);


extern u32 __cvt_fp2unsigned(f64);

void GXSetProjectionv(f32* values);

void GXGetProjectionv(f32* out);

void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);

void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);

extern void __GXSetMatrixIndex(GXAttr index);

void GXSetCurrentMtx(u32 value);

void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);

extern void fn_80038878(f32 near_z, f32 side_x);

void fn_80038DE8(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z, u32 field);

void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);

void fn_80038F10(f32* out);

#define MASK(bitCount, bitShift) ((u32)(((1 << (bitCount)) - 1) << (bitShift)))

void GXSetScissor(u32 left, u32 top, u32 width, u32 height);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height) {
    u32 y0 = gx->suScis0 & 0x7ff;
    u32 x0 = (gx->suScis0 & 0x7ff000) >> 12;
    u32 y1 = gx->suScis1 & 0x7ff;
    u32 x1 = (gx->suScis1 & 0x7ff000) >> 12;

    *left = x0 - 342;
    *top = y0 - 342;
    *width = x1 - x0 + 1;
    *height = y1 - y0 + 1;
}

u32 GXSetScissorBoxOffset(s32 x, s32 y);

void GXSetClipMode(GXClipMode mode);

// Hardware or OS state can change asynchronously.

void __GXSetMatrixIndex(GXAttr index);
