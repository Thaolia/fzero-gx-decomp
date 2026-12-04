#ifndef REL_MAIN_REL_PAD_CFG_H
#define REL_MAIN_REL_PAD_CFG_H

#include "types.h"

/* Default controller bindings (lbl_1_rodata_108). Retail holds them as bytes; the option and
 * main_rel code copy them into PadCfg / InputConfig objects and read the members, so the data
 * unit defines them with the members' real types: a little-endian host then stores the same
 * values and the copy needs no conversion. */
typedef struct {
    u16 button[4];
    u32 stick[5];
} PadCfgDefault;

typedef struct {
    PadCfgDefault cfg[3];
    u8 pad_54[4];
} PadCfgDefaults;

#endif
