#ifndef REL_MAIN_REL_COLI_COURSE_H
#define REL_MAIN_REL_COLI_COURSE_H

#include "types.h"
#include "game/vec3.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Host-side records of the course collision file (COLI_COURSEnn.lz) that stcoli.c builds from the
 * big-endian disc layout (stcoli.c: ColiDisc*). They hold real pointers; the size and field
 * offsets are retail's wherever pointers are 4 bytes (CHECK_SIZE/CHECK_OFFSET below). The data
 * blobs they point to (cell lists and polygons, segment planes, key tables, volumes, gates,
 * matrices, the period at ColiHeader.unk_90) stay in the loaded buffer; outside MWCC stcoli.c
 * converts each of them to native byte order once, after loading, so readers use plain members.
 *
 * Still big-endian in the buffer, because no code of the module reads them (checked 2026-12 by
 * renaming each member and compiling every main_rel unit, the Obj_1_bss_3BE0_Target view of
 * lbl_1_bss_3BE0 included; retail relocates their pointers and nothing follows them): the targets
 * of ColiObject.unk_B8/unk_C0/unk_C8/unk_D0/unk_E8 and its unnamed pads, of ColiHeader.unk_20/unk_2C/
 * unk_3C/unk_44, of rec24/rec70/recA0/words, the group elements' strings (read as text) and
 * ColiGroupC. Their host records hold pointers into the buffer. Converted although only some
 * sky/light code reads them: all eleven ColiSub54Anim key tables (fn_1_9AF80 walks every track),
 * the float pairs ColiSub54Ptrs.unk_0..unk_C point to (copied per record: fn_1_15176C reads the
 * second word of the first three, fn_1_10576C stores into the pair of unk_4) and ColiExtra's position.
 *
 * ColiSub54.unk_8 (read from the retail stage files, stage/COLI_COURSEnn.lz, 2026-12): the file
 * holds every pointer of the chain as an offset from the start of the loaded file, big-endian.
 * Retail relocates only `sub->unk_8` itself (fn_1_13B98 and no other pass touches the rest in
 * this module), so the readers' frames/model/name pointers are produced by code outside it; the
 * host path converts the whole chain once in stcoli.c (coli_build_model_entry, records shared by
 * several placed objects stay shared). On disc:
 *   entry (0x10 bytes): u32 flags, s32 count, u32 frames, u32 model
 *   frame (0x10 bytes, `count` of them, count >= 1): u32 flags, u32 name (NUL-terminated string
 *                       in the file), u32 object (always 0 on disc: written by fn_1_1384C, see below), f32 unk_C
 *   model (0x24 bytes, only for the collision objects; 0 otherwise): u32 flags, Vec3 center,
 *                       f32 radius, s32 n58, s32 n70, u32 polys58, u32 polys70 (0 when the
 *                       count is 0), the polygons being n58 * 0x58 / n70 * 0x70 bytes of f32.
 * Verified over all 36 GFZE01 stage files: every offset lies inside the file and counts fit. */

/* One line record of the course (0x14 bytes; ColiHeader.unk_14): four floats and two bytes. The run ends
 * with the first record whose unk_4 is <= -1 (enemy_ctrl.c walks it; stcoli.c converts it to native
 * order, terminator included). */
typedef struct ColiLineEntry {
    f32 unk_0;
    f32 unk_4;
    f32 start;
    f32 end;
    u8 unk_10;
    u8 lane;
    u8 pad_12[2];
} ColiLineEntry;

/* One animation key (0x14 bytes). */
typedef struct ColiKey {
    u32 unk_0;
    f32 time;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
} ColiKey;

typedef struct ColiAnimTrack {
    s32 count;
    ColiKey *keys;
} ColiAnimTrack;

typedef struct ColiAnim {
    ColiAnimTrack tracks[6];
} ColiAnim;

/* Two pointers to a float pair each (fn_1_78EBC passes them to fn_1_5616C); stcoli.c converts the
 * pairs to native order. */
typedef struct ColiBank {
    f32 *first;
    f32 *second;
} ColiBank;

/* The record ColiObject.extra points to (0x10 bytes read): a point that fn_1_7A9B8 transforms
 * (lbl_8006E1B0 reads three floats at +0) and a float at +0xC (ColiRuntime.unk_98). */
typedef struct ColiExtra {
    Vec3 pos;
    f32 unk_C;
} ColiExtra;

/* A collision polygon: plane distance and normal, then `count` vertices followed by `count` edge
 * normals. The cell lists index them with 0x58 (triangles) and 0x70 (quads) bytes. */
typedef struct ColiPoly3 {
    f32 d;
    Vec3 n;
    Vec3 verts[3];
    Vec3 edges[3];
} ColiPoly3;

typedef struct ColiPoly4 {
    f32 d;
    Vec3 n;
    Vec3 verts[4];
    Vec3 edges[4];
} ColiPoly4;

/* An effect placed on a collision object (0x24 bytes on PowerPC; ColiObject.unk_D8, count_D8): the
 * model entry it draws (the ColiSub54.unk_8 record format, see the header comment), a position, three
 * halfword angles and a scale. */
typedef struct ColiEffectPlace {
    struct ColiModelEntry *effect;
    Vec3 pos;
    s16 rx, ry, rz;
    u8 pad_16[2];
    Vec3 scale;
} ColiEffectPlace;

/* A collision cell grid (the course's body, then one per moving object). The lists are indexed
 * [slot][z * columns + x]; each is a run of s16 polygon indices ended by a negative one, or NULL. */
typedef struct ColiObject {
    f32 x, y, z;
    s16 rx, ry, rz;
    u16 animFlags;
    ColiAnim *anim;
    f32 ox, oy, oz;
    ColiPoly3 *polys58;
    s16 **lists58[14];
    f32 x0, z0;
    f32 sx, sz;
    s32 columns;
    s32 rows;
    ColiPoly4 *polys70;
    s16 **lists70[14];
    u8 pad_B4[4];
    void *unk_B8;
    u8 pad_BC[4];
    void *unk_C0;
    u8 pad_C4[4];
    void *unk_C8;
    u8 pad_CC[4];
    void *unk_D0;
    s32 count_D8;
    ColiEffectPlace *unk_D8;
    s32 count_E0;
    struct ColiModelEntry **unk_E0;
    u8 pad_E4[4];
    void *unk_E8;
    u8 pad_EC[8];
    ColiExtra *extra;
    u8 pad_F8[0xC];
    u32 flags;
    f32 unk_108;
    f32 unk_10C;
    ColiBank unk_110[2];
    u8 pad_120[0x4B0 - 0x120];
} ColiObject;

/* A segment of the course path (0x50 bytes): its range along the path and two boundary planes
 * (distance, normal, and a point on the plane's edge), with the flags that let a probe leave the
 * segment backwards/forwards. */
typedef struct ColiSegment {
    f32 t0, t1;
    f32 d0;
    Vec3 n0;
    Vec3 a;
    f32 d1;
    Vec3 n1;
    Vec3 b;
    f32 lo;
    f32 hi;
    f32 w;
    s8 enabledA, enabledB;
    u8 pad_4E[2];
} ColiSegment;

/* The 9 animation tracks of a node: key counts, then the key arrays. */
typedef struct ColiNodeCfg {
    s32 counts[9];
    ColiKey *keys[9];
} ColiNodeCfg;

/* The record a node's `unk_8` points to: the node's placement matrix (read with lbl_8006DBAC) and,
 * at +0x30, the scale its probes divide by. Nothing else of it is read. */
typedef struct ColiNodeInfo {
    f32 mtx[12];
    f32 unk_30;
} ColiNodeInfo;

/* A node of a segment's collider tree (0x50 bytes): its flags, an animation (`cfg`: nine key tracks
 * whose defaults are the nine floats at +0x14), its children and a collision half-extent pair.
 * On the host stcoli.c builds the nodes themselves, their `cfg` with its key tables, and converts
 * `unk_8`'s whole record in place. */
typedef struct ColiNode {
    u32 flags;
    ColiNodeCfg *cfg;
    ColiNodeInfo *unk_8;
    s32 count;
    struct ColiNode *entries;
    f32 fx, fy, fz;
    f32 rxv, ryv, rzv;
    f32 sxv, syv, szv;
    u8 pad_38[4];
    f32 unk_3C;
    f32 unk_40;
    u8 pad_44[8];
    s32 unk_4C;
} ColiNode;

/* An entry of the course's segment table (ColiHeader.models): the segment's planes and its tree. */
typedef struct ColiModelRef {
    s32 count;
    ColiSegment *base;
    ColiNode *unk_8;
} ColiModelRef;

/* The collision model of a placed object (0x24 bytes on PowerPC). */
typedef struct ColiCollModel {
    u32 flags;
    Vec3 center;
    f32 radius;
    s32 n58;
    s32 n70;
    ColiPoly3 *polys58;
    ColiPoly4 *polys70;
} ColiCollModel;

/* A name/model frame of a placed object's model entry (0x10 bytes on PowerPC). `object` is the
 * loaded model (a pointer to its GCMF header, host memory) that fn_1_1384C (stcoli.c) finds by `name`
 * in the stage's model lists after the course is loaded. The entry is the same record as a ColiGroup
 * (and the frame the same as a ColiElem): retail stores it once; the host build keeps a twin per
 * group and fn_1_1384C copies `unk_8` and the flags into it. */
typedef struct ColiModelFrame {
    u32 flags;
    char *name;
    void *object;
    f32 unk_C;
} ColiModelFrame;

/* What ColiSub54.unk_8 points to (0x10 bytes on PowerPC). */
typedef struct ColiModelEntry {
    u32 flags;
    s32 count;
    ColiModelFrame *frames;
    ColiCollModel *model;
} ColiModelEntry;

/* One animation track of a ColiSub54Anim (0x18 bytes on PowerPC): the key count, the key table
 * (ColiKey records, converted to native order by stcoli.c) and 0x10 bytes that are the per-player-slot
 * key cursors of the NEXT track (pad_1C holds those of track 0): fn_1_9AF80 (background.c) hands
 * them to fn_1_9E170, which only uses a cursor as the search start of an ordered key list, clamped
 * to the list (so a zero start gives the same value as any other). Tracks 0..2 are the scale, 3..5
 * the rotation (cloth.c's fn_1_1030D4 also plays them for the lights), 6..8 the position, 9 the
 * visibility and 10 the alpha. */
typedef struct ColiSub54Track {
    s32 count;
    ColiKey *keys;
    u8 pad_8[0x10];
} ColiSub54Track;

/* What ColiSub54.unk_30 points to (0x124 bytes on disc): the time range of the animation, then
 * eleven tracks from 0x2C. The last track ends the block after its key table pointer, so only its
 * `count` and `keys` exist. */
typedef struct ColiSub54Anim {
    f32 start;
    f32 end;
    s32 frame[4];             /* a frame per player slot (fn_1_9AF80 steps them) */
    u32 mask;                 /* the area mask fn_1_1FB80 tests the player's position against */
    u8 pad_1C[0x10];
    ColiSub54Track tracks[11];
} ColiSub54Anim;

/* The placement a ColiSub54 points to (0x30 bytes on PowerPC): four relocated pointers, then the
 * object's position, rotation and scale. */
typedef struct ColiSub54Ptrs {
    void *unk_0;
    void *unk_4;
    void *unk_8;
    void *unk_C;
    Vec3 pos;
    s16 rx, ry, rz;
    u16 pad_22;
    Vec3 scale;
} ColiSub54Ptrs;

typedef ColiSub54Ptrs ColiXform;

typedef struct ColiSub54C {
    u32 unk_0;
    void *unk_4;
    u32 unk_8;
    void *unk_C;
} ColiSub54C;

/* A placed object (0x40 bytes on PowerPC); ColiHeader.sub54 is an array of them. */
typedef struct ColiSub54 {
    u32 flags;
    u32 unk_4;                /* draw mask: fn_1_9BBE4 tests it against the stage's mask */
    ColiModelEntry *unk_8;
    Vec3 pos;
    s16 rx, ry, rz;
    u16 mask;
    Vec3 scale;
    u8 pad_2C[4];
    ColiSub54Anim *unk_30;
    ColiSub54Ptrs *unk_34;
    ColiSub54C *unk_38;
    f32 *unk_3C;
} ColiSub54;

typedef struct ColiRec24 {
    void *unk_0;
    u8 pad_4[0x20];
} ColiRec24;

typedef struct ColiElem {
    u32 unk_0;
    u8 *unk_4;
    struct Fn1_1384C_Found *unk_8;
    u32 unk_C;
} ColiElem;

typedef struct ColiGroupC {
    u8 pad_0[0x1C];
    void *unk_1C;
    void *unk_20;
} ColiGroupC;

typedef struct ColiGroup {
    u32 unk_0;
    s32 count;
    ColiElem *elems;
    ColiGroupC *unk_C;
} ColiGroup;

typedef struct ColiRec70 {
    void *unk_0;
    u8 pad_4[0x20];
    void *unk_24;
    u8 pad_28[4];
    void *unk_2C;
    u8 pad_30[4];
    void *unk_34;
    u8 pad_38[4];
    void *unk_3C;
    u8 pad_40[4];
    void *unk_44;
    u8 pad_48[4];
    void *unk_4C;
    u8 pad_50[4];
    void *unk_54;
    u8 pad_58[4];
    void *unk_5C;
    u8 pad_60[0x10];
} ColiRec70;

typedef struct ColiRecA0 {
    u8 pad_0[0xC];
    void *unk_C;
    u8 pad_10[4];
    void *unk_14;
    u8 pad_18[4];
    void *unk_1C;
    u8 pad_20[0x80];
} ColiRecA0;

/* A story-mode object trigger (0x38 bytes on PowerPC; ColiHeader.rec38): phys.c's fn_1_E2DCC reads the
 * selector nibble in unk_3, the vectors and the animation; stcoli.c fills every field in native order. */
typedef struct ColiRec38 {
    u8 pad_0[2];
    u8 unk_2;
    u8 unk_3;
    Vec3 unk_4;
    ColiAnim *anim;
    Vec3 unk_14;
    Vec3 unk_20;
    Vec3 unk_2C;
} ColiRec38;

/* A point emitter of the course (0x24 bytes; ColiHeader.unk_A8, count unk_A4): a segment from `from`
 * to `to`, two halfword parameters (fn_1_FE7D8 scales a particle's speed by unk_E >> 7 and its size
 * by unk_C >> 7; mdlload.c passes unk_E to fn_1_D6748) and flags (bit 0: spark, bit 1: light).
 * +0x10 is a third halfword (phys.c's fn_1_E2DCC scales it into the object's z angle); +0x12 is unused. */
typedef struct ColiEmitter {
    Vec3 from;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    u8 pad_12[2];
    Vec3 to;
    u32 flags;
} ColiEmitter;

/* A trigger volume (0x24 bytes): a box of half-size 5 * size around pos, rotated by rx/ry/rz. */
typedef struct ColiTriggerVolume {
    Vec3 pos;
    s16 rx, ry, rz;
    u8 pad_12[2];
    f32 size_x;
    f32 size_y;
    f32 size_z;
    u32 flags;
} ColiTriggerVolume;

/* A gate (0x24 bytes): a rectangle or ellipse of 10 * width by 10 * height in the plane z = 0. */
typedef struct ColiGate {
    Vec3 pos;
    s16 rx, ry, rz;
    u8 pad_12[2];
    f32 width;
    f32 height;
    u8 pad_1C[4];
    u32 round;
} ColiGate;

typedef struct ColiHeader {
    f32 unk_0;
    f32 unk_4;
    s32 modelCount;
    ColiModelRef *models;
    u8 pad_10[4];
    ColiLineEntry *unk_14;
    s32 objectCount;
    ColiObject *objects;
    void *unk_20;
    void *unk_24;
    u8 pad_28[4];
    void *unk_2C;
    u8 pad_30[0xC];
    void *unk_3C;
    u8 pad_40[4];
    void *unk_44;
    s32 sub54Count;
    s32 unk_4C;
    s32 unk_50;
    ColiSub54 *sub54;
    u8 pad_58[4];
    s32 rec24Count;
    ColiRec24 *rec24;
    s32 groupCount;
    ColiGroup *groups;
    s32 wordCount;
    void **words;
    s32 rec70Count;
    ColiRec70 *rec70;
    u8 pad_7C;
    u8 unk_7D;
    u8 pad_7E[2];
    ColiAnim *unk_80;
    void *unk_84;
    s32 recA0Count;
    ColiRecA0 *recA0;
    f32 *unk_90;
    u32 unk_94;
    ColiTriggerVolume *unk_98;
    u32 unk_9C;
    ColiTriggerVolume *unk_A0;
    u32 unk_A4;
    ColiEmitter *unk_A8;
    u32 unk_AC;
    ColiGate *unk_B0;
    s32 rec38Count;
    ColiRec38 *rec38;
    s16 **grid;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    f32 unk_CC;
    s32 gridColumns;
    s32 gridRows;
} ColiHeader;

typedef struct ColiRuntime {
    u32 flags;
    u8 pad_4[4];
    f32 x, y, z;
    f32 dx, dy, dz;
    s16 rx, ry, rz;
    s16 rx2, ry2, rz2;
    u8 mtx_2C[0x30];
    u8 mtx_5C[0x30];
    u8 pad_8C[0xC];
    f32 unk_98;
    u32 unk_9C;
} ColiRuntime;

/* The keyframe cursors of the animated nodes a probe has walked (car->unk_498, 0x194 bytes on
 * PowerPC): the node each of the ten slots belongs to, and the nine track cursors of each. */
typedef struct ColiMotionStack {
    u32 count;
    uptr entries[10];
    s32 cursors[10][9];
} ColiMotionStack;

CHECK_SIZE_FIXED(ColiKey, 0x14);
CHECK_SIZE_FIXED(ColiPoly3, 0x58);
CHECK_SIZE_FIXED(ColiPoly4, 0x70);
CHECK_SIZE_FIXED(ColiSegment, 0x50);
CHECK_SIZE_FIXED(ColiTriggerVolume, 0x24);
CHECK_SIZE_FIXED(ColiGate, 0x24);
CHECK_SIZE_FIXED(ColiEmitter, 0x24);
CHECK_SIZE_FIXED(ColiNodeInfo, 0x34);
CHECK_SIZE_FIXED(ColiRuntime, 0xA0);
CHECK_SIZE(ColiAnim, 0x30);
CHECK_SIZE(ColiNodeCfg, 0x48);
CHECK_SIZE(ColiMotionStack, 0x194);
CHECK_SIZE(ColiNode, 0x50);
CHECK_SIZE(ColiModelRef, 0xC);
CHECK_SIZE(ColiSub54Ptrs, 0x30);
CHECK_SIZE(ColiCollModel, 0x24);
CHECK_SIZE(ColiModelFrame, 0x10);
CHECK_SIZE(ColiModelEntry, 0x10);
CHECK_OFFSET(ColiModelEntry, model, 0xC);
CHECK_OFFSET(ColiCollModel, polys70, 0x20);
CHECK_SIZE(ColiSub54, 0x40);
CHECK_SIZE(ColiSub54Track, 0x18);
CHECK_OFFSET(ColiSub54Anim, tracks, 0x2C);
CHECK_SIZE(ColiObject, 0x4B0);
CHECK_SIZE(ColiEffectPlace, 0x24);
CHECK_SIZE(ColiRec38, 0x38);
CHECK_OFFSET(ColiRec38, unk_14, 0x14);
CHECK_OFFSET(ColiObject, animFlags, 0x12);
CHECK_OFFSET(ColiObject, count_D8, 0xD4);
CHECK_OFFSET(ColiObject, count_E0, 0xDC);
CHECK_SIZE(ColiHeader, 0xD8);
CHECK_OFFSET(ColiNode, entries, 0x10);
CHECK_OFFSET(ColiNode, rxv, 0x20);
CHECK_OFFSET(ColiNode, szv, 0x34);
CHECK_OFFSET(ColiNode, unk_3C, 0x3C);
CHECK_OFFSET(ColiNode, unk_4C, 0x4C);
CHECK_OFFSET(ColiSub54Ptrs, pos, 0x10);
CHECK_OFFSET(ColiSub54Ptrs, scale, 0x24);
CHECK_OFFSET(ColiSub54, unk_30, 0x30);
CHECK_OFFSET(ColiSub54, unk_3C, 0x3C);
CHECK_OFFSET(ColiObject, polys58, 0x24);
CHECK_OFFSET(ColiObject, x0, 0x60);
CHECK_OFFSET(ColiObject, polys70, 0x78);
CHECK_OFFSET(ColiObject, lists70, 0x7C);
CHECK_OFFSET(ColiHeader, sub54, 0x54);
CHECK_OFFSET(ColiHeader, unk_90, 0x90);
CHECK_OFFSET(ColiHeader, unk_B0, 0xB0);
CHECK_OFFSET(ColiHeader, grid, 0xBC);
CHECK_OFFSET(ColiHeader, gridRows, 0xD4);

/* The loaded course as the host record. Readers that still see the generated
 * Obj_1_bss_3BE0_Target declaration of lbl_1_bss_3BE0 go through this view. */
#ifndef COLI_HDR
#define COLI_HDR ((ColiHeader *)lbl_1_bss_3BE0)
#endif

#endif
