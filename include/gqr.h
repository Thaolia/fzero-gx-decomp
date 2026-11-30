#ifndef GQR_H
#define GQR_H

#include "types.h"

/* Graphics quantization register access as inline-assembly helpers, inlined into the
 * caller (MWCC has no mfspr/mtspr intrinsic: __mfspr compiles to a call). The SDK THP
 * decoder's __THPGQRSetup/__THPGQRRestore are written the same way. Retail main's image
 * decoder (fn_8003CBB0 and siblings) saves GQR2/5/6/7 into its context, loads the
 * dequantization formats with `li; oris` and restores the saved words at the end.
 * Kept in its own header so no widely included header gains inlines (include/ppc_ops.h). */

#ifdef __MWERKS__
static inline u32 gqr_get2(void) { register u32 v; asm { mfspr v, GQR2 } return v; }
static inline u32 gqr_get5(void) { register u32 v; asm { mfspr v, GQR5 } return v; }
static inline u32 gqr_get6(void) { register u32 v; asm { mfspr v, GQR6 } return v; }
static inline u32 gqr_get7(void) { register u32 v; asm { mfspr v, GQR7 } return v; }

static inline void gqr_put2(register u32 v) { asm { mtspr GQR2, v } }
static inline void gqr_put5(register u32 v) { asm { mtspr GQR5, v } }
static inline void gqr_put6(register u32 v) { asm { mtspr GQR6, v } }
static inline void gqr_put7(register u32 v) { asm { mtspr GQR7, v } }

/* The decoder's formats, each loaded as `li v, lo; oris v, v, hi` (not MWCC's constant
 * materialization, so the constant lives in the asm): GQR2 0x00040004, GQR5 0x00070007,
 * GQR6 0x3D043D04, GQR7 0x01040104. */
static inline void gqr_set2_decode(void) { register u32 v; asm { li v, 0x4; oris v, v, 0x4; mtspr GQR2, v } }
static inline void gqr_set5_decode(void) { register u32 v; asm { li v, 0x7; oris v, v, 0x7; mtspr GQR5, v } }
static inline void gqr_set6_decode(void) { register u32 v; asm { li v, 0x3D04; oris v, v, 0x3D04; mtspr GQR6, v } }
static inline void gqr_set7_decode(void) { register u32 v; asm { li v, 0x104; oris v, v, 0x104; mtspr GQR7, v } }

#else
/* Platform boundary: GQR0..GQR7 are Gekko special-purpose registers. A port keeps their values
 * in its platform layer; the quantized load/store model below reads them through the same hook. */
u32 fzgx_platform_get_gqr(int n);
void fzgx_platform_set_gqr(int n, u32 v);

static inline u32 gqr_get2(void) { return fzgx_platform_get_gqr(2); }
static inline u32 gqr_get5(void) { return fzgx_platform_get_gqr(5); }
static inline u32 gqr_get6(void) { return fzgx_platform_get_gqr(6); }
static inline u32 gqr_get7(void) { return fzgx_platform_get_gqr(7); }

static inline void gqr_put2(u32 v) { fzgx_platform_set_gqr(2, v); }
static inline void gqr_put5(u32 v) { fzgx_platform_set_gqr(5, v); }
static inline void gqr_put6(u32 v) { fzgx_platform_set_gqr(6, v); }
static inline void gqr_put7(u32 v) { fzgx_platform_set_gqr(7, v); }

static inline void gqr_set2_decode(void) { fzgx_platform_set_gqr(2, 0x00040004); }
static inline void gqr_set5_decode(void) { fzgx_platform_set_gqr(5, 0x00070007); }
static inline void gqr_set6_decode(void) { fzgx_platform_set_gqr(6, 0x3D043D04); }
static inline void gqr_set7_decode(void) { fzgx_platform_set_gqr(7, 0x01040104); }

/* Model of the paired-single quantizer (psq_l / psq_st), shared by the portable branches of
 * OSFastCast.h and sfxmc.h. A GQR holds the store format in its low half (type bits 0-2, scale
 * bits 8-13) and the load format in its high half (type bits 16-18, scale bits 24-29). Types:
 * 0 f32 (scale ignored), 4 u8, 5 u16, 6 s8, 7 s16; the reserved 1-3 are treated as f32 here.
 * Scales are 6-bit signed. A load converts the integer and multiplies by 2^-scale. A store
 * multiplies by 2^scale, saturates to the type's range and truncates toward zero; truncation is
 * the hardware behaviour as the Dolphin emulator models it, and mpv_umc's +1.0 bias ahead of a
 * scale -1 u8 store is the MPEG rounding average only under truncation. A NaN stores 0 here
 * (not modelled on hardware). Elements are read and written in host byte order. */
static inline f32 gqr_pow2(s32 e) {
    union { u32 u; f32 f; } v;
    v.u = (u32)(127 + e) << 23; /* |e| <= 32: always a normal float */
    return v.f;
}

static inline s32 gqr_scale(u32 field) {
    return (s32)(field & 0x3F) - ((field & 0x20) ? 0x40 : 0);
}

static inline u32 gqr_type_size(u32 type) {
    if (type == 4 || type == 6) {
        return 1;
    }
    if (type == 5 || type == 7) {
        return 2;
    }
    return 4;
}

static inline s32 gqr_quantize(u32 type, s32 scale, f32 v) {
    f32 lo, hi, x;
    switch (type) {
    case 4: lo = 0.0f; hi = 255.0f; break;
    case 5: lo = 0.0f; hi = 65535.0f; break;
    case 6: lo = -128.0f; hi = 127.0f; break;
    case 7: lo = -32768.0f; hi = 32767.0f; break;
    default: return 0;
    }
    x = v * gqr_pow2(scale);
    if (x != x) {
        return 0;
    }
    if (x < lo) {
        x = lo;
    }
    if (x > hi) {
        x = hi;
    }
    return (s32)x;
}

static inline f32 gqr_dequantize(s32 scale, s32 raw) {
    return (f32)raw * gqr_pow2(-scale);
}

/* One lane of a psq_l: lane 1 sits one element after lane 0. */
static inline f32 gqr_load(u32 gqr, const void *src, u32 lane) {
    u32 type = (gqr >> 16) & 7;
    s32 scale = gqr_scale(gqr >> 24);
    const u8 *p = (const u8 *)src + lane * gqr_type_size(type);
    switch (type) {
    case 4: return gqr_dequantize(scale, *p);
    case 5: return gqr_dequantize(scale, *(const u16 *)p);
    case 6: return gqr_dequantize(scale, *(const s8 *)p);
    case 7: return gqr_dequantize(scale, *(const s16 *)p);
    default: return *(const f32 *)p;
    }
}

/* One lane of a psq_st. */
static inline void gqr_store(u32 gqr, void *dst, u32 lane, f32 v) {
    u32 type = gqr & 7;
    s32 scale = gqr_scale(gqr >> 8);
    u8 *p = (u8 *)dst + lane * gqr_type_size(type);
    switch (type) {
    case 4: *p = (u8)gqr_quantize(type, scale, v); break;
    case 5: *(u16 *)p = (u16)gqr_quantize(type, scale, v); break;
    case 6: *(s8 *)p = (s8)gqr_quantize(type, scale, v); break;
    case 7: *(s16 *)p = (s16)gqr_quantize(type, scale, v); break;
    default: *(f32 *)p = v; break;
    }
}
#endif /* __MWERKS__ */

#endif  // GQR_H
