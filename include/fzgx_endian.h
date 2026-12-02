#ifndef FZGX_ENDIAN_H
#define FZGX_ENDIAN_H

#include "types.h"

/* Big-endian access to disc data and to bytes the game builds in a fixed order. The console reads
 * memory big-endian, so retail code does it with plain word/halfword loads and stores; a
 * little-endian host must assemble the bytes itself. Under MWCC these are the plain accesses
 * (macros only: an inline function in a header shifts MWCC's anonymous literal numbering in
 * every includer, see include/ppc_ops.h). */

#ifdef __MWERKS__
#define FZGX_BE32_LOAD(p) (*(u32 *)(p))
#define FZGX_BE16_LOAD(p) (*(u16 *)(p))
#define FZGX_BE16S_LOAD(p) (*(s16 *)(p))
#define FZGX_BE32_STORE(p, v) (*(u32 *)(p) = (v))
#define FZGX_BE32_XOR(p, v) (*(u32 *)(p) ^= (v))
#define FZGX_BE16_STORE(p, v) (*(u16 *)(p) = (v))
#define FZGX_BE_F32_LOAD(p) (*(f32 *)(p))
#define FZGX_BE_F32_STORE(p, v) (*(f32 *)(p) = (v))
/* Member read: the plain lvalue under MWCC (taking its address would change the code). */
#define FZGX_BE32_FIELD(lv) (lv)
#else
static inline u32 fzgx_be32_load(const void *p) {
    const u8 *b = (const u8 *)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
}

static inline u16 fzgx_be16_load(const void *p) {
    const u8 *b = (const u8 *)p;
    return (u16)((b[0] << 8) | b[1]);
}

static inline void fzgx_be32_store(void *p, u32 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 24);
    b[1] = (u8)(v >> 16);
    b[2] = (u8)(v >> 8);
    b[3] = (u8)v;
}

static inline void fzgx_be16_store(void *p, u32 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 8);
    b[1] = (u8)v;
}

static inline f32 fzgx_be_f32_load(const void *p) {
    union { u32 w; f32 f; } u;
    u.w = fzgx_be32_load(p);
    return u.f;
}

static inline void fzgx_be_f32_store(void *p, f32 v) {
    union { u32 w; f32 f; } u;
    u.f = v;
    fzgx_be32_store(p, u.w);
}

#define FZGX_BE32_LOAD(p) fzgx_be32_load(p)
#define FZGX_BE16_LOAD(p) fzgx_be16_load(p)
#define FZGX_BE16S_LOAD(p) ((s16)fzgx_be16_load(p))
#define FZGX_BE32_STORE(p, v) fzgx_be32_store((p), (v))
#define FZGX_BE32_XOR(p, v) fzgx_be32_store((p), fzgx_be32_load(p) ^ (u32)(v))
#define FZGX_BE16_STORE(p, v) fzgx_be16_store((p), (v))
#define FZGX_BE_F32_LOAD(p) fzgx_be_f32_load(p)
#define FZGX_BE_F32_STORE(p, v) fzgx_be_f32_store((p), (v))
#define FZGX_BE32_FIELD(lv) fzgx_be32_load(&(lv))
#endif

/* A retail data word written as a number (`0x8080`, `0x63757374`) in an initialiser whose bytes are also read
 * through a narrower view (s16/u8/char). Under MWCC and on a big-endian target it is the literal itself; on a
 * little-endian host it is byte-swapped so the object holds retail's bytes. Pointers and floats stay words. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_BE32_WORD(x) (x)
#else
#define FZGX_BE32_WORD(x) ((u32)__builtin_bswap32(x))
#endif

#endif  // FZGX_ENDIAN_H
