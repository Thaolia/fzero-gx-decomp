#ifndef REL_MAIN_REL_SHADOWMAP_H
#define REL_MAIN_REL_SHADOWMAP_H

/* The shadow-map records fn_1_5672C initialises: car.c allocates and walks the array,
 * shadowmap.c fills it. Holds four pointers, so sizeof is 0x4C only under retail's layout. */
#include "types.h"
#include "fzgx_layout.h"
#include "game/vec3.h"
#include "game/main_rel/car_types.h"

typedef Vec3 ShadowVec;

/* The object that casts the shadow. */
typedef struct {
    u32 flags;
    u8 pad_4[0x148];
    f32 mtx[3][4]; /* 0x14C */
    u8 pad_17C[0x40];
    ShadowVec dir; /* 0x1BC */
    f32 dist; /* 0x1C8 */
    u8 pad_1CC[0x8];
    ShadowVec pos; /* 0x1D4 */
} ShadowTarget;

typedef Car ShadowModel;

/* A shadow map (0x4C bytes). */
typedef struct {
    u32 flags;
    u32 state;
    f32 alpha;
    f32 mtx[3][4]; /* 0x0C */
    void *texObj; /* 0x3C */
    void *texBuf; /* 0x40 */
    ShadowModel *model; /* 0x44 */
    ShadowTarget *target; /* 0x48 */
} ShadowMap;

#if FZGX_RETAIL_LAYOUT
typedef char shadowmap_size_check[(sizeof(ShadowMap) == 0x4C) ? 1 : -1];
#endif

#endif
