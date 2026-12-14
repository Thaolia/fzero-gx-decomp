/* PAL (GFZP01) sub-range fragment of dol/gx/GXTev.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

extern struct GXTevData lbl_8012B368;

void GXSetTevOp(GXTevStageID stage, GXTevMode mode);

#define SET_REG_FIELD_RLWIMI(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

void fn_800370A0(s32 stage, s32 a, s32 b, s32 c, s32 d);

void fn_800370E4(s32 stage, s32 a, s32 b, s32 c, s32 d);

void fn_80037128(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);

void fn_80037190(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void fn_800371F8(s32 id, GXColor color);

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

void fn_8003726C(s32 id, GXColorS10 color);

void fn_800372E0(s32 id, GXColor color);

void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel) {
    u32 *reg;
    reg = &gx->tevKsel[stage >> 1];
    if (stage & 1) {
        *reg = __rlwimi(*reg, (int)(sel), 14, 13, 17);
    } else {
        *reg = __rlwimi(*reg, (int)(sel), 4, 23, 27);
    }
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel) {
    u32 *reg;
    reg = &gx->tevKsel[stage >> 1];
    if (stage & 1) {
        *reg = __rlwimi(*reg, (int)(sel), 19, 8, 12);
    } else {
        *reg = __rlwimi(*reg, (int)(sel), 9, 18, 22);
    }
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel, GXTevSwapSel texSel) {
    u32 *reg = &gx->teva[stage];
    *reg = __rlwimi(*reg, (int)(rasSel), 0, 30, 31);
    *reg = __rlwimi(*reg, (int)(texSel), 2, 28, 29);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue,
                 GXTevColorChan alpha) {
    u32 *reg;
    reg = &gx->tevKsel[table << 1];
    *reg = __rlwimi(*reg, (int)(red), 0, 30, 31);
    *reg = __rlwimi(*reg, (int)(green), 2, 28, 29);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    reg = &gx->tevKsel[(table << 1) + 1];
    *reg = __rlwimi(*reg, (int)(blue), 0, 30, 31);
    *reg = __rlwimi(*reg, (int)(alpha), 2, 28, 29);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1) {
    u32 reg = 0xF3000000;
    reg = __rlwimi(reg, (int)(ref0), 0, 24, 31);
    reg = __rlwimi(reg, (int)(ref1), 8, 16, 23);
    reg = __rlwimi(reg, (int)(comp0), 16, 13, 15);
    reg = __rlwimi(reg, (int)(comp1), 19, 10, 12);
    reg = __rlwimi(reg, (int)(op), 22, 8, 9);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

void GXSetZTexture(GXZTexOp op, GXTexFmt format, u32 bias) {
    u32 val1;
    u32 val2;
    u32 val3;
    val1 = 0;
    val1 = __rlwimi(val1, (int)(bias), 0, 8, 31);
    val1 = __rlwimi(val1, (int)(0xF4), 24, 0, 7);
    val2 = 0;
    switch (format) {
    case GX_TF_Z8:
        val3 = 0;
        break;
    case GX_TF_Z16:
        val3 = 1;
        break;
    case GX_TF_Z24X8:
        val3 = 2;
        break;
    default:
        val3 = 2;
        break;
    }
    val2 = __rlwimi(val2, (int)(val3), 0, 30, 31);
    val2 = __rlwimi(val2, (int)(op), 2, 28, 29);
    val2 = __rlwimi(val2, (int)(0xF5), 24, 0, 7);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((val1));
    ;
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((val2));
    ;
    gx->bpSentNot = ((GXBool)0);
}

extern int lbl_8012B3B8[];

void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color) {

    u32 *reg;
    u32 tempMap;
    u32 tempCoord;
    reg = &gx->tref[stage / 2];
    gx->texmapId[stage] = map;
    tempMap = map & ~0x100;
    tempMap = (tempMap >= GX_MAX_TEXMAP) ? GX_TEXMAP0 : tempMap;
    if (coord >= GX_MAXCOORD) {
        tempCoord = GX_TEXCOORD0;
        gx->tevTcEnab = gx->tevTcEnab & ~(1 << stage);
    } else {
        tempCoord = coord;
        gx->tevTcEnab = gx->tevTcEnab | (1 << stage);
    }
    if (stage & 1) {
        *reg = __rlwimi(*reg, (int)(tempMap), 12, 17, 19);
        *reg = __rlwimi(*reg, (int)(tempCoord), 15, 14, 16);
        *reg = __rlwimi(*reg, (int)((color == GX_COLOR_NULL ? 7 : lbl_8012B3B8[color])), 19, 10, 12);
        *reg = __rlwimi(*reg, (int)(((map != GX_TEXMAP_NULL) && !(map & 0x100))), 18, 13, 13);
    } else {
        *reg = __rlwimi(*reg, (int)(tempMap), 0, 29, 31);
        *reg = __rlwimi(*reg, (int)(tempCoord), 3, 26, 28);
        *reg = __rlwimi(*reg, (int)((color == GX_COLOR_NULL ? 7 : lbl_8012B3B8[color])), 7, 22, 24);
        *reg = __rlwimi(*reg, (int)(((map != GX_TEXMAP_NULL) && !(map & 0x100))), 6, 25, 25);
    }
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
    gx->dirtyState |= 1;
}

void GXSetNumTevStages(u8 arg0) {
    u32 reg = gx->genMode;
    reg = __rlwimi(reg, arg0 - 1, 10, 18, 21);
    gx->genMode = reg;
    gx->dirtyState |= 4;
}
