/* PAL (GFZP01) sub-range fragment of dol/gx/GXTev.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

extern struct GXTevData lbl_8012B368;

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

void fn_800371F8(s32 id, GXColor color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    reg_ra = __rlwimi(reg_ra, color.r, 0, 21, 31);
    reg_ra = __rlwimi(reg_ra, color.a, 12, 9, 19);
    reg_ra = __rlwimi(reg_ra, 0xe0 + id * 2, 24, 0, 7);
    reg_bg = __rlwimi(reg_bg, color.b, 0, 21, 31);
    reg_bg = __rlwimi(reg_bg, color.g, 12, 9, 19);
    reg_bg = __rlwimi(reg_bg, 0xe1 + id * 2, 24, 0, 7);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

void fn_8003726C(s32 id, GXColorS10 color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    reg_ra = __rlwimi(reg_ra, color.r & 0x7ff, 0, 21, 31);
    reg_ra = __rlwimi(reg_ra, color.a & 0x7ff, 12, 9, 19);
    reg_ra = __rlwimi(reg_ra, 0xe0 + id * 2, 24, 0, 7);
    reg_bg = __rlwimi(reg_bg, color.b & 0x7ff, 0, 21, 31);
    reg_bg = __rlwimi(reg_bg, color.g & 0x7ff, 12, 9, 19);
    reg_bg = __rlwimi(reg_bg, 0xe1 + id * 2, 24, 0, 7);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

void fn_800372E0(s32 id, GXColor color) {
    u32 reg_ra = 0;
    u32 reg_bg = 0;

    reg_ra = __rlwimi(reg_ra, color.r, 0, 24, 31);
    reg_ra = __rlwimi(reg_ra, color.a, 12, 12, 19);
    reg_ra = __rlwimi(reg_ra, 8, 20, 8, 11);
    reg_ra = __rlwimi(reg_ra, 0xe0 + id * 2, 24, 0, 7);
    reg_bg = __rlwimi(reg_bg, color.b, 0, 24, 31);
    reg_bg = __rlwimi(reg_bg, color.g, 12, 12, 19);
    reg_bg = __rlwimi(reg_bg, 8, 20, 8, 11);
    reg_bg = __rlwimi(reg_bg, 0xe1 + id * 2, 24, 0, 7);
    GX_WRITE_RAS_REG(reg_ra);
    GX_WRITE_RAS_REG(reg_bg);
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel, GXTevSwapSel texSel) {
    u32 *reg = &gx->teva[stage];
    *reg = __rlwimi(*reg, (int)(rasSel), 0, 30, 31);
    *reg = __rlwimi(*reg, (int)(texSel), 2, 28, 29);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((*reg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void GXSetNumTevStages(u32 arg0) {
    GXData *state = gx;
    u32 value;
    value = (state->genMode & 0xFFFFC3FF) | (((arg0 & 0xFF) - 1) << 10);
    state->genMode = value;
    state->dirtyState |= 4;
}
