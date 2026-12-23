/* JP (GFZJ01) copy of dol/runtime/FILE_POS.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

/* --- dol/fseek.c --- */
/* --- dol/fclose.c --- */
#include "msl/file.h"

extern int __flush_buffer(FILE *file, size_t *bytes_flushed);
extern void __begin_critical_region(int region);
extern void __end_critical_region(int region);
extern int lbl_801A6DE0;

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's MSL adds one to the file position per '\n' among the buffered bytes of a text (not binary) stream */
long pal_text_newlines(FILE *file, u32 count);
#endif

long _ftell(FILE *file);

long ftell(FILE *file);

int _fseek(FILE *file, u32 offset, int file_mode);

int fseek(FILE *file, long offset, int file_mode);

long ftell(FILE *file) {
    long retval;

    __begin_critical_region(2);
    retval = _ftell(file);
    __end_critical_region(2);
    return retval;
}
