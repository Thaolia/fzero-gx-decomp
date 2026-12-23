/* JP (GFZJ01) copy of dol/runtime/file_io.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

#include "msl/file.h"

/* MSL file_io.c: __get_file_modes */

enum { __must_exist, __create_if_necessary, __create_or_truncate };
enum { __read = 1, __write = 2, __read_write = 3, __append = 4 };
enum { __disk_file = 1 };
enum { __unoriented = 0 };

enum {
    FILE_KIND_CLOSED,
    FILE_KIND_DISK,
};

enum {
    IO_MODE_READ = 1,
    IO_MODE_WRITE = 2,
    IO_MODE_READ_WRITE = 3,
    IO_MODE_APPEND = 4,
};

enum {
    IO_STATE_NEUTRAL,
    IO_STATE_WRITING,
    IO_STATE_READING,
    IO_STATE_REREADING,
};

void __stdio_atexit(void);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int fn_8007B0B4(void);
FILE *fn_8007B2A8(void);
int fn_8008D92C(const char *name, FileMode *mode, FILE *file);
int fseek(FILE *file, u32 offset, int origin);
long ftell(FILE *file);
void fn_8008068C(FILE *file);
void fn_8007A150(void *allocation);

int fn_8007F508(const char *mode, FileMode *modes);
FILE *fopen(const char *name, const char *mode_string);
int fflush(FILE *file);
int fclose(FILE *file);
int fclose(FILE *file);
int fflush(FILE *file);

int fclose(FILE *file);

int fflush(FILE *file);

/* Retail declares these implicitly: a prior prototype reorders the symbol table. */
#ifndef __MWERKS__
void __begin_critical_region(int region);
void __end_critical_region(int region);
#endif

FILE *fopen(const char *name, const char *mode_string);

int fclose(FILE *file);

int fflush(FILE *file);

int fn_8007F508(const char *mode, FileMode *modes);

int fclose(FILE *file) {
    int flush_result;
    int close_result;
    if (file == 0) {
        return -1;
    }
    if (file->mode.bits.file_kind == FILE_KIND_CLOSED) {
        return 0;
    }
    flush_result = fflush(file);
    close_result = file->close_proc(file->handle);
    file->mode.bits.file_kind = FILE_KIND_CLOSED;
    file->handle = 0;
    if (file->state.free_buffer) {
        fn_8007A150(file->buffer);
    }
    return flush_result || close_result ? -1 : 0;
}
