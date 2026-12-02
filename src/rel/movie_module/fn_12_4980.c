#include "types.h"
#include "sofdec/sfx_handle.h"

/* --- rel/movie_module/fn_12_4980.c --- */
extern s32 fn_12_59C(void *movie, s32 index);

int fn_12_4980(SfxHandle *arg0) {
    return fn_12_59C(arg0->unk_58, arg0->unk_5c);
}

/* --- rel/movie_module/fn_12_49AC.c --- */
extern u32 fn_12_5EC(uptr, u32);

int fn_12_49AC(SfxHandle *arg0) {
    return fn_12_5EC((uptr)arg0->unk_58, arg0->unk_5c);
}

/* --- rel/movie_module/fn_12_49D8.c --- */
int fn_12_49D8(SfxHandle *state) {
    return state->unk_58 != 0;
}

/* --- rel/movie_module/fn_12_49EC.c --- */
void fn_12_49EC(SfxHandle *self, u8 *value_58, s32 value_5c) {
    self->unk_58 = value_58;
    self->unk_5c = value_5c;
}

/* --- rel/movie_module/fn_12_49F8.c --- */
extern void fn_12_63C(void);

void fn_12_49F8(void) {
    fn_12_63C();
}

/* --- rel/movie_module/fn_12_4A18.c --- */
extern void fn_12_65C(void);

void fn_12_4A18(void) {
    fn_12_65C();
}
