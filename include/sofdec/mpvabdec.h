#ifndef SOFDEC_MPVABDEC_H
#define SOFDEC_MPVABDEC_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#if !FZGX_RETAIL_LAYOUT
#include "sofdec/mpv_context.h"
#endif

typedef union MPVABDECCoefficients {
    f32 values[64];
    f64 pairs[32];
} MPVABDECCoefficients;

typedef struct MPVABDECContext {
    u32 bit_buffer;
    u32 next_buffer;
    s32 bit_count;
    const u32* stream;
    const u32* run_level_8;
    const s16* run_level_4;
    const s16* run_level_2;
    const s16* run_level_1;
    const s16* run_level_0a;
    const s16* run_level_0b;
    const s16* run_level_0c;
    const s8* scan;
    const s16* dc_sign_masks;
    const f32* coefficient_scale;
    u8 field_0x38[0x1B0];
    s32 decode_mode;
} MPVABDECContext;

/* The block decoders receive the MPV context (MPVContext_u1) as this prefix view. Past its pointer
 * members the padded tail does not hold on the host (the pointers widen), so decode_mode (the picture
 * coding type, 4 for a D picture) is read through the real context there. */
#if FZGX_RETAIL_LAYOUT
#define MPVABDEC_DECODE_MODE(ctx) ((ctx)->decode_mode)
#else
#define MPVABDEC_DECODE_MODE(ctx) (((MPVContext_u1 *)(ctx))->condition_state.decoder.picture.picture_type)
#define MPVABDEC_PREFIX_CHECK(abdec, ctx) \
    _Static_assert(LAYOUT_OFFSETOF(MPVABDECContext, abdec) == LAYOUT_OFFSETOF(MPVContext_u1, ctx), \
                   "MPVABDECContext prefix differs from MPVContext_u1")
MPVABDEC_PREFIX_CHECK(bit_buffer, bit_reader.bits);
MPVABDEC_PREFIX_CHECK(next_buffer, bit_reader.next_bits);
MPVABDEC_PREFIX_CHECK(bit_count, bit_reader.bit_offset);
MPVABDEC_PREFIX_CHECK(stream, bit_reader.words);
MPVABDEC_PREFIX_CHECK(run_level_8, run_level_8);
MPVABDEC_PREFIX_CHECK(run_level_4, run_level_4);
MPVABDEC_PREFIX_CHECK(run_level_2, run_level_2);
MPVABDEC_PREFIX_CHECK(run_level_1, run_level_1);
MPVABDEC_PREFIX_CHECK(run_level_0a, run_level_0a);
MPVABDEC_PREFIX_CHECK(run_level_0b, run_level_0b);
MPVABDEC_PREFIX_CHECK(run_level_0c, run_level_0c);
MPVABDEC_PREFIX_CHECK(scan, index_1120);
MPVABDEC_PREFIX_CHECK(dc_sign_masks, index_1100);
MPVABDEC_PREFIX_CHECK(coefficient_scale, index_1160);
#endif

typedef struct MPVABDECBlock {
    s32 run;
    s32 level;
    s32 sign;
    u32 code_length;
    s32 first_scan;
    s32 current_scan;
    u8 field_0x18[4];
    MPVABDECCoefficients* coefficients;
    const u8* quant_matrix;
    s32 quantizer_scale;
    s32* dc_predictor;
    const u8* dc_size_lut;
} MPVABDECBlock;

s32 MPVABDEC_NintraBlock(MPVABDECContext* ctx, MPVABDECBlock* block);
s32 MPVABDEC_IntraBlock(MPVABDECContext* ctx, MPVABDECBlock* block);
s32 MPVABDEC_IntraBlockDc11(MPVABDECContext* ctx, MPVABDECBlock* block);

#endif
