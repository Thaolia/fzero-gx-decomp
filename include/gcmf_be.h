#ifndef GCMF_BE_H
#define GCMF_BE_H

#include "fzgx_endian.h"

/* GCMF models (avdisp, GMA files) stay big-endian in memory on the host: the bounding sphere is read
 * through these. Under MWCC they are the plain accesses; elsewhere the centre (+8, three floats) is
 * copied into a scratch Vec3 that the callee (frustum test, sort index, matrix translate) consumes
 * before the next call, and the radius (+0x14) is assembled bytewise. `m` is the model address: an uptr, or a
 * u8 * (cast the argument at the site; the original text adds the offset to it). */
#ifdef __MWERKS__
#define GCMF_CENTER(m) ((void *)((m) + 8))
#define GCMF_RADIUS(m) (*(f32 *)((m) + 0x14))
/* the centre as the bare sum, for a struct copy `*(T *)GCMF_CENTER_SUM(m)` (a void * step changes MWCC's registers) */
#define GCMF_CENTER_SUM(m) ((m) + 8)
/* the same for a pointer to a struct view of the model: the original member accesses */
#define GCMF_CENTER_OF(p, member) (&(p)->member)
#define GCMF_RADIUS_OF(p, member) ((p)->member)
/* the centre member itself, as a value of type T */
#define GCMF_CENTER_VAL(T, p, member) ((p)->member)
#else
struct GcmfBeVec3 { f32 x, y, z; };
static struct GcmfBeVec3 gcmf_be_center_copy;
static inline void *gcmf_be_center(const void *model) {
    const u8 *p = (const u8 *)model + 8;
    gcmf_be_center_copy.x = FZGX_BE_F32_LOAD(p);
    gcmf_be_center_copy.y = FZGX_BE_F32_LOAD(p + 4);
    gcmf_be_center_copy.z = FZGX_BE_F32_LOAD(p + 8);
    return &gcmf_be_center_copy;
}
#define GCMF_CENTER(m) gcmf_be_center((const void *)(m))
#define GCMF_RADIUS(m) FZGX_BE_F32_LOAD((const u8 *)(m) + 0x14)
#define GCMF_CENTER_SUM(m) gcmf_be_center((const void *)(m))
#define GCMF_CENTER_OF(p, member) gcmf_be_center((const void *)(p))
#define GCMF_RADIUS_OF(p, member) GCMF_RADIUS(p)
#define GCMF_CENTER_VAL(T, p, member) (*(T *)gcmf_be_center((const void *)(p)))
#endif

#endif /* GCMF_BE_H */
