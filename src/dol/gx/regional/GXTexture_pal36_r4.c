/* PAL (GFZP01) sub-range fragment of dol/gx/GXTexture.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include <types.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx_platform.h"

void *memset(void *dest, int value, u32 size);

typedef enum _GXCITexFmt { GX_TF_C4 = 8, GX_TF_C8, GX_TF_C14X2 } GXCITexFmt;

static inline void __GXGetTexTileShift(GXTexFmt format, u32 *widthTiles, u32 *heightTiles) {
    switch (format) {
    case GX_TF_I4:
    case GX_TF_C4:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *widthTiles = 3;
        *heightTiles = 3;
        break;
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_C8:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_RG8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *widthTiles = 3;
        *heightTiles = 2;
        break;
    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case GX_TF_C14X2:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_GB8:
    case 44:
    case GX_CTF_Z16L:
        *widthTiles = 2;
        *heightTiles = 2;
        break;
    default:
        *heightTiles = 0;
        *widthTiles = 0;
        break;
    }
}

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod);

void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32 *a, u32 *b, u32 *c);

typedef enum _GXTexWrapMode {
    GX_CLAMP,
    GX_REPEAT,
    GX_MIRROR,
    GX_MAX_TEXWRAPMODE,
} GXTexWrapMode;

typedef struct __GXTexObjInt_struct {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    u32 userData;
    GXTexFmt fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} __GXTexObjInt;

void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, GXTexFmt format,
                 GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, u8 mipmap);

extern u8 lbl_801A6570[6];

void GXInitTexObjLOD(GXTexObj *obj, GXTexFilter minFilter, GXTexFilter maxFilter, f32 minLOD,
                 f32 maxLOD, f32 lodBias, GXBool doBiasClamp, GXBool doEdgeLOD,
                 GXAnisotropy maxAniso);

void fn_80036058(struct fn_80036058_Arg0 *arg0, void *arg1);

void fn_80036070(const Fn80036070Data *data, u32 *out_scaled, u16 *out_width, u16 *out_height,
                 u32 *out_value, u32 *out_flags_low, u32 *out_flags_high, u8 *out_enabled);

uptr fn_800360D8(struct fn_800360D8_Arg0 *arg0);

u32 GXGetTexObjWidth(struct GXGetTexObjWidth_Arg0 *arg0);

u32 GXGetTexObjHeight(struct GXGetTexObjHeight_Arg0 *arg0);

u32 fn_80036104(struct fn_80036104_Arg0 *arg0);

extern u8 lbl_801A6578[8];
extern const f32 lbl_801A70E0;
extern const f32 lbl_801A70E4;

void fn_8003610C(const Fn8003610CData *data, u32 *out_table, u32 *out_bit,
                 f32 *out_low, f32 *out_high, f32 *out_signed,
                 u8 *out_flag, u8 *out_inverse, u32 *out_bits);

void fn_800361F0(GXTexObj *obj, GXTexRegion *region, GXTexMapID map);

extern u8 lbl_801A6538[8];

extern u8 lbl_801A6540[8];

extern u8 lbl_801A6548[8];

extern u8 lbl_801A6550[8];

extern u8 lbl_801A6558[8];

extern u8 lbl_801A6560[8];

extern u8 lbl_801A6568[8];

void fn_800361F0(GXTexObj *obj, GXTexRegion *region, GXTexMapID map);

void GXLoadTexObj(GXTexObj *obj, GXTexMapID id);

void GXInitTexCacheRegion(GXTexRegion *region, u8 enable, u32 tmem_even, s32 size_even,
                          u32 tmem_odd, s32 size_odd);

void GXInitTlutRegion(GXTlutRegion *arg0, u32 arg1, u32 arg2);

void __GXFlushTextureState(void);

void GXInvalidateTexAll(void);

GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback callback);

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback callback);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))
#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

void fn_800365B4(u32 tex_map, u32 tex_coord);

void __GXSetSUTexRegs(void) {
    u32 i;
    u32 b;
    u32 a;
    u32 c;
    u32 d;
    u32 stackFiller;
    if (gx->tcsManEnab != 0xff) {
        a = ((gx->genMode) >> (31 - (18) - ((21 - 18 + 1)) + 1) & ((1 << ((21 - 18 + 1))) - 1)) + 1;
        b = ((gx->genMode) >> (31 - (13) - ((15 - 13 + 1)) + 1) & ((1 << ((15 - 13 + 1))) - 1));
        for (i = 0; i < b; i++) {
            switch (i) {
            case 0:
                c = ((gx->iref) >> (31 - (29) - ((31 - 29 + 1)) + 1) &
                     ((1 << ((31 - 29 + 1))) - 1));
                d = ((gx->iref) >> (31 - (26) - ((28 - 26 + 1)) + 1) &
                     ((1 << ((28 - 26 + 1))) - 1));
                break;
            case 1:
                c = ((gx->iref) >> (31 - (23) - ((25 - 23 + 1)) + 1) &
                     ((1 << ((25 - 23 + 1))) - 1));
                d = ((gx->iref) >> (31 - (20) - ((22 - 20 + 1)) + 1) &
                     ((1 << ((22 - 20 + 1))) - 1));
                break;
            case 2:
                c = ((gx->iref) >> (31 - (17) - ((19 - 17 + 1)) + 1) &
                     ((1 << ((19 - 17 + 1))) - 1));
                d = ((gx->iref) >> (31 - (14) - ((16 - 14 + 1)) + 1) &
                     ((1 << ((16 - 14 + 1))) - 1));
                break;
            case 3:
                c = ((gx->iref) >> (31 - (11) - ((13 - 11 + 1)) + 1) &
                     ((1 << ((13 - 11 + 1))) - 1));
                d = ((gx->iref) >> (31 - (8) - ((10 - 8 + 1)) + 1) & ((1 << ((10 - 8 + 1))) - 1));
                break;
            }
            if (!(gx->tcsManEnab & (1 << d))) {
                fn_800365B4(c, d);
            }
        }
        for (i = 0; i < a; i++) {
            u32 *g = &gx->tref[i / 2];
            c = gx->texmapId[i] & ~0x100;
            if (i & 1) {
                d = ((*g) >> (31 - (14) - ((16 - 14 + 1)) + 1) & ((1 << ((16 - 14 + 1))) - 1));
            } else {
                d = ((*g) >> (31 - (26) - ((28 - 26 + 1)) + 1) & ((1 << ((28 - 26 + 1))) - 1));
            }
            if (c != 0xff && !(gx->tcsManEnab & (1 << d)) && gx->tevTcEnab & (1 << i)) {
                fn_800365B4(c, d);
            }
        }
    }
}

void __GXSetTmemConfig(u32 config);
