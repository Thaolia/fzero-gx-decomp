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
#define FZGX_BE16_FIELD(lv) (lv)
#define FZGX_BE16S_FIELD(lv) (lv)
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
#define FZGX_BE16_FIELD(lv) fzgx_be16_load(&(lv))
#define FZGX_BE16S_FIELD(lv) ((s16)fzgx_be16_load(&(lv)))
#endif

/* Three floats (x, y, z members) between a big-endian model buffer and host data. The original code
 * copies the struct; component-wise accesses schedule differently under MWCC. */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: the struct copy */
#define FZGX_BE_VEC3_LOAD(dst, src) (*(dst) = *(src))
#define FZGX_BE_VEC3_STORE(dst, src) (*(dst) = *(src))
/* Three words copied between a big-endian buffer and host data (either direction: the swap is its own
 * inverse); T is the 12-byte struct the original copies as a whole. */
#define FZGX_BE_WORD3_COPY(T, dst, src) (*(T *)(dst) = *(const T *)(src))
/* the same for two struct lvalues of one 12-byte type */
#define FZGX_BE_WORD3_ASSIGN(dst, src) ((dst) = (src))
#else
#define FZGX_BE_WORD3_ASSIGN(dst, src) FZGX_BE_WORD3_COPY(void, &(dst), &(src))
#define FZGX_BE_WORD3_COPY(T, dst, src) \
    do { FZGX_BE32_STORE((u32 *)(dst) + 0, ((const u32 *)(src))[0]); FZGX_BE32_STORE((u32 *)(dst) + 1, ((const u32 *)(src))[1]); \
         FZGX_BE32_STORE((u32 *)(dst) + 2, ((const u32 *)(src))[2]); } while (0)
#define FZGX_BE_VEC3_LOAD(dst, src) \
    do { (dst)->x = FZGX_BE_F32_LOAD(&(src)->x); (dst)->y = FZGX_BE_F32_LOAD(&(src)->y); (dst)->z = FZGX_BE_F32_LOAD(&(src)->z); } while (0)
#define FZGX_BE_VEC3_STORE(dst, src) \
    do { FZGX_BE_F32_STORE(&(dst)->x, (src)->x); FZGX_BE_F32_STORE(&(dst)->y, (src)->y); FZGX_BE_F32_STORE(&(dst)->z, (src)->z); } while (0)
#endif

/* A retail data word written as a number (`0x8080`, `0x63757374`) in an initialiser whose bytes are also read
 * through a narrower view (s16/u8/char). Under MWCC and on a big-endian target it is the literal itself; on a
 * little-endian host it is byte-swapped so the object holds retail's bytes. Pointers and floats stay words. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_BE32_WORD(x) (x)
#else
#define FZGX_BE32_WORD(x) ((u32)__builtin_bswap32(x))
#endif

/* Two s16/u16 values written as one `0xAAAABBBB` word in an initialiser read back as two halfwords: `first` is
 * the halfword at the lower address. Same literal as `(first << 16) | second` under MWCC and on a big-endian
 * target; on a little-endian host the halfwords swap places so each field reads its own value. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_S16_PAIR(first, second) ((((u32)(first) & 0xFFFF) << 16) | ((u32)(second) & 0xFFFF))
#else
#define FZGX_S16_PAIR(first, second) ((((u32)(second) & 0xFFFF) << 16) | ((u32)(first) & 0xFFFF))
#endif

/* Four bytes `a b c d` of an initialiser (`u8` list, `pad` leaves) that the code reads back as ONE u32/f32 (the
 * big-endian word 0xAABBCCDD): the same four values under MWCC and on a big-endian target, reversed on a
 * little-endian host so the native word read gives retail's number. For a table read both as words and as
 * bytes use FZGX_BE32_WORD on a u32 initialiser instead (it keeps the bytes in retail order). */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_U8_QUAD(a, b, c, d) a, b, c, d
#else
#define FZGX_U8_QUAD(a, b, c, d) d, c, b, a
#endif

/* Four bytes `a b c d` read back as TWO halfwords (a b) and (c d): each halfword's bytes swap on a little-endian
 * host (the byte-list counterpart of FZGX_S16_PAIR). */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_U8_PAIRS(a, b, c, d) a, b, c, d
#else
#define FZGX_U8_PAIRS(a, b, c, d) b, a, d, c
#endif

/* Two bytes `a b` read back as ONE halfword (the single-halfword counterpart of FZGX_U8_PAIRS, for a record whose
 * leading u8 fields stay bytes). */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_U8_PAIR(a, b) a, b
#else
#define FZGX_U8_PAIR(a, b) b, a
#endif

#endif  // FZGX_ENDIAN_H
