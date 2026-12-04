#ifndef REL_MAIN_REL_OBJPUT_GCMF_H
#define REL_MAIN_REL_OBJPUT_GCMF_H

#include "types.h"
#include "fzgx_endian.h"
#include "rel/main_rel/objput_node.h"

/* The queued objects are GCMF models, big-endian in memory: the sphere (+8, +0x14) and the two counts
 * (+0x1A, +0x1C) are read through these (the plain members under MWCC). The host position is a
 * scratch copy, consumed by the callee before the next call. Same text as objput.c's (USA) and used by
 * font_d_regional.c (PAL/JP). */
#ifdef __MWERKS__
#define OBJPUT_POS(obj) (&(obj)->pos)
#define OBJPUT_RADIUS(obj) ((obj)->radius)
#define OBJPUT_COUNT_1A(obj) ((obj)->unk_1A)
#define OBJPUT_COUNT_1C(obj) ((obj)->unk_1C)
#else
static ObjPutVec objput_pos_copy;
static inline ObjPutVec *objput_pos(ObjPutObject *obj) {
    FZGX_BE_VEC3_LOAD(&objput_pos_copy, &obj->pos);
    return &objput_pos_copy;
}
#define OBJPUT_POS(obj) objput_pos(obj)
#define OBJPUT_RADIUS(obj) FZGX_BE_F32_LOAD(&(obj)->radius)
#define OBJPUT_COUNT_1A(obj) FZGX_BE16_LOAD(&(obj)->unk_1A)
#define OBJPUT_COUNT_1C(obj) FZGX_BE16_LOAD(&(obj)->unk_1C)
#endif

#endif  // REL_MAIN_REL_OBJPUT_GCMF_H
