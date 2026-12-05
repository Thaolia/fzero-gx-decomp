#ifndef REL_MAIN_REL_FMI_SWAP_H
#define REL_MAIN_REL_FMI_SWAP_H

#include "types.h"

/* Hand-owned: byte order of the 0x320-byte machine image a `<name>.fmi` file holds (fn_1_12A7C4
 * copies the file as it is). Loaders: fn_1_80294 (car.c) loads it at the start of a `Car`,
 * fn_1_14D728 (sel_static_disp_c.c) at `StaticDispRecord.text`; the offsets below are image offsets,
 * identical on both sides because neither destination has a pointer member before 0x320.
 * What the game reads from it: the s8 at 2 (joint count, one byte), the 14 joint records at 0x208,
 * 0x14 bytes each, whose first three floats are a position (Vec3), and the engine-flame descriptors
 * fn_1_983CC (burner.c) walks: the s8 at 3 is their count and each is 0x38 bytes from 0x40 (a one-byte
 * type at +0, then 13 floats at +4: emitter position, direction, size, idle and boost colours). Car and
 * StaticDispRecord name nothing else of 4..0x207; a raw-offset access into that range must be checked
 * against this list. The console reads the
 * image big-endian; a little-endian host converts the floats once after the load. Under MWCC and on a
 * big-endian host this is nothing at all. */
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
    /* the descriptors end at 0x200 for 8 of them, before the joints; the count is a signed byte */
    {
        int count = ((u8 *)image)[3] > 0x7F ? 0 : ((u8 *)image)[3];
        u32 *desc = (u32 *)((u8 *)image + 0x44);

        if (count > 8) {
            count = 8;
        }
        for (i = 0; i < count; i++) {
            int w;

            for (w = 0; w < 13; w++) {
                desc[w] = __builtin_bswap32(desc[w]);
            }
            desc += 14;
        }
    }
}
#define FZGX_FMI_SWAP(image) fzgx_fmi_swap(image)
#endif

#endif
