#include "types.h"
#include "sofdec/mws_player.h"

/* --- rel/movie_module/fn_12_3412C.c --- */
extern int fn_12_21AE4(void *movie, void *arg);

typedef MwsPlayer MovieModule_u1;

int fn_12_3412C(MovieModule_u1 *self, void *arg) {
    return fn_12_21AE4(self->sfd, arg);
}

/* --- rel/movie_module/fn_12_34150.c --- */
typedef MwsPlayer MovieModule_u2;

extern void fn_12_21B70(void *movie, void *arg0, void *arg1);

void fn_12_34150(MovieModule_u2 *module, void *arg0, void *arg1) {
    fn_12_21B70(module->sfd, arg0, arg1);
}

/* --- rel/movie_module/fn_12_34174.c --- */
/* --- rel/movie_module/fn_12_34174.c --- */
extern int fn_12_219E8(void *);

s32 fn_12_34174(MovieModule_u1 *self) {
    return fn_12_219E8(self->sfd);
}

/* --- rel/movie_module/fn_12_34198.c --- */
extern void fn_12_21A64(void *movie, void *arg);

void fn_12_34198(MovieModule_u1 *module, void *arg) {
    fn_12_21A64(module->sfd, arg);
}
