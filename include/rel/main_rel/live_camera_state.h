#ifndef REL_MAIN_REL_LIVE_CAMERA_STATE_H
#define REL_MAIN_REL_LIVE_CAMERA_STATE_H

#include "types.h"

/* Hand-owned: the live camera's .bss run lbl_1_bss_1148 .. lbl_1_bss_17C0 (0x679 bytes). Retail defines
 * seven objects there (src/rel/main_rel/data/lbl_1_bss_{1148,1160,17B0,17C0}.c), but live_camera.c's
 * fn_1_E174/fn_1_EBE4 address the run off lbl_1_bss_1148 (+0x14 .. +0x678). Under MWCC the retail objects
 * keep their definitions and this header declares nothing but the type. Elsewhere the run is the single
 * object live_camera_state and every retail name is a macro for its member. Nothing in the run holds a
 * pointer, so the member offsets are retail's on every target (checked in data/lbl_1_bss_1148.c).
 *
 * Members are named by their offset from lbl_1_bss_1148. Include this header after every declaration
 * of the retail names (live_camera.h, game.h). */
typedef struct LiveCameraState {
    u8 unk_0[0x14];       /* lbl_1_bss_1148 */
    u8 unk_14;            /* lbl_1_bss_115C */
    u8 pad_15[0x3];
    f32 unk_18[403];      /* lbl_1_bss_1160: the menu rows and the per-track tables */
    u8 unk_664;           /* lbl_1_bss_17AC */
    u8 pad_665[0x3];
    u32 unk_668;          /* lbl_1_bss_17B0 */
    u8 unk_66C[12];       /* lbl_1_bss_17B4 */
    u8 unk_678;           /* lbl_1_bss_17C0 */
    u8 pad_679[0x3];
} LiveCameraState;

#ifndef __MWERKS__
extern LiveCameraState live_camera_state;
#define lbl_1_bss_1148 (live_camera_state.unk_0)
#define lbl_1_bss_115C (live_camera_state.unk_14)
#define lbl_1_bss_1160 (live_camera_state.unk_18)
#define lbl_1_bss_17AC (live_camera_state.unk_664)
#define lbl_1_bss_17B0 (live_camera_state.unk_668)
#define lbl_1_bss_17B4 (live_camera_state.unk_66C)
#define lbl_1_bss_17C0 (live_camera_state.unk_678)
/* the byte views the per-function copies of live_camera.c take of the run's objects */
#define lbl_1_bss_1148__fzgx_owner ((u8 *)&live_camera_state)
#define lbl_1_bss_115C__fzgx_owner ((u8 *)&live_camera_state + 0x14)
#define lbl_1_bss_1160__fzgx_owner ((u8 *)&live_camera_state + 0x18)
#define lbl_1_bss_17AC__fzgx_owner ((u8 *)&live_camera_state + 0x664)
#define lbl_1_bss_17B4__fzgx_owner ((u8 *)&live_camera_state + 0x66C)
#endif

#endif  // REL_MAIN_REL_LIVE_CAMERA_STATE_H
