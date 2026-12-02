#ifndef REL_MAIN_REL_OBJPUT_NODE_H
#define REL_MAIN_REL_OBJPUT_NODE_H

#include "types.h"
#include "layout_check.h"

/* Types of the object put queue shared by objput.c (USA) and font_d_regional.c (PAL/JP): the two TUs
 * allocate, fill and draw the same nodes. They hold pointers, so they are larger on the host: allocate
 * and copy by sizeof, never by the retail sizes asserted below. */

typedef struct {
    f32 x, y, z;
} ObjPutVec;

typedef f32 ObjPutMtx[3][4];

/* The game's shared work block; only the fields this TU uses are named. */
typedef struct {
    u8 unk_0[0xE0];
    ObjPutMtx lights[4];
} ObjPutWork;

typedef struct {
    u8 r, g, b, a;
} ObjPutColor;

/* Render state applied to every queued draw (0x28 bytes). */
typedef struct {
    ObjPutColor color;
    ObjPutColor color2;
    f32 scale;
    s8 zCompareEnable; /* z mode (fn_80074918, called with 1, 3, 1 = enable, LEQUAL, update) */
    u8 zCompareFunc;
    s8 zUpdateEnable;
    u8 unk_F;
    u8 dstAlphaEnable;
    u8 dstAlpha;
    u8 fogEnable;
    u8 fogType;
    ObjPutColor fogColor;
    f32 fogStart;
    f32 fogEnd;
    uptr unk_20; /* material hook (AvMaterialHook) */
    void *unk_24;
} ObjPutState;

/* The object being drawn: a sphere tested against the frustum. */
typedef struct {
    u8 unk_0[8];
    ObjPutVec pos;
    f32 radius;
    u8 unk_18[2];
    u16 unk_1A;
    u16 unk_1C;
} ObjPutObject;

/* A queued draw: an ord_tbl node followed by the state captured when it was queued. */
typedef struct ObjPutNode {
    struct ObjPutNode *next;
    void (*drawFunc)(struct ObjPutNode *);
    ObjPutObject *obj;
    ObjPutMtx mtx;
    u16 unk_3C;
    ObjPutState state;
    ObjPutMtx *lights[4];
} ObjPutNode;

typedef void (*ObjPutCallback)(ObjPutObject *obj, void *arg0, void *arg1);

/* A queued draw that calls back into the caller. */
typedef struct {
    ObjPutNode node;
    void *arg0;
    void *arg1;
    ObjPutCallback callback;
} ObjPutCallbackNode;

CHECK_SIZE(ObjPutState, 0x28);
CHECK_SIZE(ObjPutNode, 0x78);
CHECK_SIZE(ObjPutCallbackNode, 0x84);

#endif
