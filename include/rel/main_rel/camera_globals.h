#ifndef REL_MAIN_REL_CAMERA_GLOBALS_H
#define REL_MAIN_REL_CAMERA_GLOBALS_H

#include "types.h"

/* Hand-owned: the camera .bss cluster behind lbl_1_bss_1010, whose members camera_snapshot copies. camera.h declares
 * lbl_1_bss_1010 with this tag (typedefs.json). Retail orders the accesses of the cluster by one declared object, so
 * under MWCC the object spans it; elsewhere the members are separate objects (camera_state at +0x08, lbl_1_bss_104C at
 * +0x3C, lbl_1_bss_10D8 at +0xC8) and no host code reads the cluster, so the type exists only under MWCC. */
#ifdef __MWERKS__
typedef struct CameraGlobals {
    u8 pad_00[0x08];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u8 pad_2C[0x10];
    u32 unk_3C;
    u8 pad_40[0x88];
    u32 unk_C8;
    u32 unk_CC;
    u32 unk_D0;
    u32 unk_D4;
    u32 unk_D8;
    u32 unk_DC;
    u32 unk_E0;
    u32 unk_E4;
    u32 unk_E8;
} CameraGlobals;
extern CameraGlobals lbl_1_bss_1010;
#endif

#endif  // REL_MAIN_REL_CAMERA_GLOBALS_H
