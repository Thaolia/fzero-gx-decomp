#include "types.h"
#include "sofdec/mws_player.h"
#pragma dont_inline on

/* --- rel/movie_module/fn_12_3500C.c --- */
// fn_12_3500C: empty in retail (single blr).
void fn_12_3500C(void *player) {
}

/* --- rel/movie_module/fn_12_35010.c --- */
// fn_12_35010: empty in retail (single blr).
void fn_12_35010(void *self, s32 arg1, s32 arg2) {
}

/* --- rel/movie_module/fn_12_35014.c --- */
// fn_12_35014: empty in retail (single blr).
void fn_12_35014(void *self, s32 arg1, s32 arg2) {
}

/* --- rel/movie_module/fn_12_35018.c --- */
extern int fn_12_49AC(void *);

int fn_12_35018(MwsPlayer *self) {
    return fn_12_49AC(self->sfx);
}

/* --- rel/movie_module/fn_12_3503C.c --- */
extern int fn_12_4980(void *);

int fn_12_3503C(MwsPlayer *self) {
    return fn_12_4980(self->sfx);
}
