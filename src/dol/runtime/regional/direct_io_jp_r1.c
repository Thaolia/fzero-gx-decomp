/* JP (GFZJ01) copy of dol/runtime/direct_io.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

#include "msl/file.h"

void __stdio_atexit(void);
void __prep_buffer(FILE *file);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int fseek(FILE *file, u32 offset, int origin);
int fwide(FILE *file, int mode);
void *memcpy(void *destination, const void *source, unsigned long size);
extern void *__memrchr(const void *memory, int character, size_t count);
extern void __begin_critical_region(int);
extern void __end_critical_region(int);
extern s32 fn_8007B028(void);
extern s32 fn_8007EC80(FILE *, unsigned int *, s32);

size_t __fwrite(const void *data, size_t member_size, size_t member_count, FILE *file);
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file);



size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file);

size_t __fwrite(const void *data, size_t member_size, size_t member_count, FILE *file);

size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file) {
    int result;

    __begin_critical_region(2);
    result = __fwrite(ptr, size, count, file);
    __end_critical_region(2);
    return result;
}
