#ifndef REL_MAIN_REL_BG_NAME_RULE_H
#define REL_MAIN_REL_BG_NAME_RULE_H

#include "types.h"

/* One rule of a model-name filter table (background.c fn_1_9CF78, fn_1_9D0EC): type 0 matches a
 * prefix, 1 the whole name, 2 a suffix; type 3 with a NULL string ends the table. */
typedef struct BgNameRule {
    s32 type;
    const char *str;
} BgNameRule;

#endif
