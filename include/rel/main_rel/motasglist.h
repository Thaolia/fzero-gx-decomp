#ifndef REL_MAIN_REL_MOTASGLIST_H
#define REL_MAIN_REL_MOTASGLIST_H

#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/globals.h"

/* Disc formats (all big-endian; retail reads them in place, a 64-bit host converts once).
 *
 * Motion file (.mta), relocated by fn_1_41328 and read by fn_1_41418/41488 (names) and fn_1_4270C:
 *   u32 count (bit 31 = relocated), u32 offsets[count + 1] from the start of the file: [0] is
 *   the name strings (count NUL-terminated strings back to back), [1 + id] the animation id.
 *   Animation: u16 frames, u16 bones, then per bone u16 channel mask + 2 unused bytes and, for
 *   each set bit of the 9-bit mask (3 groups of 3 axes: translation, rotation, scale), u16 key
 *   count + 2 unused bytes + count MotaKey-sized keys {u16 flags, u16 frame, f32 value, f32 tanIn,
 *   f32 tanOut}. Retail turns the offsets into pointers in place; the host converts the whole
 *   file to native values once (fn_1_41328) and keeps the offsets as u32 offsets.
 * Skeleton file (.skl), read by fn_1_4247C: u16 bone count, u16 pad, then per bone u16 parent,
 *   u16 flags, 2 quaternions (4 f32 each), f32 position[3], the NUL-terminated name padded to
 *   a multiple of 4. The host reads it with FZGX_BE*_LOAD (the loader owner reads the u16 bone
 *   count at the start of the file to size the skeleton: that read needs FZGX_BE16_LOAD too).
 * Signal list file (fn_1_41518): header In (motasglist.c), then the entry, key-track, track, key
 *   and name-pool tables at offsets given by the header; the host copies the tables into
 *   allocated host structures (keys and key tracks included); the name pool stays in the file.
 *
 * Recovered from fn_1_41518 construction and fn_1_41C18 name binding.
 * MotaList is the accessed 0x50-byte prefix of a 0x60-byte allocation. */
typedef struct MotaSignal {
    u16 value0;
    u16 value2;
    s16 value4;
    u16 pad6;
    u32 value8;
    u32 pad_0C;
} MotaSignal;

/* One key of a track: a 0x10-byte record of the motion data (tree links left/right). */
typedef struct MotaKey {
    u16 unk_00;
    u16 frame;
    u16 unk_04;
    u8 type;
    u8 pad_07;
    u32 value;
    u16 left;
    u16 right;
} MotaKey;

typedef struct MotaKeyTrack {
    u8 unk_00;
    u8 count;
    u16 start;
} MotaKeyTrack;

/* One 0x34-byte entry: an array element, or a node of a singly linked list (next at +0x30). */
typedef struct MotaEntry {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u16 unk_12;
    f32 unk_14;
    f32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    MotaKeyTrack *unk_28;
    u32 unk_2C;
    struct MotaEntry *unk_30;
} MotaEntry;

typedef struct MotaTrack {
    u8 *unk_00;
    MotaEntry *unk_04;
    u16 unk_08;
    u16 unk_0A;
} MotaTrack;

typedef struct MotaVec {
    f32 x;
    f32 y;
    f32 z;
} MotaVec;

typedef struct MotaQuat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} MotaQuat;

/* the 8-byte per-bone mirror record that MotaBone.mirror points to */
typedef struct MotaMirror {
    u8 flags;
    u8 rot[3];
    u16 index;
    u16 pad_06;
} MotaMirror;

/* One 0x18C-byte bone of a skeleton. The counts, cursors and keys arrays hold the three
 * channel groups (translation, rotation, scale) of six slots each: the current three and the
 * previous three of a blend. */
typedef struct MotaBone {
    const u8 *name;
    u16 flags;
    u16 parent;
    MotaVec pos;
    f32 length;
    MotaVec pos18;
    f32 value24;
    u8 rot28[0x30];
    u8 rot58[0x30];
    f32 mtx[3][4];
    MotaVec scale;
    MotaVec offsetC4;
    const MotaMirror *mirror;
    u16 counts[3][6];
    u16 cursors[3][6];
    void *keys[3][6];
    MotaQuat quat;
    MotaVec prevScale;
    MotaVec prevOffset;
} MotaBone;

/* A playing animation: current at +0x40 of the skeleton, the one it blends from at +0x58 */
typedef struct MotaAnim {
    u16 flags;
    u16 start;
    u16 end;
    u16 restart;
    f32 speed;
    f32 position;
    f32 unk_10;
    u16 count;
    u16 pad_16;
} MotaAnim;

/* The skeleton object (retail size 0x70, followed by its bones in the same allocation). */
typedef struct MotaSkel {
    u16 count;
    u16 flags;
    f32 value4;
    MotaBone *entries;
    MotaVec scale;
    MotaVec offset;
    void *motion;
    f32 frame;
    f32 duration;
    MotaVec prev;
    const MotaMirror *mirror;
    MotaAnim anim;
    MotaAnim prevAnim;
} MotaSkel;

typedef struct MotaList {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    void *unk_04;
    MotaSkel *unk_08;
    MotaEntry *unk_0C;
    u16 unk_10;
    u16 unk_12;
    u8 *unk_14;
    u32 unk_18;
    void *unk_1C;
    MotaKey *unk_20;
    u16 unk_24;
    u8 unk_26;
    u8 unk_27;
    MotaTrack *unk_28;
    MotaSignal *unk_2C;
    MotaSignal *unk_30;
    MotaTrack *unk_34;
    void *unk_38;
    MotaKey *unk_3C;
    u8 *unk_40;
    u32 unk_44;
    u16 unk_48;
    u16 unk_4A;
    u8 unk_4C;
} MotaList;

#if FZGX_RETAIL_LAYOUT
#define MOTALIST_ALLOC_SIZE 0x60
#else
#define MOTALIST_ALLOC_SIZE sizeof(MotaList)
#endif

#if FZGX_RETAIL_LAYOUT
typedef char mota_entry_size_check[(sizeof(MotaEntry) == 0x34) ? 1 : -1];
typedef char mota_key_size_check[(sizeof(MotaKey) == 0x10) ? 1 : -1];
typedef char mota_bone_size_check[(sizeof(MotaBone) == 0x18C) ? 1 : -1];
typedef char mota_bone_mirror_check[((uptr)&((MotaBone *)0)->mirror == 0xD0) ? 1 : -1];
typedef char mota_bone_counts_check[((uptr)&((MotaBone *)0)->counts == 0xD4) ? 1 : -1];
typedef char mota_bone_keys_check[((uptr)&((MotaBone *)0)->keys == 0x11C) ? 1 : -1];
typedef char mota_bone_quat_check[((uptr)&((MotaBone *)0)->quat == 0x164) ? 1 : -1];
typedef char mota_bone_prev_check[((uptr)&((MotaBone *)0)->prevOffset == 0x180) ? 1 : -1];
typedef char mota_anim_size_check[(sizeof(MotaAnim) == 0x18) ? 1 : -1];
typedef char mota_skel_size_check[(sizeof(MotaSkel) == 0x70) ? 1 : -1];
typedef char mota_skel_entries_check[((uptr)&((MotaSkel *)0)->entries == 0x8) ? 1 : -1];
typedef char mota_skel_motion_check[((uptr)&((MotaSkel *)0)->motion == 0x24) ? 1 : -1];
typedef char mota_skel_mirror_check[((uptr)&((MotaSkel *)0)->mirror == 0x3C) ? 1 : -1];
typedef char mota_skel_anim_check[((uptr)&((MotaSkel *)0)->anim == 0x40) ? 1 : -1];
typedef char mota_list_unk_34_check[((uptr)&((MotaList *)0)->unk_34 == 0x34) ? 1 : -1];
typedef char mota_list_unk_3C_check[((uptr)&((MotaList *)0)->unk_3C == 0x3C) ? 1 : -1];
typedef char mota_list_unk_4C_check[((uptr)&((MotaList *)0)->unk_4C == 0x4C) ? 1 : -1];
#endif

// Generated by `fzgx headers --module main_rel --tu motasglist.c`: globals of motasglist.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_data_6720: .data size 0xD, 2 refs from motasglist.c (own data block)
extern u8 lbl_1_data_6720[0xD];

#endif  // REL_MAIN_REL_MOTASGLIST_H
