#ifndef SOFDEC_MWS_CREATE_H
#define SOFDEC_MWS_CREATE_H

#include "types.h"

/* Creation parameters of mwsfdcre.c's fn_12_3763C. lbl_12_data_D38 (data unit) owns one
 * MwsPlayerInterfaceTable followed by the three SfdCreateConfig presets, the MPV and ADXT
 * parameters; see rel/movie_module/data/lbl_12_data_D38.h. Retail sizes: 0x44, 0x44, 0x24, 0x1C. */
typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportSetup {
    const SfdTransportInterface *entries[9];
} SfdTransportSetup;

typedef struct SfdMpvParameters {
    s32 chroma_width;
    s32 chroma_height;
    s32 width;
    s32 height;
    s32 reference_buffer;
    s32 maximum_width;
    int maximum_height;
    s32 frame_count;
    s32 frame_buffer;
} SfdMpvParameters;

typedef struct MwsPlayerInterfaceTable {
    void *reserved[3];
    void (*functions[14])(void);
} MwsPlayerInterfaceTable;

typedef struct SfdBufferCreateConfig {
    const SfdTransportSetup *transport_setup;
    unsigned char *memory;
    int buffer_sizes[7];
    int field_24;
    int ring_alignment;
} SfdBufferCreateConfig;

typedef struct SfdCreateConfig {
    SfdBufferCreateConfig buffer;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    unsigned char *handle_memory;
    int handle_memory_size;
} SfdCreateConfig;

#endif
