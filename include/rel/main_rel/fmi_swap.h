#ifndef REL_MAIN_REL_FMI_SWAP_H
#define REL_MAIN_REL_FMI_SWAP_H

#include "types.h"

/* Hand-owned: byte order of the 0x320-byte machine image a `<name>.fmi` file holds (fn_1_12A7C4
 * copies the file as it is). Loaders: fn_1_80294 (car.c) loads it at the start of a `Car`,
 * fn_1_14D728 (sel_static_disp_c.c) at `StaticDispRecord.text`; the offsets below are image offsets,
 * identical on both sides because neither destination has a pointer member before 0x320.
 * What the game reads from it: the s8 at 2 (joint count, one byte) and the 14 joint records at 0x208,
 * 0x14 bytes each, whose first three floats are a position (Vec3). Bytes 3..0x207 and the last 8 bytes
 * of each joint are read by no code of the tree. The console reads the image big-endian; a
 * little-endian host converts the floats once after the load. Under MWCC and on a big-endian host
 * this is nothing at all. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_FMI_SWAP(image) ((void)0)
#else
static inline void fzgx_fmi_swap(void *image) {
    u32 *joint = (u32 *)((u8 *)image + 0x208);
    int i;

    for (i = 0; i < 14; i++) {
        joint[0] = __builtin_bswap32(joint[0]);
        joint[1] = __builtin_bswap32(joint[1]);
        joint[2] = __builtin_bswap32(joint[2]);
        joint += 5;
    }
}
#define FZGX_FMI_SWAP(image) fzgx_fmi_swap(image)
#endif

#endif
