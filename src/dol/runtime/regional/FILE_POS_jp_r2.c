/* JP (GFZJ01) copy of dol/runtime/FILE_POS.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

#include "msl/file.h"

extern void __begin_critical_region(int region);
extern void __end_critical_region(int region);
int _fseek(FILE *file, file_position offset, int file_mode);

int fseek(FILE *file, long offset, int file_mode) {
    file_position position;
    int retval;

    position = offset;
    __begin_critical_region(2);
    retval = _fseek(file, position, file_mode);
    __end_critical_region(2);
    return retval;
}
