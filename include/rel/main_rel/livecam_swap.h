#ifndef REL_MAIN_REL_LIVECAM_SWAP_H
#define REL_MAIN_REL_LIVECAM_SWAP_H

#include "types.h"

/* Hand-owned: byte order of the three live-camera files fn_1_F6A8 (live_camera.c) loads: the camera
 * keys `livecam_stage_N.bin` (0x54 bytes each), the records `livecam_N.bin` (0x28) and the points
 * `livecam_ball_N.bin` (12). The console reads them big-endian through the structs of live_camera.c
 * (duration, rate, positions, fov: u32 / f32 / s16 members). A little-endian host converts each file
 * once, right after the load; every later reader (fn_1_10138's duration sum, which times the course
 * view, fn_1_10268, fn_1_103B0, fn_1_107B8, fn_1_10AF0) then reads host values. The files are never
 * written back. Under MWCC and on a big-endian host these are nothing at all.
 *
 * Key (0x54): u32 duration @0, f32 rate @4, two frames @8 and @0x2C (u32 flags, Vec3 pos, Vec3 target,
 * f32 fov, s16 roll, s16 pad: 0x24 bytes each), s16 mode @0x50, s16 pad @0x52.
 * Record (0x28): u32 @0, Vec3 @4, Vec3 @0x10, s16 @0x1C, s16 pad @0x1E, f32 @0x20, u8 @0x24, 3 pad bytes. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_LIVECAM_SWAP_KEYS(buf, count) ((void)0)
#define FZGX_LIVECAM_SWAP_RECORDS(buf, count) ((void)0)
#define FZGX_LIVECAM_SWAP_POINTS(buf, count) ((void)0)
#else
static inline void fzgx_livecam_swap32(u8 *p) {
    u8 t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}

static inline void fzgx_livecam_swap16(u8 *p) {
    u8 t = p[0];
    p[0] = p[1];
    p[1] = t;
}

static inline void fzgx_livecam_swap_keys(void *buf, u32 count) {
    u8 *key = (u8 *)buf;
    u32 i;
    u32 off;

    for (i = 0; i < count; i++, key += 0x54) {
        for (off = 0; off < 0x28; off += 4) {
            fzgx_livecam_swap32(key + off);
        }
        fzgx_livecam_swap16(key + 0x28);
        fzgx_livecam_swap16(key + 0x2A);
        for (off = 0x2C; off < 0x4C; off += 4) {
            fzgx_livecam_swap32(key + off);
        }
        fzgx_livecam_swap16(key + 0x4C);
        fzgx_livecam_swap16(key + 0x4E);
        fzgx_livecam_swap16(key + 0x50);
        fzgx_livecam_swap16(key + 0x52);
    }
}

static inline void fzgx_livecam_swap_records(void *buf, u32 count) {
    u8 *rec = (u8 *)buf;
    u32 i;
    u32 off;

    for (i = 0; i < count; i++, rec += 0x28) {
        for (off = 0; off < 0x1C; off += 4) {
            fzgx_livecam_swap32(rec + off);
        }
        fzgx_livecam_swap16(rec + 0x1C);
        fzgx_livecam_swap16(rec + 0x1E);
        fzgx_livecam_swap32(rec + 0x20);
    }
}

static inline void fzgx_livecam_swap_points(void *buf, u32 count) {
    u8 *point = (u8 *)buf;
    u32 i;
    u32 off;

    for (i = 0; i < count; i++, point += 12) {
        for (off = 0; off < 12; off += 4) {
            fzgx_livecam_swap32(point + off);
        }
    }
}

#define FZGX_LIVECAM_SWAP_KEYS(buf, count) fzgx_livecam_swap_keys((buf), (count))
#define FZGX_LIVECAM_SWAP_RECORDS(buf, count) fzgx_livecam_swap_records((buf), (count))
#define FZGX_LIVECAM_SWAP_POINTS(buf, count) fzgx_livecam_swap_points((buf), (count))
#endif

#endif
