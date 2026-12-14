/* PAL (GFZP01) sub-range fragment of dol/gx/GXAttr.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include <types.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx_platform.h"
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

void __GXXfVtxSpecs(void);

static inline void SETVCDATTR(GXAttr attr, GXAttrType type) {
    switch (attr) {
    case GX_VA_PNMTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_POSMTXIDX_END - GX_CP_VCD_LO_POSMTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_POSMTXIDX_ST) -
                   ((GX_CP_VCD_LO_POSMTXIDX_END - GX_CP_VCD_LO_POSMTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_POSMTXIDX_ST) -
                             ((GX_CP_VCD_LO_POSMTXIDX_END - GX_CP_VCD_LO_POSMTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX0MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX0MTXIDX_END - GX_CP_VCD_LO_TEX0MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX0MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX0MTXIDX_END - GX_CP_VCD_LO_TEX0MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX0MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX0MTXIDX_END - GX_CP_VCD_LO_TEX0MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX1MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX1MTXIDX_END - GX_CP_VCD_LO_TEX1MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX1MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX1MTXIDX_END - GX_CP_VCD_LO_TEX1MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX1MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX1MTXIDX_END - GX_CP_VCD_LO_TEX1MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX2MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX2MTXIDX_END - GX_CP_VCD_LO_TEX2MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX2MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX2MTXIDX_END - GX_CP_VCD_LO_TEX2MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX2MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX2MTXIDX_END - GX_CP_VCD_LO_TEX2MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX3MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX3MTXIDX_END - GX_CP_VCD_LO_TEX3MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX3MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX3MTXIDX_END - GX_CP_VCD_LO_TEX3MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX3MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX3MTXIDX_END - GX_CP_VCD_LO_TEX3MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX4MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX4MTXIDX_END - GX_CP_VCD_LO_TEX4MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX4MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX4MTXIDX_END - GX_CP_VCD_LO_TEX4MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX4MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX4MTXIDX_END - GX_CP_VCD_LO_TEX4MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX5MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX5MTXIDX_END - GX_CP_VCD_LO_TEX5MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX5MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX5MTXIDX_END - GX_CP_VCD_LO_TEX5MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX5MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX5MTXIDX_END - GX_CP_VCD_LO_TEX5MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX6MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX6MTXIDX_END - GX_CP_VCD_LO_TEX6MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX6MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX6MTXIDX_END - GX_CP_VCD_LO_TEX6MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX6MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX6MTXIDX_END - GX_CP_VCD_LO_TEX6MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_TEX7MTXIDX:
        (gx->vcdLo) =
            (gx->vcdLo &
             ~(((1 << ((GX_CP_VCD_LO_TEX7MTXIDX_END - GX_CP_VCD_LO_TEX7MTXIDX_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_LO_TEX7MTXIDX_ST) -
                   ((GX_CP_VCD_LO_TEX7MTXIDX_END - GX_CP_VCD_LO_TEX7MTXIDX_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_TEX7MTXIDX_ST) -
                             ((GX_CP_VCD_LO_TEX7MTXIDX_END - GX_CP_VCD_LO_TEX7MTXIDX_ST + 1)) + 1));
        break;
    case GX_VA_POS:
        (gx->vcdLo) = (gx->vcdLo & ~(((1 << ((GX_CP_VCD_LO_POS_END - GX_CP_VCD_LO_POS_ST + 1))) - 1)
                                     << (31 - (GX_CP_VCD_LO_POS_ST) -
                                         ((GX_CP_VCD_LO_POS_END - GX_CP_VCD_LO_POS_ST + 1)) + 1))) |
                      ((int)(type) << (31 - (GX_CP_VCD_LO_POS_ST) -
                                       ((GX_CP_VCD_LO_POS_END - GX_CP_VCD_LO_POS_ST + 1)) + 1));
        break;
    case GX_VA_NRM:
        if (type != GX_NONE) {
            gx->hasNrms = 1;
            gx->hasBiNrms = 0;
            gx->nrmType = type;
        } else {
            gx->hasNrms = 0;
        }
        break;
    case GX_VA_NBT:
        if (type != GX_NONE) {
            gx->hasBiNrms = 1;
            gx->hasNrms = 0;
            gx->nrmType = type;
        } else {
            gx->hasBiNrms = 0;
        }
        break;
    case GX_VA_CLR0:
        (gx->vcdLo) =
            (gx->vcdLo & ~(((1 << ((GX_CP_VCD_LO_CLRDIF_END - GX_CP_VCD_LO_CLRDIF_ST + 1))) - 1)
                           << (31 - (GX_CP_VCD_LO_CLRDIF_ST) -
                               ((GX_CP_VCD_LO_CLRDIF_END - GX_CP_VCD_LO_CLRDIF_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_CLRDIF_ST) -
                             ((GX_CP_VCD_LO_CLRDIF_END - GX_CP_VCD_LO_CLRDIF_ST + 1)) + 1));
        break;
    case GX_VA_CLR1:
        (gx->vcdLo) =
            (gx->vcdLo & ~(((1 << ((GX_CP_VCD_LO_CLRSPEC_END - GX_CP_VCD_LO_CLRSPEC_ST + 1))) - 1)
                           << (31 - (GX_CP_VCD_LO_CLRSPEC_ST) -
                               ((GX_CP_VCD_LO_CLRSPEC_END - GX_CP_VCD_LO_CLRSPEC_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_LO_CLRSPEC_ST) -
                             ((GX_CP_VCD_LO_CLRSPEC_END - GX_CP_VCD_LO_CLRSPEC_ST + 1)) + 1));
        break;
    case GX_VA_TEX0:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX0COORD_END - GX_CP_VCD_HI_TEX0COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX0COORD_ST) -
                   ((GX_CP_VCD_HI_TEX0COORD_END - GX_CP_VCD_HI_TEX0COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX0COORD_ST) -
                             ((GX_CP_VCD_HI_TEX0COORD_END - GX_CP_VCD_HI_TEX0COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX1:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX1COORD_END - GX_CP_VCD_HI_TEX1COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX1COORD_ST) -
                   ((GX_CP_VCD_HI_TEX1COORD_END - GX_CP_VCD_HI_TEX1COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX1COORD_ST) -
                             ((GX_CP_VCD_HI_TEX1COORD_END - GX_CP_VCD_HI_TEX1COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX2:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX2COORD_END - GX_CP_VCD_HI_TEX2COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX2COORD_ST) -
                   ((GX_CP_VCD_HI_TEX2COORD_END - GX_CP_VCD_HI_TEX2COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX2COORD_ST) -
                             ((GX_CP_VCD_HI_TEX2COORD_END - GX_CP_VCD_HI_TEX2COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX3:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX3COORD_END - GX_CP_VCD_HI_TEX3COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX3COORD_ST) -
                   ((GX_CP_VCD_HI_TEX3COORD_END - GX_CP_VCD_HI_TEX3COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX3COORD_ST) -
                             ((GX_CP_VCD_HI_TEX3COORD_END - GX_CP_VCD_HI_TEX3COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX4:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX4COORD_END - GX_CP_VCD_HI_TEX4COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX4COORD_ST) -
                   ((GX_CP_VCD_HI_TEX4COORD_END - GX_CP_VCD_HI_TEX4COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX4COORD_ST) -
                             ((GX_CP_VCD_HI_TEX4COORD_END - GX_CP_VCD_HI_TEX4COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX5:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX5COORD_END - GX_CP_VCD_HI_TEX5COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX5COORD_ST) -
                   ((GX_CP_VCD_HI_TEX5COORD_END - GX_CP_VCD_HI_TEX5COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX5COORD_ST) -
                             ((GX_CP_VCD_HI_TEX5COORD_END - GX_CP_VCD_HI_TEX5COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX6:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX6COORD_END - GX_CP_VCD_HI_TEX6COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX6COORD_ST) -
                   ((GX_CP_VCD_HI_TEX6COORD_END - GX_CP_VCD_HI_TEX6COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX6COORD_ST) -
                             ((GX_CP_VCD_HI_TEX6COORD_END - GX_CP_VCD_HI_TEX6COORD_ST + 1)) + 1));
        break;
    case GX_VA_TEX7:
        (gx->vcdHi) =
            (gx->vcdHi &
             ~(((1 << ((GX_CP_VCD_HI_TEX7COORD_END - GX_CP_VCD_HI_TEX7COORD_ST + 1))) - 1)
               << (31 - (GX_CP_VCD_HI_TEX7COORD_ST) -
                   ((GX_CP_VCD_HI_TEX7COORD_END - GX_CP_VCD_HI_TEX7COORD_ST + 1)) + 1))) |
            ((int)(type) << (31 - (GX_CP_VCD_HI_TEX7COORD_ST) -
                             ((GX_CP_VCD_HI_TEX7COORD_END - GX_CP_VCD_HI_TEX7COORD_ST + 1)) + 1));
        break;
    }
}

void GXSetVtxDesc(GXAttr name, GXAttrType type);

void GXSetVtxDescv(GXVtxDescList *list);

// Hardware or OS state can change asynchronously.

void __GXSetVCD(void);

extern u8 lbl_801A6528[4];
extern u8 lbl_801A652C[4];
extern u8 lbl_801A6530[8];
void __GXCalculateVLim(void) {

    u32 vlim;
    u32 vcdLoReg;
    u32 vcdHiReg;
    s32 compCnt;
    if (gx->vNum == 0) {
        return;
    }
    vcdLoReg = gx->vcdLo;
    vcdHiReg = gx->vcdHi;
    compCnt = gx->vatA[GX_VTXFMT0];
    compCnt = (compCnt & 0x200) >> 9;
    vlim = ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_POSMTXIDX_ST) -
                           ((GX_CP_VCD_LO_POSMTXIDX_END - GX_CP_VCD_LO_POSMTXIDX_ST + 1)) + 1) &
            ((1 << ((GX_CP_VCD_LO_POSMTXIDX_END - GX_CP_VCD_LO_POSMTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX0MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX0MTXIDX_END - GX_CP_VCD_LO_TEX0MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX0MTXIDX_END - GX_CP_VCD_LO_TEX0MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX1MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX1MTXIDX_END - GX_CP_VCD_LO_TEX1MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX1MTXIDX_END - GX_CP_VCD_LO_TEX1MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX2MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX2MTXIDX_END - GX_CP_VCD_LO_TEX2MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX2MTXIDX_END - GX_CP_VCD_LO_TEX2MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX3MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX3MTXIDX_END - GX_CP_VCD_LO_TEX3MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX3MTXIDX_END - GX_CP_VCD_LO_TEX3MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX4MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX4MTXIDX_END - GX_CP_VCD_LO_TEX4MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX4MTXIDX_END - GX_CP_VCD_LO_TEX4MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX5MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX5MTXIDX_END - GX_CP_VCD_LO_TEX5MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX5MTXIDX_END - GX_CP_VCD_LO_TEX5MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX6MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX6MTXIDX_END - GX_CP_VCD_LO_TEX6MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX6MTXIDX_END - GX_CP_VCD_LO_TEX6MTXIDX_ST + 1))) - 1));
    vlim += ((vcdLoReg) >> (31 - (GX_CP_VCD_LO_TEX7MTXIDX_ST) -
                            ((GX_CP_VCD_LO_TEX7MTXIDX_END - GX_CP_VCD_LO_TEX7MTXIDX_ST + 1)) + 1) &
             ((1 << ((GX_CP_VCD_LO_TEX7MTXIDX_END - GX_CP_VCD_LO_TEX7MTXIDX_ST + 1))) - 1));
    vlim += lbl_801A6530[((vcdLoReg) >> (31 - (GX_CP_VCD_LO_POS_ST) -
                                         ((GX_CP_VCD_LO_POS_END - GX_CP_VCD_LO_POS_ST + 1)) + 1) &
                          ((1 << ((GX_CP_VCD_LO_POS_END - GX_CP_VCD_LO_POS_ST + 1))) - 1))];
    vlim += lbl_801A6530[((vcdLoReg) >> (31 - (GX_CP_VCD_LO_NRM_ST) -
                                         ((GX_CP_VCD_LO_NRM_END - GX_CP_VCD_LO_NRM_ST + 1)) + 1) &
                          ((1 << ((GX_CP_VCD_LO_NRM_END - GX_CP_VCD_LO_NRM_ST + 1))) - 1))] *
            (compCnt == GX_NRM_NBT ? 3 : 1);
    vlim +=
        lbl_801A6528[((vcdLoReg) >> (31 - (GX_CP_VCD_LO_CLRDIF_ST) -
                                     ((GX_CP_VCD_LO_CLRDIF_END - GX_CP_VCD_LO_CLRDIF_ST + 1)) + 1) &
                      ((1 << ((GX_CP_VCD_LO_CLRDIF_END - GX_CP_VCD_LO_CLRDIF_ST + 1))) - 1))];
    vlim += lbl_801A6528[((vcdLoReg) >>
                              (31 - (GX_CP_VCD_LO_CLRSPEC_ST) -
                               ((GX_CP_VCD_LO_CLRSPEC_END - GX_CP_VCD_LO_CLRSPEC_ST + 1)) + 1) &
                          ((1 << ((GX_CP_VCD_LO_CLRSPEC_END - GX_CP_VCD_LO_CLRSPEC_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX0COORD_ST) -
                       ((GX_CP_VCD_HI_TEX0COORD_END - GX_CP_VCD_HI_TEX0COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX0COORD_END - GX_CP_VCD_HI_TEX0COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX1COORD_ST) -
                       ((GX_CP_VCD_HI_TEX1COORD_END - GX_CP_VCD_HI_TEX1COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX1COORD_END - GX_CP_VCD_HI_TEX1COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX2COORD_ST) -
                       ((GX_CP_VCD_HI_TEX2COORD_END - GX_CP_VCD_HI_TEX2COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX2COORD_END - GX_CP_VCD_HI_TEX2COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX3COORD_ST) -
                       ((GX_CP_VCD_HI_TEX3COORD_END - GX_CP_VCD_HI_TEX3COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX3COORD_END - GX_CP_VCD_HI_TEX3COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX4COORD_ST) -
                       ((GX_CP_VCD_HI_TEX4COORD_END - GX_CP_VCD_HI_TEX4COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX4COORD_END - GX_CP_VCD_HI_TEX4COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX5COORD_ST) -
                       ((GX_CP_VCD_HI_TEX5COORD_END - GX_CP_VCD_HI_TEX5COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX5COORD_END - GX_CP_VCD_HI_TEX5COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX6COORD_ST) -
                       ((GX_CP_VCD_HI_TEX6COORD_END - GX_CP_VCD_HI_TEX6COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX6COORD_END - GX_CP_VCD_HI_TEX6COORD_ST + 1))) - 1))];
    vlim += lbl_801A652C[(
        (vcdHiReg) >> (31 - (GX_CP_VCD_HI_TEX7COORD_ST) -
                       ((GX_CP_VCD_HI_TEX7COORD_END - GX_CP_VCD_HI_TEX7COORD_ST + 1)) + 1) &
        ((1 << ((GX_CP_VCD_HI_TEX7COORD_END - GX_CP_VCD_HI_TEX7COORD_ST + 1))) - 1))];
    gx->vLim = vlim;
}

void GXGetVtxDesc(GXAttr attr, GXAttrType *type);

void fn_80032EB8(GXVtxDescList *vcd);

void GXClearVtxDesc(void);

static inline void SETVAT(u32 *vatA, u32 *vatB, u32 *vatC, GXAttr attr, GXCompCnt compCnt,
                          GXCompType compType, u8 shift) {
    switch (attr) {
    case GX_VA_POS:
        (*vatA) =
            (*vatA & ~(((1 << ((GX_CP_VAT_GRP0_POS_CNT_END - GX_CP_VAT_GRP0_POS_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP0_POS_CNT_ST) -
                           ((GX_CP_VAT_GRP0_POS_CNT_END - GX_CP_VAT_GRP0_POS_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP0_POS_CNT_ST) -
                                ((GX_CP_VAT_GRP0_POS_CNT_END - GX_CP_VAT_GRP0_POS_CNT_ST + 1)) +
                                1));
        (*vatA) =
            (*vatA & ~(((1 << ((GX_CP_VAT_GRP0_POS_TYPE_END - GX_CP_VAT_GRP0_POS_TYPE_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP0_POS_TYPE_ST) -
                           ((GX_CP_VAT_GRP0_POS_TYPE_END - GX_CP_VAT_GRP0_POS_TYPE_ST + 1)) + 1))) |
            ((int)(compType) << (31 - (GX_CP_VAT_GRP0_POS_TYPE_ST) -
                                 ((GX_CP_VAT_GRP0_POS_TYPE_END - GX_CP_VAT_GRP0_POS_TYPE_ST + 1)) +
                                 1));
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_POS_SHIFT_END - GX_CP_VAT_GRP0_POS_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_POS_SHIFT_ST) -
                   ((GX_CP_VAT_GRP0_POS_SHIFT_END - GX_CP_VAT_GRP0_POS_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP0_POS_SHIFT_ST) -
                              ((GX_CP_VAT_GRP0_POS_SHIFT_END - GX_CP_VAT_GRP0_POS_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        (*vatA) =
            (*vatA & ~(((1 << ((GX_CP_VAT_GRP0_NRM_TYPE_END - GX_CP_VAT_GRP0_NRM_TYPE_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP0_NRM_TYPE_ST) -
                           ((GX_CP_VAT_GRP0_NRM_TYPE_END - GX_CP_VAT_GRP0_NRM_TYPE_ST + 1)) + 1))) |
            ((int)(compType) << (31 - (GX_CP_VAT_GRP0_NRM_TYPE_ST) -
                                 ((GX_CP_VAT_GRP0_NRM_TYPE_END - GX_CP_VAT_GRP0_NRM_TYPE_ST + 1)) +
                                 1));
        if (compCnt == GX_NRM_NBT3) {
            (*vatA) = (*vatA &
                       ~(((1 << ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1))) - 1)
                         << (31 - (GX_CP_VAT_GRP0_NRM_CNT_ST) -
                             ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1)) + 1))) |
                      ((int)(GX_NRM_NBT)
                       << (31 - (GX_CP_VAT_GRP0_NRM_CNT_ST) -
                           ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1)) + 1));
            (*vatA) =
                (*vatA &
                 ~(((1 << ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1))) - 1)
                   << (31 - (GX_CP_VAT_GRP0_NRMIDX3_ST) -
                       ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1)) + 1))) |
                ((int)(1) << (31 - (GX_CP_VAT_GRP0_NRMIDX3_ST) -
                              ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1)) + 1));
        } else {
            (*vatA) = (*vatA &
                       ~(((1 << ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1))) - 1)
                         << (31 - (GX_CP_VAT_GRP0_NRM_CNT_ST) -
                             ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1)) + 1))) |
                      ((int)(compCnt)
                       << (31 - (GX_CP_VAT_GRP0_NRM_CNT_ST) -
                           ((GX_CP_VAT_GRP0_NRM_CNT_END - GX_CP_VAT_GRP0_NRM_CNT_ST + 1)) + 1));
            (*vatA) =
                (*vatA &
                 ~(((1 << ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1))) - 1)
                   << (31 - (GX_CP_VAT_GRP0_NRMIDX3_ST) -
                       ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1)) + 1))) |
                ((int)(0) << (31 - (GX_CP_VAT_GRP0_NRMIDX3_ST) -
                              ((GX_CP_VAT_GRP0_NRMIDX3_END - GX_CP_VAT_GRP0_NRMIDX3_ST + 1)) + 1));
        }
        break;
    case GX_VA_CLR0:
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_CLRDIFF_CNT_END - GX_CP_VAT_GRP0_CLRDIFF_CNT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_CLRDIFF_CNT_ST) -
                   ((GX_CP_VAT_GRP0_CLRDIFF_CNT_END - GX_CP_VAT_GRP0_CLRDIFF_CNT_ST + 1)) + 1))) |
            ((int)(compCnt)
             << (31 - (GX_CP_VAT_GRP0_CLRDIFF_CNT_ST) -
                 ((GX_CP_VAT_GRP0_CLRDIFF_CNT_END - GX_CP_VAT_GRP0_CLRDIFF_CNT_ST + 1)) + 1));
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_CLRDIFF_TYPE_END - GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST) -
                   ((GX_CP_VAT_GRP0_CLRDIFF_TYPE_END - GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST + 1)) + 1))) |
            ((int)(compType)
             << (31 - (GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST) -
                 ((GX_CP_VAT_GRP0_CLRDIFF_TYPE_END - GX_CP_VAT_GRP0_CLRDIFF_TYPE_ST + 1)) + 1));
        break;
    case GX_VA_CLR1:
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_CLRSPEC_CNT_END - GX_CP_VAT_GRP0_CLRSPEC_CNT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_CLRSPEC_CNT_ST) -
                   ((GX_CP_VAT_GRP0_CLRSPEC_CNT_END - GX_CP_VAT_GRP0_CLRSPEC_CNT_ST + 1)) + 1))) |
            ((int)(compCnt)
             << (31 - (GX_CP_VAT_GRP0_CLRSPEC_CNT_ST) -
                 ((GX_CP_VAT_GRP0_CLRSPEC_CNT_END - GX_CP_VAT_GRP0_CLRSPEC_CNT_ST + 1)) + 1));
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_CLRSPEC_TYPE_END - GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST) -
                   ((GX_CP_VAT_GRP0_CLRSPEC_TYPE_END - GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST + 1)) + 1))) |
            ((int)(compType)
             << (31 - (GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST) -
                 ((GX_CP_VAT_GRP0_CLRSPEC_TYPE_END - GX_CP_VAT_GRP0_CLRSPEC_TYPE_ST + 1)) + 1));
        break;
    case GX_VA_TEX0:
        (*vatA) =
            (*vatA & ~(((1 << ((GX_CP_VAT_GRP0_TXC0_CNT_END - GX_CP_VAT_GRP0_TXC0_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP0_TXC0_CNT_ST) -
                           ((GX_CP_VAT_GRP0_TXC0_CNT_END - GX_CP_VAT_GRP0_TXC0_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP0_TXC0_CNT_ST) -
                                ((GX_CP_VAT_GRP0_TXC0_CNT_END - GX_CP_VAT_GRP0_TXC0_CNT_ST + 1)) +
                                1));
        (*vatA) = (*vatA &
                   ~(((1 << ((GX_CP_VAT_GRP0_TXC0_TYPE_END - GX_CP_VAT_GRP0_TXC0_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP0_TXC0_TYPE_ST) -
                         ((GX_CP_VAT_GRP0_TXC0_TYPE_END - GX_CP_VAT_GRP0_TXC0_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP0_TXC0_TYPE_ST) -
                       ((GX_CP_VAT_GRP0_TXC0_TYPE_END - GX_CP_VAT_GRP0_TXC0_TYPE_ST + 1)) + 1));
        (*vatA) =
            (*vatA &
             ~(((1 << ((GX_CP_VAT_GRP0_TXC0_SHIFT_END - GX_CP_VAT_GRP0_TXC0_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP0_TXC0_SHIFT_ST) -
                   ((GX_CP_VAT_GRP0_TXC0_SHIFT_END - GX_CP_VAT_GRP0_TXC0_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP0_TXC0_SHIFT_ST) -
                              ((GX_CP_VAT_GRP0_TXC0_SHIFT_END - GX_CP_VAT_GRP0_TXC0_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX1:
        (*vatB) =
            (*vatB & ~(((1 << ((GX_CP_VAT_GRP1_TXC1_CNT_END - GX_CP_VAT_GRP1_TXC1_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP1_TXC1_CNT_ST) -
                           ((GX_CP_VAT_GRP1_TXC1_CNT_END - GX_CP_VAT_GRP1_TXC1_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP1_TXC1_CNT_ST) -
                                ((GX_CP_VAT_GRP1_TXC1_CNT_END - GX_CP_VAT_GRP1_TXC1_CNT_ST + 1)) +
                                1));
        (*vatB) = (*vatB &
                   ~(((1 << ((GX_CP_VAT_GRP1_TXC1_TYPE_END - GX_CP_VAT_GRP1_TXC1_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP1_TXC1_TYPE_ST) -
                         ((GX_CP_VAT_GRP1_TXC1_TYPE_END - GX_CP_VAT_GRP1_TXC1_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP1_TXC1_TYPE_ST) -
                       ((GX_CP_VAT_GRP1_TXC1_TYPE_END - GX_CP_VAT_GRP1_TXC1_TYPE_ST + 1)) + 1));
        (*vatB) =
            (*vatB &
             ~(((1 << ((GX_CP_VAT_GRP1_TXC1_SHIFT_END - GX_CP_VAT_GRP1_TXC1_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP1_TXC1_SHIFT_ST) -
                   ((GX_CP_VAT_GRP1_TXC1_SHIFT_END - GX_CP_VAT_GRP1_TXC1_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP1_TXC1_SHIFT_ST) -
                              ((GX_CP_VAT_GRP1_TXC1_SHIFT_END - GX_CP_VAT_GRP1_TXC1_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX2:
        (*vatB) =
            (*vatB & ~(((1 << ((GX_CP_VAT_GRP1_TXC2_CNT_END - GX_CP_VAT_GRP1_TXC2_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP1_TXC2_CNT_ST) -
                           ((GX_CP_VAT_GRP1_TXC2_CNT_END - GX_CP_VAT_GRP1_TXC2_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP1_TXC2_CNT_ST) -
                                ((GX_CP_VAT_GRP1_TXC2_CNT_END - GX_CP_VAT_GRP1_TXC2_CNT_ST + 1)) +
                                1));
        (*vatB) = (*vatB &
                   ~(((1 << ((GX_CP_VAT_GRP1_TXC2_TYPE_END - GX_CP_VAT_GRP1_TXC2_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP1_TXC2_TYPE_ST) -
                         ((GX_CP_VAT_GRP1_TXC2_TYPE_END - GX_CP_VAT_GRP1_TXC2_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP1_TXC2_TYPE_ST) -
                       ((GX_CP_VAT_GRP1_TXC2_TYPE_END - GX_CP_VAT_GRP1_TXC2_TYPE_ST + 1)) + 1));
        (*vatB) =
            (*vatB &
             ~(((1 << ((GX_CP_VAT_GRP1_TXC2_SHIFT_END - GX_CP_VAT_GRP1_TXC2_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP1_TXC2_SHIFT_ST) -
                   ((GX_CP_VAT_GRP1_TXC2_SHIFT_END - GX_CP_VAT_GRP1_TXC2_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP1_TXC2_SHIFT_ST) -
                              ((GX_CP_VAT_GRP1_TXC2_SHIFT_END - GX_CP_VAT_GRP1_TXC2_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX3:
        (*vatB) =
            (*vatB & ~(((1 << ((GX_CP_VAT_GRP1_TXC3_CNT_END - GX_CP_VAT_GRP1_TXC3_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP1_TXC3_CNT_ST) -
                           ((GX_CP_VAT_GRP1_TXC3_CNT_END - GX_CP_VAT_GRP1_TXC3_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP1_TXC3_CNT_ST) -
                                ((GX_CP_VAT_GRP1_TXC3_CNT_END - GX_CP_VAT_GRP1_TXC3_CNT_ST + 1)) +
                                1));
        (*vatB) = (*vatB &
                   ~(((1 << ((GX_CP_VAT_GRP1_TXC3_TYPE_END - GX_CP_VAT_GRP1_TXC3_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP1_TXC3_TYPE_ST) -
                         ((GX_CP_VAT_GRP1_TXC3_TYPE_END - GX_CP_VAT_GRP1_TXC3_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP1_TXC3_TYPE_ST) -
                       ((GX_CP_VAT_GRP1_TXC3_TYPE_END - GX_CP_VAT_GRP1_TXC3_TYPE_ST + 1)) + 1));
        (*vatB) =
            (*vatB &
             ~(((1 << ((GX_CP_VAT_GRP1_TXC3_SHIFT_END - GX_CP_VAT_GRP1_TXC3_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP1_TXC3_SHIFT_ST) -
                   ((GX_CP_VAT_GRP1_TXC3_SHIFT_END - GX_CP_VAT_GRP1_TXC3_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP1_TXC3_SHIFT_ST) -
                              ((GX_CP_VAT_GRP1_TXC3_SHIFT_END - GX_CP_VAT_GRP1_TXC3_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX4:
        (*vatB) =
            (*vatB & ~(((1 << ((GX_CP_VAT_GRP1_TXC4_CNT_END - GX_CP_VAT_GRP1_TXC4_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP1_TXC4_CNT_ST) -
                           ((GX_CP_VAT_GRP1_TXC4_CNT_END - GX_CP_VAT_GRP1_TXC4_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP1_TXC4_CNT_ST) -
                                ((GX_CP_VAT_GRP1_TXC4_CNT_END - GX_CP_VAT_GRP1_TXC4_CNT_ST + 1)) +
                                1));
        (*vatB) = (*vatB &
                   ~(((1 << ((GX_CP_VAT_GRP1_TXC4_TYPE_END - GX_CP_VAT_GRP1_TXC4_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP1_TXC4_TYPE_ST) -
                         ((GX_CP_VAT_GRP1_TXC4_TYPE_END - GX_CP_VAT_GRP1_TXC4_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP1_TXC4_TYPE_ST) -
                       ((GX_CP_VAT_GRP1_TXC4_TYPE_END - GX_CP_VAT_GRP1_TXC4_TYPE_ST + 1)) + 1));
        (*vatC) =
            (*vatC &
             ~(((1 << ((GX_CP_VAT_GRP2_TXC4_SHIFT_END - GX_CP_VAT_GRP2_TXC4_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP2_TXC4_SHIFT_ST) -
                   ((GX_CP_VAT_GRP2_TXC4_SHIFT_END - GX_CP_VAT_GRP2_TXC4_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP2_TXC4_SHIFT_ST) -
                              ((GX_CP_VAT_GRP2_TXC4_SHIFT_END - GX_CP_VAT_GRP2_TXC4_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX5:
        (*vatC) =
            (*vatC & ~(((1 << ((GX_CP_VAT_GRP2_TXC5_CNT_END - GX_CP_VAT_GRP2_TXC5_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP2_TXC5_CNT_ST) -
                           ((GX_CP_VAT_GRP2_TXC5_CNT_END - GX_CP_VAT_GRP2_TXC5_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP2_TXC5_CNT_ST) -
                                ((GX_CP_VAT_GRP2_TXC5_CNT_END - GX_CP_VAT_GRP2_TXC5_CNT_ST + 1)) +
                                1));
        (*vatC) = (*vatC &
                   ~(((1 << ((GX_CP_VAT_GRP2_TXC5_TYPE_END - GX_CP_VAT_GRP2_TXC5_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP2_TXC5_TYPE_ST) -
                         ((GX_CP_VAT_GRP2_TXC5_TYPE_END - GX_CP_VAT_GRP2_TXC5_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP2_TXC5_TYPE_ST) -
                       ((GX_CP_VAT_GRP2_TXC5_TYPE_END - GX_CP_VAT_GRP2_TXC5_TYPE_ST + 1)) + 1));
        (*vatC) =
            (*vatC &
             ~(((1 << ((GX_CP_VAT_GRP2_TXC5_SHIFT_END - GX_CP_VAT_GRP2_TXC5_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP2_TXC5_SHIFT_ST) -
                   ((GX_CP_VAT_GRP2_TXC5_SHIFT_END - GX_CP_VAT_GRP2_TXC5_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP2_TXC5_SHIFT_ST) -
                              ((GX_CP_VAT_GRP2_TXC5_SHIFT_END - GX_CP_VAT_GRP2_TXC5_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX6:
        (*vatC) =
            (*vatC & ~(((1 << ((GX_CP_VAT_GRP2_TXC6_CNT_END - GX_CP_VAT_GRP2_TXC6_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP2_TXC6_CNT_ST) -
                           ((GX_CP_VAT_GRP2_TXC6_CNT_END - GX_CP_VAT_GRP2_TXC6_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP2_TXC6_CNT_ST) -
                                ((GX_CP_VAT_GRP2_TXC6_CNT_END - GX_CP_VAT_GRP2_TXC6_CNT_ST + 1)) +
                                1));
        (*vatC) = (*vatC &
                   ~(((1 << ((GX_CP_VAT_GRP2_TXC6_TYPE_END - GX_CP_VAT_GRP2_TXC6_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP2_TXC6_TYPE_ST) -
                         ((GX_CP_VAT_GRP2_TXC6_TYPE_END - GX_CP_VAT_GRP2_TXC6_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP2_TXC6_TYPE_ST) -
                       ((GX_CP_VAT_GRP2_TXC6_TYPE_END - GX_CP_VAT_GRP2_TXC6_TYPE_ST + 1)) + 1));
        (*vatC) =
            (*vatC &
             ~(((1 << ((GX_CP_VAT_GRP2_TXC6_SHIFT_END - GX_CP_VAT_GRP2_TXC6_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP2_TXC6_SHIFT_ST) -
                   ((GX_CP_VAT_GRP2_TXC6_SHIFT_END - GX_CP_VAT_GRP2_TXC6_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP2_TXC6_SHIFT_ST) -
                              ((GX_CP_VAT_GRP2_TXC6_SHIFT_END - GX_CP_VAT_GRP2_TXC6_SHIFT_ST + 1)) +
                              1));
        break;
    case GX_VA_TEX7:
        (*vatC) =
            (*vatC & ~(((1 << ((GX_CP_VAT_GRP2_TXC7_CNT_END - GX_CP_VAT_GRP2_TXC7_CNT_ST + 1))) - 1)
                       << (31 - (GX_CP_VAT_GRP2_TXC7_CNT_ST) -
                           ((GX_CP_VAT_GRP2_TXC7_CNT_END - GX_CP_VAT_GRP2_TXC7_CNT_ST + 1)) + 1))) |
            ((int)(compCnt) << (31 - (GX_CP_VAT_GRP2_TXC7_CNT_ST) -
                                ((GX_CP_VAT_GRP2_TXC7_CNT_END - GX_CP_VAT_GRP2_TXC7_CNT_ST + 1)) +
                                1));
        (*vatC) = (*vatC &
                   ~(((1 << ((GX_CP_VAT_GRP2_TXC7_TYPE_END - GX_CP_VAT_GRP2_TXC7_TYPE_ST + 1))) - 1)
                     << (31 - (GX_CP_VAT_GRP2_TXC7_TYPE_ST) -
                         ((GX_CP_VAT_GRP2_TXC7_TYPE_END - GX_CP_VAT_GRP2_TXC7_TYPE_ST + 1)) + 1))) |
                  ((int)(compType)
                   << (31 - (GX_CP_VAT_GRP2_TXC7_TYPE_ST) -
                       ((GX_CP_VAT_GRP2_TXC7_TYPE_END - GX_CP_VAT_GRP2_TXC7_TYPE_ST + 1)) + 1));
        (*vatC) =
            (*vatC &
             ~(((1 << ((GX_CP_VAT_GRP2_TXC7_SHIFT_END - GX_CP_VAT_GRP2_TXC7_SHIFT_ST + 1))) - 1)
               << (31 - (GX_CP_VAT_GRP2_TXC7_SHIFT_ST) -
                   ((GX_CP_VAT_GRP2_TXC7_SHIFT_END - GX_CP_VAT_GRP2_TXC7_SHIFT_ST + 1)) + 1))) |
            ((int)(shift) << (31 - (GX_CP_VAT_GRP2_TXC7_SHIFT_ST) -
                              ((GX_CP_VAT_GRP2_TXC7_SHIFT_END - GX_CP_VAT_GRP2_TXC7_SHIFT_ST + 1)) +
                              1));
        break;
    }
}

void GXSetVtxAttrFmt(GXVtxFmt format, GXAttr attr, GXCompCnt count, GXCompType type, u8 frac);

void GXSetVtxAttrFmtv(GXVtxFmt format, GXVtxAttrFmtList *list);

void fn_80033650(void);

static inline u8 GetFracForNrm(GXCompType type) {
    u8 frac;
    switch (type) {
    case GX_S8:
        frac = 6;
        break;
    case GX_S16:
        frac = 14;
        break;
    default:
    case GX_U16:
        frac = 0;
        break;
    }
    return frac;
}

void GXGetVtxAttrFmt(GXVtxFmt fmt, int attr, GXCompCnt *cnt, GXCompType *type, u8 *frac);

void GXGetVtxAttrFmtv(GXVtxFmt vat, GXVtxAttrFmt *fmt);

void GXSetArray(GXAttr attr, void *base_ptr, u8 stride);

// Hardware FIFO register is intentionally volatile.

void GXInvalidateVtxCache(void);

void __GXSetMatrixIndex(GXAttr index);

void GXSetTexCoordGen2(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx,
                 GXBool normalize, u32 pt_texmtx);

// Hardware FIFO register is intentionally volatile.

void GXSetNumTexGens(u8 nTexGens);
