#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "mmu_addr.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"
#include "rel/main_rel/bg_san_d_work.h"
#include "rel/main_rel/cloth_entry.h"
#include "rel/main_rel/ord_tbl_work.h"

extern void fn_1_DC6FC(void *context);
extern void fn_1_DC5E8(BgSanDWork *, sptr);
extern void fn_1_9AD54(void);
extern void fn_1_103F58(void *arg);
extern void fn_1_9AD88(void);
extern void fn_1_9A508(void);
extern u32 fn_1_5910(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: one retail call loads &lbl_1_data_2A7E0 into r3
 * before this call; fn_1_9D260 takes no argument and returns a mode mask */
extern void *fn_1_9D260();
#define FN_1_9D260_SCENE() fn_1_9D260(&lbl_1_data_2A7E0)
#else
extern u32 fn_1_9D260(void);
#define FN_1_9D260_SCENE() fn_1_9D260()
#endif
extern void fn_1_103D28(void *arg0, f32 arg1, u32 arg2);
extern void fn_1_72648(void);
extern void fn_1_103090(void *);
extern void fn_1_1030A4(void *);
extern void *fn_1_54448(s32);
extern void *fn_1_548AC(s32);
struct Handler;
extern void fn_1_DC764(struct Handler *handler);
extern void fn_1_5489C(void *, void *);
extern void fn_1_103264(void *, void *);

/* fzgx:begin fn_1_DC204 */
// fn_1_DC204: empty in retail (single blr).
void fn_1_DC204(void) {
}
/* fzgx:end fn_1_DC204 */

/* fzgx:begin fn_1_DC208 */
#include "rel/main_rel/bg_san.h"

struct fn_1_DC3A4_Container;
extern void fn_1_DC3A4(struct fn_1_DC3A4_Container *container);

void fn_1_DC208(void) {
    BgSanDWork *obj = lbl_1_data_2A7E0.unk_3C;

    obj->count = 0;
    fn_1_9A508();
    fn_1_103D28(obj->sub, 0.5f, 0x14);
    fn_1_DC3A4((struct fn_1_DC3A4_Container *)obj);
}
/* fzgx:end fn_1_DC208 */

/* fzgx:begin fn_1_DC264 */
// fn_1_DC264: empty in retail (single blr).
void fn_1_DC264(void) {
}
/* fzgx:end fn_1_DC264 */

/* fzgx:begin fn_1_DC268 */
void fn_1_9AD54(void);

void fn_1_DCB10(void);
void fn_1_DC454();
s32 fn_1_58C4(void);
void fn_1_5948(u32);
void fn_1_DC648();
void fn_1_627C(s32);

// Initializes scene data and updates each active scene entry.
void fn_1_DC268(void) {
    BgSanDWork *scene_data;
    s32 entry_index;
    sptr entry_count;

    scene_data = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    entry_count = (sptr)fn_1_9D260();
    fn_1_DCB10();
    fn_1_DC454(scene_data, entry_count);

    entry_count = fn_1_58C4();
    for (entry_index = 0; entry_index < entry_count; entry_index++) {
        fn_1_5948(entry_index);
        fn_1_DC648(scene_data);
        fn_1_627C(entry_index);
    }
}
/* fzgx:end fn_1_DC268 */

/* fzgx:begin fn_1_DC2F8 */
void fn_1_103F10(void *arg);
#include "rel/main_rel/bg_san.h"

struct fn_1_DC404_Container;
extern void fn_1_DC404(struct fn_1_DC404_Container *container);

void fn_1_DC2F8(void) {
    BgSanDWork *obj;

    obj = lbl_1_data_2A7E0.unk_3C;
    fn_1_72648();
    fn_1_DC404((struct fn_1_DC404_Container *)obj);
    fn_1_103F10(obj->sub);
}
/* fzgx:end fn_1_DC2F8 */

/* fzgx:begin fn_1_DC33C */
// Builds the active background scene and publishes it to the renderer.
void fn_1_DC33C(void) {
    BgSanDWork *background;
    sptr scene_data;

    background = lbl_1_data_2A7E0.unk_3C;
    scene_data = (sptr)FN_1_9D260_SCENE();
    fn_1_103F58(background->sub);
    fn_1_DC6FC(background);
    fn_1_DC5E8(background, scene_data);
    fn_1_9AD88();
}
/* fzgx:end fn_1_DC33C */

/* fzgx:begin fn_1_DC3A0 */
// fn_1_DC3A0: empty in retail (single blr).
void fn_1_DC3A0(void) {
}
/* fzgx:end fn_1_DC3A0 */

/* fzgx:begin fn_1_DC3A4 */
typedef LightClothEntry fn_1_DC3A4_Entry;

typedef struct fn_1_DC3A4_Container {
    s32 count;
    fn_1_DC3A4_Entry entries[1];
} fn_1_DC3A4_Container;

// Marks each entry as initialized and processes all entries in the container.
void fn_1_DC3A4(fn_1_DC3A4_Container *container) {
    s32 count;
    fn_1_DC3A4_Entry *entry;

    count = container->count;
    entry = container->entries;
    while (count > 0) {
        entry->count = 1;
        fn_1_103090(entry);
        count--;
        entry++;
    }
}
/* fzgx:end fn_1_DC3A4 */

/* fzgx:begin fn_1_DC404 */
// Calls the cleanup routine for each entry in the container.
typedef LightClothEntry fn_1_DC404_Entry;

typedef struct fn_1_DC404_Container {
    s32 count;
    fn_1_DC404_Entry entries[1];
} fn_1_DC404_Container;

void fn_1_DC404(fn_1_DC404_Container *container) {
    s32 count;
    fn_1_DC404_Entry *entry;

    count = container->count;
    entry = container->entries;
    while (count > 0) {
        fn_1_1030A4(entry);
        count--;
        entry++;
    }
}
/* fzgx:end fn_1_DC404 */

/* fzgx:begin fn_1_DC454 */
extern u32 lbl_801A66A0;
extern f32 lbl_8006D188(s32);
extern void fn_1_1030D4(void *entry, void *arg);

typedef LightClothEntry SanEntry;

typedef struct SanContainer {
    s32 count;
    SanEntry entries[1];
} SanContainer;

void fn_1_DC454(SanContainer *container, void *arg) {
    void *saved_arg;
    s32 count;
    SanEntry *entry;

    saved_arg = arg;
    entry = container->entries;
    count = container->count;
    while (count > 0) {
        if (((1) & ((entry->flags >> 28)))) {
            entry->color[0] = 0.6499999761581421f;
            entry->color[1] = 0.75f;
            entry->color[2] = 1.0f;
        } else if ((entry->flags >> 29) & 1) {
            entry->color[0] = 1.0f;
            entry->color[1] = 0.0f;
            entry->color[2] = 0.0f;
        } else {
            entry->color[0] = __fabs(lbl_8006D188(
                (182.04444885253906f * lbl_801A66A0)));
            entry->color[1] = __fabs(lbl_8006D188(
                ((((lbl_801A66A0) * (182.04444885253906f)) * (0.5)))));
            entry->color[2] = __fabs(lbl_8006D188(
                (2.0 * (182.04444885253906f * lbl_801A66A0))));
        }
        fn_1_1030D4(entry, saved_arg);
        count--;
        entry++;
    }
}
/* fzgx:end fn_1_DC454 */

/* fzgx:begin fn_1_DC5E8 */
typedef LightClothEntry fn_1_DC5E8_Entry;

typedef struct fn_1_DC5E8_Container {
    s32 unk_00;
    fn_1_DC5E8_Entry unk_04[1];
} fn_1_DC5E8_Container;

// Apply the supplied argument to each active entry in the container.
void fn_1_DC5E8(BgSanDWork *container, sptr arg) {
    s32 count;
    fn_1_DC5E8_Entry *entry;
    fn_1_DC5E8_Container *data;

    data = (fn_1_DC5E8_Container *)container;
    entry = data->unk_04;
    count = data->unk_00;
    while (count > 0) {
        fn_1_103264(entry, (void *)arg);
        count--;
        entry++;
    }
}
/* fzgx:end fn_1_DC5E8 */

/* fzgx:begin fn_1_DC648 */
extern void fn_1_681C(u8, void *);
extern s32 fn_1_1FB80(u8 *, s32);

void fn_1_DC648(BgSanDWork *object) {
    u32 index;
    u32 direction;
    u8 local[12];  /* fn_1_681C stores a whole Vec3 */
    s32 value;
    u32 offset;

    index = fn_1_5910();
    fn_1_681C(index, local);
    direction = fn_1_1FB80(local, 1);
    offset = (index << 1) + (uptr)&((BgSanDWork *)0)->unk_2264[0];
    if ((direction & 1) != 0) {
        value = *(s16 *)((u8 *)object + offset);
        value += 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    } else {
        value = *(s16 *)((u8 *)object + offset);
        value -= 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    }
}
/* fzgx:end fn_1_DC648 */

/* fzgx:begin fn_1_DC6FC */
typedef struct Handler {
    OrdTblNode node;
    void *unk_08;
} Handler;
CHECK_SIZE(Handler, 12);

// Registers the callback and its context with a newly allocated handler.
void fn_1_DC6FC(void *context) {
    void *value;
    Handler *handler;

    value = fn_1_54448(0);
    handler = fn_1_548AC(sizeof(Handler));
    if (handler != 0) {
        handler->node.drawFunc = (void (*)(OrdTblNode *))fn_1_DC764;
        handler->unk_08 = context;
        fn_1_5489C(value, handler);
    }
}
/* fzgx:end fn_1_DC6FC */

/* fzgx:begin fn_1_DC764 */
#include "dolphin/hw_regs.h"

/* .rodata 0x66D0: the literals fn_1_DC208 and fn_1_DC454 pool before this function's own */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SanVec;

#include "game/main_rel/car_types.h"

typedef CarProgress SanProgress; /* unk_108 sits past two pointers on LP64 */


extern s16 camera_get_mode(void);
extern void fn_1_869B0(s32, SanVec *);
extern void fn_1_862A8(s32, SanVec *);
extern SanProgress *fn_1_8627C(s32);
extern void fn_1_681C(u8, void *);
extern void fn_1_6914(u8, SanVec *);
extern f32 lbl_8006D6FC(SanVec *, SanVec *);
extern f32 lbl_8006D188(s32);
extern u32 lbl_801A66A0;
extern void GXGetProjectionv(f32 *);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void lbl_8006D7F4(f32, f32, f32);
extern void fn_80072558(void);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void fn_80074A60(s32, s32);
extern void lbl_8006D860(f32, f32, f32);
extern void fn_80072B7C(s32);
extern void fn_1_56000(u8, u8, u8);
extern void lbl_8006DB74(f32 (*)[4]);
extern void fn_1_560F0(s32, f32 (*)[4]);
extern void fn_1_556B8(void *);
extern void fn_80074A6C(void);
extern void fn_80072270(f32 *);

static inline void san_cross(const SanVec *a, const SanVec *b, SanVec *out) {
    f32 ax, ay, az, bx, bz, by;
    f32 x, y, z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;
    x = ay * bz;
    y = az * bx;
    z = ax * by;
    x = FZGX_FNMSUBS(az, by, x);
    y = FZGX_FNMSUBS(ax, bz, y);
    z = FZGX_FNMSUBS(ay, bx, z);
    out->x = x;
    out->y = y;
    out->z = z;
}

/* the viewport's own pad port (fn_1_5910) and its camera mode */
static inline s32 view_mode(s32 *port) {
    *port = fn_1_5910();
    return camera_get_mode();
}

#define LC_MTX ((f32 *)LC_BASE)

/* moves the locked-cache matrix A's translation by t times its first column */
static inline void lc_translate(f32 t) {
    f32 tx;
    f32 ty;
    f32 tz;

    tx = LC_MTX[0];
    tx = FZGX_FMADDS(tx, t, LC_MTX[3]);
    ty = LC_MTX[4];
    ty = FZGX_FMADDS(ty, t, LC_MTX[7]);
    tz = LC_MTX[8];
    tz = FZGX_FMADDS(tz, t, LC_MTX[11]);
    LC_MTX[3] = tx;
    LC_MTX[7] = ty;
    LC_MTX[11] = tz;
}

/* retail translates mtxA in place (each fmadds result in its column-0 load register), as in fn_1_44A74 */
#pragma opt_lifetimes off
void fn_1_DC764(Handler *handler) {
    BgSanDWork *obj = handler->unk_08;
    void *model = (void *)FZGX_MMU_ADDR(obj->unk_2260);
    s32 port;
    s32 mode;
    SanVec from;
    SanVec to;
    SanVec dir;
    SanVec fwd;
    SanVec up;
    SanVec side;
    f32 proj[7];
    f32 ortho[4][4];
    f32 mtx[3][4];
    f32 lateral;
    f32 d;
    f32 d2;
    f32 size;
    f32 scale;
    f32 base;
    f32 wave;
    f32 x;
    f32 t;
    s8 sign;

    mode = view_mode(&port);
    if (mode == -1) {
        return;
    }
    if (obj->unk_2264[port] <= 0) {
        return;
    }
    fn_1_869B0(mode, &fwd);
    fn_1_862A8(mode, &up);
    san_cross(&fwd, &up, &side);
    lateral = fn_1_8627C(mode)->unk_108;
    fn_1_681C(port, &from);
    fn_1_6914(port, &to);
    dir.x = to.x - from.x;
    dir.y = to.y - from.y;
    dir.z = to.z - from.z;
    d = lbl_8006D6FC(&fwd, &dir);
    sign = (d > 0.0f) ? 1 : -1;
    d2 = lbl_8006D6FC(&side, &dir);
    wave = 0.85f + FZGX_FMULS_CAST(0.15f, lbl_8006D188(65536.0f * (lbl_801A66A0 % 60) / 60.0f));
    base = 0.0f;
    size = base + (f64)FZGX_DMUL(wave / 2.0f, __fabs(d));
    scale = size * obj->unk_2264[port] / 30.0f;
    GXGetProjectionv(proj);
    C_MTXOrtho(ortho, 5.0f, -5.0f, -5.0f, 5.0f, 0.1f, 90000.0f);
    fn_800737E4(ortho, 1);
    lbl_8006D7F4(0.0f, 0.0f, -0.1f);
    fn_80072558();
    fn_1_5621C(scale, scale, scale, 1.0f);
    fn_80074A60(1, 1);
    x = -(sign * (d2 + lateral / 60.0f));
    lbl_8006D860(1.0 / (1.0 + (f64)FZGX_DMUL(3.0, __fabs(x))), 1.0f, 1.0f);
    t = (x > 0.0f) ? 0.0f : -(3.0f * x);
    lc_translate(t);
    fn_80072B7C(0);
    fn_1_56000(1, 3, 0);
    lbl_8006DB74(mtx);
    fn_1_560F0(0, mtx);
    fn_1_556B8(model);
    fn_80072B7C(1);
    fn_1_56000(1, 3, 1);
    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80074A6C();
    fn_80072270(proj);
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_DC764 */

/* fzgx:begin fn_1_DCB10 */
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/bg_san.h"

typedef struct fn_1_DCB10_Entry {
    Vec3 position;
    u8 pad_0c[0x14];
    u32 flags;
} fn_1_DCB10_Entry;

void fn_1_DCB10(void) {
    ColiHeader **global;
    s32 i;
    fn_1_DCB10_Entry *entry;

    global = (ColiHeader **)&lbl_1_bss_3BE0;
    i = 0;
    entry = (fn_1_DCB10_Entry *)(*global)->unk_A8;
    while (i < (s32)(*global)->unk_A4) {
        if (entry->flags & 2) {
            fn_1_D6C10(&entry->position, 6.0f);
        }
        i++;
        entry++;
    }
}
/* fzgx:end fn_1_DCB10 */

/* fzgx:begin fn_1_DCB9C */
#include "rel/main_rel/bg_san.h"

s32 fn_1_DCB9C(s32 value, u32 *data) {
    BgSanDWork *obj;

    obj = lbl_1_data_2A7E0.unk_3C;
    switch (value) {
    case 0:
        obj->unk_1584 = *data;
        break;
    case 1:
        obj->unk_225C = *data;
        break;
    case 2:
        obj->unk_2260 = *data;
        break;
    }
    return 1;
}
#undef LC_MTX
/* fzgx:end fn_1_DCB9C */

/* fzgx:begin fn_1_DCBF4 noprologue */
#include "types.h"
#include "gcmf_be.h"
#include "fzgx_layout.h"
#include "game/main_rel/car_types.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/coli_work.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/phys_elem.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "game/vec3.h"
#include "mathutil_vec_dot_prod.h"
#include "fzgx_ppcfp_expr.h"
#include "mathutil_lc.h"
#include "rel/main_rel/game_mode.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgForVec;

/* A spot light of the course light list: the shared 0xAC-byte light entry, whose light pointer takes an
   8-byte slot on LP64 (cloth.c reads it through LightClothEntry). */
#include "rel/main_rel/cloth_entry.h"
typedef LightClothEntry BgForSpotLight;

typedef struct {
    s32 count; /* 0x0000 */
    BgForSpotLight lights[32]; /* 0x0004 */
    u32 unk_1584;
    s32 unk_1588; /* 0x1588 */
} BgForLightList;

/* A camera (0xA0 bytes). */
typedef struct {
    BgForVec pos; /* 0x00 */
    BgForVec prevPos; /* 0x0C */
    BgForVec target; /* 0x18 */
    BgForVec up; /* 0x24 */
    f32 fovy; /* 0x30 */
    f32 aspect; /* 0x34 */
    f32 near; /* 0x38 */
    f32 far; /* 0x3C */
    f32 projMtx[3][4]; /* 0x40 */
    f32 viewMtx[3][4]; /* 0x70 */
} BgForCamera;
extern void OSPanic(const char *file, int line, const char *msg, ...);
#ifdef __MWERKS__

#else
/* the literal pool the views below run through is one object (phys_pool.h) */
#include "rel/main_rel/phys_pool.h"

#endif

#ifdef __MWERKS__

#endif

extern BgForCamera lbl_1_bss_7ADE8;

BgForCamera lbl_1_bss_7ADE8;
s32 fn_1_DCBF4(s32 type, void *data) {
    BgForLightList *list = (BgForLightList *)lbl_1_data_2A7E0.unk_3C;

    switch (type) {
    case 0:
        list->unk_1588 = FZGX_MMU_HANDLE(data); /* read back by fn_1_103D28 through FZGX_MMU_ADDR */
        break;
    case 1:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x10000000;
        list->lights[list->count].light.ptr = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x21D, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x20000000;
        list->lights[list->count].light.ptr = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x224, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x10000000;
        list->lights[list->count].flags |= 0x08000000;
        list->lights[list->count].light.ptr = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x22C, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
        list->lights[list->count].flags |= 0x40000000;
        list->lights[list->count].flags |= 0x20000000;
        list->lights[list->count].flags |= 0x08000000;
        list->lights[list->count].light.ptr = data;
        list->count++;
        if (list->count >= 32) {
            OSPanic("bg_for.c", 0x234, "SPOT LIGHT OVER!");
        }
        break;
    }
    return 1;
}
/* fzgx:end fn_1_DCBF4 */
