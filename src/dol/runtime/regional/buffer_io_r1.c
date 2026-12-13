/* PAL (GFZP01) sub-range fragment of dol/runtime/buffer_io.c: the USA source without the functions PAL compiles differently or that need a device (fn_8007EC80, __prep_buffer). USA does not build this file. */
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

void __prep_buffer(FILE *buffer);

s32 fn_8007EC80(FILE *arg0, u32 *arg1, s32 arg2);

int __flush_buffer(FILE *file, size_t *bytes_flushed) {
    size_t buffer_len;
    int io_result;
    buffer_len = file->buffer_ptr - file->buffer;
    if (buffer_len != 0) {
        file->buffer_length = buffer_len;
        io_result =
            file->write_proc(file->handle, file->buffer, &file->buffer_length, file->idle_proc);
        if (bytes_flushed != 0)
            *bytes_flushed = file->buffer_length;
        if (io_result != 0)
            return io_result;
        file->position += file->buffer_length;
    }
    file->buffer_ptr = file->buffer;
    file->buffer_length = file->buffer_size;
    file->buffer_length -= file->position & file->buffer_alignment;
    file->buffer_position = file->position;
    return 0;
}

int setvbuf(FILE *file, char *buffer, int mode, size_t size) {
    int io_mode;
#ifdef __MWERKS__
    io_mode = (file->mode.half[0] >> 6) & 7;
#else
    /* half[0] is the high half of the big-endian mode word on retail (bits 7-9 from the MSB: file_kind); the host's is the low one */
    io_mode = file->mode.bits.file_kind;
#endif
    if (mode == 0)
        fflush(file);
    if (file->state.io_state != 0 || io_mode == 0)
        return -1;
    if (mode != 0 && mode != 1 && mode != 2)
        return -1;
    if (file->buffer != 0 && file->state.free_buffer)
        fn_8007A150(file->buffer);
    __begin_critical_region(2);
    file->mode.bits.buffer_mode = mode;
    file->state.free_buffer = 0;
    file->buffer = (u8 *)&file->char_buffer;
    file->buffer_ptr = (u8 *)&file->char_buffer;
    file->buffer_size = 1;
    file->buffer_length = 0;
    file->buffer_alignment = 0;
    if (mode == 0 || size < 1) {
        *file->buffer_ptr = 0;
        __end_critical_region(2);
        return 0;
    }
    if (buffer == 0) {
        buffer = fn_8007A1C0(size);
        if (buffer == 0) {
            __end_critical_region(2);
            return -1;
        }
        file->state.free_buffer = 1;
    }
    file->buffer = (u8 *)buffer;
    file->buffer_ptr = file->buffer;
    file->buffer_size = size;
    file->buffer_alignment = 0;
    __end_critical_region(2);
    return 0;
}
