#include "types.h"
#include "sofdec/sfx.h"

/* --- rel/movie_module/fn_12_34A8.c --- */
void fn_12_34A8(SFXAlphaObject *self, u32 *value_c, u32 *value_10, u32 *value_8) {
    *value_8 = self->mode;
    *value_c = self->low;
    *value_10 = self->high;
}

/* --- rel/movie_module/fn_12_34C4.c --- */
void fn_12_34C4(SFXAlphaObject *self, u32 value4, u32 value5, u32 value8) {
    self->mode = value8;
    self->low = value4;
    self->high = value5;
    self->changed = 1;
}

/* --- rel/movie_module/fn_12_34DC.c --- */
int fn_12_34DC(SFXAlphaObject *module) {
    return module->changed;
}

/* --- rel/movie_module/fn_12_34E4.c --- */
extern void fn_12_3B65C(void *);

void fn_12_34E4(void *arg0, void *arg1, void *arg2) {
    fn_12_3B65C(arg2);
}

/* --- rel/movie_module/fn_12_3508.c --- */
extern void fn_12_3BEF0(s32 mode, s32 lo, s32 hi, f32 *tbl);

void fn_12_3508(SFXAlphaObject *module, s32 adjustment, f32 *arg2) {
    fn_12_3BEF0(module->mode, module->low, module->high, arg2);
    module->changed = 0;
}

/* --- rel/movie_module/fn_12_354C.c --- */
extern SFXAlphaPool lbl_12_bss_4C0;

void fn_12_354C(SFXAlphaObject *module) {
    if (module != 0) {
        module->active = 0;
        lbl_12_bss_4C0.count -= 1;
    }
}

/* --- rel/movie_module/fn_12_3570.c --- */
static inline SFXAlphaObject *find_object(void) {
    SFXAlphaObject *cur = lbl_12_bss_4C0.objects;
    int i;
    for (i = 0; i < lbl_12_bss_4C0.max_objects; i++) {
        if (cur->active == 0) {
            return cur;
        }
        cur++;
    }
    return 0;
}

#pragma opt_dead_assignments off
SFXAlphaObject *fn_12_3570(void) {
    int fzgx_value;
    SFXAlphaObject *obj = find_object();
    if (obj != 0) {
        obj->mode = 0;
        fzgx_value = 0x1f;
        obj->low = fzgx_value;
        obj->high = 0x64;
        obj->changed = 1;
        lbl_12_bss_4C0.count += 1;
        obj->active = 1;
    }
    return obj;
}
#pragma opt_dead_assignments reset
