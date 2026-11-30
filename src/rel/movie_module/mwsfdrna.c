#include "types.h"

/* --- rel/movie_module/fn_12_3412C.c --- */
extern int fn_12_21AE4(void *movie, void *arg);

typedef struct MovieModule_u1 {
    u8 pad_00[0x40];
    void *field_40;
} MovieModule_u1;

int fn_12_3412C(MovieModule_u1 *self, void *arg) {
    return fn_12_21AE4(self->field_40, arg);
}

/* --- rel/movie_module/fn_12_34150.c --- */
typedef struct MovieModule_u2 {
    u8 pad[0x40];
    void *movie;
} MovieModule_u2;

extern void fn_12_21B70(void *movie, void *arg0, void *arg1);

void fn_12_34150(MovieModule_u2 *module, void *arg0, void *arg1) {
    fn_12_21B70(module->movie, arg0, arg1);
}

/* --- rel/movie_module/fn_12_34174.c --- */
/* --- rel/movie_module/fn_12_34174.c --- */
extern int fn_12_219E8(void *);

s32 fn_12_34174(MovieModule_u1 *self) {
    return fn_12_219E8(self->field_40);
}

/* --- rel/movie_module/fn_12_34198.c --- */
extern void fn_12_21A64(void *movie, void *arg);

void fn_12_34198(MovieModule_u1 *module, void *arg) {
    fn_12_21A64(module->field_40, arg);
}
