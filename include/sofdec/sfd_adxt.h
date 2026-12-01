#ifndef SOFDEC_SFD_ADXT_H
#define SOFDEC_SFD_ADXT_H

#include "types.h"

/* SFADXT's ADX decoder parameters: set by fn_12_2145C, copied into every
 * SfdAdxtWork by fn_12_206B8. Retail 0x1C bytes in a 0x20-byte object. */
typedef struct SfdAdxtParameters {
    int stream_buffer_size;
    int stream_buffer_extra_size;
    void *stream_buffer;
    int maximum_channels;
    int decoder_work_size;
    int decoder_buffer_size;
    void *decoder_buffer;
} SfdAdxtParameters;

/* lbl_12_bss_6990 holds one SfdAdxtParameters; outside MWCC it is sized for
 * the target's layout (0x28 bytes on LP64). */
#ifdef __MWERKS__
#define SFD_ADXT_PARAMETER_WORDS 8
#else
#define SFD_ADXT_PARAMETER_WORDS ((sizeof(SfdAdxtParameters) + 15) / 16 * 4)
#endif
extern u32 lbl_12_bss_6990[SFD_ADXT_PARAMETER_WORDS];

#endif
