#ifndef REL_TITLE_TITLE_SNAPSHOT_H
#define REL_TITLE_TITLE_SNAPSHOT_H

/* Hand-owned. The attract-demo machine snapshot (stage `.fzc`, loaded by fn_8_988C) is a dump of a
 * running machine in retail layout and big-endian byte order:
 *   0x000  0x5A0 bytes  the start of a CarBody (retail 0x620 bytes, the tail is never loaded)
 *   0x5A0  0x1FC bytes  the CarProgress the body's unk_49C points to
 *   0x79C  4 x 0xC0     the four TrackQuery records of unk_488
 *   0xA9C  0x194 bytes  the ColiMotionStack unk_498 points to
 * Outside MWCC, title_snapshot_convert turns the numeric fields into native byte order once, in the
 * retail-layout buffer (offsets come from the host records' members, less what the widened pointers
 * add), and the title_*_load functions copy a retail-layout record into the host record, keeping the
 * host record's own pointer slots. Under MWCC the file is empty and fn_8_8E00 keeps its plain copies. */

#ifndef __MWERKS__
#include "types.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/track_query.h"
#include "rel/main_rel/coli_course.h"

#define TITLE_SNAP_BODY_SIZE 0x5A0
#define TITLE_SNAP_PROGRESS_OFFSET 0x5A0
#define TITLE_SNAP_PROGRESS_SIZE 0x1FC
#define TITLE_SNAP_QUERY_OFFSET 0x79C
#define TITLE_SNAP_QUERY_SIZE 0xC0
#define TITLE_SNAP_MOTION_OFFSET 0xA9C
#define TITLE_SNAP_MOTION_SIZE 0x194

/* Retail offset of a host member: members behind a widened pointer slot sit lower in the file. */
#define TITLE_SNAP_BODY_OFF(m) \
    (__builtin_offsetof(CarBody, m) - (__builtin_offsetof(CarBody, m) >= __builtin_offsetof(CarBody, unk_4A0) ? sizeof(CarBody) - 0x620 : 0))
#define TITLE_SNAP_PROG_OFF(m) \
    (__builtin_offsetof(CarProgress, m) - (__builtin_offsetof(CarProgress, m) >= __builtin_offsetof(CarProgress, unk_98) ? __builtin_offsetof(CarProgress, unk_98) - 0x98 : 0))
#define TITLE_SNAP_MOTION_OFF(m) \
    (__builtin_offsetof(ColiMotionStack, m) - (__builtin_offsetof(ColiMotionStack, m) >= __builtin_offsetof(ColiMotionStack, cursors) ? sizeof(ColiMotionStack) - 0x194 : 0))

typedef struct TitleSnapField {
    u16 off;
    u8 width;
    u16 count;
} TitleSnapField;

#define TS_W32(off, n) { (u16)(off), 4, (u16)(n) }
#define TS_W16(off, n) { (u16)(off), 2, (u16)(n) }
#define TS_BODY32(m) TS_W32(TITLE_SNAP_BODY_OFF(m), sizeof(((CarBody *)0)->m) / 4)
#define TS_BODY16(m) TS_W16(TITLE_SNAP_BODY_OFF(m), sizeof(((CarBody *)0)->m) / 2)
#define TS_PROG32(m) TS_W32(TITLE_SNAP_PROG_OFF(m), sizeof(((CarProgress *)0)->m) / 4)
#define TS_CORNER(k) \
    TS_W32(__builtin_offsetof(CarBody, unk_244[k].unk_0), 1), TS_W32(__builtin_offsetof(CarBody, unk_244[k].unk_8), 3)

/* Not converted (width unknown, no member names them): CarBody's pad_* ranges (0x8..0x34, 0x3C..0x5C
 * apart from name, 0x94..0xA4, 0xA8..0xEC, 0x11C..0x14C, 0x180, 0x18B.., 0x1D4.., 0x208.., 0x21C..,
 * 0x228.., the corners' pad_4/pad_14, 0x3B4..0x474, 0x476.., 0x4B2.., 0x4C6.., 0x4E2.., 0x50F..,
 * 0x518..0x58C, 0x591..), CarProgress's pad_0/pad_38/pad_44/pad_70/pad_106, the byte fields, and the
 * unnamed pads of each TrackQuery hit record (the node pointers are retail addresses, dropped). */
static const TitleSnapField title_snap_body[] = {
    TS_BODY32(unk_0), TS_BODY16(index), TS_BODY16(unk_6), TS_BODY32(unk_34), TS_BODY32(unk_38),
    TS_BODY32(pos), TS_BODY32(unk_88), TS_BODY32(unk_A4), TS_BODY32(unk_EC), TS_BODY32(mtx),
    TS_BODY32(unk_17C), TS_BODY32(unk_184), TS_BODY16(unk_188),
    TS_BODY32(unk_1BC), TS_BODY32(unk_1C0), TS_BODY32(unk_1C4), TS_BODY32(unk_1C8), TS_BODY32(unk_1CC), TS_BODY32(unk_1D0),
    TS_BODY32(unk_1F4), TS_BODY32(unk_1F8), TS_BODY32(unk_1FC), TS_BODY32(unk_200), TS_BODY32(unk_204),
    TS_BODY16(unk_214), TS_BODY32(unk_218), TS_BODY32(unk_224),
    TS_CORNER(0), TS_CORNER(1), TS_CORNER(2), TS_CORNER(3),
    TS_BODY32(unk_4A0), TS_BODY32(unk_4A4), TS_BODY32(unk_4A8), TS_BODY32(unk_4AC), TS_BODY16(unk_4B0),
    TS_BODY16(unk_4E0), TS_BODY32(unk_510), TS_BODY32(unk_514), TS_BODY32(unk_58C),
};

static const TitleSnapField title_snap_progress[] = {
    TS_PROG32(unk_30), TS_PROG32(unk_34), TS_PROG32(unk_3C), TS_PROG32(unk_40),
    TS_PROG32(unk_50), TS_PROG32(unk_5C), TS_PROG32(unk_68), TS_PROG32(unk_6C),
    TS_PROG32(unk_7C), TS_PROG32(unk_80), TS_PROG32(unk_84), TS_PROG32(unk_88), TS_PROG32(unk_8C),
    TS_PROG32(unk_98), TS_PROG32(unk_9C), TS_PROG32(unk_AC), TS_PROG32(unk_B8), TS_PROG32(unk_C8),
    TS_PROG32(unk_D8), TS_PROG32(unk_E8), TS_PROG32(unk_F8), TS_PROG32(unk_FC), TS_PROG32(unk_100),
    TS_W16(TITLE_SNAP_PROG_OFF(unk_104), 1), TS_PROG32(unk_108), TS_PROG32(unk_10C), TS_PROG32(unk_110),
    TS_PROG32(unk_118), TS_PROG32(unk_11C), TS_PROG32(unk_120), TS_PROG32(unk_130),
    TS_PROG32(unk_140), TS_PROG32(unk_144), TS_PROG32(unk_148), TS_PROG32(unk_154), TS_PROG32(unk_158), TS_PROG32(unk_15C),
};

static const TitleSnapField title_snap_motion[] = {
    TS_W32(0, 1), TS_W32(TITLE_SNAP_MOTION_OFF(cursors), sizeof(((ColiMotionStack *)0)->cursors) / 4),
};

#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(CarBody) - 0x620 == __builtin_offsetof(CarBody, unk_4A0) - 0x4A0, "CarBody shift");
_Static_assert(sizeof(CarProgress) >= __builtin_offsetof(CarProgress, unk_98) + 0x1FC - 0x98, "CarProgress tail");
_Static_assert(sizeof(ColiMotionStack) - 0x194 == __builtin_offsetof(ColiMotionStack, cursors) - 0x2C, "ColiMotionStack shift");
#endif

static inline void title_snap_swap(u8 *p, const TitleSnapField *f) {
    u32 i, k;
    for (i = 0; i < f->count; i++, p += f->width) {
        for (k = 0; k < f->width / 2; k++) {
            u8 t = p[k];
            p[k] = p[f->width - 1 - k];
            p[f->width - 1 - k] = t;
        }
    }
}

static inline void title_snap_apply(u8 *base, const TitleSnapField *t, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        title_snap_swap(base + t[i].off, &t[i]);
    }
}

/* Converts the freshly loaded file (retail layout, big-endian) in place. */
static inline void title_snapshot_convert(void *file) {
    u8 *base = (u8 *)file;
    u32 i;
    static const TitleSnapField time_frames = TS_W32(0, 2);
    static const TitleSnapField time_ms = TS_W16(0, 1);

    title_snap_apply(base, title_snap_body, sizeof(title_snap_body) / sizeof(title_snap_body[0]));
    title_snap_apply(base + TITLE_SNAP_PROGRESS_OFFSET, title_snap_progress, sizeof(title_snap_progress) / sizeof(title_snap_progress[0]));
    /* CarProgress::unk_160[9] and unk_1CC..unk_1E4: twelve CarTime of 12 bytes from 0x160 */
    for (i = 0; i < 12; i++) {
        u8 *time = base + TITLE_SNAP_PROGRESS_OFFSET + 0x160 + i * 12;
        title_snap_swap(time, &time_frames);
        title_snap_swap(time + 0xA, &time_ms);
    }
    title_snap_apply(base + TITLE_SNAP_MOTION_OFFSET, title_snap_motion, sizeof(title_snap_motion) / sizeof(title_snap_motion[0]));
    /* The TrackQuery hit records (two per query, after the two cursors): count, two flag words, the
     * four f32, u32 and s32 of each; the node pointers are retail addresses and are dropped on load. */
    for (i = 0; i < 8; i++) {
        u8 *rec = base + TITLE_SNAP_QUERY_OFFSET + (i >> 1) * TITLE_SNAP_QUERY_SIZE + 8 + (i & 1) * 0x5C;
        static const TitleSnapField hit_words[] = {
            TS_W32(0, 1), TS_W32(8, 1), TS_W32(0x18, 1), TS_W32(0x2C, 12),
        };
        title_snap_apply(rec, hit_words, sizeof(hit_words) / sizeof(hit_words[0]));
    }
}

/* The record the snapshot's 0xC0 / 0x1FC / 0x194 bytes describe, copied into the live host record:
 * its pointer members stay as they are. */
static inline void title_progress_load(CarProgress *dst, const void *src) {
    __builtin_memcpy(dst, src, TITLE_SNAP_PROG_OFF(unk_90));
    __builtin_memcpy((u8 *)dst + __builtin_offsetof(CarProgress, unk_98), (const u8 *)src + TITLE_SNAP_PROG_OFF(unk_98), 0x1FC - TITLE_SNAP_PROG_OFF(unk_98));
}

static inline void title_query_load(TrackQuery *dst, const void *src) {
    u32 i;

    __builtin_memset(dst->data, 0, sizeof(dst->data));
    for (i = 0; i < 2; i++) {
        const u8 *rec = (const u8 *)src + 8 + i * 0x5C;
        TrackQueryHit *hit = (TrackQueryHit *)(dst->data + i * TRACK_QUERY_REC1);

        __builtin_memcpy(&hit->count, rec, 4);
        __builtin_memcpy(&hit->unk_8, rec + 8, 4);
        __builtin_memcpy(&hit->unk_18, rec + 0x18, 4);
        __builtin_memcpy(hit->unk_2C, rec + 0x2C, sizeof(hit->unk_2C));
        __builtin_memcpy(hit->unk_3C, rec + 0x3C, sizeof(hit->unk_3C));
        __builtin_memcpy(hit->unk_4C, rec + 0x4C, sizeof(hit->unk_4C));
    }
}

static inline void title_motion_load(ColiMotionStack *dst, const void *src) {
    __builtin_memcpy(&dst->count, src, sizeof(dst->count));
    __builtin_memcpy(dst->cursors, (const u8 *)src + TITLE_SNAP_MOTION_OFF(cursors), sizeof(dst->cursors));
}
#define TITLE_SNAPSHOT_CONVERT(file) title_snapshot_convert(file)
#define TITLE_PROGRESS_LOAD(dst, src) title_progress_load((CarProgress *)(dst), (void *)(src))
#define TITLE_QUERY_LOAD(dst, src) title_query_load((TrackQuery *)(dst), (void *)(src))
#define TITLE_MOTION_LOAD(dst, src) title_motion_load((ColiMotionStack *)(dst), (void *)(src))
#else
#define TITLE_SNAPSHOT_CONVERT(file) ((void)0)
#define TITLE_PROGRESS_LOAD(dst, src) fn_80008BA8(dst, (void *)(src), 0x1fc)
#define TITLE_QUERY_LOAD(dst, src) fn_80008BA8(dst, (void *)(src), 0xc0)
#define TITLE_MOTION_LOAD(dst, src) fn_80008BA8(dst, (void *)(src), 0x194)
#endif

#endif
