/* PAL (GFZP01) sub-range fragment of dol/gx/GXBump.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

__declspec(section ".fzgxpool")
void GXSetTevIndirect(GXTevStageID tevStage, GXIndTexStageID texStage, GXIndTexFormat texFmt,
                 GXIndTexBiasSel biasSel, GXIndTexMtxID mtxID, GXIndTexWrap wrapS,
                 GXIndTexWrap wrapT, u8 addPrev, u8 utcLod, GXIndTexAlphaSel alphaSel) {
    u32 field = 0;
    field = __rlwimi(field, (int)(texStage), 0, 30, 31);
    field = __rlwimi(field, (int)(texFmt), 2, 28, 29);
    field = __rlwimi(field, (int)(biasSel), 4, 25, 27);
    field = __rlwimi(field, (int)(alphaSel), 7, 23, 24);
    field = __rlwimi(field, (int)(mtxID), 9, 19, 22);
    field = __rlwimi(field, (int)(wrapS), 13, 16, 18);
    field = __rlwimi(field, (int)(wrapT), 16, 13, 15);
    field = __rlwimi(field, (int)(utcLod), 19, 12, 12);
    field = __rlwimi(field, (int)(addPrev), 20, 11, 11);
    field = __rlwimi(field, (int)(tevStage + 0x10), 24, 0, 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(field);
    gx->bpSentNot = 0;
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

__declspec(section ".fzgxpool")
void fn_80036AC4(GXIndTexMtxID mtx_id, const f32 offset[2][3], s8 scale_exp) {
    s32 mtx[6];
    u32 reg;
    u32 id;

    switch (mtx_id) {
    case GX_ITM_0:
    case GX_ITM_1:
    case GX_ITM_2:
        id = mtx_id - 1;
        break;
    case GX_ITM_S0:
    case GX_ITM_S1:
    case GX_ITM_S2:
        id = mtx_id - 5;
        break;
    case GX_ITM_T0:
    case GX_ITM_T1:
    case GX_ITM_T2:
        id = mtx_id - 9;
        break;
    default:
        id = 0;
        break;
    }

    mtx[0] = (s32)(1024.0f * offset[0][0]) & 0x7FF;
    mtx[1] = (s32)(1024.0f * offset[1][0]) & 0x7FF;
    scale_exp += 0x11;
    reg = 0;
    SET_REG_FIELD_RL(reg, 11, 0, mtx[0]);
    SET_REG_FIELD_RL(reg, 11, 11, mtx[1]);
    SET_REG_FIELD_RL(reg, 2, 22, scale_exp & 3);
    SET_REG_FIELD_RL(reg, 8, 24, id * 3 + 6);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(reg);

    mtx[2] = (s32)(1024.0f * offset[0][1]) & 0x7FF;
    mtx[3] = (s32)(1024.0f * offset[1][1]) & 0x7FF;
    reg = 0;
    SET_REG_FIELD_RL(reg, 11, 0, mtx[2]);
    SET_REG_FIELD_RL(reg, 11, 11, mtx[3]);
    SET_REG_FIELD_RL(reg, 2, 22, (scale_exp >> 2) & 3);
    SET_REG_FIELD_RL(reg, 8, 24, id * 3 + 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(reg);

    mtx[4] = (s32)(1024.0f * offset[0][2]) & 0x7FF;
    mtx[5] = (s32)(1024.0f * offset[1][2]) & 0x7FF;
    reg = 0;
    SET_REG_FIELD_RL(reg, 11, 0, mtx[4]);
    SET_REG_FIELD_RL(reg, 11, 11, mtx[5]);
    SET_REG_FIELD_RL(reg, 2, 22, (scale_exp >> 4) & 3);
    SET_REG_FIELD_RL(reg, 8, 24, id * 3 + 8);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(reg);

    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void GXSetIndTexCoordScale(GXIndTexStageID texStage, GXIndTexScale scaleS, GXIndTexScale scaleT) {
    GXData *data;
    switch (texStage) {
    case GX_INDTEXSTAGE0:
        data = gx;
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(scaleS), 0, 28, 31);
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(scaleT), 4, 24, 27);
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(0x25), 24, 0, 7);
        GX_WRITE_U8(0x61);
        GX_WRITE_S32(data->IndTexScale0);
        break;
    case GX_INDTEXSTAGE1:
        data = gx;
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(scaleS), 8, 20, 23);
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(scaleT), 12, 16, 19);
        data->IndTexScale0 = __rlwimi(data->IndTexScale0, (int)(0x25), 24, 0, 7);
        GX_WRITE_U8(0x61);
        GX_WRITE_S32(data->IndTexScale0);
        break;
    case GX_INDTEXSTAGE2:
        data = gx;
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(scaleS), 0, 28, 31);
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(scaleT), 4, 24, 27);
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(0x26), 24, 0, 7);
        GX_WRITE_U8(0x61);
        GX_WRITE_S32(data->IndTexScale1);
        break;
    case GX_INDTEXSTAGE3:
        data = gx;
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(scaleS), 8, 20, 23);
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(scaleT), 12, 16, 19);
        data->IndTexScale1 = __rlwimi(data->IndTexScale1, (int)(0x26), 24, 0, 7);
        GX_WRITE_U8(0x61);
        GX_WRITE_S32(data->IndTexScale1);
        break;
    }
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
static inline void GXSetWasteFlags() {
    GXData *data = gx;
    data->dirtyState |= GX_DIRTY_SU_TEX | GX_DIRTY_BP_MASK;
    data->bpSentNot = 0;
}

void GXSetIndTexOrder(GXIndTexStageID stage, GXTexCoordID coord, GXTexMapID map) {
    if (map == 0xFF) {
        map = 0;
    }
    if (coord == 0xFF) {
        coord = 0;
    }
    switch (stage) {
    case GX_INDTEXSTAGE0:
        (gx->iref) = __rlwimi(gx->iref, (int)(map), 0, 29, 31);
        gx->iref = __rlwimi(gx->iref, (int)(coord), 3, 26, 28);
        break;
    case GX_INDTEXSTAGE1:
        (gx->iref) = __rlwimi(gx->iref, (int)(map), 6, 23, 25);
        gx->iref = __rlwimi(gx->iref, (int)(coord), 9, 20, 22);
        break;
    case GX_INDTEXSTAGE2:
        (gx->iref) = __rlwimi(gx->iref, (int)(map), 12, 17, 19);
        gx->iref = __rlwimi(gx->iref, (int)(coord), 15, 14, 16);
        break;
    case GX_INDTEXSTAGE3:
        (gx->iref) = __rlwimi(gx->iref, (int)(map), 18, 11, 13);
        gx->iref = __rlwimi(gx->iref, (int)(coord), 21, 8, 10);
        break;
    }
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(gx->iref);
    GXSetWasteFlags();
}

__declspec(section ".fzgxpool")
void GXSetNumIndStages(u32 arg0) {
    GXData *state = gx;
    state->genMode = (state->genMode & 0xFFF8FFFF) | ((arg0 & 0xFF) << 16);
    state->dirtyState |= 6;
}

void GXSetTevIndirect(GXTevStageID tevStage, GXIndTexStageID texStage, GXIndTexFormat texFmt,
                      GXIndTexBiasSel biasSel, GXIndTexMtxID mtxID, GXIndTexWrap wrapS,
                      GXIndTexWrap wrapT, u8 addPrev, u8 utcLod, GXIndTexAlphaSel alphaSel);

__declspec(section ".fzgxpool")
void fn_80036EDC(GXTevStageID tevStage) {
    GXSetTevIndirect(tevStage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF,
                     GX_ITW_OFF, 0, 0, GX_ITBA_OFF);
}

#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

__declspec(section ".fzgxpool")
void fn_80036F24(void) {
    u32 stage_count;
    u32 i;
    u32 tex_map;
    u32 new_mask;

    new_mask = 0;
    stage_count = GET_REG_FIELD(gx->genMode, 3, 16);
    for (i = 0; i < stage_count; i++) {
        switch (i) {
        case 0:
            tex_map = GET_REG_FIELD(gx->iref, 3, 0);
            break;
        case 1:
            tex_map = GET_REG_FIELD(gx->iref, 3, 6);
            break;
        case 2:
            tex_map = GET_REG_FIELD(gx->iref, 3, 12);
            break;
        case 3:
            tex_map = GET_REG_FIELD(gx->iref, 3, 18);
            break;
        }
        new_mask |= 1 << tex_map;
    }
    if ((gx->bpMask & 0xff) != new_mask) {
        SET_REG_FIELD(gx->bpMask, 8, 0, new_mask);
        GX_WRITE_RAS_REG(gx->bpMask);
        gx->bpSentNot = 0;
    }
}

__declspec(section ".fzgxpool")
void __GXFlushTextureState(void) {
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(gx->bpMask);
    gx->bpSentNot = 0;
}
