/* PAL (GFZP01) sub-range fragment of dol/gx/GXTransform.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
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

void GXSetCurrentMtx(u32 id) {
    gx->matIdxA = __rlwimi(gx->matIdxA, id, 0, 26, 31);
    __GXSetMatrixIndex(0);
}

void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);

extern void fn_80038878(f32 near_z, f32 side_x);

void fn_80038DE8(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z, u32 field);

void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);

void fn_80038F10(f32* out);

#define MASK(bitCount, bitShift) ((u32)(((1 << (bitCount)) - 1) << (bitShift)))

void GXSetScissor(u32 left, u32 top, u32 width, u32 height);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);

u32 GXSetScissorBoxOffset(s32 x, s32 y);

void GXSetClipMode(GXClipMode mode);

// Hardware or OS state can change asynchronously.

void __GXSetMatrixIndex(GXAttr index);
