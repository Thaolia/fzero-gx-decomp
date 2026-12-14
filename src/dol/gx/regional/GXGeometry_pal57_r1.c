/* PAL (GFZP01) sub-range fragment of dol/gx/GXGeometry.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

void __GXSetSUTexRegs(void);
void fn_80036F24(void);
void __GXSetGenMode(void);
void __GXSetVCD(void);
void fn_80033650(void);
void __GXCalculateVLim(void);
void __GXSendFlushPrim(void);

void fn_8003458C(void) {
    u32 dirty = gx->dirtyState;
    if (dirty & 1) {
        __GXSetSUTexRegs();
    }
    if (dirty & 2) {
        fn_80036F24();
    }
    if (dirty & 4) {
        __GXSetGenMode();
    }
    if (dirty & 8) {
        __GXSetVCD();
    }
    if (dirty & 0x10) {
        fn_80033650();
    }
    if (dirty & 0x18) {
        __GXCalculateVLim();
    }
    gx->dirtyState = 0;
}

void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts) {
    if (gx->dirtyState != 0) {
        fn_8003458C();
    }
    if (*(u32 *)&gx->vNumNot == 0) {
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

__declspec(section ".fzgxpool")
void __GXSendFlushPrim(void) {
    u32 i;
    u32 sz = gx->vNum * gx->vLim;
    GX_WRITE_U8(0x98);
    GX_WRITE_U16(gx->vNum);
    for (i = 0; i < sz; i += 4) {
        GX_WRITE_S32(0);
    }
    gx->bpSentNot = 1;
}

__declspec(section ".fzgxpool")
void GXSetLineWidth(u8 width, GXTexOffset offsets) {
    GXData *data = gx;
    data->lpSize = __rlwimi(data->lpSize, (int)(width), 0, 24, 31);
    data->lpSize = __rlwimi(data->lpSize, (int)(offsets), 16, 13, 15);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(data->lpSize);
    data->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void GXSetPointSize(u32 arg0, u32 arg1) {
    GXData *reg;
    u32 shifted;
    u32 command;
    // The FIFO pointer is volatile because it names memory-mapped hardware.
    volatile u8 *fifo;
    u16 zero;

    reg = gx;
    shifted = arg1 << 19;
    command = 0x61;
    // The GX write-gather FIFO is memory-mapped hardware.
    fifo = GX_FIFO_PORT;
    reg->lpSize = ((reg->lpSize & 0xFFFF00FF) & ~0xFF00) | ((arg0 << 8) & 0xFF00);
    zero = 0;
    reg->lpSize = (reg->lpSize & 0xFFC7FFFF) | shifted;
    GX_FIFO_PTR_U8(fifo, command);
    // The FIFO write is volatile because it accesses memory-mapped hardware.
    GX_FIFO_PTR_U32(fifo, reg->lpSize);
    reg->bpSentNot = zero;
}

__declspec(section ".fzgxpool")
void fn_80034834(u32 arg0, u32 arg1, u32 arg2) {
    GXData *reg;
    u32 command;
    // The GX write-gather FIFO is memory-mapped hardware.
    volatile u8 *fifo;

    reg = gx;
    reg->suTs0[arg0] = (reg->suTs0[arg0] & 0xFFFBFFFF) | ((arg1 & 0xFF) << 18);
    reg->suTs0[arg0] = (reg->suTs0[arg0] & 0xFFF7FFFF) | ((arg2 & 0xFF) << 19);
    command = 0x61;
    fifo = GX_FIFO_PORT;
    GX_FIFO_PTR_U8(fifo, command);
    // The FIFO data write is volatile because it accesses memory-mapped hardware.
    GX_FIFO_PTR_U32(fifo, *(u32 *)((u8 *)reg->suTs0 + arg0 * 4));
    reg->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void fn_80034890(s32 mode) {
    GXData *state;

    switch (mode) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 1;
        break;
    }

    state = gx;
    state->genMode = (state->genMode & 0xffff3fff) | (mode << 14);
    state->dirtyState |= 4;
}

__declspec(section ".fzgxpool")
void GXSetCoPlanar(u32 arg0) {
    GXData *data;
    u32 value;

    data = gx;
    value = (arg0 & 0xFF) << 19;
    data->genMode = (data->genMode & 0xFFF7FFFF) | value;
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(0xFE080000);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(data->genMode);
}

__declspec(section ".fzgxpool")
void __GXSetGenMode(void) {
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(gx->genMode);
    gx->bpSentNot = 0;
}
