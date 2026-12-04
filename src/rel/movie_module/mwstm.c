#include "types.h"
extern s32 fn_8004AEE4(void *stream);
extern void fn_8004AD84(void *stream);
extern void fn_8004B0EC(void *);
extern s32 fn_8004ADF4(uptr stream);
extern void fn_8004AC04(void *stream, int end_sector);
extern void fn_8004B180(void *stream, const char *filename, void *directory, s32 offset, s32 sectors);
extern void fn_8004B1DC(void *stream);
extern void *fn_8004B4E0(void *source, s32 kind);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
extern void fn_8004A550(void *);
#else
extern s32 fn_8004A550(void *data, s32 value4, s32 value5);
#endif

/* fzgx:begin fn_12_34E90 */
/* --- rel/movie_module/fn_12_34E90.c --- */

s32 fn_12_34E90(void *stream) {
    return fn_8004AEE4(stream);
}
/* fzgx:end fn_12_34E90 */

/* fzgx:begin fn_12_34EB0 */
/* --- rel/movie_module/fn_12_34EB0.c --- */

void fn_12_34EB0(void *arg) {
    fn_8004AD84(arg);
    fn_8004B0EC(arg);
}
/* fzgx:end fn_12_34EB0 */

/* fzgx:begin fn_12_34EE4 */
/* --- rel/movie_module/fn_12_34EE4.c --- */

s32 fn_12_34EE4(void *stream) {
    return fn_8004ADF4((uptr)stream);
}
/* fzgx:end fn_12_34EE4 */

/* fzgx:begin fn_12_34F04 */
/* --- rel/movie_module/fn_12_34F04.c --- */

void fn_12_34F04(void *stream, const char *filename, void *directory, int offset, int end_position) {
    fn_8004B0EC(stream);
    fn_8004B180(stream, filename, directory, offset, end_position);
    fn_8004AC04(stream, end_position);
}
/* fzgx:end fn_12_34F04 */

/* fzgx:begin fn_12_34F64 */
#pragma dont_inline on

/* --- rel/movie_module/fn_12_34F64.c --- */
/* --- rel/movie_module/fn_12_34F64.c --- */

void fn_12_34F64(void *stream) {
    fn_8004B1DC(stream);
}
/* fzgx:end fn_12_34F64 */

/* fzgx:begin fn_12_34F84 */
/* --- rel/movie_module/fn_12_34F84.c --- */

void *fn_12_34F84(void *sj) {
    return fn_8004B4E0(sj, 0);
}
/* fzgx:end fn_12_34F84 */

/* fzgx:begin fn_12_34FA8 */
/* --- rel/movie_module/fn_12_34FA8.c --- */

/* Retail's fn_12_34FA8 takes only the stream and leaves r4/r5 as its caller (fn_12_3A384) passed them,
   which fn_8004A550 reads as the stream's minimum size and read size (0, 0 there stops every read). */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
#define MWSTM_BUFFER_PARAMS
#define MWSTM_BUFFER_ARGS
#else
#define MWSTM_BUFFER_PARAMS , s32 minimum_size, s32 read_size
#define MWSTM_BUFFER_ARGS , minimum_size, read_size
#endif
void fn_12_34FA8(void *arg MWSTM_BUFFER_PARAMS) {
    if (arg != 0) {
        fn_8004A550(arg MWSTM_BUFFER_ARGS);
    }
}
/* fzgx:end fn_12_34FA8 */

/* fzgx:begin fn_12_34FD0 */
/* --- rel/movie_module/fn_12_34FD0.c --- */

s32 fn_12_34FD0(void *stream) {
    u32 t0;
    t0 = fn_8004AEE4(stream);
    return ((u32)__cntlzw((4 - t0)) >> 5);
}
/* fzgx:end fn_12_34FD0 */

/* fzgx:begin fn_12_34FFC */
/* --- rel/movie_module/fn_12_34FFC.c --- */
// fn_12_34FFC: returns a constant.
int fn_12_34FFC(void) {
    return 0;
}
/* fzgx:end fn_12_34FFC */

/* fzgx:begin fn_12_35004 */
/* --- rel/movie_module/fn_12_35004.c --- */
// fn_12_35004: returns a constant.
int fn_12_35004(void) {
    return 0;
}
/* fzgx:end fn_12_35004 */
