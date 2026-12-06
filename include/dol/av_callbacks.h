#ifndef DOL_AV_CALLBACKS_H
#define DOL_AV_CALLBACKS_H

#include "types.h"
#include "fzgx_layout.h"

/* Hook avdisp_mat.c calls for every material it sets up (lbl_801A6D40), given the material's
 * callback record. fn_80074A7C installs one (NULL removes it) and returns the previous hook. */
typedef void (*AvMaterialHook)(void *record);

/* The record is { u32 a0; void *material; void *args; u32 state[11]; } (avdisp_mat.c
 * fn_80075908_Callback): `state` (stage count, texcoord count, ...) sits at 0xC with 4-byte pointers
 * and at 0x18 with 8-byte ones. A hook that names its fields by raw offset takes this. */
#if FZGX_RETAIL_LAYOUT
#define AV_HOOK_STATE_OFS 0xC
#else
#define AV_HOOK_STATE_OFS 0x18
#endif
AvMaterialHook fn_80074A7C(AvMaterialHook hook);

/* Hook avsystem.c's frame loop calls (lbl_801A6CB0). fn_8006FFCC installs one (NULL removes it)
 * and returns the previous hook. */
typedef void (*AvFrameHook)(void);
AvFrameHook fn_8006FFCC(AvFrameHook hook);

#endif  // DOL_AV_CALLBACKS_H
