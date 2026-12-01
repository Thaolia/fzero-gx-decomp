#ifndef DOL_AV_CALLBACKS_H
#define DOL_AV_CALLBACKS_H

#include "types.h"

/* Hook avdisp_mat.c calls for every material it sets up (lbl_801A6D40), given the material's
 * callback record. fn_80074A7C installs one (NULL removes it) and returns the previous hook. */
typedef void (*AvMaterialHook)(void *record);
AvMaterialHook fn_80074A7C(AvMaterialHook hook);

/* Hook avsystem.c's frame loop calls (lbl_801A6CB0). fn_8006FFCC installs one (NULL removes it)
 * and returns the previous hook. */
typedef void (*AvFrameHook)(void);
AvFrameHook fn_8006FFCC(AvFrameHook hook);

#endif  // DOL_AV_CALLBACKS_H
