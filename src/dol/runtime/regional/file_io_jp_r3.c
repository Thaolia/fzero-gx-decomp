/* JP (GFZJ01) copy of dol/runtime/file_io.c: the JP runtime is built at optimisation level 0, and fopen is split in two. */
#include "types.h"

#include "msl/file.h"

enum {
    FILE_KIND_CLOSED,
};

enum {
    IO_MODE_APPEND = 4,
};

void __stdio_atexit(void);
void fn_8007B1CC(FILE *file, FileMode mode, char *buffer, size_t buffer_size);
FILE *fn_8007B2A8(void);
int fn_8007F508(const char *mode, FileMode *modes);
#ifdef __MWERKS__
int fn_8008D92C(const char *name, FileMode mode, FILE *file);
#else
/* the definition (trk/UDP_Stubs.c) takes a pointer: the PPC ABI passes this struct by address, a 64-bit host does not */
int fn_8008D92C(const char *name, FileMode *mode, FILE *file);
#endif
int fseek(FILE *file, u32 offset, int origin);
int fclose(FILE *file);
void fn_8008068C(FILE *file);
void fn_8007A150(void *allocation);
void __begin_critical_region(int region);
void __end_critical_region(int region);
FILE *fn_8007DEBC(const char *name, const char *mode_string, FILE *file);

FILE *fn_8007DEBC(const char *name, const char *mode_string, FILE *file) {
    FileMode mode;

    __stdio_atexit();
    if (file == 0) {
        return 0;
    }
    fclose(file);
    fn_8008068C(file);
    if (!fn_8007F508(mode_string, &mode)) {
        return 0;
    }
    fn_8007B1CC(file, mode, 0, 0x400);
#ifdef __MWERKS__
    if (fn_8008D92C(name, mode, file) != 0) {
#else
    if (fn_8008D92C(name, &mode, file) != 0) {
#endif
        file->mode.bits.file_kind = FILE_KIND_CLOSED;
        if (file->state.free_buffer) {
            fn_8007A150(file->buffer);
        }
        return 0;
    }
    if (mode.io_mode & IO_MODE_APPEND) {
        fseek(file, 0, 2);
    }
    return file;
}

FILE *fopen(const char *name, const char *mode_string) {
    FILE *file;

    __begin_critical_region(2);
    file = fn_8007DEBC(name, mode_string, fn_8007B2A8());
    __end_critical_region(2);
    return file;
}
