#ifndef SOFDEC_MPV_CONTEXT_H
#define SOFDEC_MPV_CONTEXT_H

#include "types.h"
#include "sofdec/sj.h"
#include "layout_check.h"

typedef struct SJ_u1 SJ_u1;

typedef struct SJInterface_u1 SJInterface_u1;

typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface_u1 {
    void *reserved[3];
    void (*destroy)(SJ_u1 *sj);
    const void *(*get_uuid)(SJ_u1 *sj);
    void (*reset)(SJ_u1 *sj);
    void (*get_chunk)(SJ_u1 *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ_u1 *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ_u1 *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ_u1 *sj, int channel);
    int (*is_get_chunk)(SJ_u1 *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ_u1 *sj, SJErrorCallback callback, void *object);
};

struct SJ_u1 {
    const SJInterface_u1 *interface;
};

typedef union DctFsriBlock {
    s16 samples[64];
    u32 packed[32];
} DctFsriBlock;

typedef struct DctFsriParams {
    s8 block_nonzero[6];
    u8 field_06[0x22];
    int coded_block_pattern;
    float *coefficients;
    DctFsriBlock **output_blocks;
    u8 field_34[0x14];
    float *workspace;
    u8 field_4C[8];
} DctFsriParams;

typedef struct MPVContext_u1 MPVContext_u1;

typedef void (*MPVErrorCallback)(void *object, int error);

typedef struct MPVErrorInfo {
    MPVErrorCallback callback;
    void *callback_object;
    int first_error;
    int field_0C;
    int field_10;
} MPVErrorInfo;

typedef struct MPVMCContext_u1 MPVMCContext_u1;

typedef void (*MPVMCFunction)(MPVMCContext_u1 *context);

/* The four-entry function set fn_12_2013C copies into MPVMCContext_u1.functions16 (retail: lbl_12_rodata_A08, all null). */
typedef struct MPVMCFunctionTable {
    MPVMCFunction entries[4];
} MPVMCFunctionTable;

struct MPVMCContext_u1 {
    MPVMCFunction functions08[4];
    u8 field_10[4];
    f64 *block_destination; /* output cursor of the block-copy routines (mpv_cdec.c) */
    u8 *destination;
    s32 stride;
    s32 reference_stride;
    const u8 *reference0;
    const u8 *reference1;
    u8 field_2c[8];
    MPVMCFunction functions16[4];
};

typedef struct MPVBlockOffsets {
    s32 chroma;
    s32 luma;
} MPVBlockOffsets;

typedef struct MPVPlaneSet {
    u8 *planes[3];
    s16 chroma_stride;
    s16 luma_stride;
} MPVPlaneSet;

typedef void (*MPVOffsetFunction)(MPVContext_u1 *context, s32 macroblock, MPVBlockOffsets *offsets, const MPVPlaneSet *planes);

typedef struct MPVOutputBlock {
    u8 *destination;
    s32 stride;
} MPVOutputBlock;

typedef struct MPVOutputBlocks {
    s32 count;
    MPVOutputBlock blocks[6];
} MPVOutputBlocks;

typedef struct MPVMacroblockSources {
    void *field_00;
    s16 *residual;
    u8 *prediction0;
    u8 *prediction1;
} MPVMacroblockSources;

typedef struct MPVMotionInfo {
    s32 full_pel;
    s32 r_size;
    s32 shift;
    s32 limit;
    s32 previous_horizontal;
    s32 previous_vertical;
    s32 horizontal;
    s32 vertical;
    u8 field_20[4];
} MPVMotionInfo;

typedef struct MPVPictureAttributes {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int frame_rate_code;
    int temporal_reference;
    int picture_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
    int group_count;
    int field_34;
    int field_38;
    int field_3C;
    int field_40;
    int field_44;
    int field_48;
    int field_4C;
} MPVPictureAttributes;

typedef struct MPVPictureInfo {
    MPVPictureAttributes attributes;
} MPVPictureInfo;

typedef struct MPVFrameBuffers {
    MPVPlaneSet forward;
    MPVPlaneSet backward;
    u8 *output_rfb;
    MPVPictureInfo *picture_info;
    s32 decoded_dct_count;
    s32 skipped_dct_count;
} MPVFrameBuffers;

typedef struct MPVBitReader {
    u32 bits;
    u32 next_bits;
    s32 bit_offset;
    const u32 *words;
} MPVBitReader;

typedef struct MPVDecoderFields {
    u8 field_190[0x0C];
    s32 mc_table;
    s32 field_1A0;
    s32 field_1A4;
    s32 field_1A8;
    s32 field_1AC;
    void (*callback)(void *argument);
    void *callback_argument;
    u8 field_1B8[0x18];
    MPVPictureAttributes picture;
} MPVDecoderFields;

typedef union MPVConditionState {
    int conditions[17];
    MPVDecoderFields decoder;
} MPVConditionState;

typedef struct MPVDctCounters {
    u8 field_078[0x18];
    s32 decoded;
    s32 skipped;
    u8 field_098[0x34];
} MPVDctCounters;

typedef union MPVDctState {
    DctFsriParams params;
    MPVDctCounters counters;
} MPVDctState;

typedef union MPVTransformWorkspace {
    float coefficients[9][64];
    DctFsriBlock blocks[6];
} MPVTransformWorkspace;

typedef struct MPVCodingBlock {
    s32 run;
    s32 level;
    s32 sign;
    u32 code_length;
    s32 first_scan;
    s32 current_scan;
    u8 field_18[4];
    void *coefficients;
    const u8 *quant_matrix;
    s32 quantizer_scale;
    s32 *dc_predictor;
    const u8 *dc_size_lut;
} MPVCodingBlock;

typedef struct MPVCodingWorkspace {
    MPVCodingBlock block;
    s32 non_intra_mode;
} MPVCodingWorkspace;

typedef struct MPVUserStream {
    SJ *stream;
    void (*callback)(void *argument, int index);
    void *callback_argument;
} MPVUserStream;

struct MPVContext_u1 {
    MPVBitReader bit_reader;
    u32 *run_level_8;
    s16 *run_level_4;
    s16 *run_level_2;
    s16 *run_level_1;
    s16 *run_level_0a;
    s16 *run_level_0b;
    s16 *run_level_0c;
    void *index_1120;
    void *index_1100;
    void *index_1160;
    void *index_1260;
    void *index_1280;
    u8 *clip_base;
    MPVCodingWorkspace coding;
    MPVDctState dct_state;
    MPVMCContext_u1 mc;
    MPVMacroblockSources sources;
    MPVOutputBlocks output_blocks;
    MPVOutputBlocks secondary_output_blocks;
    s32 state;
    s32 field_18C;
    MPVConditionState condition_state;
    MPVErrorInfo error_info;
    MPVFrameBuffers frame_buffers;
    MPVPlaneSet output;
    u32 field_274;
    s32 bit_rate;
    s32 vbv_buffer_units;
    u32 field_280;
    s32 link_flag_0;
    s32 link_flag_1;
    s32 vbv_delay;
    MPVOffsetFunction get_offsets;
    void (*decode_macroblock)(MPVContext_u1 *, SJ_u1 *);
    void (*skip_macroblocks)(MPVContext_u1 *, int);
    int (*decode_intra_blocks)(void *);
    int (*decode_nonintra_blocks)(void *);
    void (*motion_intra)(MPVContext_u1 *);
    void (*motion_skipped)(MPVContext_u1 *);
    void (*motion_backward)(MPVContext_u1 *);
    void (*motion_forward)(MPVContext_u1 *);
    void (*motion_bidirect)(MPVContext_u1 *);
    s32 field_2B8;
    u32 quantizer_scale;
    MPVMotionInfo forward_motion;
    MPVMotionInfo backward_motion;
    s32 macroblock_index;
    s32 last_macroblock_index;
    u32 field_310;
    s32 cbp_mask;
    s32 dc_predictor_y;
    s32 dc_predictor_cb;
    s32 dc_predictor_cr;
    DctFsriBlock *block_list[6]; /* the six transform blocks, in decode order */
    s32 macroblock_column;
    MPVTransformWorkspace transform;
    s8 intra_quant_matrix[64];
    s8 nonintra_quant_matrix[64];
    u8 field_CC0[0x600];
    s32 field_12c0; /* set when a picture was dropped */
    s32 field_12c4;
    SJCK header_chunk;
    s32 field_12d0;
    s32 field_12d4;
    s32 stc_code[3];
    s32 dc_mode;
    int (*decode_intra_block)(void *, void *);
    int (*decode_nonintra_block)(void *, void *);
    u8 field_12f0[4];
    s32 field_12f4;
    u8 *y_dc_size;
    u8 *chroma_dc_size;
    u32 field_1300;
    s32 header_level; /* 1 sequence, 2 GOP, 3 picture */
    MPVUserStream user_streams[4];
    void *picture_user_buffer;
    s32 picture_user_capacity;
    s32 picture_user_size;
    u8 mb_position[0x654][2];
    u8 field_1FEC[0x2000 - 0x1FEC];
};

/* Hand-owned partial view of the MPV decoder context (0x2000 bytes: one 8 KB slot per decoder, see MPV_Init in mpv_lib.c).
 * Everything the plane, motion-compensation and frame code reaches is a named member; the rest is
 * padding. Pointer members hold host pointers (frame planes, output blocks), so the layout is
 * retail's only where pointers are 4 bytes. */
CHECK_SIZE(MPVContext_u1, 0x2000);
CHECK_OFFSET(MPVContext_u1, clip_base, 0x40);
CHECK_OFFSET(MPVContext_u1, mc, 0xCC);
CHECK_OFFSET(MPVContext_u1, mc.block_destination, 0xE0);
CHECK_OFFSET(MPVContext_u1, mc.stride, 0xE8);
CHECK_OFFSET(MPVContext_u1, sources, 0x110);
CHECK_OFFSET(MPVContext_u1, output_blocks, 0x120);
CHECK_OFFSET(MPVContext_u1, state, 0x188);
CHECK_OFFSET(MPVContext_u1, condition_state, 0x190);
CHECK_OFFSET(MPVContext_u1, error_info, 0x220);
CHECK_OFFSET(MPVContext_u1, frame_buffers, 0x234);
CHECK_OFFSET(MPVContext_u1, frame_buffers.output_rfb, 0x254);
CHECK_OFFSET(MPVContext_u1, output, 0x264);
CHECK_OFFSET(MPVContext_u1, get_offsets, 0x290);
CHECK_OFFSET(MPVContext_u1, skip_macroblocks, 0x298);
CHECK_OFFSET(MPVContext_u1, field_274, 0x274);
CHECK_OFFSET(MPVContext_u1, field_280, 0x280);
CHECK_OFFSET(MPVContext_u1, motion_intra, 0x2A4);
CHECK_OFFSET(MPVContext_u1, field_2B8, 0x2B8);
CHECK_OFFSET(MPVContext_u1, quantizer_scale, 0x2BC);
CHECK_OFFSET(MPVContext_u1, forward_motion, 0x2C0);
CHECK_OFFSET(MPVContext_u1, backward_motion, 0x2E4);
CHECK_OFFSET(MPVContext_u1, macroblock_index, 0x308);
CHECK_OFFSET(MPVContext_u1, field_310, 0x310);
CHECK_OFFSET(MPVContext_u1, cbp_mask, 0x314);
CHECK_OFFSET(MPVContext_u1, dc_predictor_y, 0x318);
CHECK_OFFSET(MPVContext_u1, block_list, 0x324);
CHECK_OFFSET(MPVContext_u1, macroblock_column, 0x33C);
CHECK_OFFSET(MPVContext_u1, transform, 0x340);
CHECK_OFFSET(MPVContext_u1, intra_quant_matrix, 0xC40);
CHECK_OFFSET(MPVContext_u1, field_CC0, 0xCC0);
CHECK_OFFSET(MPVContext_u1, header_chunk, 0x12C8);
CHECK_OFFSET(MPVContext_u1, field_12d0, 0x12D0);
CHECK_OFFSET(MPVContext_u1, decode_intra_block, 0x12E8);
CHECK_OFFSET(MPVContext_u1, field_12f4, 0x12F4);
CHECK_OFFSET(MPVContext_u1, y_dc_size, 0x12F8);
CHECK_OFFSET(MPVContext_u1, chroma_dc_size, 0x12FC);
CHECK_OFFSET(MPVContext_u1, stc_code, 0x12D8);
CHECK_OFFSET(MPVContext_u1, dc_mode, 0x12E4);
CHECK_OFFSET(MPVContext_u1, header_level, 0x1304);
CHECK_OFFSET(MPVContext_u1, user_streams, 0x1308);
CHECK_OFFSET(MPVContext_u1, picture_user_buffer, 0x1338);
CHECK_OFFSET(MPVContext_u1, mb_position, 0x1344);
CHECK_OFFSET(MPVContext_u1, field_12d4, 0x12D4);

/* The decoder pool of MPV_Init (mpv_lib.c, fn_12_D0B8): `count` decoder contexts, one work area of
 * MPV_WORK_AREA_SIZE bytes (the shared tables, raw bytes at retail offsets) and 32 bytes to align
 * the first context: 73760 bytes for 8 decoders on PowerPC. */
#define MPV_WORK_AREA_SIZE 0x2000
#define MPV_POOL_SIZE(count) ((count) * sizeof(MPVContext_u1) + MPV_WORK_AREA_SIZE + 32)

/* Host layout invariants the decoder relies on (retail's offsets do not hold where pointers are 8 bytes;
 * the CHECK_OFFSETs above are skipped there). fn_12_8F80 selects the motion routine by indexing from
 * &motion_skipped, which needs the four routine pointers to be one array. */
#include "fzgx_layout.h"
#if !FZGX_RETAIL_LAYOUT
typedef void (*MPVContextRoutine)(MPVContext_u1 *);
_Static_assert(LAYOUT_OFFSETOF(MPVContext_u1, motion_backward) ==
                   LAYOUT_OFFSETOF(MPVContext_u1, motion_skipped) + sizeof(MPVContextRoutine),
               "motion_backward follows motion_skipped");
_Static_assert(LAYOUT_OFFSETOF(MPVContext_u1, motion_forward) ==
                   LAYOUT_OFFSETOF(MPVContext_u1, motion_skipped) + 2 * sizeof(MPVContextRoutine),
               "motion_forward follows motion_backward");
_Static_assert(LAYOUT_OFFSETOF(MPVContext_u1, motion_bidirect) ==
                   LAYOUT_OFFSETOF(MPVContext_u1, motion_skipped) + 3 * sizeof(MPVContextRoutine),
               "motion_bidirect follows motion_forward");
_Static_assert(LAYOUT_OFFSETOF(MPVContext_u1, last_macroblock_index) ==
                   LAYOUT_OFFSETOF(MPVContext_u1, macroblock_index) + sizeof(s32),
               "macroblock_index and last_macroblock_index are adjacent words");
#endif

#endif
