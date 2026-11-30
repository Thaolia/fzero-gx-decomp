#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef signed short s16;
/* MWCC types the retail code with long: int gives different register allocation
 * (measured 2026-11-28, 117 objects change). Other compilers get int so the
 * 32-bit types stay 32-bit on LP64 targets. */
#ifdef __MWERKS__
typedef signed long s32;
typedef unsigned long u32;
#else
typedef signed int s32;
typedef unsigned int u32;
#endif
/* Integers that hold an address. Under MWCC they are the same types as s32/u32,
 * so retail codegen cannot change; elsewhere they are pointer-sized. */
#ifdef __MWERKS__
typedef signed long sptr;
typedef unsigned long uptr;
#else
typedef __INTPTR_TYPE__ sptr;
typedef __UINTPTR_TYPE__ uptr;
#endif
/* The retail-matching build (MWCC). Per-function units carry private copies of
 * their TU's data and literal-pool primers so MWCC reproduces retail section
 * layout; those copies are build-only constructs and sit under this macro, so
 * any other compiler sees one declaration per object. */
#if defined(__MWERKS__) && !defined(FZGX_PORTABLE)
#define FZGX_MATCHING 1
#endif
typedef signed long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;
typedef unsigned long size_t;

#ifndef NULL
#define NULL ((void *)0)
#endif
#define TRUE 1
#define FALSE 0

#endif
