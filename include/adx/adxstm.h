#ifndef ADX_ADXSTM_H
#define ADX_ADXSTM_H

#include "types.h"

typedef struct ADXStreamChunk {
    unsigned char *data;
    int len;
} ADXStreamChunk;

/* An ADX stream (ADXSTM) object: 0x5C bytes on PowerPC, ADXSTM_NUM_OBJECTS of them in
 * lbl_8017D708. Offsets measured from the retail accessors. */
typedef struct ADXStream {
    s8 used;
    s8 status;
    s8 read_active;
    s8 retry_count;
    struct SJ *sj;
    void *file;
    s32 file_offset;
    s32 file_size;
    s32 read_size;
    s32 minimum_size;
    s32 request_sectors;
    ADXStreamChunk request_chunk;
    s32 maximum_request_sectors;
    s32 eos_sector;
    u32 transferred_bytes;
    void (*eos_callback)(void *object);
    void *eos_object;
    s32 buffer_size;
    s8 stop_now;
    s8 stop_requested;
    s8 bind_requested;
    s8 release_requested;
    s8 start_requested;
    s8 stop_pending;
    u8 reserved_46[6];
    char *filename;
    void *directory;
    s32 position;
    u32 transfer_limit;
} ADXStream;


#endif
