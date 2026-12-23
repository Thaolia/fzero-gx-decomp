#include "types.h"
#include "version.h"
#include "fzgx_ppcfp_expr.h"
#include "mmu_addr.h"
#include "fzgx_layout.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/bg_san.h"
#include "rel/main_rel/bg_san_c_work.h"
#include "rel/main_rel/ord_tbl_work.h"

extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern void fn_1_9A508(void);
extern void fn_1_DAF94(BgSanCWork *obj);
extern u32 fn_1_5910(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail loads &lbl_1_data_2A7E0 into r3 before this
 * call; fn_1_9D260 takes no argument and returns a mode mask */
extern void *fn_1_9D260();
#define FN_1_9D260() fn_1_9D260(&lbl_1_data_2A7E0)
#else
extern u32 fn_1_9D260(void);
#define FN_1_9D260() ((void *)(uptr)fn_1_9D260())
#endif
extern s16 fn_1_7B054(void);
extern s16 fn_1_3F0C8(void);
extern void fn_1_1067A8(void *arg0, f32 arg1, f32 arg2);
extern void *fn_1_548AC(s32);
extern void fn_1_5489C(void *, void *);
extern void lbl_8006DCA4(void);
extern void fn_1_DB53C(void *, f32);
extern void fn_1_105AB8(u8 *base, s32 value);

/* fzgx:begin fn_1_DAD68 */
// fn_1_DAD68: empty in retail (single blr).
void fn_1_DAD68(void) {
}
/* fzgx:end fn_1_DAD68 */

/* fzgx:begin fn_1_DAD6C */
#include "rel/main_rel/bg_san.h"

void fn_1_DAD6C(void) {
    BgSanCWork *obj;

    obj = lbl_1_data_2A7E0.unk_3C;
    fn_1_9A508();
    fn_1_DAF94(obj);
}
/* fzgx:end fn_1_DAD6C */

/* fzgx:begin fn_1_DADA8 */
#include "types.h"

extern u32 fn_1_58C4(void);
extern void fn_1_5948(u32);
extern void fn_1_627C(s32 index);

void fn_1_DADA8(void) {
    BgSanCWork *v0;
    s32 v1;
    u32 t0;
    v0 = lbl_1_data_2A7E0.unk_3C;
    t0 = fn_1_58C4();
    v1 = 0;
    while (v1 < (s32)t0) {
    fn_1_5948(v1);
    fn_1_105AB8(v0->rib, v1);
    fn_1_627C(v1);
    v1++;
    }
}
/* fzgx:end fn_1_DADA8 */

/* fzgx:begin fn_1_DAE24 */
extern u32 fn_1_58C4(void);
extern void fn_1_5948(u32);

extern void fn_1_106084(void *target, s32 index, f32 x, f32 y, f32 z);
extern void fn_1_627C(s32 index);
extern void fn_1_DB138(BgSanCWork *context);

void fn_1_DAE24(void) {
    s32 count;
    f32 *value;
    s32 index;
    BgSanCWork *object;

    object = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    count = fn_1_58C4();
    value = object->vals;
    for (index = 0; index < count; index++) {
        fn_1_5948(index);
        if (fn_1_7B054() == 42) {
            if (fn_1_3F0C8() != 39) {
                fn_1_106084(object->rib, index,
                    0.0f, *value, 30.0f);
            }
        }
        fn_1_627C(index);
        value++;
    }
    fn_1_DB138(object);
}
/* fzgx:end fn_1_DAE24 */

/* fzgx:begin fn_1_DAEF8 */
// fn_1_DAEF8: empty in retail (single blr).
void fn_1_DAEF8(void) {
}
/* fzgx:end fn_1_DAEF8 */

/* fzgx:begin fn_1_DAEFC */
extern void fn_1_DB198(BgSanCWork *object, void *arg1);

// Initializes the current background object and updates it for the active state.
void fn_1_DAEFC(void) {
    s32 slot;
    BgSanCWork *background;

    slot = fn_1_5910();
    background = lbl_1_data_2A7E0.unk_3C;
    fn_1_DB198(background, FN_1_9D260());
    fn_1_9AD88();
    if (fn_1_7B054() == 42) {
        if (fn_1_3F0C8() != 39) {
            fn_1_1067A8(
                background->rib,
                background->vals[slot],
                30.0f
            );
        }
    }
}
/* fzgx:end fn_1_DAEFC */

/* fzgx:begin fn_1_DAF90 */
// fn_1_DAF90: empty in retail (single blr).
void fn_1_DAF90(void) {
}
/* fzgx:end fn_1_DAF90 */

/* fzgx:begin fn_1_DAF94 */
extern u32 fn_1_58C4(void);

void fn_1_DAF94(BgSanCWork *obj) {
    BgSanTrailEntry *e = obj->entries;
    if (fn_1_58C4() < 2) {
        f32 one;
        f32 zero;
        BgSanTrailSource *s;
        s32 n;
        zero = 0.0f;
        one = 1.0f;
        n = obj->count;
        for (; n > 0; n--) {
            s32 i;
            BgSanTrailPoint *p;
            s = e->source;
            obj->entries[0].trail.head = 0;
            obj->entries[0].trail.height = zero;
            for (i = 128, p = obj->entries[0].trail.upper; i != 0; i--, p++) {
                p->pos = s->pos;
                p->t = zero;
            }
            for (i = 128, p = obj->entries[0].trail.lower; i != 0; i--, p++) {
                p->pos = s->pos;
                p->t = zero;
            }
            e->pos = s->pos;
            e->age = 0;
            e->alpha = one;
            e++;
        }
    }
}
/* fzgx:end fn_1_DAF94 */

/* fzgx:begin fn_1_DB138 */
extern u32 fn_1_58C4(void);
extern void fn_1_DB268(BgSanTrailEntry *effect);

// Process each background-san entry when the object is in an eligible state.
void fn_1_DB138(BgSanCWork *context) {
    BgSanTrailEntry *entry;
    s32 count;

    if (fn_1_58C4() < 2) {
        count = context->count;
        entry = context->entries;
        while (count > 0) {
            fn_1_DB268(entry);
            count -= 1;
            entry++;
        }
    }
}
/* fzgx:end fn_1_DB138 */

/* fzgx:begin fn_1_DB198 */
typedef struct BgSanPosition {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} BgSanPosition;

typedef struct BgSanAllocation {
    OrdTblNode node;
    void *unk_08;
} BgSanAllocation;
CHECK_SIZE(BgSanAllocation, 12);

extern u32 fn_1_58C4(void);
extern void *fn_1_5448C(BgSanPosition *position);
extern void fn_1_DB53C(void *, f32);

// Builds a scaled position event when the object is active.
void fn_1_DB198(BgSanCWork *object, void *arg1) {
    BgSanPosition position;
    void *result;
    BgSanAllocation *allocation;

    if (fn_1_58C4() < 2 && object->count != 0) {
        position.unk_00 = (object->entries[0].source->pos.x + object->entries[0].trail.upper[127].pos.x) * 0.5f;
        position.unk_04 = (object->entries[0].source->pos.y + object->entries[0].trail.upper[127].pos.y) * 0.5f;
        position.unk_08 = (object->entries[0].source->pos.z + object->entries[0].trail.upper[127].pos.z) * 0.5f;
        lbl_8006DCA4();
        result = fn_1_5448C(&position);
        allocation = (BgSanAllocation *)fn_1_548AC(sizeof(BgSanAllocation));
        if (allocation != 0) {
            allocation->node.drawFunc = (void (*)(OrdTblNode *))fn_1_DB53C;
            allocation->unk_08 = arg1;
            fn_1_5489C(result, allocation);
        }
    }
}
/* fzgx:end fn_1_DB198 */

/* fzgx:begin fn_1_DB268 */
extern u32 fn_1_58C4(void);
extern u32 lbl_801A66A0;
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D7DC(void *);
extern void mathutil_mtxA_rotate_z(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void lbl_8006E1B0(void *, void *);

void fn_1_DB268(BgSanTrailEntry *effect) {
    BgSanTrail *slot; /* the trail shifted to the head entry: slot->upper[0] is upper[head] */
    BgSanTrailSource *source;
    BgSanTrail *trail;
    Vec3 vecs[2];
    f32 dist;
    f32 drop;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 rise;
    s32 i;
    BgSanTrailPoint *upper;
    BgSanTrailPoint *lower;

    if (fn_1_58C4() >= 2) {
        return;
    }
    source = effect->source;
    trail = &effect->trail;
    if (lbl_801A66A0 & 1) {
        return;
    }
    if (effect->age < 0xF8) {
        effect->age++;
    }
    dx = source->pos.x - effect->pos.x;
    dy = source->pos.y - effect->pos.y;
    dz = source->pos.z - effect->pos.z;
    vecs[1].x = dx;
    vecs[1].y = dy;
    vecs[1].z = dz;
    dist = dx * dx;
    FZGX_MADD_EQ(dist, dy, dy);
    FZGX_MADD_EQ(dist, dz, dz);
    dist = lbl_8006D0B4(dist);
    trail->head = (trail->head + 1) % 128;
    slot = (BgSanTrail *)((u8 *)trail + trail->head * sizeof(BgSanTrailPoint));
    lbl_8006D7DC(&source->pos);
    mathutil_mtxA_rotate_z(source->rot_z);
    mathutil_mtxA_rotate_y(source->rot_y);
    mathutil_mtxA_rotate_x(source->rot_x);
    rise = 25.0f;
    rise *= source->scale;
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};
        offset.y = rise;
        vecs[0] = offset;
        lbl_8006E1B0(&vecs[0], &vecs[0]);
        slot->upper[0].pos = vecs[0];
    }
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};
        offset.y = -rise;
        vecs[0] = offset;
        lbl_8006E1B0(&vecs[0], &vecs[0]);
        slot->lower[0].pos = vecs[0];
    }
    drop = FZGX_FMULS(0.1f, dist);
    trail->height -= drop;
    slot->upper[0].t = trail->height;
    slot->lower[0].t = trail->height;
    upper = trail->upper;
    lower = trail->lower;
    for (i = 0; i < 128; i++, upper++, lower++) {
        if (i != trail->head) {
            upper->t += FZGX_FMULS(0.02f, dist);
            lower->t += FZGX_FMULS(0.02f, dist);
        }
    }
    effect->pos = source->pos;
}
/* fzgx:end fn_1_DB268 */

/* fzgx:begin fn_1_DB53C */
typedef Vec3 DB53CVec;
DB53CVec lbl_1_bss_7ADB8[4];

typedef struct DB53CTexHolder {
    u8 pad_0[0x24];
    u32 tex;
} DB53CTexHolder;

typedef struct DB53CScene {
    u8 pad_0[VERSION_SELECT(0x1C0, 0x1C0, 0x130)];
    u32 holder;
} DB53CScene;

typedef struct DB53CRoot {
    u8 pad_0[0x8];
    DB53CScene *scene;
} DB53CRoot;

s32 lbl_1_data_3DC70 = -1;
extern uptr lbl_801A6D00;

extern u32 fn_1_58C4(void);

extern s32 fn_1_6F84(void);
extern f32 fn_1_DC084(Vec3 *pos);
extern s32 fn_1_54E34(DB53CVec *, f32);
extern s16 camera_get_mode(void);
extern s32 camera_get_flags(void);
extern u32 camera_forward_status(void);
extern void fn_1_862D4(s32, DB53CVec *);
extern u32 fn_1_864E8(s32);
extern u32 fn_1_1FC98(DB53CVec *, s32);
#include "game/main_rel/car_types.h"
extern CarProgress *fn_1_8627C(s32);
extern void fn_1_DB9B0(void *arg0, void *arg1);

extern void u_gxutil_upload_some_mtx(uptr, u32);
extern void fn_80072864(s32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80073778(void *, s32);
extern u32 fn_80036104(void *);
extern u16 GXGetTexObjHeight(void *);
extern u16 GXGetTexObjWidth(void *);
extern void *fn_800360D8(void *);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void fn_8007245C(u32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80072EDC(s32, s32);
extern void fn_80073678(u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_80073898(u32);

/* Pool primer: reproduces the TU's shared literal pool layout (0.0f). */
void fn_1_DB53C(void *arg0, f32 arg1) {
    DB53CVec mid;
    DB53CVec b;
    DB53CVec a;
    DB53CVec pos;
    BgSanTrailEntry *item;
    s32 count;
    void *ctx;
    s32 mode;
    u32 flags;
    void *tex;
    BgSanCWork *group;
    f32 dist;

    if (fn_1_58C4() >= 2) {
        return;
    }

    ctx = ((BgSanAllocation *)arg0)->unk_08;
    group = lbl_1_data_2A7E0.unk_3C;
    item = group->entries;
    tex = (void *)FZGX_MMU_ADDR(((DB53CTexHolder *)FZGX_MMU_ADDR(((DB53CRoot *)lbl_1_bss_38458)->scene->holder))->tex);

    lbl_8006DCA4();
    u_gxutil_upload_some_mtx(lbl_801A6D00, 0);
    fn_80072864(0);
    fn_800728A8(1, 4, 1, 0);
    fn_80073778(tex, 0);
    GXInitTexObj(tex, fn_800360D8(tex), GXGetTexObjWidth(tex), GXGetTexObjHeight(tex),
                 fn_80036104(tex), 0, 1, 0);
    fn_8007245C(0x2A00);
    fn_800747D0(4, 0, 1, 1, 0, 2, 2);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 4);
    fn_80072EDC(0, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80074788(1);
    fn_80073898(0);

    for (count = group->count; count > 0; count--, item++) {
        b = item->source->pos;
        a = item->trail.lower[0].pos;
        mid.x = 0.5f * (a.x + b.x);
        mid.y = 0.5f * (a.y + b.y);
        mid.z = 0.5f * (a.z + b.z);

        dist = fn_1_DC084((Vec3 *)&mid);
        if (dist > 2000.0f) {
            if (dist > 2500.0f) {
                item->alpha = 0.0f;
                continue;
            }
            item->alpha = 1.0f - (dist - 2000.0f) / 500.0f;
        } else {
            item->alpha = 1.0f;
        }

        lbl_8006DCA4();
        if (fn_1_54E34(&mid, 650.0f) == 0 && fn_1_3F0C8() != 39) {
            continue;
        }

        flags = 0;
        mode = camera_get_mode();
        if (camera_get_flags() != 0 && lbl_1_data_3DC70 >= 0) {
            mode = lbl_1_data_3DC70;
        }
        lbl_1_data_3DC70 = mode;

        if (mode >= 0) {
            CarProgress *cam;

            fn_1_862D4(mode, &pos);
            if (fn_1_864E8(mode) & 0x800) {
                pos = lbl_1_bss_7ADB8[fn_1_5910()];
            } else if (fn_1_6F84() != 0) {
                if (camera_forward_status() & 0x80000000) {
                    lbl_1_bss_7ADB8[fn_1_5910()] = pos;
                } else {
                    pos = lbl_1_bss_7ADB8[fn_1_5910()];
                }
            } else {
                lbl_1_bss_7ADB8[fn_1_5910()] = pos;
            }
            flags = fn_1_1FC98(&pos, -1);
            cam = fn_1_8627C(mode);
            if (cam != NULL) {
                s32 idx = cam->unk_B8[0];
                if (idx >= 0
#ifndef __MWERKS__
                    && COLI_HDR != NULL && COLI_HDR->models != NULL
#endif
                    ) {
                    ColiNode *data = (ColiNode *)COLI_HDR->models[idx].unk_8;
                    if (data != NULL) {
                        flags |= *(u32 *)data->pad_38;
                    }
                }
            }
        }

        if (flags & item->source->mask) {
            fn_1_DB9B0(item, ctx);
        } else if (fn_1_3F0C8() == 39) {
            fn_1_DB9B0(item, ctx);
        }
    }
}
/* fzgx:end fn_1_DB53C */

/* fzgx:begin fn_1_DB9B0 */
#include "psvec.h"
#include "rel/main_rel/bg_lig.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx.h"

#ifndef GAME_MAIN_REL_BG_SAN_TYPES_H
#define GAME_MAIN_REL_BG_SAN_TYPES_H

#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H

#endif  // GAME_MAIN_REL_SHARED_TYPES_H

#endif  // GAME_MAIN_REL_BG_SAN_TYPES_H

/* end game/main_rel/bg_san_types.h */
/* takes the handler (reads handler->unk_08); non-prototype so Handler.unk_04 accepts it */

extern u32 fn_1_58C4(void);




extern void fn_1_DB9B0(void *arg0, void *arg1);

extern f32 lbl_8006D188(s32);
extern f32 lbl_8006D534(Vec3 *, Vec3 *);
extern f64 __fabs(f64);
extern u32 lbl_8006D46C(f32);
extern void lbl_8006D5F0(Vec3 *, Vec3 *, f32);
extern void fn_1_681C(u8, void *);
extern void fn_8003462C(u32 arg0, u32 arg1, u32 arg2);

void fn_1_5948(u32);

typedef BgSanTrailPoint DB9B0Point;
typedef BgSanTrailEntry DB9B0Item;
typedef BgSanTrail DB9B0Trail;

/* Prime the module's shared literal pool in retail order. */
static inline void DB9B0_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 x = a->y * b->z;
    f32 y = a->z * b->x;
    f32 z = a->x * b->y;
    FZGX_MSUB_EQ(z, a->y, b->x);
    FZGX_MSUB_EQ(x, a->z, b->y);
    FZGX_MSUB_EQ(y, a->x, b->z);
    out->y = y;
    out->x = x;
    out->z = z;
}

static inline void DB9B0_position_yzx(f32 y, f32 z, f32 x) {
    GX_WRITE_F32(x); GX_WRITE_F32(y); GX_WRITE_F32(z);
}
static inline void DB9B0_position(f64 x, f32 y, f32 z) {
    GX_WRITE_F32(x); GX_WRITE_F32(y); GX_WRITE_F32(z);
}
static inline void DB9B0_color(u8 r, u8 g, u8 b, u8 a) {
    GX_WRITE_U8(r); GX_WRITE_U8(g); GX_WRITE_U8(b); GX_WRITE_U8(a);
}
static inline void DB9B0_tex(f32 s, f32 t) {
    GX_WRITE_F32(s); GX_WRITE_F32(t);
}

/* BgSanTrailSource::scale: retail's offset, the member's own where the course placement's pointer widens it */
#if FZGX_RETAIL_LAYOUT
#define BG_SAN_TRAIL_SCALE_OFS 32
#else
#define BG_SAN_TRAIL_SCALE_OFS LAYOUT_OFFSETOF(BgSanTrailSource, scale)
#endif
#pragma opt_lifetimes off
void fn_1_DB9B0(void *arg0, void *arg1) {
    s32 v3_r2;
    BgSanTrailSource *v1;
    u8 *v0;
    s32 v3;
    DB9B0Point *v52;
    f32 v20, v33, v49, v62;
    s32 v34, v63, v43;
    if (fn_1_58C4() < 2) {
        v0 = (u8 *)&((DB9B0Item *)arg0)->trail;
        v1 = ((DB9B0Item *)arg0)->source;
        if (((DB9B0Item *)arg0)->age >= 128) {
            fn_8003462C(152, 0, 30);
            {
            Vec3 loc_8C, loc_80;
            s32 v19 = (*(s16 *)v0 + 1) % 128;
            Vec3 loc_74 = { 0.5f, 0.0f, 0.0f };
            Vec3 loc_68, loc_5C, loc_50;
            DB9B0Point *v25;
            s32 next;
            for (v3 = 0; v3 < 15; v3++) {
                v20 = v3 / 14.0f;
                fn_1_681C(fn_1_5910(), &loc_50);
                next = v19;
                v19 = (v19 + 8) % 128;
                v25 = (DB9B0Point *)(v0 + (next << 4) + 8);
                psvec_sub(&v25->pos, &loc_50, &loc_8C);
                psvec_sub(&v25->pos, &((DB9B0Trail *)v0)->upper[v19].pos, &loc_80);
                DB9B0_cross(&loc_8C, &loc_80, &loc_68);
                if (0.0 != loc_68.x ||
                    0.0 != loc_68.y ||
                    0.0 != loc_68.z) {
                    lbl_8006D5F0(&loc_68, &loc_74, 0.5f);
                }
                /* v1->scale: reading it typed changes MWCC's @N numbering */
                psvec_scale(&loc_74, ((2.5 * *(f32 *)((u8 *)v1 + BG_SAN_TRAIL_SCALE_OFS)) * (1.0 + v20)), &loc_5C);
                v33 = __fabs(lbl_8006D188(lbl_8006D46C(lbl_8006D534(&loc_8C, &loc_80))));
                v34 = (v33 * (255.0f * lbl_8006D188((32768.0f * v20))));
                if (((DB9B0Item *)arg0)->age < 248) {
                    v34 = ((u8)v34 * ((((DB9B0Item *)arg0)->age - 128) / 120.0f));
                }
                v34 = ((u8)v34 * ((DB9B0Item *)arg0)->alpha);
                {
                f32 positionX = ((volatile DB9B0Point *)v25)->pos.x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
                f32 offsetX = loc_5C.x;
                DB9B0_position_yzx(v25->pos.y + loc_5C.y, v25->pos.z + loc_5C.z, positionX + offsetX);
                DB9B0_color(255, 255, 255, v34);
                DB9B0_tex(0.0f, v25->t);
                DB9B0_position_yzx(v25->pos.y - loc_5C.y, v25->pos.z - loc_5C.z, v25->pos.x - offsetX);
                DB9B0_color(255, 255, 255, v34);
                DB9B0_tex(1.0f, v25->t);
                }
            }
            }
            fn_8003462C(152, 0, 30);
            {
            Vec3 loc_44, loc_38;
            s32 v13 = (*(s16 *)v0 + 1) % 128;
            Vec3 loc_2C = { 0.5f, 0.0f, 0.0f };
            Vec3 loc_20, loc_14, loc_8;
            for (v3_r2 = 0; v3_r2 < 15; v3_r2++) {
                v49 = v3_r2 / 14.0f;
                fn_1_681C(fn_1_5910(), &loc_8);
                v43 = v13;
                v13 = (v13 + 8) % 128;
                v52 = (DB9B0Point *)((uptr)v0 + (v43 << 4) + 2056);
                psvec_sub(&v52->pos, &loc_8, &loc_44);
                psvec_sub(&v52->pos, (v0 + (v13 << 4) + 2056), &loc_38);
                DB9B0_cross(&loc_44, &loc_38, &loc_20);
                if (0.0 != loc_20.x ||
                    0.0 != loc_20.y ||
                    0.0 != loc_20.z) {
                    lbl_8006D5F0(&loc_20, &loc_2C, 0.5f);
                }
                psvec_scale(&loc_2C, ((2.5 * *(f32 *)((u8 *)v1 + BG_SAN_TRAIL_SCALE_OFS)) * (1.0 + v49)), &loc_14);
                v62 = __fabs(lbl_8006D188(lbl_8006D46C(lbl_8006D534(&loc_44, &loc_38))));
                v63 = (v62 * (255.0f * lbl_8006D188((32768.0f * v49))));
                if (((DB9B0Item *)arg0)->age < 248) {
                    v63 = ((u8)v63 * ((((DB9B0Item *)arg0)->age - 128) / 120.0f));
                }
                {
                    f32 baseX = ((volatile DB9B0Point *)v52)->pos.x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
                    f32 offsetX = loc_14.x;
                    f32 positionX = baseX + offsetX;
                    DB9B0_position(positionX, v52->pos.y + loc_14.y, v52->pos.z + loc_14.z);
                    DB9B0_color(255, 255, 255, v63);
                    DB9B0_tex(0.0f, v52->t);
                    DB9B0_position(v52->pos.x - offsetX, v52->pos.y - loc_14.y, v52->pos.z - loc_14.z);
                    DB9B0_color(255, 255, 255, v63);
                    DB9B0_tex(1.0f, v52->t);
                }
            }
            }
        }
    }
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_DB9B0 */

/* fzgx:begin fn_1_DC084 */
extern u32 fn_1_58C4(void);
extern void fn_1_681C(u8, void *);
extern f32 lbl_8006D0B4(f32 value);

static inline f32 distance_squared(Vec3 *a, Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;

    dx = dx * dx;
    FZGX_MADD_EQ(dx, dy, dy);
    FZGX_MADD_EQ(dx, dz, dz);
    return dx;
}

f32 fn_1_DC084(Vec3 *pos) {
    Vec3 point;
    u32 i;
    f32 best;
    u32 count;

    count = fn_1_58C4();
    fn_1_681C(0, &point);
    best = lbl_8006D0B4(distance_squared(pos, &point));
    for (i = 1; i < count; i++) {
        fn_1_681C(i, &point);
        best = best < lbl_8006D0B4(distance_squared(pos, &point))
                   ? best
                   : lbl_8006D0B4(distance_squared(pos, &point));
    }
    return best;
}
/* fzgx:end fn_1_DC084 */

/* fzgx:begin fn_1_DC1B8 */
// fn_1_DC1B8: returns a constant.
int fn_1_DC1B8(void) {
    return 0;
}
/* fzgx:end fn_1_DC1B8 */

/* fzgx:begin fn_1_DC1C0 */
int fn_1_DC1C0(int arg0, BgSanTrailSource *arg1) {
    BgSanCWork *obj = lbl_1_data_2A7E0.unk_3C;
    switch (arg0) {
    case 0:
        if (obj->count < 20) {
            obj->entries[obj->count].source = arg1;
            obj->count = obj->count + 1;
        }
        break;
    default:
        break;
    }
    return 1;
}
/* fzgx:end fn_1_DC1C0 */
