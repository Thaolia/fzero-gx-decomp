/* PAL (GFZP01) sub-range fragment of dol/runtime/buffer_io.c: the USA source without the functions PAL compiles differently or that need a device (setvbuf, __flush_buffer, fn_8007EC80). USA does not build this file. */
#include "types.h"

#include "msl/file.h"

extern int fflush(FILE *file);
extern void *fn_8007A1C0(unsigned long size);
extern void fn_8007A150(void *allocation);

void __begin_critical_region(int region);
void __end_critical_region(int region);

int setvbuf(FILE *file, char *buffer, int mode, size_t size);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
s32 fn_8007EC80(FILE *arg0, u32 *arg1, s32 arg2);
void __prep_buffer(FILE *buffer);

void __prep_buffer(FILE *buffer) {
    buffer->buffer_ptr = buffer->buffer;
    buffer->buffer_length = buffer->buffer_size;
    buffer->buffer_length -= buffer->position & buffer->buffer_alignment;
    buffer->buffer_position = buffer->position;
}

s32 fn_8007EC80(FILE *arg0, u32 *arg1, s32 arg2);

int __flush_buffer(FILE *file, size_t *bytes_flushed);

int setvbuf(FILE *file, char *buffer, int mode, size_t size);
