#ifndef REL_MAIN_REL_SAVE_IMAGE_H
#define REL_MAIN_REL_SAVE_IMAGE_H

#include "types.h"
#include "fzgx_endian.h"
#include "layout_check.h"

/* Hand-owned: the memory card file image of main_rel's card code (memcard.c) and what its payload
 * holds, for hosts whose memory is not retail's big-endian one.
 *
 * A card file is written byte for byte as the console builds it, and a console (or Dolphin) reads
 * it back: the format on the card is retail's, big-endian. memcard.c keeps the work buffer
 * (`unk_94`) of a card operation in that on-card form:
 *
 *     +0x0     u16 CRC of bytes [2, size), big-endian (fn_1_1563E8 is byte-wise, so it needs no change)
 *     +0x2     kind byte (MemcardKind index), +0x3 version byte
 *     +0x4     comment line 1, +0x24 comment line 2 (text)
 *     +0x60    banner, +0x1860 icon: GX texture bytes read from the disc, already big-endian
 *     +0x2060  payload (SAVE_IMAGE_PAYLOAD)
 *
 * The data of the game itself stays host-native in RAM. The payload is converted where it crosses
 * between the two: fzgx_save_pack_payload() right after memcard.c copied it into the image
 * (fn_1_AD1E4, fn_1_C062C, fn_1_C0E00), fzgx_save_unpack_payload() right after it copied it out
 * (fn_1_B03CC, the file list of fn_1_B277C). The image is never converted in place, so a retried
 * write or a second read cannot convert twice. The CRC word and the card serial halfwords (+0x2060,
 * +0x2066, +0x2200, +0x7580) are accessed with FZGX_BE16_*. Only the payload of the kinds below
 * holds numbers the host would store another way round:
 *
 *     kind 1 "f_zero" (sys_e.bin)  SaveOptionImage, 0x59E0 bytes: options, controller set-up and the
 *                                   progress block (0x5360 bytes, scrambled with a keystream)
 *     kind 2 "fzg"    (gho_e.bin)  a ghost: 0x28-byte header and 1000 records of 0x10 bytes (the layout of
 *                                   the staff ghost files ghost.c fn_1_F0508 reads), 0x3EA8 bytes
 *     kind 3 "fzc"    (gar_e.bin)  four garage slots of 0x81C0 bytes
 *
 * Not converted (passed through as the console wrote it): kind 4 "fze" (a 64x64 RGB5A3 emblem, texture
 * bytes) and kind 5 "fzr" (a bit stream read byte by byte).
 *
 * The layout below is retail's and holds on every target (nothing in it is a pointer). */

#define SAVE_IMAGE_PAYLOAD 0x2060
#define SAVE_OPTION_SIZE 0x59E0
#define SAVE_GARAGE_SLOT 0x81C0
#define SAVE_GARAGE_SIZE 0x20700
#define SAVE_GHOST_SIZE 0x3EA8
#define SAVE_GHOST_RECORDS 1000
#define SAVE_RANK_SIZE 0x5360
#define SAVE_RANK_COURSES 48
#define SAVE_RANK_COURSE_SIZE 0x180

/* One controller binding, as lbl_1_bss_AA0[port][kind] and main_rel's input config hold it. */
typedef struct SavePadCfg {
    u16 button[4];
    u32 stick[5];
} SavePadCfg;

/* The 0x59E0-byte option save (lbl_1_bss_718E0; the host object is 8 bytes longer, those belong to
 * lbl_1_bss_772C0 and are not saved). The 0x5360-byte block at 0x1C0 is the progress table
 * lbl_1_bss_7F0C0 in its scrambled form (fn_1_F85A0). */
typedef struct SaveOptionImage {
    u16 serial0;
    u8 unk_2;
    u8 unk_3;
    u8 pad_4[2];
    u16 serial1;
    u8 cal_gate[0x40];
    u8 cal_center[8];
    SavePadCfg pad_cfg[4][3];
    u16 serial2;
    u8 pad_1A2[0x1E];
    u8 rank[SAVE_RANK_SIZE];
    u16 serial3;
    char name[0x20];
    u8 cal_max[8];
    u8 cal_dead[8];
    u8 pad_5552[4];
    u8 rumble[4];
    u8 pad_555A[0x68];
    u8 stamp[4]; /* u32 at 0x55C2: not word aligned */
    u8 pad_55C6[0x4];
    u8 sel_keys[6]; /* three s16 (lbl_1_bss_8B3A0 +0x8C) */
    u8 players[4][0x20]; /* s16 at +2 */
    u8 pad_5650[SAVE_OPTION_SIZE - 0x5650];
} SaveOptionImage;

/* one sample of a ghost's run, as ghost.c's GhostRec */
typedef struct SaveGhostRec {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} SaveGhostRec;

/* a ghost file's payload: GhostHeader (u16 sample count at 0x18, minutes, seconds and u16 milliseconds
 * at 0x24..0x27; the other header bytes are copied as they are) and the samples */
typedef struct SaveGhost {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0xA];
    u8 min;
    u8 sec;
    u16 ms;
    SaveGhostRec rec[SAVE_GHOST_RECORDS];
} SaveGhost;

CHECK_SIZE_FIXED(SavePadCfg, 0x1C);
CHECK_SIZE_FIXED(SaveGhostRec, 0x10);
CHECK_SIZE_FIXED(SaveGhost, SAVE_GHOST_SIZE);
CHECK_OFFSET_FIXED(SaveGhost, count, 0x18);
CHECK_OFFSET_FIXED(SaveGhost, ms, 0x26);
CHECK_OFFSET_FIXED(SaveGhost, rec, 0x28);
CHECK_OFFSET_FIXED(SaveGhostRec, unk_8, 0x8);
CHECK_SIZE_FIXED(SaveOptionImage, SAVE_OPTION_SIZE);
CHECK_OFFSET_FIXED(SaveOptionImage, serial1, 0x6);
CHECK_OFFSET_FIXED(SaveOptionImage, cal_center, 0x48);
CHECK_OFFSET_FIXED(SaveOptionImage, pad_cfg, 0x50);
CHECK_OFFSET_FIXED(SaveOptionImage, serial2, 0x1A0);
CHECK_OFFSET_FIXED(SaveOptionImage, rank, 0x1C0);
CHECK_OFFSET_FIXED(SaveOptionImage, serial3, 0x5520);
CHECK_OFFSET_FIXED(SaveOptionImage, name, 0x5522);
CHECK_OFFSET_FIXED(SaveOptionImage, cal_max, 0x5542);
CHECK_OFFSET_FIXED(SaveOptionImage, cal_dead, 0x554A);
CHECK_OFFSET_FIXED(SaveOptionImage, rumble, 0x5556);
CHECK_OFFSET_FIXED(SaveOptionImage, stamp, 0x55C2);
CHECK_OFFSET_FIXED(SaveOptionImage, sel_keys, 0x55CA);
CHECK_OFFSET_FIXED(SaveOptionImage, players, 0x55D0);

#ifndef __MWERKS__

/* One field in place: `to_disk` converts a host-native number to the on-card big-endian bytes, 0 the
 * other way. They are plain byte assemblies, so they hold on any host byte order and at any
 * alignment (the stamp at 0x55C2 is not word aligned). */
static inline void fzgx_save_x16(u8 *p, int to_disk) {
    u16 v;
    if (to_disk) {
        __builtin_memcpy(&v, p, 2);
        FZGX_BE16_STORE(p, v);
    } else {
        v = FZGX_BE16_LOAD(p);
        __builtin_memcpy(p, &v, 2);
    }
}

static inline void fzgx_save_x32(u8 *p, int to_disk) {
    u32 v;
    if (to_disk) {
        __builtin_memcpy(&v, p, 4);
        FZGX_BE32_STORE(p, v);
    } else {
        v = FZGX_BE32_LOAD(p);
        __builtin_memcpy(p, &v, 4);
    }
}

/* a 64-bit mask: retail keeps it as two big-endian words, high word first */
static inline void fzgx_save_x64(u8 *p, int to_disk) {
    u64 v;
    if (to_disk) {
        __builtin_memcpy(&v, p, 8);
        FZGX_BE32_STORE(p, (u32)(v >> 32));
        FZGX_BE32_STORE(p + 4, (u32)v);
    } else {
        v = ((u64)FZGX_BE32_LOAD(p) << 32) | FZGX_BE32_LOAD(p + 4);
        __builtin_memcpy(p, &v, 8);
    }
}

/* The numbers of the progress table lbl_1_bss_7F0C0 (0x5360 bytes), from the accessors in spline.c
 * and the record users (ghost.c, ranking.c, story_mode.c, customize): nine 64-bit masks, the key
 * word, three story slots, forty-eight course records, the money word, the flag words and the 41
 * halfwords of the work area at 0x4B5C. Everything else in it is bytes (names, flag bytes and bit
 * arrays) or unused. */
static inline void fzgx_save_x_rank(u8 *p, int to_disk) {
    static const u16 masks[] = { 0x00, 0x08, 0x10, 0x18, 0x20, 0x28, 0x48, 0x50, 0x58 };
    static const u16 words[] = { 0x60, 0xF4, 0x48F8, 0x4900, 0x4904, 0x4910, 0x4914 };
    u32 i;
    u32 j;

    for (i = 0; i < sizeof(masks) / sizeof(masks[0]); i++) {
        fzgx_save_x64(p + masks[i], to_disk);
    }
    for (i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        fzgx_save_x32(p + words[i], to_disk);
    }
    /* story: three difficulties of 0x30 bytes, four flag halfwords then ten times {min, sec, ms} */
    for (i = 0; i < 3; i++) {
        u8 *slot = p + 0x64 + i * 0x30;

        for (j = 0; j < 4; j++) {
            fzgx_save_x16(slot + j * 2, to_disk);
        }
        for (j = 0; j < 10; j++) {
            fzgx_save_x16(slot + 8 + j * 4 + 2, to_disk);
        }
    }
    /* courses: ten times and the best time (0x20 bytes each: two time words, the 16-byte name,
     * a halfword and six bytes), then a halfword at 0x160 */
    for (i = 0; i < SAVE_RANK_COURSES; i++) {
        u8 *course = p + 0xF8 + i * SAVE_RANK_COURSE_SIZE;

        for (j = 0; j < 11; j++) {
            fzgx_save_x32(course + j * 0x20, to_disk);
            fzgx_save_x32(course + j * 0x20 + 4, to_disk);
            fzgx_save_x16(course + j * 0x20 + 0x18, to_disk);
        }
        fzgx_save_x16(course + 0x160, to_disk);
    }
    for (i = 0; i < 41; i++) {
        fzgx_save_x16(p + 0x4B5C + 0xA + i * 2, to_disk);
    }
}

/* The keystream fn_1_F85A0 / fn_1_F8918 xor over the block (the same operation both ways): a
 * generator seeded from the key word at 0x60, which itself stays as it is. A private generator
 * state: the original keeps it in lbl_801A63C0. */
static inline void fzgx_save_scramble(const u8 *src, u8 *dst, u32 key) {
    u32 state = key ^ 0xcae87fb5u;
    u32 i;

    for (i = 0; i < SAVE_RANK_SIZE; i++) {
        if (i < 0x60 || i >= 0x64) {
            state = state * 0x676a4b6bu + 0x33cbu;
            dst[i] = (u8)(src[i] ^ (((state >> 16) & 0x7fff) % 255 + 1));
        } else {
            dst[i] = src[i];
        }
    }
}

/* The scrambled progress block of the option image: unscramble, convert, scramble again with the
 * same key. The key word is a number of its own (host-native in RAM, big-endian on the card): the
 * keystream depends on its value, not on its bytes. */
static inline void fzgx_save_x_rank_block(u8 *block, int to_disk) {
    u8 plain[SAVE_RANK_SIZE];
    u32 key;

    if (to_disk) {
        __builtin_memcpy(&key, block + 0x60, 4);
    } else {
        key = FZGX_BE32_LOAD(block + 0x60);
    }
    fzgx_save_scramble(block, plain, key);
    fzgx_save_x_rank(plain, to_disk);
    fzgx_save_scramble(plain, block, key);
}

static inline void fzgx_save_x_option(u8 *p, int to_disk) {
    u32 i;
    u32 j;

    fzgx_save_x16(p + 0x0, to_disk);
    fzgx_save_x16(p + 0x6, to_disk);
    fzgx_save_x16(p + 0x1A0, to_disk);
    fzgx_save_x16(p + 0x5520, to_disk);
    for (i = 0; i < 12; i++) {
        u8 *cfg = p + 0x50 + i * 0x1C;

        for (j = 0; j < 4; j++) {
            fzgx_save_x16(cfg + j * 2, to_disk);
        }
        for (j = 0; j < 5; j++) {
            fzgx_save_x32(cfg + 8 + j * 4, to_disk);
        }
    }
    fzgx_save_x_rank_block(p + 0x1C0, to_disk);
    fzgx_save_x32(p + 0x55C2, to_disk);
    for (i = 0; i < 3; i++) {
        fzgx_save_x16(p + 0x55CA + i * 2, to_disk);
    }
    for (i = 0; i < 4; i++) {
        fzgx_save_x16(p + 0x55D0 + i * 0x20 + 2, to_disk);
    }
}

/* One of the four garage slots (the paste slot of the emblem editor): a flag word, four emblem
 * entries of 0x2060 bytes (a header of numbers, then 0x2000 bytes of RGB5A3 pixels) and the machine's
 * part words at the end. */
static inline void fzgx_save_x_garage(u8 *p, int to_disk) {
    u32 s;
    u32 e;
    u32 k;

    for (s = 0; s < 4; s++) {
        u8 *slot = p + s * SAVE_GARAGE_SLOT;

        fzgx_save_x32(slot, to_disk);
        for (e = 0; e < 4; e++) {
            u8 *entry = slot + 0x20 + e * 0x2060;

            fzgx_save_x16(entry + 0x0, to_disk);
            fzgx_save_x32(entry + 0x4, to_disk);
            fzgx_save_x16(entry + 0x8, to_disk);
            fzgx_save_x16(entry + 0xA, to_disk);
            fzgx_save_x16(entry + 0xC, to_disk);
            fzgx_save_x32(entry + 0x10, to_disk);
            fzgx_save_x32(entry + 0x14, to_disk);
            for (k = 0; k < 8; k++) {
                fzgx_save_x32(entry + 0x28 + k * 4, to_disk);
            }
        }
        for (k = 0; k < 3; k++) {
            fzgx_save_x32(slot + 0x81A8 + k * 8, to_disk);
        }
    }
}

static inline void fzgx_save_x_ghost(u8 *p, int to_disk) {
    u32 i;

    fzgx_save_x16(p + 0x18, to_disk);
    fzgx_save_x16(p + 0x26, to_disk);
    for (i = 0; i < SAVE_GHOST_RECORDS; i++) {
        u8 *rec = p + 0x28 + i * sizeof(SaveGhostRec);

        fzgx_save_x16(rec + 4, to_disk);
        fzgx_save_x16(rec + 6, to_disk);
        fzgx_save_x32(rec + 8, to_disk);
        fzgx_save_x32(rec + 0xC, to_disk);
    }
}

static inline void fzgx_save_xlate_payload(u32 kind, u8 *payload, u32 size, int to_disk) {
    if (kind == 1 && size >= SAVE_OPTION_SIZE) {
        fzgx_save_x_option(payload, to_disk);
    } else if (kind == 2 && size >= SAVE_GHOST_SIZE) {
        fzgx_save_x_ghost(payload, to_disk);
    } else if (kind == 3 && size >= SAVE_GARAGE_SIZE) {
        fzgx_save_x_garage(payload, to_disk);
    }
}

/* the payload of kind `kind` (`size` bytes at `payload`), host-native -> on-card bytes */
static inline void fzgx_save_pack_payload(u32 kind, u8 *payload, u32 size) {
    fzgx_save_xlate_payload(kind, payload, size, 1);
}

/* on-card bytes -> host-native */
static inline void fzgx_save_unpack_payload(u32 kind, u8 *payload, u32 size) {
    fzgx_save_xlate_payload(kind, payload, size, 0);
}
#endif

#endif
