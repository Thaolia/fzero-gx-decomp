#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/motasglist.h"
#include "game/vec3.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"
#include "rel/main_rel/skl_bones.h"

struct fn_1_4322C_Arg0 {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
};

struct Fn143264Object {
    u16 flags;
    u16 start;
    u16 end;
    u16 restart;
    f32 speed;
    f32 position;
    f32 unk10;
    u16 count;
};

struct fn_1_4270C_Arg1 {
    u8 pad_0[0x2];
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
};

struct fn_1_442D8_Arg0;

/* begin game/main_rel/motasglist_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_MOTASGLIST_TYPES_H
#define GAME_MAIN_REL_MOTASGLIST_TYPES_H

// Types (and the externs that name them) of motasglist.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


/* begin game/main_rel/shared_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H

// Types that two or more main_rel TU type headers defined identically; one definition here so
// the TU headers can be included together. Hand-owned (librarian).


typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings; /* an offset from the table: fn_1_41488 reads it so on LP64 */
#endif
} Sig_fn_1_41488_Fn41488Data;

typedef struct Sig_fn_80015EE8_Fn80015EE8Out {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
} Sig_fn_80015EE8_Fn80015EE8Out;

struct Sig_fn_80077B14_fn_80077B14_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x18];
    u32 unk_20;
};

struct Sig_fn_80077B64_fn_80077B64_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
};

struct FzgxCopy_88 { u32 words[22]; };

#endif  // GAME_MAIN_REL_SHARED_TYPES_H

/* end game/main_rel/shared_types.h */

typedef struct Sig_fn_1_41328_RelocData {
    u32 count;
    u32 values[1];
} Sig_fn_1_41328_RelocData;

typedef struct Fn1433A4Object {
    u16 value0;
    u16 value1;
    u16 value2;
    u16 value3;
    f32 value4;
    f32 value5;
    f32 value6;
} Fn1433A4Object;

struct fn_1_41850_lbl_801A6410_fn_1_433E0 {
    u32 unk_0;
};

extern int fn_1_41488(Sig_fn_1_41488_Fn41488Data *, const char *);
extern void fn_1_4270C(void *arg0, struct fn_1_4270C_Arg1 *arg1, u32 arg2);
extern void fn_1_433A4(Fn1433A4Object *dst, Fn1433A4Object *src);
extern void fn_1_438AC(MotaSkel *object, MotaBone *entry, s32 arg2);
extern void fn_1_433E0(void *object);
extern void fn_1_4300C(void *arg);
extern void fn_1_43E08(MotaSkel *object, MotaBone *entry, u16 frameA, u16 frameB, f32 value);
extern void fn_8006E8DC(MotaQuat *);
extern void fn_8006EB4C(MotaQuat *, MotaQuat *, MotaQuat *, f32);

#endif  // GAME_MAIN_REL_MOTASGLIST_TYPES_H

/* end game/main_rel/motasglist_types.h */

extern void fn_1_41328(void *arg0);
extern void fn_1_4322C(struct fn_1_4322C_Arg0 *arg0);
extern void fn_1_43264(struct Fn143264Object *arg0, f32 arg1);
extern s32 fn_1_442D8(struct fn_1_442D8_Arg0 *arg0, MotaBone *arg1, u32 arg2, f32 arg3, s32 arg4);
extern void fn_1_44A74(MotaSkel *object, MotaBone *entry);
extern void fn_8006E250(void *src, void *dst);
extern s32 fn_1_431B8(void *base_, void *object_);
extern void mathutil_mtxA_from_quat(void *q);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D784(void *);
extern u32 strlen(const char *);
extern void lbl_8006D758(void);
extern void lbl_8006D7B0(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006D5A4(void *a, void *b, void *out, f32 t);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern f32 *lbl_801A6D00;
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006D668(void *vector);
extern void lbl_8006DBAC(void *value);
extern void fn_1_449A8(void *vector);
extern void lbl_8006DB74(void *value);
extern u32 lbl_1_bss_384CC;
extern void fn_8006E5FC(void *);
extern const f32 lbl_1_rodata_F50;
extern const f32 lbl_1_rodata_F54;
extern const f32 lbl_1_rodata_F68;
extern const f32 lbl_1_rodata_F6C;
extern const f32 lbl_1_rodata_F70, lbl_1_rodata_F74, lbl_1_rodata_F78, lbl_1_rodata_F7C, lbl_1_rodata_F80;

/* fzgx:begin fn_1_4247C */
typedef MotaVec Vec4247C;
#define BONE_4247C(object, offset) ((MotaBone *)((u8 *)(object)->entries + (offset)))

/* a quaternion of the skeleton file is 4 big-endian floats; the host reads it from a native copy */
#if FZGX_RETAIL_LAYOUT
#define MOTA_FILE_QUAT(q) ((void)0)
#else
#define MOTA_FILE_QUAT(q)                      \
    (host_quat.x = FZGX_BE_F32_LOAD((q)),      \
     host_quat.y = FZGX_BE_F32_LOAD((q) + 4),  \
     host_quat.z = FZGX_BE_F32_LOAD((q) + 8),  \
     host_quat.w = FZGX_BE_F32_LOAD((q) + 12), \
     (q) = (u8 *)&host_quat)
#endif

#if !FZGX_RETAIL_LAYOUT
/* Host guard: the bone count of the file is its own word, so a damaged or truncated skeleton must not make
 * the parse run past the block the loader filled (fzgx_noted_block_size, 0 = unknown, no guard). A bone is
 * 0x30 bytes and a NUL-terminated name; it fits when all of it lies inside the block. */

static int skl_bone_fits(const u8 *data, const u8 *p, size_t size) {
    size_t used = (size_t)(p - data);
    size_t length = 0;

    if (used > size || size - used < 0x31) {
        return 0;
    }
    while (size - used - 0x30 > length && p[0x30 + length] != 0) {
        length++;
    }
    return size - used - 0x30 > length;
}
#endif

#pragma opt_propagation off
static inline void fn_1_4247C_set(Vec4247C *v) {
    v->x = lbl_1_rodata_F50;
    v->y = lbl_1_rodata_F50;
    v->z = lbl_1_rodata_F50;
}

void fn_1_4247C(MotaSkel *object, u8 *entries, u8 *data) {
    f32 vy;
    f32 vz;
    Vec4247C *v;
    u32 offset;
    u8 *p;
    u32 i;
    u32 length;
    u32 adv;
    u32 next;
    u8 *quat;
#if !FZGX_RETAIL_LAYOUT
    MotaQuat host_quat;
    size_t block = fzgx_noted_block_size(data);
#endif

    object->value4 = lbl_1_rodata_F50;
    object->count = SKL_BONE_COUNT(data);
    object->entries = (MotaBone *)entries;
    object->scale.x = lbl_1_rodata_F50;
    object->scale.y = lbl_1_rodata_F50;
    object->scale.z = lbl_1_rodata_F50;
    object->motion = 0;
    object->flags = 0x100;
    object->frame = lbl_1_rodata_F54;
    object->duration = lbl_1_rodata_F54;
    object->offset.x = lbl_1_rodata_F54;
    object->offset.y = lbl_1_rodata_F54;
    object->offset.z = lbl_1_rodata_F54;
    object->prev.x = lbl_1_rodata_F54;
    object->prev.y = lbl_1_rodata_F54;
    object->prev.z = lbl_1_rodata_F54;
    fn_1_4322C((struct fn_1_4322C_Arg0 *)&object->anim);
    fn_1_4322C((struct fn_1_4322C_Arg0 *)&object->prevAnim);

    p = data + 4;
    i = 0;
    offset = 0;
    while (i < object->count) {
#if !FZGX_RETAIL_LAYOUT
        if (block != 0 && !skl_bone_fits(data, p, block)) {
            object->count = i;
            break;
        }
#endif
        BONE_4247C(object, offset)->parent = FZGX_BE16_LOAD(p);
        BONE_4247C(object, offset)->flags = FZGX_BE16_LOAD(p + 2);
        p += 4;
        quat = p;
        p += 0x10;
        MOTA_FILE_QUAT(quat);
        mathutil_mtxA_from_quat(quat);
        lbl_8006DB74(BONE_4247C(object, offset)->rot28);
        quat = p;
        MOTA_FILE_QUAT(quat);
        mathutil_mtxA_from_quat(quat);
        lbl_8006DB74(BONE_4247C(object, offset)->rot58);
        BONE_4247C(object, offset)->pos.x = FZGX_BE_F32_LOAD(p + 0x10);
        BONE_4247C(object, offset)->pos.y = FZGX_BE_F32_LOAD(p + 0x14);
        BONE_4247C(object, offset)->pos.z = FZGX_BE_F32_LOAD(p + 0x18);
        p += 0x1c;
        v = &BONE_4247C(object, offset)->pos;
        {
            f32 square = v->x * v->x;
            vy = v->y;
            square = FZGX_FMADDS(vy, vy, square);
            vz = v->z;
            square = FZGX_FMADDS(vz, vz, square);
            BONE_4247C(object, offset)->length = lbl_8006D0B4(square);
        }
        BONE_4247C(object, offset)->pos18 = BONE_4247C(object, offset)->pos;
        BONE_4247C(object, offset)->value24 = lbl_1_rodata_F50;
        BONE_4247C(object, offset)->name = p;
        BONE_4247C(object, offset)->mirror = 0;
        fn_1_4247C_set(&BONE_4247C(object, offset)->scale);
        lbl_8006D784(BONE_4247C(object, offset)->mtx);
        length = strlen((char *)p);
        adv = length + (3 - (length & 3));
        next = adv + 1;
        p += next;
        offset += sizeof(MotaBone);
        i++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_4247C */

/* fzgx:begin fn_1_426AC */
void fn_1_426AC(MotaSkel *object, void *value) {
    u32 offset;
    s32 i;

    object->mirror = value;
    i = 0;
    offset = 0;
    for (; i < object->count; i++) {
        ((MotaBone *)((u8 *)object->entries + offset))->mirror = value;
        offset += sizeof(MotaBone);
        value = (u8 *)value + 8;
    }
}
/* fzgx:end fn_1_426AC */

/* fzgx:begin fn_1_426E4 */
void fn_1_426E4(MotaSkel *object, void *value) {
    object->motion = value;
    fn_1_41328(value);
}
/* fzgx:end fn_1_426E4 */

/* fzgx:begin fn_1_4270C */
#ifdef __MWERKS__
typedef struct Sig_fn_1_431B8_Fn1431B8Object {
    u8 pad0[4];
    u16 flags;
    u16 index;
    u8 pad8[0xD8];
    u16 value0;
    u16 value1;
    u16 value2;
} Sig_fn_1_431B8_Fn1431B8Object;
typedef struct Fn14270CEntry {
    u8 pad0[0xD4];
    u16 counts0[6];
    u16 counts1[6];
    u16 counts2[6];
    u16 cursors0[6];
    u16 cursors1[6];
    u16 cursors2[6];
    u32 pointers0[6];
    u32 pointers1[6];
    u32 pointers2[6];
    u8 pad164[0x28];
} Fn14270CEntry;
#endif
void fn_1_4270C(void *arg0, struct fn_1_4270C_Arg1 *arg1, u32 arg2) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    u32 v26_2;
    u32 v2;
    s32 v4;
    uptr v5;
    s32 v6;
    u16 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    u32 v11;
    u32 v12;
    u16 v13;
    u32 v15;
    s32 v16;
    s32 v17;
    u32 v18;
    u32 v19;
    u16 v20;
    u32 v22;
    s32 v23;
    s32 v24;
    u32 v26;
    u16 v27;
    uptr v32;
    uptr v33;
    v5 = *(u32 *)((((*(uptr *)((u8 *)arg0 + 36)) + (8)) + (((arg2 & 0xFFFF) << 2))));
    *(f32 *)((u8 *)arg0 + 40) = lbl_1_rodata_F54;
    *(f32 *)((u8 *)arg0 + 44) = lbl_1_rodata_F54;
    *(u16 *)((u8 *)arg0 + 2) &= 778;
    *(f32 *)((u8 *)arg0 + 48) = lbl_1_rodata_F54;
    *(f32 *)((u8 *)arg0 + 52) = lbl_1_rodata_F54;
    *(f32 *)((u8 *)arg0 + 56) = lbl_1_rodata_F54;
    if (((0) != arg1)) {
        if (*(u16 *)((u8 *)arg0 + 68) >= arg1->unk_4) {
            *(u16 *)((u8 *)arg0 + 68) = arg1->unk_4;
        } else {
            *(u16 *)((u8 *)arg0 + 68) = *(u16 *)((u8 *)v5);
        }
        *(u16 *)((u8 *)arg0 + 66) = arg1->unk_2;
        *(u16 *)((u8 *)arg0 + 70) = arg1->unk_6;
        *(u16 *)((u8 *)arg0 + 84) = 0;
    } else {
        *(u16 *)((u8 *)arg0 + 68) = *(u16 *)((u8 *)v5);
        *(u16 *)((u8 *)arg0 + 66) = 0;
        *(u16 *)((u8 *)arg0 + 70) = 0;
        *(u16 *)((u8 *)arg0 + 84) = 0;
    }
    *(u16 *)((u8 *)arg0 + 64) = 0;
    *(f32 *)((u8 *)arg0 + 80) = (f32)(u32)*(u16 *)((u8 *)v5);
    *(f32 *)((u8 *)arg0 + 76) = (f32)(u32)*(u16 *)((u8 *)arg0 + 66);
    v2 = *(u16 *)(v5 + 2);
    if (*(u16 *)arg0 < v2) {
        v2 = *(u16 *)arg0;
    }
    v6 = 0;
    v4 = 0;
    v5 += 4;
    while (v6 < v2) {
        v7 = *(u16 *)(v5);
        v9 = 0;
        v10 = 0;
        v11 = v7;
        v5 += 4;
        {
    u32 fzgx_loop_v8_2766;
for (fzgx_loop_v8_2766 = 3; ((0) != fzgx_loop_v8_2766); fzgx_loop_v8_2766--) {
            if (((1) & v11)) {
                v12 = v5;
                v12 = v12 + 4;
                v13 = *(u16 *)(v5);
                v5 += 2;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts0[v9] = v13;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers0[v10] = v12;
                v5 += ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts0[v9] << 4;
                v5 += 2;
            } else {
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts0[v9] = 0;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers0[v10] = 0;
            }
            v11 = ((0x7FFF) & ((v11 >> 1)));
            v10++;
            ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].cursors0[v9] = 0;
            v9++;
        }
    v8 = fzgx_loop_v8_2766;
}
        v16 = 0;
        v17 = 0;
        v18 = v11;
        {
    u32 fzgx_loop_v15_3672;
for (fzgx_loop_v15_3672 = 3; ((0) != fzgx_loop_v15_3672); fzgx_loop_v15_3672--) {
            if (((1) & v18)) {
                v19 = v5 + 4;
                v20 = *(u16 *)(v5);
                v5 += 2;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts1[v17] = v20;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers1[v16] = v19;
                v5 += ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts1[v17] << 4;
                v5 += 2;
            } else {
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts1[v17] = 0;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers1[v16] = 0;
            }
            v18 = ((0x7FFF) & ((v18 >> 1)));
            v16++;
            ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].cursors1[v17] = 0;
            v17++;
        }
    v15 = fzgx_loop_v15_3672;
}
        v23 = 0;
        v24 = 0;
        {
    u32 fzgx_loop_v22_4540;
for (fzgx_loop_v22_4540 = 3; fzgx_loop_v22_4540 != 0; fzgx_loop_v22_4540--) {
            if (v18 & 1) {
                v26 = v5 + 4;
                v27 = *(u16 *)(v5);
                v5 += 2;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts2[v24] = v27;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers2[v23] = v26;
                v5 += ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts2[v24] << 4;
                v5 += 2;
            } else {
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].counts2[v24] = 0;
                ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].pointers2[v23] = 0;
            }
            v18 = (v18 >> 1) & 0x7FFF;
            v23++;
            ((Fn14270CEntry *)*(uptr *)((u8 *)arg0 + 8))[v6].cursors2[v24] = 0;
            v24++;
        }
    v22 = fzgx_loop_v22_4540;
}
        v4 += 396;
        v6++;
    }
    v6 = 0;
    while ((u32)v6 < *(u16 *)arg0) {
        v26_2 = *(u32 *)((u8 *)arg0 + 8);
        v32 = v26_2;
        v33 = v32 + v6 * 396;
        if ((*(u16 *)((u8 *)v33 + 4) & 1) && *(u16 *)(v33 + 236) == 0 && *(u16 *)(v33 + 238) == 0 && *(u16 *)(v33 + 240) == 0 && fn_1_431B8((Sig_fn_1_431B8_Fn1431B8Object *)v32, (Sig_fn_1_431B8_Fn1431B8Object *)v33)) {
            *(u16 *)((u8 *)v33 + 4) |= 256;
        }
        v6++;
    }
#else
    MotaSkel *skel = (MotaSkel *)arg0;
    MotaBone *v26_2;
    u32 v2;
    s32 v4;
    u8 *v5;
    s32 v6;
    u16 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    u32 v11;
    u8 *v12;
    u16 v13;
    u32 v15;
    s32 v16;
    s32 v17;
    u32 v18;
    u8 *v19;
    u16 v20;
    u32 v22;
    s32 v23;
    s32 v24;
    u8 *v26;
    u16 v27;
    MotaBone *v32;
    MotaBone *v33;
    /* the table at +8 holds offsets from the start of the motion file (fn_1_41328 keeps them as such) */
    v5 = (u8 *)skel->motion + *(u32 *)((u8 *)skel->motion + 8 + ((arg2 & 0xFFFF) << 2));
    skel->frame = lbl_1_rodata_F54;
    skel->duration = lbl_1_rodata_F54;
    skel->flags &= 778;
    skel->prev.x = lbl_1_rodata_F54;
    skel->prev.y = lbl_1_rodata_F54;
    skel->prev.z = lbl_1_rodata_F54;
    if (((0) != arg1)) {
        if (skel->anim.end >= arg1->unk_4) {
            skel->anim.end = arg1->unk_4;
        } else {
            skel->anim.end = *(u16 *)v5;
        }
        skel->anim.start = arg1->unk_2;
        skel->anim.restart = arg1->unk_6;
        skel->anim.count = 0;
    } else {
        skel->anim.end = *(u16 *)v5;
        skel->anim.start = 0;
        skel->anim.restart = 0;
        skel->anim.count = 0;
    }
    skel->anim.flags = 0;
    skel->anim.unk_10 = (f32)(u32)*(u16 *)v5;
    skel->anim.position = (f32)(u32)skel->anim.start;
    v2 = *(u16 *)(v5 + 2);
    if (skel->count < v2) {
        v2 = skel->count;
    }
    v6 = 0;
    v4 = 0;
    v5 += 4;
    while (v6 < v2) {
        v7 = *(u16 *)(v5);
        v9 = 0;
        v10 = 0;
        v11 = v7;
        v5 += 4;
        {
    u32 fzgx_loop_v8_2766;
for (fzgx_loop_v8_2766 = 3; ((0) != fzgx_loop_v8_2766); fzgx_loop_v8_2766--) {
            if (((1) & v11)) {
                v12 = v5;
                v12 = v12 + 4;
                v13 = *(u16 *)(v5);
                v5 += 2;
                skel->entries[v6].counts[0][v9] = v13;
                skel->entries[v6].keys[0][v10] = v12;
                v5 += skel->entries[v6].counts[0][v9] << 4;
                v5 += 2;
            } else {
                skel->entries[v6].counts[0][v9] = 0;
                skel->entries[v6].keys[0][v10] = 0;
            }
            v11 = ((0x7FFF) & ((v11 >> 1)));
            v10++;
            skel->entries[v6].cursors[0][v9] = 0;
            v9++;
        }
    v8 = fzgx_loop_v8_2766;
}
        v16 = 0;
        v17 = 0;
        v18 = v11;
        {
    u32 fzgx_loop_v15_3672;
for (fzgx_loop_v15_3672 = 3; ((0) != fzgx_loop_v15_3672); fzgx_loop_v15_3672--) {
            if (((1) & v18)) {
                v19 = v5 + 4;
                v20 = *(u16 *)(v5);
                v5 += 2;
                skel->entries[v6].counts[1][v17] = v20;
                skel->entries[v6].keys[1][v16] = v19;
                v5 += skel->entries[v6].counts[1][v17] << 4;
                v5 += 2;
            } else {
                skel->entries[v6].counts[1][v17] = 0;
                skel->entries[v6].keys[1][v16] = 0;
            }
            v18 = ((0x7FFF) & ((v18 >> 1)));
            v16++;
            skel->entries[v6].cursors[1][v17] = 0;
            v17++;
        }
    v15 = fzgx_loop_v15_3672;
}
        v23 = 0;
        v24 = 0;
        {
    u32 fzgx_loop_v22_4540;
for (fzgx_loop_v22_4540 = 3; fzgx_loop_v22_4540 != 0; fzgx_loop_v22_4540--) {
            if (v18 & 1) {
                v26 = v5 + 4;
                v27 = *(u16 *)(v5);
                v5 += 2;
                skel->entries[v6].counts[2][v24] = v27;
                skel->entries[v6].keys[2][v23] = v26;
                v5 += skel->entries[v6].counts[2][v24] << 4;
                v5 += 2;
            } else {
                skel->entries[v6].counts[2][v24] = 0;
                skel->entries[v6].keys[2][v23] = 0;
            }
            v18 = (v18 >> 1) & 0x7FFF;
            v23++;
            skel->entries[v6].cursors[2][v24] = 0;
            v24++;
        }
    v22 = fzgx_loop_v22_4540;
}
        v4 += 396;
        v6++;
    }
    v6 = 0;
    while ((u32)v6 < skel->count) {
        v26_2 = skel->entries;
        v32 = v26_2;
        v33 = (MotaBone *)((u8 *)v32 + v6 * sizeof(MotaBone));
        if ((v33->flags & 1) && v33->counts[2][0] == 0 && v33->counts[2][1] == 0 && v33->counts[2][2] == 0 && fn_1_431B8(v32, v33)) {
            v33->flags |= 256;
        }
        v6++;
    }
#endif
}
/* fzgx:end fn_1_4270C */

/* fzgx:begin fn_1_42AD0 */
void fn_1_42AD0(MotaSkel *skel, void *data, u32 arg2, u16 blend, u32 flags) {
    f32 progress;
    f32 length;
    f32 start;
    f32 new_length;
    s32 i;
    MotaBone *bone;
    s32 keep;
    u16 mode;

    if (blend == 0 || (skel->flags & 0x100)) {
        fn_1_4270C(skel, (struct fn_1_4270C_Arg1 *)data, arg2);
        return;
    }
    start = skel->anim.start;
    length = skel->anim.end - start;
    progress = (skel->anim.position - start) / length;
    fn_1_433A4((Fn1433A4Object *)&skel->prevAnim, (Fn1433A4Object *)&skel->anim);
    keep = flags & 2;
    mode = flags;
    if (keep) {
        for (i = 0; i < skel->count; i++) {
            bone = &skel->entries[i];
            bone->counts[0][3] = bone->counts[0][0];
            bone->counts[1][3] = bone->counts[1][0];
            bone->counts[2][3] = bone->counts[2][0];
            bone->keys[0][3] = bone->keys[0][0];
            bone->keys[1][3] = bone->keys[1][0];
            bone->keys[2][3] = bone->keys[2][0];
            bone->cursors[0][3] = bone->cursors[0][0];
            bone->cursors[1][3] = bone->cursors[1][0];
            bone->cursors[2][3] = bone->cursors[2][0];
            bone->counts[0][4] = bone->counts[0][1];
            bone->counts[1][4] = bone->counts[1][1];
            bone->counts[2][4] = bone->counts[2][1];
            bone->keys[0][4] = bone->keys[0][1];
            bone->keys[1][4] = bone->keys[1][1];
            bone->keys[2][4] = bone->keys[2][1];
            bone->cursors[0][4] = bone->cursors[0][1];
            bone->cursors[1][4] = bone->cursors[1][1];
            bone->cursors[2][4] = bone->cursors[2][1];
            bone->counts[0][5] = bone->counts[0][2];
            bone->counts[1][5] = bone->counts[1][2];
            bone->counts[2][5] = bone->counts[2][2];
            bone->keys[0][5] = bone->keys[0][2];
            bone->keys[1][5] = bone->keys[1][2];
            bone->keys[2][5] = bone->keys[2][2];
            bone->cursors[0][5] = bone->cursors[0][2];
            bone->cursors[1][5] = bone->cursors[1][2];
            bone->cursors[2][5] = bone->cursors[2][2];
        }
    } else {
        for (i = 0; i < skel->count; i++) {
            bone = &skel->entries[i];
            lbl_8006DBAC(bone->mtx);
            fn_8006E5FC(&bone->quat);
            bone->prevScale = bone->scale;
            bone->prevOffset = bone->offsetC4;
        }
    }
    fn_1_4270C(skel, (struct fn_1_4270C_Arg1 *)data, arg2);
    new_length = (skel->anim.end - skel->anim.start);
    if (keep) {
        skel->flags |= 1;
        skel->prevAnim.speed *= length / new_length;
    }
    if (mode & 0x20) {
        skel->flags |= 0x400;
    }
    if (mode & 0x80) {
        skel->flags |= 0x800;
    }
    if (mode & 0x40) {
        skel->flags |= 0x200;
    }
    if (mode & 1) {
        f32 offset = FZGX_FMULS(new_length, progress);

        skel->anim.position = skel->anim.start + offset;
    }
    if (mode & 4) {
        skel->flags |= 0x20;
    }
    if (mode & 8) {
        skel->flags |= 0x40;
    }
    if (mode & 0x10) {
        skel->flags |= 0x80;
    }
    skel->duration = blend;
    skel->prev.x = skel->entries->mtx[0][3];
    skel->prev.y = skel->entries->mtx[1][3];
    skel->prev.z = skel->entries->mtx[2][3];
}
/* fzgx:end fn_1_42AD0 */

/* fzgx:begin fn_1_42E74 */
void fn_1_42E74(MotaSkel *object) {
    s32 i;
    MotaBone *entry;

    lbl_8006DAEC();
    if (object->flags & 1) {
        for (i = 0; i < object->count; i++) {
            fn_1_438AC(object, (MotaBone *)((u8 *)object->entries + i * (s32)sizeof(MotaBone)), 1);
        }

        for (i = 0; i < object->count; i++) {
            entry = (MotaBone *)((u8 *)object->entries + i * (s32)sizeof(MotaBone));
            lbl_8006DBAC(entry->mtx);
            fn_8006E5FC(&entry->quat);
            entry->prevScale = entry->scale;
            entry->prevOffset = entry->offsetC4;
        }
    }

    for (i = 0; i < object->count; i++) {
        fn_1_438AC(object, (MotaBone *)((u8 *)object->entries + i * (s32)sizeof(MotaBone)), 0);
    }
    object->offset.x = object->entries->mtx[0][3];
    object->offset.y = object->entries->mtx[1][3];
    object->offset.z = object->entries->mtx[2][3];
    fn_1_433E0(object);
    lbl_8006DB30();
    if (!(object->flags & 0x10)) {
        fn_1_4300C(object);
    }
    if (object->anim.flags & 2) {
        object->flags |= 4;
    } else {
        object->flags &= ~4;
    }
    object->flags &= ~0x100;
}
/* fzgx:end fn_1_42E74 */

/* fzgx:begin fn_1_4300C */
void fn_1_4300C(void *arg) {
    MotaSkel *object = (MotaSkel *)arg;
    fn_1_43264((struct Fn143264Object *)&object->anim, object->value4);
    if (object->flags & 1) {
        fn_1_43264((struct Fn143264Object *)&object->prevAnim, object->value4);
    }
}
/* fzgx:end fn_1_4300C */

/* fzgx:begin fn_1_43058 */
void fn_1_43058(MotaSkel *object, u16 arg2, u16 arg3, f32 value) {
    u32 offset;
    s32 i;

    lbl_8006DAEC();
    i = 0;
    offset = 0;
    for (; i < object->count; i++) {
        fn_1_43E08(object, (MotaBone *)((u8 *)object->entries + offset), arg2, arg3, value);
        offset += sizeof(MotaBone);
    }
    object->offset.x = object->entries->mtx[0][3];
    object->offset.y = object->entries->mtx[1][3];
    object->offset.z = object->entries->mtx[2][3];
    fn_1_433E0(object);
    lbl_8006DB30();
    object->flags &= ~0x100;
}
/* fzgx:end fn_1_43058 */

/* fzgx:begin fn_1_43120 */
void fn_1_43120(MotaSkel *object, u32 index, f32 *vector) {
    MotaBone *entry;
    f32 delta[3];

    entry = (MotaBone *)((u8 *)object->entries + (index & 0xffff) * sizeof(MotaBone));
    lbl_8006DAEC();
    delta[0] = vector[0] - entry->mtx[0][2];
    delta[1] = vector[1] - entry->mtx[1][2];
    delta[2] = vector[2] - entry->mtx[2][2];
    lbl_8006D668(delta);
    lbl_8006DBAC(entry->mtx);
    fn_1_449A8(delta);
    lbl_8006DB74(entry->mtx);
    lbl_8006DB30();
}
/* fzgx:end fn_1_43120 */

/* fzgx:begin fn_1_431B8 */
typedef enum Fn1431B8Index {
    FN1431B8_INVALID = -1
} Fn1431B8Index;

s32 fn_1_431B8(void *base_, void *object_) {
    MotaBone *base = (MotaBone *)base_;
    MotaBone *object = (MotaBone *)object_;
    MotaBone *entry;
    s32 count;

    entry = (MotaBone *)((u8 *)base + object->parent * sizeof(MotaBone));
    count = 0;
    while (!(entry->flags & 2)) {
        if (count == 2) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        if (entry->parent == FN1431B8_INVALID) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        count++;
        if (entry->counts[1][0] != 0 || entry->counts[1][1] != 0 || entry->counts[1][2] != 0) {
            return 1;
        }
        entry = (MotaBone *)((u8 *)base + entry->parent * sizeof(MotaBone));
    }
done:
    return 0;
}
/* fzgx:end fn_1_431B8 */

/* fzgx:begin fn_1_4322C */

void fn_1_4322C(struct fn_1_4322C_Arg0 *arg0) {
    const f32 *value;
    f32 v0;
    u16 zero;

    value = &lbl_1_rodata_F50;
    zero = 0;
    arg0->unk_0 = zero;
    v0 = *value;
    arg0->unk_8 = v0;
    arg0->unk_C = lbl_1_rodata_F54;
    arg0->unk_10 = lbl_1_rodata_F54;
    arg0->unk_2 = zero;
    arg0->unk_4 = zero;
    arg0->unk_6 = zero;
}
/* fzgx:end fn_1_4322C */

/* fzgx:begin fn_1_43264 */
void fn_1_43264(struct Fn143264Object *arg0, f32 arg1) {
    f32 restart;
    f32 start;
    f32 end;
    f32 step;
    if (arg0->flags & 2) return;
    step = arg1 * arg0->speed;
    start = arg0->start;
    end = arg0->end;
    arg0->flags &= ~4;
    if ((arg0->position += step) > end) {
        if (arg0->flags & 1) {
            arg0->position = end;
            arg0->flags |= 2;
        } else {
            restart = arg0->restart;
            arg0->start = restart;
            arg0->position -= end + step - restart;
            arg0->count++;
            arg0->flags |= 4;
        }
    } else if (arg0->position < start) {
        if (arg0->flags & 1) {
            arg0->position = start;
            arg0->flags |= 2;
        } else {
            arg0->position += end - step - start;
            arg0->start = arg0->restart;
            arg0->count++;
            arg0->flags |= 4;
        }
    }
}
/* fzgx:end fn_1_43264 */

/* fzgx:begin fn_1_433A4 */
void fn_1_433A4(Fn1433A4Object *dst, Fn1433A4Object *src) {
    dst->value0 = src->value0;
    dst->value5 = src->value5;
    dst->value6 = src->value6;
    dst->value4 = src->value4;
    dst->value1 = src->value1;
    dst->value3 = src->value3;
    dst->value2 = src->value2;
}
/* fzgx:end fn_1_433A4 */

/* fzgx:begin fn_1_433E0 */
#include "dolphin/hw_regs.h"


extern f32 lbl_8006D188(s32);
extern void lbl_8006DD7C(void);
extern void lbl_8006E15C(f32, f32, f32);

// Matrix A lives at the start of the locked-cache window.
#define MTXA ((f32 *)(LC_BASE + 0x0))

static inline void mtxA_clear_translation(void) {
    f32 *m = MTXA;
    m[3] = lbl_1_rodata_F54;
    m[7] = lbl_1_rodata_F54;
    m[11] = lbl_1_rodata_F54;
}

#pragma opt_propagation off
void fn_1_433E0(void *arg) {
    MotaSkel *object = (MotaSkel *)arg;
    f32 *mtxA;
    MotaBone *entry;
    MotaBone *entries;
    s32 i;
    MotaBone *parent;
    f32 t;
    MotaVec tmp;
    f32 mtx[3][4];
    MotaVec vec;
    MotaQuat q1;
    MotaQuat q0;
    f32 base;
    f32 z;
    f32 y;
    f32 x;

    if (object->frame < object->duration) {
        t = object->frame / object->duration;
        if (object->flags & 0xC00) {
            t = lbl_8006D188((lbl_1_rodata_F68 * (lbl_1_rodata_F6C * t)));
            if (object->flags & 0x800) {
                t = t * t;
            }
        }
        object->frame = object->frame + lbl_1_rodata_F50;
    } else {
        t = lbl_1_rodata_F50;
        object->frame = lbl_1_rodata_F54;
        object->duration = lbl_1_rodata_F54;
        object->flags &= ~1;
    }

    entries = object->entries;
    entry = entries;
    for (i = 0; i < object->count; i++) {
        parent = NULL;
        if (i == 0) {
            vec.x = object->offset.x * object->scale.x;
            vec.y = object->offset.y * object->scale.y;
            vec.z = object->offset.z * object->scale.z;
            if (!(object->flags & 0x20)) {
                base = object->prev.x;
                vec.x = base + FZGX_FMULS_CAST(t, (vec.x - base));
            }
            if (!(object->flags & 0x40)) {
                base = object->prev.y;
                vec.y = base + FZGX_FMULS_CAST(t, (vec.y - base));
            }
            if (!(object->flags & 0x80)) {
                base = object->prev.z;
                vec.z = base + FZGX_FMULS_CAST(t, (vec.z - base));
            }
        } else {
            if (entry->parent == 0xFFFF) {
                lbl_8006D758();
            } else {
                parent = (MotaBone *)((u8 *)entries + entry->parent * sizeof(MotaBone));
                lbl_8006DBAC(parent->mtx);
            }
            if (entry->flags & 0x11) {
                base = entry->length * object->scale.x;
                vec.y = lbl_1_rodata_F54;
                vec.x = base;
                vec.z = lbl_1_rodata_F54;
                if (object->flags & 8) {
                    vec.x = base * entry->value24;
                }
            } else {
                if (object->flags & 8) {
                    tmp = entry->pos18;
                } else {
                    tmp = entry->offsetC4;
                }
                vec = tmp;
                if (t < (lbl_1_rodata_F50) && (entry->flags & 0x40)) {
                    base = FZGX_FMULS(entry->prevOffset.x, (entry->prevScale.x / entry->scale.x));
                    vec.x = base + FZGX_FMULS_CAST(t, (vec.x - base));
                    base = FZGX_FMULS(entry->prevOffset.y, (entry->prevScale.y / entry->scale.y));
                    vec.y = base + FZGX_FMULS_CAST(t, (vec.y - base));
                    base = FZGX_FMULS(entry->prevOffset.z, (entry->prevScale.z / entry->scale.z));
                    vec.z = base + FZGX_FMULS_CAST(t, (vec.z - base));
                }
            }
            lbl_8006E1B0(&vec, &vec);
        }

        entry->scale.x = entry->scale.x * object->scale.x;
        entry->scale.y = entry->scale.y * object->scale.y;
        entry->scale.z = entry->scale.z * object->scale.z;

        if (t < lbl_1_rodata_F50) {
            if ((object->flags & 0x200) && parent != NULL && entry->parent != 0) {
                mathutil_mtxA_from_quat(&entry->quat);
                lbl_8006DB74(mtx);
                mathutil_mtxA_from_quat(&parent->quat);
                lbl_8006DD7C();
                lbl_8006DFC4(mtx);
                fn_8006E5FC( &q0);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DD7C();
                lbl_8006DFC4(entry->mtx);
                mtxA_clear_translation();
                fn_8006E5FC( &q1);
                fn_8006E8DC(&q1);
                fn_8006E8DC(&q0);
                fn_8006EB4C(&q1, &q0, &q1, t);
                fn_8006E8DC(&q1);
                mathutil_mtxA_from_quat(&q1);
                lbl_8006DB74(mtx);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DFC4(mtx);
            } else {
                lbl_8006DBAC(entry->mtx);
                fn_8006E5FC( &q1);
                fn_8006EB4C(&q1, &entry->quat, &q1, t);
                mathutil_mtxA_from_quat(&q1);
            }
        } else {
            lbl_8006DBAC(entry->mtx);
        }

        x = vec.x;
        y = vec.y;
        z = vec.z;
        mtxA = MTXA;
        mtxA[3] = x;
        mtxA[7] = y;
        mtxA[11] = z;
        lbl_8006E15C(entry->scale.x, entry->scale.y, entry->scale.z);
        lbl_8006DB74(entry->mtx);
        entry++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_433E0 */

/* fzgx:begin fn_1_438AC */
#include "mathutil_lc.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "dolphin/hw_regs.h"

/* begin game/main_rel/car_test_types.h (deltawave784/fzgx@7d73e43f (CC0)) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;


#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H


static inline void fn_1_438AC_set_translate(Fn183D28Vec3 *v) {
    f32 x = *(volatile f32 *)&v->x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
    f32 y = v->y;
    f32 z = v->z;
    mathutilData->mtxA[0][3] = x;
    mathutilData->mtxA[1][3] = y;
    mathutilData->mtxA[2][3] = z;
}

void fn_1_438AC(MotaSkel *arg0, MotaBone *arg1, s32 arg2) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    u32 v1;
    u16 v2;
    void *v3;
    MotaBone *v5 = arg1;
    u8 *v6;
    Fn183D28Vec3 scale;
    Fn183D28Vec3 rot;
    Fn183D28Vec3 loc_8;
    {
    f32 v0;
    if (arg2 != 0) {
        v0 = *(f32 *)((u8 *)arg0 + 100);
        v1 = 3;
    } else {
        v1 = 0;
        v0 = *(f32 *)((u8 *)arg0 + 76);
    }
    v2 = *(u16 *)((u8 *)arg1 + 6);
    if (v2 == 65535) {
        lbl_8006D758();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else if ((*(u16 *)((u8 *)arg1 + 4) & 4) != 0) {
        lbl_8006D7B0();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else {
        v3 = (u8 *)arg0->entries + v2 * 396;
        lbl_8006DBAC((u8 *)v3 + 136);
        scale = *(Fn183D28Vec3 *)((u8 *)v3 + 184);
    }
    if ((arg0->flags & 2) != 0) {
        v6 = *(u8 **)((u8 *)arg1 + 208);
        if ((v6[0] & 64) == 0) {
            v5 = (MotaBone *)((u8 *)arg0->entries + *(u16 *)(v6 + 4) * 396);
        }
    }
    if ((*(u16 *)((u8 *)arg1 + 4) & 1) != 0) {
        lbl_8006E1B0((Fn183D28Vec3 *)((u8 *)arg1 + 8), &loc_8);
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&loc_8, v5, (v1 + 12) & 0xFFFF, v0, arg2);
        if ((arg0->flags & 2) != 0) {
            if ((**(u8 **)((u8 *)arg1 + 208) & 1) != 0) loc_8.x = -loc_8.x;
            if ((**(u8 **)((u8 *)arg1 + 208) & 2) != 0) loc_8.y = -loc_8.y;
            if ((**(u8 **)((u8 *)arg1 + 208) & 4) != 0) loc_8.z = -loc_8.z;
        }
    } else {
        loc_8 = *(Fn183D28Vec3 *)((u8 *)arg1 + 8);
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&loc_8, v5, (v1 + 12) & 0xFFFF, v0, arg2);
        if ((arg0->flags & 2) != 0) {
            if ((**(u8 **)((u8 *)arg1 + 208) & 1) != 0) loc_8.x = -loc_8.x;
            if ((**(u8 **)((u8 *)arg1 + 208) & 2) != 0) loc_8.y = -loc_8.y;
            if ((**(u8 **)((u8 *)arg1 + 208) & 4) != 0) loc_8.z = -loc_8.z;
        }
        lbl_8006E1B0(&loc_8, &loc_8);
    }
    /* Capture the column before writing the locked-cache matrix. */
    fn_1_438AC_set_translate(&loc_8);
    psvec_set(&((struct { u8 pad[196]; Fn183D28Vec3 v; } *)arg1)->v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    rot.x = lbl_1_rodata_F54;
    rot.y = lbl_1_rodata_F54;
    rot.z = lbl_1_rodata_F54;
    lbl_8006DFC4((u8 *)arg1 + 40);
    if ((arg0->flags & 2) != 0) {
        mathutil_mtxA_rotate_z((lbl_1_rodata_F68 * ((s8)(*(u8 **)((u8 *)arg1 + 208))[3] * 45)));
        mathutil_mtxA_rotate_y((lbl_1_rodata_F68 * ((s8)(*(u8 **)((u8 *)arg1 + 208))[2] * 45)));
        mathutil_mtxA_rotate_x((lbl_1_rodata_F68 * ((s8)(*(u8 **)((u8 *)arg1 + 208))[1] * 45)));
    }
    if ((*(u16 *)((u8 *)arg1 + 4) & 1) != 0) {
        lbl_8006DB74((u8 *)arg1 + 136);
        fn_1_44A74(arg0, arg1);
    }
    if (fn_1_442D8((struct fn_1_442D8_Arg0 *)&rot, v5, (v1 + 6) & 0xFFFF, v0, arg2)) {
        if ((arg0->flags & 2) != 0) {
            if ((**(u8 **)((u8 *)arg1 + 208) & 8) != 0) rot.x = -rot.x;
            if ((**(u8 **)((u8 *)arg1 + 208) & 16) != 0) rot.y = -rot.y;
            if ((**(u8 **)((u8 *)arg1 + 208) & 32) != 0) rot.z = -rot.z;
        }
        mathutil_mtxA_rotate_z((lbl_1_rodata_F68 * rot.z));
        mathutil_mtxA_rotate_y((lbl_1_rodata_F68 * rot.y));
        mathutil_mtxA_rotate_x((lbl_1_rodata_F68 * rot.x));
    } else if ((*(u16 *)((u8 *)arg1 + 4) & 4) == 0) {
        lbl_8006DFC4((u8 *)arg1 + 88);
    }
    *(f32 *)((u8 *)arg1 + 184) = lbl_1_rodata_F50;
    *(f32 *)((u8 *)arg1 + 188) = lbl_1_rodata_F50;
    *(f32 *)((u8 *)arg1 + 192) = lbl_1_rodata_F50;
    fn_1_442D8((struct fn_1_442D8_Arg0 *)((u8 *)arg1 + 184), v5, v1 & 0xFFFF, v0, arg2);
    ((struct { u8 pad[184]; f32 x, y, z; } *)arg1)->x *= scale.x;
    *(f32 *)((u8 *)arg1 + 188) *= scale.y;
    *(f32 *)((u8 *)arg1 + 192) *= scale.z;
    lbl_8006DB74((u8 *)arg1 + 136);
    if ((*(u16 *)((u8 *)arg1 + 4) & 1) == 0) {
        v2 = *(u16 *)((u8 *)arg1 + 6);
        if (v2 != 65535) {
            lbl_8006DBAC((u8 *)arg0->entries + v2 * 396 + 136);
            fn_8006E250((Vec3f *)((u8 *)arg1 + 196), (Vec3f *)((u8 *)arg1 + 196));
        }
    }
    }
#else
    u32 v1;
    u16 v2;
    MotaBone *v3;
    MotaBone *v5 = arg1;
    const MotaMirror *v6;
    Fn183D28Vec3 scale;
    Fn183D28Vec3 rot;
    Fn183D28Vec3 loc_8;
    {
    f32 v0;
    if (arg2 != 0) {
        v0 = arg0->prevAnim.position;
        v1 = 3;
    } else {
        v1 = 0;
        v0 = arg0->anim.position;
    }
    v2 = arg1->parent;
    if (v2 == 65535) {
        lbl_8006D758();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else if ((arg1->flags & 4) != 0) {
        lbl_8006D7B0();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else {
        v3 = (MotaBone *)((u8 *)arg0->entries + v2 * (s32)sizeof(MotaBone));
        lbl_8006DBAC(v3->mtx);
        scale = *(Fn183D28Vec3 *)&v3->scale;
    }
    if ((arg0->flags & 2) != 0) {
        v6 = arg1->mirror;
        if ((v6->flags & 64) == 0) {
            v5 = (MotaBone *)((u8 *)arg0->entries + v6->index * (s32)sizeof(MotaBone));
        }
    }
    if ((arg1->flags & 1) != 0) {
        lbl_8006E1B0((Fn183D28Vec3 *)&arg1->pos, &loc_8);
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&loc_8, v5, (v1 + 12) & 0xFFFF, v0, arg2);
        if ((arg0->flags & 2) != 0) {
            if ((arg1->mirror->flags & 1) != 0) loc_8.x = -loc_8.x;
            if ((arg1->mirror->flags & 2) != 0) loc_8.y = -loc_8.y;
            if ((arg1->mirror->flags & 4) != 0) loc_8.z = -loc_8.z;
        }
    } else {
        loc_8 = *(Fn183D28Vec3 *)&arg1->pos;
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&loc_8, v5, (v1 + 12) & 0xFFFF, v0, arg2);
        if ((arg0->flags & 2) != 0) {
            if ((arg1->mirror->flags & 1) != 0) loc_8.x = -loc_8.x;
            if ((arg1->mirror->flags & 2) != 0) loc_8.y = -loc_8.y;
            if ((arg1->mirror->flags & 4) != 0) loc_8.z = -loc_8.z;
        }
        lbl_8006E1B0(&loc_8, &loc_8);
    }
    /* Capture the column before writing the locked-cache matrix. */
    fn_1_438AC_set_translate(&loc_8);
    psvec_set((Fn183D28Vec3 *)&arg1->offsetC4, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    rot.x = lbl_1_rodata_F54;
    rot.y = lbl_1_rodata_F54;
    rot.z = lbl_1_rodata_F54;
    lbl_8006DFC4(arg1->rot28);
    if ((arg0->flags & 2) != 0) {
        mathutil_mtxA_rotate_z((lbl_1_rodata_F68 * ((s8)arg1->mirror->rot[2] * 45)));
        mathutil_mtxA_rotate_y((lbl_1_rodata_F68 * ((s8)arg1->mirror->rot[1] * 45)));
        mathutil_mtxA_rotate_x((lbl_1_rodata_F68 * ((s8)arg1->mirror->rot[0] * 45)));
    }
    if ((arg1->flags & 1) != 0) {
        lbl_8006DB74(arg1->mtx);
        fn_1_44A74(arg0, arg1);
    }
    if (fn_1_442D8((struct fn_1_442D8_Arg0 *)&rot, v5, (v1 + 6) & 0xFFFF, v0, arg2)) {
        if ((arg0->flags & 2) != 0) {
            if ((arg1->mirror->flags & 8) != 0) rot.x = -rot.x;
            if ((arg1->mirror->flags & 16) != 0) rot.y = -rot.y;
            if ((arg1->mirror->flags & 32) != 0) rot.z = -rot.z;
        }
        mathutil_mtxA_rotate_z((lbl_1_rodata_F68 * rot.z));
        mathutil_mtxA_rotate_y((lbl_1_rodata_F68 * rot.y));
        mathutil_mtxA_rotate_x((lbl_1_rodata_F68 * rot.x));
    } else if ((arg1->flags & 4) == 0) {
        lbl_8006DFC4(arg1->rot58);
    }
    arg1->scale.x = lbl_1_rodata_F50;
    arg1->scale.y = lbl_1_rodata_F50;
    arg1->scale.z = lbl_1_rodata_F50;
    fn_1_442D8((struct fn_1_442D8_Arg0 *)&arg1->scale, v5, v1 & 0xFFFF, v0, arg2);
    arg1->scale.x *= scale.x;
    arg1->scale.y *= scale.y;
    arg1->scale.z *= scale.z;
    lbl_8006DB74(arg1->mtx);
    if ((arg1->flags & 1) == 0) {
        v2 = arg1->parent;
        if (v2 != 65535) {
            lbl_8006DBAC(((MotaBone *)((u8 *)arg0->entries + v2 * (s32)sizeof(MotaBone)))->mtx);
            fn_8006E250((Vec3f *)&arg1->offsetC4, (Vec3f *)&arg1->offsetC4);
        }
    }
    }
#endif
}
#undef MTXA
/* fzgx:end fn_1_438AC */

/* fzgx:begin fn_1_43E08 */
#include "dolphin/hw_regs.h"
#include "psvec.h"

#define LC_MTX ((f32 *)LC_BASE)

#pragma opt_propagation off
void fn_1_43E08(MotaSkel *object, MotaBone *entry, u16 frameA, u16 frameB, f32 value) {
    f32 *fzgx_value;
    MotaVec scale;
    MotaVec rot;
    MotaVec unit;
    MotaVec pos;
    MotaVec start;
    u16 parent;

    parent = entry->parent;
    if (parent == 0xFFFF) {
        lbl_8006D758();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else if (entry->flags & 4) {
        lbl_8006D7B0();
        scale.x = lbl_1_rodata_F50;
        scale.y = lbl_1_rodata_F50;
        scale.z = lbl_1_rodata_F50;
    } else {
        MotaBone *parentEntry = (MotaBone *)((u8 *)object->entries + parent * sizeof(MotaBone));
        lbl_8006DBAC(parentEntry->mtx);
        scale = parentEntry->scale;
    }

    if (entry->flags & 1) {
        lbl_8006E1B0(&entry->pos, &pos);
        start = pos;
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&start, entry, 12, frameA, 0);
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&pos, entry, 12, frameB, 0);
        lbl_8006D5A4(&start, &pos, &pos, value);
    } else {
        pos = entry->pos;
        start = pos;
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&start, entry, 12, frameA, 0);
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&pos, entry, 12, frameB, 0);
        lbl_8006D5A4(&start, &pos, &pos, value);
        lbl_8006E1B0(&pos, &pos);
    }

    {
        f32 z, y, x;
        /* volatile read keeps x's load ahead of y and z, as retail schedules it */
        x = pos.x;
        y = pos.y;
        z = pos.z;
        LC_MTX[3] = x;
        LC_MTX[7] = y;
        LC_MTX[11] = z;
    }
    psvec_set(&entry->offsetC4, LC_MTX[11], LC_MTX[7], LC_MTX[3]);

    lbl_8006DFC4(entry->rot28);
    if (fn_1_442D8((struct fn_1_442D8_Arg0 *)&rot, entry, 6, frameB, 0)) {
        fn_1_442D8((struct fn_1_442D8_Arg0 *)&start, entry, 6, frameA, 0);
        lbl_8006D5A4(&start, &rot, &rot, value);
        if (object->flags & 2) {
            rot.x = -rot.x;
            rot.y = -rot.y;
        }
        mathutil_mtxA_rotate_z((lbl_1_rodata_F68 * rot.z));
        mathutil_mtxA_rotate_y((lbl_1_rodata_F68 * rot.y));
        mathutil_mtxA_rotate_x((lbl_1_rodata_F68 * rot.x));
    } else {
        lbl_8006DFC4(entry->rot58);
    }

    fzgx_value = &unit.x;
    *fzgx_value = lbl_1_rodata_F50;
    unit.y = lbl_1_rodata_F50;
    unit.z = lbl_1_rodata_F50;
    entry->scale.x = lbl_1_rodata_F50;
    entry->scale.y = lbl_1_rodata_F50;
    entry->scale.z = lbl_1_rodata_F50;
    fn_1_442D8((struct fn_1_442D8_Arg0 *)&unit, entry, 0, frameA, 0);
    fn_1_442D8((struct fn_1_442D8_Arg0 *)(&entry->scale), entry, 0, frameB, 0);
    lbl_8006D5A4(&unit, &entry->scale, &entry->scale, value);
    entry->scale.x *= scale.x;
    entry->scale.y *= scale.y;
    entry->scale.z *= scale.z;

    if (entry->flags & 1) {
        fn_1_44A74(object, entry);
    } else {
        lbl_8006DB74(entry->mtx);
        if (entry->parent != 0xFFFF) {
            lbl_8006DBAC(((MotaBone *)((u8 *)object->entries + entry->parent * sizeof(MotaBone)))->mtx);
            fn_8006E250(&entry->offsetC4, &entry->offsetC4);
        }
    }
}
#pragma opt_propagation reset
#undef LC_MTX
/* fzgx:end fn_1_43E08 */

/* fzgx:begin fn_1_442D8 */
typedef struct fn_1_442D8_Key {
    u16 flags;
    u16 frame;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} fn_1_442D8_Key;
struct fn_1_442D8_Arg0 { f32 unk_0, unk_4, unk_8; };

/* Evaluate a keyframe track: linear (mode 1) or Hermite (mode 0) between the bracketing keys. */
#define EVAL_TRACK(idx, dst)                                                                        \
    {                                                                                               \
        s32 i;                                                                                      \
        u32 count = ((u16 *)arg1->counts)[idx];                                                              \
        if (count != 0) {                                                                           \
            fn_1_442D8_Key *keys = (fn_1_442D8_Key *)((void **)arg1->keys)[idx];                                              \
            fn_1_442D8_Key *key;                                                                    \
            u32 start;                                                                              \
            f32 c, b, a, value, duration, t, t3, t2, three, negprod;                                \
            if (arg3 < keys[0].frame) {                                                        \
                value = keys[0].value;                                                              \
            } else if (arg3 >= keys[count - 1].frame) {                                        \
                value = keys[count - 1].value;                                                      \
            } else {                                                                                \
                key = keys;                                                                         \
                i = 0;                                                                              \
                while (arg3 >= key[1].frame) {                                                 \
                    key++;                                                                          \
                    i++;                                                                            \
                }                                                                                   \
                keys += i;                                                                          \
                key = keys;                                                                         \
                start = key[0].frame;                                                               \
                duration = (key[1].frame - (s32)start);                                   \
                t = (arg3 - start) / duration;                                                 \
                value = key[0].value;                                                               \
                a = key[1].value;                                                                   \
                b = key[0].tanOut;                                                                  \
                c = key[1].tanIn;                                                                   \
                switch (key[0].flags & 3) {                                                         \
                case 1:                                                                             \
                    value = value + FZGX_FMULS_CAST(t, (a - value));                                         \
                    break;                                                                          \
                case 0:                                                                             \
                    t2 = FZGX_FMULS(t, t);                                                                     \
                    t3 = FZGX_FMULS(t2, t);                                                                    \
                    three = FZGX_FMULS(lbl_1_rodata_F70, t2);                                                  \
                    negprod = FZGX_FMULS(lbl_1_rodata_F78, t3);                                                \
                    value = FZGX_FMULS_CAST(value, (lbl_1_rodata_F50 + (FZGX_FMULS_CAST(2.0f, t3) - three))) +        \
                            FZGX_FMULS_CAST(a, (negprod + three));                                  \
                    value = value + FZGX_FMULS_CAST((lbl_1_rodata_F7C * duration),                      \
                                          (FZGX_FMULS_CAST(b, (t + (t3 - FZGX_FMULS_CAST(2.0f, t2)))) +               \
                                           FZGX_FMULS_CAST(c, (t3 - t2))));                         \
                    break;                                                                          \
                }                                                                                   \
            }                                                                                       \
            dst = value;                                                                            \
            result = 1;                                                                             \
        }                                                                                           \
    }

s32 fn_1_442D8(struct fn_1_442D8_Arg0 *arg0, MotaBone *arg1, u32 arg2, f32 arg3, s32 arg4) {
    s32 result = 0;

    EVAL_TRACK((u16)arg2, arg0->unk_0)
    EVAL_TRACK((u16)((u16)arg2 + 1), arg0->unk_4)
    EVAL_TRACK((u16)((u16)arg2 + 2), arg0->unk_8)
    return result;
}
/* fzgx:end fn_1_442D8 */

/* fzgx:begin fn_1_44884 */
static inline Vec3 *fn_1_44884_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    by = b->y;
    bx = b->x;
    ax = a->x;

    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

#pragma opt_propagation off
void fn_1_44884(Vec3 *dir) {
    Vec3 side;
    Vec3 up;
    Vec3 *pu = &up;

    pu->x = lbl_801A6D00[2];
    pu->y = lbl_801A6D00[6];
    pu->z = lbl_801A6D00[10];
    lbl_8006D668(fn_1_44884_cross(pu, dir, &side));
    fn_1_44884_cross(dir, &side, pu);
    lbl_801A6D00[0] = dir->x;
    lbl_801A6D00[4] = dir->y;
    lbl_801A6D00[8] = dir->z;
    lbl_801A6D00[1] = side.x;
    lbl_801A6D00[5] = side.y;
    lbl_801A6D00[9] = side.z;
    lbl_801A6D00[2] = pu->x;
    lbl_801A6D00[6] = pu->y;
    lbl_801A6D00[10] = pu->z;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_44884 */

/* fzgx:begin fn_1_449A8 */
#include "mathutil_lc.h"
#include "psvec.h"

extern void fn_8006E978(void *out, void *a, void *b);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_449A8_Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    u8 data[56];
} TmpMtx;

void fn_1_449A8(void *vector) {
    fn_1_449A8_Vec3 src;
    fn_1_449A8_Vec3 v;
    Quat q;
    TmpMtx m;
    Vec4 *p;

    p = (Vec4 *)lbl_801A6D00;
    src.x = p[0].x;
    src.y = p[1].x;
    src.z = p[2].x;

    lbl_8006DB74(&m);

    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
        mathutilData->mtxA[0][3]);

    fn_8006E978(&q, &src, vector);
    mathutil_mtxA_from_quat(&q);
    lbl_8006DFC4(&m);

    mathutilData->mtxA[0][3] = v.x;
    mathutilData->mtxA[1][3] = v.y;
    mathutilData->mtxA[2][3] = v.z;
}
/* fzgx:end fn_1_449A8 */

/* fzgx:begin fn_1_44A74 */
#include "dolphin/hw_regs.h"

extern void lbl_8006E1F0(void *, f32, f32, f32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_44A74_Vec3;

#define LC_MTX ((f32 *)LC_BASE)

static inline fn_1_44A74_Vec3 *fn_1_44A74_cross(fn_1_44A74_Vec3 *a, fn_1_44A74_Vec3 *b, fn_1_44A74_Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    az = a->z;
    ax = a->x;
    bz = b->z;
    bx = b->x;
    by = b->y;

    x = ay * bz;
    FZGX_MSUB_EQ(x, az, by);
    y = az * bx;
    FZGX_MSUB_EQ(y, ax, bz);
    z = ax * by;
    FZGX_MSUB_EQ(z, ay, bx);
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

/* fn_1_44884, which MWCC inlines here */
static inline void fn_1_44884_inlined(fn_1_44A74_Vec3 *dir) {
    fn_1_44A74_Vec3 side;
    fn_1_44A74_Vec3 up;
    fn_1_44A74_Vec3 *pu = &up;

    pu->x = lbl_801A6D00[2];
    pu->y = lbl_801A6D00[6];
    pu->z = lbl_801A6D00[10];
    lbl_8006D668(fn_1_44A74_cross(pu, dir, &side));
    fn_1_44A74_cross(dir, &side, pu);
    lbl_801A6D00[0] = dir->x;
    lbl_801A6D00[4] = dir->y;
    lbl_801A6D00[8] = dir->z;
    lbl_801A6D00[1] = side.x;
    lbl_801A6D00[5] = side.y;
    lbl_801A6D00[9] = side.z;
    lbl_801A6D00[2] = pu->x;
    lbl_801A6D00[6] = pu->y;
    lbl_801A6D00[10] = pu->z;
}

/* sets the translation of the locked-cache matrix A */
static inline void set_translate(fn_1_44A74_Vec3 *v) {
    f32 *m = LC_MTX;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    m[3] = x;
    m[7] = y;
    m[11] = z;
}

/* retail keeps fn_1_44884's reloads and argument setup in its three inlined copies, as fn_1_44884 does */
#pragma opt_propagation off
/* retail translates mtxA in place (each fmadds result in its LC column register) */
#pragma opt_lifetimes off
void fn_1_44A74(MotaSkel *object, MotaBone *entry) {
    f32 tz;
    f32 ty;
    f32 tx;
    MotaBone *chain[3];
    fn_1_44A74_Vec3 v;
    fn_1_44A74_Vec3 w;
    fn_1_44A74_Vec3 p;
    fn_1_44A74_Vec3 *pp = &p;
    MotaBone *nodes;
    MotaBone *node;
    MotaBone *root;
    s32 n;
    f32 len;
    f32 a;
    f32 b;
    f32 x;
    f32 h;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 bb;
    f32 s;

    nodes = object->entries;
    n = 0;
    if (entry->flags & 0x100) {
        return;
    }
    for (node = &nodes[entry->parent]; !(node->flags & 2); node = &nodes[node->parent]) {
        if (n == 2 || node->parent == -1) {
            break;
        }
        chain[n++] = node;
    }
    if (n == 0 || (n == 1 && chain[0]->length > lbl_1_rodata_F80)) {
        chain[n++] = node;
    }
    lbl_8006DBAC(node->mtx);
    v.x = dx = entry->mtx[0][3] - lbl_801A6D00[3];
    len = dx * dx;
    v.y = dy = entry->mtx[1][3] - lbl_801A6D00[7];
    FZGX_MADD_EQ(len, dy, dy);
    v.z = dz = entry->mtx[2][3] - lbl_801A6D00[11];
    FZGX_MADD_EQ(len, dz, dz);
    len = lbl_8006D0B4(len);
    lbl_8006D668(&v);
    fn_1_44884_inlined(&v);
    if (n > 1) {
        a = chain[0]->length;
        b = entry->length;
        bb = FZGX_FMULS(b, b);
        x = (FZGX_FMULS(a, a) - bb + FZGX_FMULS_CAST(len, len)) / (lbl_1_rodata_F74 * len);
        if (a > x) {
            h = lbl_8006D0B4(FZGX_FMULS(a, a) - FZGX_FMULS_CAST(x, x));
        } else {
            x = a;
            h = lbl_1_rodata_F54;
        }
        if (!(chain[0]->flags & 8)) {
            h = -h;
        }
        lbl_8006E1F0(&w, x, h, lbl_1_rodata_F54);
        root = chain[1];
        pp->x = root->mtx[0][3] + w.x;
        pp->y = root->mtx[1][3] + w.y;
        pp->z = root->mtx[2][3] + w.z;
        lbl_8006D668(&w);
        fn_1_44884_inlined(&w);
        lbl_8006DB74(root->mtx);
        w.x = entry->mtx[0][3] - p.x;
        w.y = entry->mtx[1][3] - p.y;
        w.z = entry->mtx[2][3] - p.z;
        lbl_8006D668(&w);
        fn_1_44884_inlined(&w);
        set_translate(pp);
        lbl_8006DB74(chain[0]->mtx);
    } else {
        lbl_8006DB74(chain[0]->mtx);
    }
    s = entry->length;
    tx = LC_MTX[0];
    tx = FZGX_FMADDS(tx, s, LC_MTX[3]);
    ty = LC_MTX[4];
    ty = FZGX_FMADDS(ty, s, LC_MTX[7]);
    tz = LC_MTX[8];
    tz = FZGX_FMADDS(tz, s, LC_MTX[11]);
    LC_MTX[3] = tx;
    LC_MTX[7] = ty;
    LC_MTX[11] = tz;
    if (entry->flags & 4) {
        lbl_8006D7B0();
    }
    lbl_8006DB74(entry->mtx);
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
/* fzgx:end fn_1_44A74 */

/* fzgx:begin fn_1_4502C */
#include "rel/main_rel/load_state.h"
extern void fn_1_46EB4(u32, u32);
extern uptr lbl_1_bss_958[2];

#ifdef __MWERKS__
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fn_1_442D8__fzgx_obj_lbl_1_bss_384C0;
u32 fn_1_442D8__fzgx_pool_gap_384C4;
volatile u32 fn_1_442D8__fzgx_obj_lbl_1_bss_384C8; /* fzgx-allow: S2 load state that fn_1_451E4 polls */
volatile u32 fn_1_442D8__fzgx_obj_lbl_1_bss_384CC; /* fzgx-allow: S2 cleared by the ARQ callback fn_1_451D4 */
volatile u32 fn_1_442D8__fzgx_obj_lbl_1_bss_384D0; /* fzgx-allow: S2 cleared by the ARQ callback fn_1_45890 */
u32 fn_1_442D8__fzgx_pool_gap_384D4;
LoadEntry fn_1_442D8__fzgx_obj_lbl_1_bss_384D8[0x400];
LoadCommand fn_1_442D8__lbl_1_bss_384D8__fzgx_offset_4000[0x200];
u32 fn_1_442D8__fzgx_obj_lbl_1_bss_3DCD8;
u32 fn_1_442D8__fzgx_obj_lbl_1_bss_3DCDC;
u32 fn_1_442D8__lbl_1_bss_3DCDC__fzgx_offset_4;
u32 fn_1_442D8__fzgx_obj_lbl_1_bss_3DCE4[16];
u32 fn_1_442D8__lbl_1_bss_3DCE4__fzgx_offset_40;
u32 fn_1_442D8__fzgx_obj_lbl_1_bss_3DD28;
u32 fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_4;
u32 fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_8;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_384C0;
    s = *(u8 *)&fn_1_442D8__fzgx_pool_gap_384C4;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_384C8;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_384CC;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_384D0;
    s = *(u8 *)&fn_1_442D8__fzgx_pool_gap_384D4;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_384D8;
    s = *(u8 *)&fn_1_442D8__lbl_1_bss_384D8__fzgx_offset_4000;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_3DCD8;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_3DCDC;
    s = *(u8 *)&fn_1_442D8__lbl_1_bss_3DCDC__fzgx_offset_4;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_3DCE4;
    s = *(u8 *)&fn_1_442D8__lbl_1_bss_3DCE4__fzgx_offset_40;
    s = *(u8 *)&fn_1_442D8__fzgx_obj_lbl_1_bss_3DD28;
    s = *(u8 *)&fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_4;
    s = *(u8 *)&fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_8;
}
#pragma section code_type ".text"
#else
#define fn_1_442D8__fzgx_obj_lbl_1_bss_384C8 (*(volatile u32 *)&lbl_1_bss_384C8) /* fzgx-allow: S2 load state that fn_1_451E4 polls */
#define fn_1_442D8__fzgx_obj_lbl_1_bss_384CC (*(volatile u32 *)&lbl_1_bss_384CC) /* fzgx-allow: S2 cleared by the ARQ callback fn_1_451D4 */
#define fn_1_442D8__fzgx_obj_lbl_1_bss_384D0 (*(volatile s32 *)&lbl_1_bss_384D0.busy) /* fzgx-allow: S2 cleared by the ARQ callback fn_1_45890 */
#define fn_1_442D8__fzgx_obj_lbl_1_bss_384D8 (lbl_1_bss_384D8.entries)
#define fn_1_442D8__lbl_1_bss_384D8__fzgx_offset_4000 (lbl_1_bss_384D8.commands)
#define fn_1_442D8__fzgx_obj_lbl_1_bss_3DCD8 lbl_1_bss_3DCD8
#define fn_1_442D8__fzgx_obj_lbl_1_bss_3DCDC (lbl_1_bss_3DCDC.start)
#define fn_1_442D8__lbl_1_bss_3DCDC__fzgx_offset_4 (lbl_1_bss_3DCDC.next_slot)
#define fn_1_442D8__fzgx_obj_lbl_1_bss_3DCE4 (lbl_1_bss_3DCE4.pending)
#define fn_1_442D8__lbl_1_bss_3DCE4__fzgx_offset_40 (lbl_1_bss_3DCE4.open_kind)
#define fn_1_442D8__fzgx_obj_lbl_1_bss_3DD28 (lbl_1_bss_3DD28.mode)
#define fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_4 (lbl_1_bss_3DD28.buffer)
#define fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_8 (lbl_1_bss_3DD28.buffer_size)
#endif

void fn_1_4502C(void) {
    s32 i;
    LoadEntry *p;

    p = fn_1_442D8__fzgx_obj_lbl_1_bss_384D8;
    for (i = 0; i < 0x400; i++, p++) {
        p->flags = 0;
    }
    for (i = 0; i < 0x200; i++) {
        fn_1_442D8__lbl_1_bss_384D8__fzgx_offset_4000[i].type = 0;
    }
    fn_1_46EB4(0x704000, 0xF23FFF);
    fn_1_442D8__fzgx_obj_lbl_1_bss_3DCD8 = fn_1_442D8__fzgx_obj_lbl_1_bss_3DCDC;
    fn_1_442D8__fzgx_obj_lbl_1_bss_384C8 = 0;
    fn_1_442D8__fzgx_obj_lbl_1_bss_384D0 = 0;
    fn_1_442D8__lbl_1_bss_3DCDC__fzgx_offset_4 = 0;
    fn_1_442D8__fzgx_obj_lbl_1_bss_384CC = 0;
    for (i = 0; i < 16; i++) {
        fn_1_442D8__fzgx_obj_lbl_1_bss_3DCE4[i] = 0;
    }
    fn_1_442D8__lbl_1_bss_3DCE4__fzgx_offset_40 = 0;
    fn_1_442D8__fzgx_obj_lbl_1_bss_3DD28 = 0;
    fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_4 = lbl_1_bss_958[0];
    fn_1_442D8__lbl_1_bss_3DD28__fzgx_offset_8 = 0x1E000;
}
/* fzgx:end fn_1_4502C */

/* fzgx:begin fn_1_451D4 */
void fn_1_451D4(void) {
    lbl_1_bss_384CC = 0;
}
#undef EVAL_TRACK
#undef LC_MTX
/* fzgx:end fn_1_451D4 */
