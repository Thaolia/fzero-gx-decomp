/* PAL (GFZP01) sub-range fragment of dol/gx/GXGeometry.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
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

void fn_8003458C(void);

void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

void __GXSendFlushPrim(void);

void GXSetLineWidth(u8 width, GXTexOffset offsets);

void GXSetPointSize(u8 width, GXTexOffset offsets);

void fn_80034834(u32 arg0, u32 arg1, u32 arg2);

void fn_80034890(s32 mode) {
    switch (mode) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 1;
        break;
    }
    gx->genMode = __rlwimi(gx->genMode, mode, 14, 16, 17);
    gx->dirtyState |= 4;
}

void GXSetCoPlanar(u8 enable) {
    u32 reg;
    gx->genMode = __rlwimi(gx->genMode, enable, 19, 12, 12);
    reg = 0xFE080000;
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(gx->genMode);
}

void __GXSetGenMode(void);
