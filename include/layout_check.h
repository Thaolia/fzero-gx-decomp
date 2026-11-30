#ifndef LAYOUT_CHECK_H
#define LAYOUT_CHECK_H

/* Compile-time layout checks for owned types. They declare array typedefs
 * only, so they emit no code or data under MWCC: a wrong size or offset is
 * a negative array bound and fails the compile. */
#define LAYOUT_CHECK_JOIN2(a, b) a##b
#define LAYOUT_CHECK_JOIN(a, b) LAYOUT_CHECK_JOIN2(a, b)
/* A field's offset as an integer constant expression. GCC and clang do not fold the null-pointer
 * form into one, so there the bound would be a variably modified array that checks nothing. */
#ifdef __MWERKS__
#define LAYOUT_OFFSETOF(T, field) ((unsigned long)&((T *)0)->field)
#else
#define LAYOUT_OFFSETOF(T, field) __builtin_offsetof(T, field)
#endif
/* The sizes and offsets are retail's 32-bit layout. They hold wherever pointers are 4 bytes
 * (MWCC, or a port built with -m32); with wider pointers a type that holds one cannot have
 * retail's layout, so the checks are skipped there (disc data must not be read into such types
 * by memcpy on those targets). */
#if defined(__MWERKS__) || (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4)
#define CHECK_SIZE(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__) \
        [(LAYOUT_OFFSETOF(T, field) == offset) ? 1 : -1]
#else
#define CHECK_SIZE(T, size) typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__)[1]
#endif

/* For types without pointers, whose layout is retail's on every target (disc data, the 0xB4-byte
 * car descriptors): checked everywhere. */
#define CHECK_SIZE_FIXED(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_fixed_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET_FIXED(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_fixed_, T), __LINE__) \
        [(LAYOUT_OFFSETOF(T, field) == offset) ? 1 : -1]

#endif
