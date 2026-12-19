/* PAL (GFZP01) sub-range fragment of dol/gx/GXTransform.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "psvec_fifo.h"
#include "dolphin/hw_regs.h"

__declspec(section ".fzgxpool")
void GXSetProjection(const Mtx44 proj, GXProjectionType type) {
// Hardware or OS state can change asynchronously.
    volatile void *fifo; // fzgx-allow: S2 SDK asynchronous state
    u32 reg;
    gx->projType = type;
    gx->projMtx[0] = proj[0][0];
    gx->projMtx[2] = proj[1][1];
    gx->projMtx[4] = proj[2][2];
    gx->projMtx[5] = proj[2][3];
    if (type == GX_ORTHOGRAPHIC) {
        gx->projMtx[1] = proj[0][3];
        gx->projMtx[3] = proj[1][3];
    } else {
        gx->projMtx[1] = proj[0][2];
        gx->projMtx[3] = proj[1][2];
    }
    reg = 0x00061020;
    GX_WRITE_U8((u8)(0x10));
    GX_WRITE_U32((u32)(reg));
    do {
        GX_WRITE_F32((f32)(gx->projMtx[0]));
        ;
    } while (0);
    do {
        GX_WRITE_F32((f32)(gx->projMtx[1]));
        ;
    } while (0);
    do {
        GX_WRITE_F32((f32)(gx->projMtx[2]));
        ;
    } while (0);
    do {
        GX_WRITE_F32((f32)(gx->projMtx[3]));
        ;
    } while (0);
    do {
        GX_WRITE_F32((f32)(gx->projMtx[4]));
        ;
    } while (0);
    do {
        GX_WRITE_F32((f32)(gx->projMtx[5]));
        ;
    } while (0);
    do {
        GX_WRITE_U32((u32)(gx->projType));
    } while (0);
    gx->bpSentNot = ((GXBool)1);
}


extern u32 __cvt_fp2unsigned(f64);

__declspec(section ".fzgxpool")
void GXSetProjectionv(f32* values) {
    u32 first = __cvt_fp2unsigned(values[0]);
    GXData * context = gx;

    context->projType = first;
    context->projMtx[0] = values[1];
    context->projMtx[1] = values[2];
    context->projMtx[2] = values[3];
    context->projMtx[3] = values[4];
    context->projMtx[4] = values[5];
    context->projMtx[5] = values[6];

    GX_FIFO_LITERAL_U8(0x10);
    GX_FIFO_LITERAL_U32(0x00061020);
    GX_FIFO_LITERAL_F32(context->projMtx[0]);
    GX_FIFO_LITERAL_F32(context->projMtx[1]);
    GX_FIFO_LITERAL_F32(context->projMtx[2]);
    GX_FIFO_LITERAL_F32(context->projMtx[3]);
    GX_FIFO_LITERAL_F32(context->projMtx[4]);
    GX_FIFO_LITERAL_F32(context->projMtx[5]);
    GX_FIFO_LITERAL_U32(context->projType);
    context->bpSentNot = 1;
}

__declspec(section ".fzgxpool")
void GXGetProjectionv(f32* out) {
    GXData * context = gx;
    out[0] = (f32)context->projType;
    out[1] = context->projMtx[0];
    out[2] = context->projMtx[1];
    out[3] = context->projMtx[2];
    out[4] = context->projMtx[3];
    out[5] = context->projMtx[4];
    out[6] = context->projMtx[5];
}

__declspec(section ".fzgxpool")
void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id) {
    u32 reg;
    u32 addr;

    addr = id * 4;
    reg = addr | 0xB0000;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(reg);
    WriteMTXPS4x3(mtx, &GXWGFifo);
}

__declspec(section ".fzgxpool")
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id) {
    u32 reg;
    u32 addr;

    addr = id * 3 + 0x400;
    reg = addr | 0x80000;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(reg);
    WriteMTXPS3x3from3x4(mtx, &GXWGFifo);
}

extern void __GXSetMatrixIndex(GXAttr index);

__declspec(section ".fzgxpool")
void GXSetCurrentMtx(u32 value) {
    GXData * context = gx;
    context->matIdxA = (context->matIdxA & ~0x3fu) | value;
    __GXSetMatrixIndex(0);
}

__declspec(section ".fzgxpool")
void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type) {
    u32 command;
    u32 count;
    u32 addr;

    if (id >= 64) {
        addr = (id - 64) * 4 + 0x500;
    } else {
        addr = id * 4;
    }
    if (type == 1) {
        count = 8;
    } else {
        count = 12;
    }
    command = (count - 1) << 16;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | command);
    if (type == 0) {
        WriteMTXPS4x3(mtx, &GXWGFifo);
    } else {
        WriteMTXPS4x2(mtx, &GXWGFifo);
    }
}

extern void fn_80038878(f32 near_z, f32 side_x);

__declspec(section ".fzgxpool")
void fn_80038DE8(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z, u32 field) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 zmin;
    f32 zmax;
    f32 half_height;

    if (field == 0) {
        top -= 0.5f;
    }
    sx = width / 2.0f;
    sy = -height / 2.0f;
    ox = 342.0f + (left + (width / 2.0f));
    half_height = height / 2.0f;
    oy = 342.0f + (top + half_height);
    zmin = 1.6777215e7f * near_z;
    zmax = 1.6777215e7f * far_z;
    sz = zmax - zmin;
    oz = zmax;
    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = width;
    gx->vpHt = height;
    gx->vpNearz = near_z;
    gx->vpFarz = far_z;
    if (gx->fgRange != 0) {
        fn_80038878(near_z, gx->fgSideX);
    }
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x5101a);
    GX_WRITE_F32(sx);
    GX_WRITE_F32(sy);
    GX_WRITE_F32(sz);
    GX_WRITE_F32(ox);
    GX_WRITE_F32(oy);
    GX_WRITE_F32(oz);
    gx->bpSentNot = 1;
}

extern void fn_8003A7C4(void);

#ifndef __MWERKS__
/* Host definition of retail fn_8003A7C4 (no C yet: the retail asm is linked under MWCC): the viewport words of
 * GXSetViewport. The z scale and offset are the PAL shadow words GXInit sets (2^24 and 0); the USA fn_80038DE8 uses the literal 2^24 - 1. */
void fn_8003A7C4(void) {
    f32 sx = gx->vpWd * 0.5f;
    f32 sy = -gx->vpHt * 0.5f;
    f32 far_z = gx->vpFarz * GX_PAL_ZSCALE(gx);
    f32 sz = far_z - gx->vpNearz * GX_PAL_ZSCALE(gx);
    f32 ox = 342.0f + (gx->vpLeft + sx);
    f32 oy = 342.0f + (gx->vpTop + gx->vpHt * 0.5f);
    f32 oz = far_z + GX_PAL_ZOFFSET(gx);
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x5101a);
    GX_WRITE_F32(sx);
    GX_WRITE_F32(sy);
    GX_WRITE_F32(sz);
    GX_WRITE_F32(ox);
    GX_WRITE_F32(oy);
    GX_WRITE_F32(oz);
}
#endif

void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z) {
    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = width;
    gx->vpHt = height;
    gx->vpNearz = near_z;
    gx->vpFarz = far_z;
    fn_8003A7C4();
    gx->bpSentNot = 1;
}

__declspec(section ".fzgxpool")
void fn_80038F10(f32* out) {
    GXData * context = gx;
    out[0] = context->vpLeft;
    out[1] = context->vpTop;
    out[2] = context->vpWd;
    out[3] = context->vpHt;
    out[4] = context->vpNearz;
    out[5] = context->vpFarz;
}

#define MASK(bitCount, bitShift) ((u32)(((1 << (bitCount)) - 1) << (bitShift)))

__declspec(section ".fzgxpool")
void GXSetScissor(u32 left, u32 top, u32 width, u32 height) {
    u32 tp, lf, bm, rt;

    tp = top + 342;
    lf = left + 342;
    bm = tp + height - 1;
    rt = lf + width - 1;
    gx->suScis0 = __rlwimi(gx->suScis0, tp, 0, 21, 31);
    gx->suScis0 = __rlwimi(gx->suScis0, lf, 12, 9, 19);
    gx->suScis1 = __rlwimi(gx->suScis1, bm, 0, 21, 31);
    gx->suScis1 = __rlwimi(gx->suScis1, rt, 12, 9, 19);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((gx->suScis0));
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((gx->suScis1));
    gx->bpSentNot = 0;
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
u32 GXSetScissorBoxOffset(s32 x, s32 y) {
    u32 reg = 0;
    u32 hx = (u32)(x + 0x156) >> 1;
    u32 hy = (u32)(y + 0x156) >> 1;
    GXData *context = gx;
    reg = __rlwimi(reg, hx, 0, 22, 31);
    reg = __rlwimi(reg, hy, 10, 12, 21);
    reg = __rlwimi(reg, 0x59, 24, 0, 7);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    context->bpSentNot = 0;
    return (uptr)context;
}

__declspec(section ".fzgxpool")
void GXSetClipMode(GXClipMode mode) {
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_XF_REG);
    GX_WRITE_S32((GX_XF_REG_CLIPDISABLE));
    ;
    GX_WRITE_S32((mode));
    ;
    gx->bpSentNot = ((GXBool)1);
}

// Hardware or OS state can change asynchronously.

__declspec(section ".fzgxpool")
void __GXSetMatrixIndex(GXAttr index) {
    if (index < GX_VA_TEX4MTXIDX) {
        GX_WRITE_S8(GX_FIFO_CMD_LOAD_CP_REG);
        GX_WRITE_S8((GX_CP_REG_MTXIDXA));
        GX_WRITE_S32((gx->matIdxA));
        ;
        GX_WRITE_S8(GX_FIFO_CMD_LOAD_XF_REG);
        GX_WRITE_S32((GX_XF_REG_MATRIXINDEX0));
        ;
        GX_WRITE_S32((gx->matIdxA));
        ;
    } else {
        GX_WRITE_S8(GX_FIFO_CMD_LOAD_CP_REG);
        GX_WRITE_S8((GX_CP_REG_MTXIDXB));
        GX_WRITE_S32((gx->matIdxB));
        ;
        GX_WRITE_S8(GX_FIFO_CMD_LOAD_XF_REG);
        GX_WRITE_S32((GX_XF_REG_MATRIXINDEX1));
        ;
        GX_WRITE_S32((gx->matIdxB));
        ;
    }
    gx->bpSentNot = ((GXBool)1);
}
