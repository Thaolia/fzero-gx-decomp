#ifndef ADX_ADXF_H
#define ADX_ADXF_H

#include "types.h"

/* CRI ADX file system (ADXF) state, used by dol/adx/adx_fs.c and adx_fini.c. These objects hold
 * pointers: size and clear them with sizeof, never with their PowerPC byte counts. */

#define ADXF_MAX_FILES 16
#define ADXF_COMMAND_HISTORY 16
#define ADXF_MAX_PARTITIONS 256

typedef struct ADXFCommandRecord {
    u8 command;
    u8 phase;
    u16 sequence;
    void *file;
    s32 position;
    s32 length;
} ADXFCommandRecord;

typedef struct ADXFFile {
    s8 used;
    s8 state;
    s8 sjflag;
    s8 stop_requested;
    struct ADXStream *stm;
    struct SJ *sj;
    u8 reserved_0C[8];
    s32 skpos;
    u8 reserved_18[8];
    s32 rdsct;
    void *buf;
    s32 bsize;
    u8 reserved_2C[0x18];
} ADXFFile;

#endif
