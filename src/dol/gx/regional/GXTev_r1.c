/* PAL (GFZP01) sub-range fragment of dol/gx/GXTev.c: the USA source without the functions PAL compiles differently or that need a device (fn_800371F8, fn_8003726C, fn_800372E0, GXSetTevKColorSel, GXSetTevKAlphaSel, GXSetTevSwapMode, GXSetTevSwapModeTable, GXSetAlphaCompare, GXSetZTexture, GXSetTevOrder, GXSetNumTevStages). USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

extern struct GXTevData lbl_8012B368;

void GXSetTevOp(GXTevStageID stage, GXTevMode mode) {
    struct GXTevData *data = &lbl_8012B368;

    u32 *color;
    u32 *alpha;
    u32 tevReg;
    if (stage == GX_TEVSTAGE0) {
        color = ((u32 *)((u8 *)data + (uptr) & ((struct GXTevData *)0)->TEVCOpTableST0) + mode);
        alpha = ((u32 *)((u8 *)data + (uptr) & ((struct GXTevData *)0)->TEVAOpTableST0) + mode);
    } else {
        color = ((u32 *)((u8 *)data + (uptr) & ((struct GXTevData *)0)->TEVCOpTableST1) + mode);
        alpha = ((u32 *)((u8 *)data + (uptr) & ((struct GXTevData *)0)->TEVAOpTableST1) + mode);
    }
    tevReg = gx->tevc[stage];
    tevReg = (*color & ~0xFF000000) | (tevReg & 0xFF000000);
    do {
        GX_WRITE_U8((u8)(0x61));
        GX_WRITE_U32((u32)(tevReg));
        ;
    } while (0);
    gx->tevc[stage] = tevReg;
    tevReg = gx->teva[stage];
    tevReg = (*alpha & ~0xFF00000F) | (tevReg & 0xFF00000F);
    do {
        GX_WRITE_U8((u8)(0x61));
        GX_WRITE_U32((u32)(tevReg));
        ;
    } while (0);
    gx->teva[stage] = tevReg;
    gx->bpSentNot = ((GXBool)0);
}

#define SET_REG_FIELD_RLWIMI(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

void fn_800370A0(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 reg = gx->tevc[stage];

    SET_REG_FIELD_RLWIMI(reg, 4, 12, a);
    GX_FIFO_LITERAL_U8(0x61);
    SET_REG_FIELD_RLWIMI(reg, 4, 8, b);
    SET_REG_FIELD_RLWIMI(reg, 4, 4, c);
    SET_REG_FIELD_RLWIMI(reg, 4, 0, d);
    GX_FIFO_LITERAL_U32(reg);
    gx->tevc[stage] = reg;
    gx->bpSentNot = 0;
}

void fn_800370E4(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 reg = gx->teva[stage];

    SET_REG_FIELD_RLWIMI(reg, 3, 13, a);
    SET_REG_FIELD_RLWIMI(reg, 3, 10, b);
    SET_REG_FIELD_RLWIMI(reg, 3, 7, c);
    SET_REG_FIELD_RLWIMI(reg, 3, 4, d);
    GX_WRITE_RAS_REG(reg);
    gx->teva[stage] = reg;
    gx->bpSentNot = 0;
}

void fn_80037128(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 reg = gx->tevc[stage];

    SET_REG_FIELD_RLWIMI(reg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, scale);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, bias);
    } else {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, 3);
    }
    SET_REG_FIELD_RLWIMI(reg, 1, 19, clamp);
    SET_REG_FIELD_RLWIMI(reg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(reg);
    gx->tevc[stage] = reg;
    gx->bpSentNot = 0;
}

void fn_80037190(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 reg = gx->teva[stage];

    SET_REG_FIELD_RLWIMI(reg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, scale);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, bias);
    } else {
        SET_REG_FIELD_RLWIMI(reg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD_RLWIMI(reg, 2, 16, 3);
    }
    SET_REG_FIELD_RLWIMI(reg, 1, 19, clamp);
    SET_REG_FIELD_RLWIMI(reg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(reg);
    gx->teva[stage] = reg;
    gx->bpSentNot = 0;
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void fn_800371F8(s32 id, GXColor color);

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

void fn_8003726C(s32 id, GXColorS10 color);

void fn_800372E0(s32 id, GXColor color);

void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);

void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);

void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel, GXTevSwapSel texSel);

void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue,
                 GXTevColorChan alpha);

void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1);

void GXSetZTexture(GXZTexOp op, GXTexFmt format, u32 bias);

extern int lbl_8012B3B8[];

void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);

void GXSetNumTevStages(u32 arg0);
