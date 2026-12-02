#ifndef ADX_BSC_H
#define ADX_BSC_H

#include "types.h"
#include "fzgx_layout.h"

typedef void (*AdxGetWriteInfo)(void *, s32 *, s32 *, s32 *);
typedef void (*AdxAddWriteInfo)(void *, s32, s32);

typedef struct AdxDecodeParams {
    const u16 *input;
    s32 input_blocks;
    s32 channel_count;
    s32 block_size;
    s32 samples_per_block;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    s32 write_position;
    s32 room;
    s32 loop_samples;
} AdxDecodeParams;

typedef struct AdxBasicDecoder {
    s16 used;
    s16 header_decoded;
    s32 status;
    void *expander;
    s8 encoding;
    s8 bits_per_sample;
    s8 channel_count;
    s8 block_length;
    s32 samples_per_block;
    s32 sample_rate;
    s32 total_samples;
    s16 coefficient;
    s16 pad_1E;
    s32 loop_insert_samples;
    s16 loop_count;
    s16 loop_type;
    s32 loop_start_sample;
    s32 loop_start_offset;
    s32 loop_end_sample;
    s32 loop_end_offset;
    s32 max_channels;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    AdxDecodeParams decode;
    s32 field_74;
    AdxGetWriteInfo get_write_info;
    void *get_write_object;
    AdxAddWriteInfo add_write_info;
    void *add_write_object;
    s32 total_decoded_samples;
    s32 current_write_position;
    s32 decoded_samples;
    s32 decoded_data_length;
    s16 format_type;
    s16 raw_format_type;
} AdxBasicDecoder;

#if FZGX_RETAIL_LAYOUT
typedef struct AdxBasicDecoderExt {
    AdxBasicDecoder base;
    s16 default_key[3];
    s16 snapshot_key[3];
    s16 delay_left[2];
    s16 delay_right[2];
    void *ahx_decoder;
    s32 ahx_max_decoded_samples;
    s32 ahx_max_decoded_blocks;
    s32 ainf_length;
    u8 ainf[16];
    s16 default_out_volume;
    s16 default_pan[2];
} AdxBasicDecoderExt;
#else
/* The extension starts where retail's base ends (0x9C), in the padding AdxBasicDecoder gets once its
 * pointers widen: the other adx units read the s16 at that offset as codec_type. */
typedef struct AdxBasicDecoderExt {
    union {
        AdxBasicDecoder base;
        struct {
            u8 base_end[__builtin_offsetof(AdxBasicDecoder, raw_format_type) + sizeof(s16)];
            s16 default_key[3];
            s16 snapshot_key[3];
            s16 delay_left[2];
            s16 delay_right[2];
            void *ahx_decoder;
            s32 ahx_max_decoded_samples;
            s32 ahx_max_decoded_blocks;
            s32 ainf_length;
            u8 ainf[16];
            s16 default_out_volume;
            s16 default_pan[2];
        };
    };
} AdxBasicDecoderExt;
#endif

#endif
