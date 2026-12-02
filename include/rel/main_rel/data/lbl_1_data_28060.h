#ifndef DATA_LBL_1_DATA_28060_H
#define DATA_LBL_1_DATA_28060_H

#include "types.h"
#include "fzgx_layout.h"

/* The 41 built-in machine parameter records: 0xB4 bytes each, copied whole into the buffers that
 * fn_1_22B10/fn_1_22E8C/fn_1_14F6F8 and the menus read at these retail offsets. Kept at 0xB4 on
 * every target: only the name pointer (offset 0, never read on a host) is replaced by a 32-bit pad
 * where pointers are wider, so the floats stay at their retail offsets. */
#if FZGX_RETAIL_LAYOUT
#define MACHINE_PARAMETER_NAME(sym) ((const char *)(&sym))
typedef const char *MachineParameterName;
#else
#define MACHINE_PARAMETER_NAME(sym) 0
typedef u32 MachineParameterName;
#endif

typedef struct MachineParameterRecord {
    MachineParameterName name;
    f32 unk_4;
    f32 params_8[16];
    u8 bytes_48[4];
    f32 params_4C[26];
} MachineParameterRecord;

struct MachineParameterTable {
    MachineParameterRecord entries[41];
    u8 tail_1CD4[0x38C];  /* Measured zero-filled storage, not compiler padding. */
};
typedef struct MachineParameterTable Obj_1_data_28060;

#endif
