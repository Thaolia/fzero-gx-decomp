#ifndef REL_TITLE_TITLE_GARAGE_H
#define REL_TITLE_TITLE_GARAGE_H

/* Hand-owned. The attract demo (`.rep` stream, fn_8_5C54) fills the 0x81C0-byte garage records of
 * fn_1_36AD0 byte by byte in retail byte order. The race reads their numeric fields natively
 * (car.c fn_1_7F254 / fn_1_82C70: the flags word at 0, bg_cas_c.c fn_1_FD844: the four texture
 * entries, archive.c fn_1_12AF7C: the part colours), so outside MWCC TITLE_GARAGE_CONVERT turns
 * them into native byte order once, in place. Layout (retail offsets, see PasteSlot in
 * customize/emb_paste_editor.c): u32 flags at 0; four 0x2060-byte entries from 0x20, each
 * {s16 index; u32 flags at 4; s16 x3 at 8; f32 at 0x10, 0x14; two f32[3] at 0x28 (eye, target);
 * f32 at 0x40, 0x44; texels from 0x60}; u8 machine at 0x81A0; three parts {u8 id; u32 colour} at
 * 0x81A4 + 8 * k. Header bytes 4..0x1F, the 0x18..0x27 bytes of an entry and the texels are bytes
 * or texture data and stay as they are. Under MWCC the file is empty: retail reads the bytes in place. */

#ifndef __MWERKS__
#include "types.h"
#include "fzgx_endian.h"

#define TITLE_GARAGE_ENTRY_BASE 0x20
#define TITLE_GARAGE_ENTRY_SIZE 0x2060
#define TITLE_GARAGE_PARTS_OFFSET 0x81A4

static inline void title_garage_word(u8 *p) {
    u32 v = FZGX_BE32_LOAD(p);
    __builtin_memcpy(p, &v, sizeof(v));
}

static inline void title_garage_half(u8 *p) {
    u16 v = FZGX_BE16_LOAD(p);
    __builtin_memcpy(p, &v, sizeof(v));
}

static inline void title_garage_convert(void *record) {
    u8 *rec = (u8 *)record;
    u32 i, k;

    title_garage_word(rec);
    for (i = 0; i < 4; i++) {
        u8 *e = rec + TITLE_GARAGE_ENTRY_BASE + i * TITLE_GARAGE_ENTRY_SIZE;

        title_garage_half(e);
        title_garage_word(e + 4);
        title_garage_half(e + 8);
        title_garage_half(e + 0xA);
        title_garage_half(e + 0xC);
        title_garage_word(e + 0x10);
        title_garage_word(e + 0x14);
        for (k = 0; k < 6; k++) {
            title_garage_word(e + 0x28 + k * 4);
        }
        title_garage_word(e + 0x40);
        title_garage_word(e + 0x44);
    }
    for (k = 0; k < 3; k++) {
        title_garage_word(rec + TITLE_GARAGE_PARTS_OFFSET + k * 8 + 4);
    }
}
#define TITLE_GARAGE_CONVERT(record) title_garage_convert(record)
#else
#define TITLE_GARAGE_CONVERT(record) ((void)0)
#endif

#endif
