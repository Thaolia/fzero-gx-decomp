#include "types.h"

#include "msl/file.h"

extern int fflush(FILE *file);
extern void *fn_8007A1C0(unsigned long size);
extern void fn_8007A150(void *allocation);
extern u8 lbl_8015B200[256];

void __begin_critical_region(int region);
void __end_critical_region(int region);

int setvbuf(FILE *file, char *buffer, int mode, size_t size);

int __flush_buffer(FILE *file, size_t *bytes_flushed);

s32 fn_8007EC80(FILE *arg0, u32 *arg1, s32 arg2);

void __prep_buffer(FILE *buffer);

void __end_critical_region(int region);

void __begin_critical_region(int region);

void __kill_critical_regions(void);

s32 fn_8007ED90(s32 value) {
    if (value == -1) {
        return -1;
    }
    return lbl_8015B200[(u8)value];
}
