#include "types.h"
#include "sofdec/mwsfd.h"
#pragma readonly_strings on

extern void MWSFSVM_Error(const char *format, ...);
extern s32 fn_800570DC(void *lsc, const char *filename);
extern s32 fn_12_3A36C(void *object);
extern void fn_80056730(uptr arg0, u32 arg1);
extern int fn_12_23280(void *arg0);
extern void fn_800567EC(uptr arg0, u32 arg1);
extern s32 fn_80056C20(uptr arg0);
u8 lbl_12_bss_1B780[288];
extern s32 fn_8004F818(s32 arg0, s32 arg1, char *arg2, u32 *arg3, u32 *arg4, u32 *arg5);
extern s32 fn_80056E9C(void *lsc, const char *filename, void *directory, s32 offset, s32 sector_count);
extern s32 fn_80056BE0(void *lsc);
extern s32 fn_80056B50(void* movies, int index);
struct LSCObject;
extern uptr fn_80056A50(struct LSCObject *lsc, s32 id);
extern void fn_80056CD0(void *);
extern void fn_12_3916C(MwsPlayer *, void *);
extern void fn_12_38DC8(MwsPlayer *);
extern void LSC_Start(void *);
extern void fn_12_3858C(MwsPlayer *);

/* fzgx:begin fn_12_341E4 */
#pragma use_lmw_stmw on
/* --- rel/movie_module/fn_12_341E4.c --- */

void fn_12_341E4(MwsPlayer *movie, int value) {
    if (fn_12_3A36C(movie) == 0) {
        MWSFSVM_Error("E1122642: mwPlyLinkStm: handle is invalid.");
    } else {
        void *field = movie->sfd;

        if (movie->concat_play == 1 && value == 0) {
            movie->concat_stopped = 1;
        }
        if ((s8)movie->concat_play == 0 && value == 1 &&
            fn_12_23280(field) != 0) {
            MWSFSVM_Error("E99072101 mwPlyLinkStm: can't link stream");
        }
        movie->concat_play = value;
    }
}
/* fzgx:end fn_12_341E4 */

/* fzgx:begin fn_12_3428C */
/* --- rel/movie_module/fn_12_3428C.c --- */


void fn_12_3428C(MwsPlayer *arg0, u32 value) {
    if (arg0->loader != 0) {
    fn_800567EC((uptr)arg0->loader, value);
    }
}
/* fzgx:end fn_12_3428C */

/* fzgx:begin fn_12_342B8 */
/* --- rel/movie_module/fn_12_342B8.c --- */

int fn_12_342B8(void *loader) {
    u32 t0;
    t0 = fn_80056C20((uptr)loader);
    return ((u32)__cntlzw((3 - t0)) >> 5);
}
/* fzgx:end fn_12_342B8 */

/* fzgx:begin fn_12_342E4 */
const char *fn_12_342E4(MwsPlayer *player, int index) {
    if (!fn_12_3A36C(player)) {
        MWSFSVM_Error("E1122637: mwPlyGetSlFname: handle is invalid.");
        return 0;
    }

    if (index >= fn_80056BE0(player->loader)) {
        return 0;
    }

    if (index < 0) {
        MWSFSVM_Error("E10821B : Invalid value of stm_no : %d", index);
        return 0;
    }

    return (const char *)fn_80056A50((struct LSCObject *)player->loader, fn_80056B50(player->loader, index));
}
/* fzgx:end fn_12_342E4 */

/* fzgx:begin fn_12_34390 */


void fn_12_34390(MwsPlayer *module, s32 arg1, s32 arg2) {
    void * fzgx_live_;
    void (*fzgx_live)(SJ *);
    
    void *movies;
    MwsPlayer *current;
    int z;
    int y;
    int x;
    void *field;

    

    if (!fn_12_3A36C(module)) {
        MWSFSVM_Error(((char *)"E1122632: mwPlyStartAfsLp: handle is invalid."));
        return;
    }

    fn_80056CD0((module->loader));

    if (!fn_12_3A36C(module)) {
        MWSFSVM_Error(((char *)"E1122636: mwPlyEntryAfs: handle is invalid."));
    } else {
        movies = module->loader;
        if (!fn_8004F818(arg1, arg2, (char *)(u8 *)(lbl_12_bss_1B780), (u32 *)(int *)(&x), (u32 *)(int *)(&y), (u32 *)(int *)(&z))) {
            fn_80056E9C(movies, (const char *)lbl_12_bss_1B780, (void *)(uptr)x, y, z);
        } else {
            MWSFSVM_Error(((char *)"E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d"), arg1, arg2);
        }
    }

    if (!fn_12_3A36C(module)) {
        MWSFSVM_Error(((char *)"E1122641: mwPlySetLpFlg: handle is invalid."));
    } else {
        fn_80056730( (uptr)(void *)(module->loader), 1);
    }

    if (!fn_12_3A36C(module)) {
        MWSFSVM_Error(((char *)"E1122634: mwPlyStartSeamless: handle is invalid."));
        return;
    }

    current = (MwsPlayer *)(uptr)module;
    if (!fn_12_3A36C(module)) {
        MWSFSVM_Error(((char *)"E1122642: mwPlyLinkStm: handle is invalid."));
    } else {
        field = module->sfd;
        if (module->concat_play == 0 && fn_12_23280(field) != 0) {
            MWSFSVM_Error(((char *)"E99072101 mwPlyLinkStm: can't link stream"));
        }
        module->concat_play = 1;
    }

    fn_12_3916C(current, current->input_sj);
    fn_12_38DC8(current);
    fzgx_live_ = current->loader;
    LSC_Start(fzgx_live_);

    if (current->supply_sj != 0) {
        SJ *object = current->supply_sj;
        fzgx_live = object->interface->reset;
        fzgx_live(object);
    }
    fn_12_3858C(current);
}
/* fzgx:end fn_12_34390 */

/* fzgx:begin fn_12_3454C */
/* --- rel/movie_module/fn_12_3454C.c --- */

void fn_12_3454C(MwsPlayer *self, s32 arg1, s32 arg2) {
    u32 value_10;
    u32 value_0c;
    u32 value_08;

    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error("E1122636: mwPlyEntryAfs: handle is invalid.");
    } else {
        void *movie = self->loader;

        if (fn_8004F818(arg1, arg2, (char *)(u8 *)((((u8 *)&lbl_12_bss_1B780))),
                        &value_10, &value_0c, &value_08) == 0) {
            fn_80056E9C(movie, (const char *)(((u8 *)&lbl_12_bss_1B780)),
                        (void *)(uptr)value_10, value_0c, value_08);
        } else {
            MWSFSVM_Error("E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d", arg1, arg2);
        }
    }
}
/* fzgx:end fn_12_3454C */

/* fzgx:begin fn_12_34610 */
/* --- rel/movie_module/fn_12_34610.c --- */

void fn_12_34610(MwsPlayer *module) {
    fn_80056BE0(module->loader);
}
/* fzgx:end fn_12_34610 */

/* fzgx:begin fn_12_34634 */
void fn_12_34634(MwsPlayer *self) {
    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error("E1122635: mwPlyReleaseSeamless: handle is invalid.");
    } else {
        if (fn_12_3A36C((void *)self) == 0) {
            MWSFSVM_Error("E1122642: mwPlyLinkStm: handle is invalid.");
        } else {
            if (self->concat_play == 1) {
                self->concat_stopped = 1;
            }
            self->concat_play = 0;
        }
    }
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_34634 */

/* fzgx:begin fn_12_346BC */


void fn_12_346BC(uptr arg0) {
    MwsPlayer *player = (MwsPlayer *)arg0;
    
    uptr v0;
    u32 t0;
    u32 t2;
    s32 t5;
    u32 t7;
    
    t0 = ((u32)fn_12_3A36C((void *)arg0));
    v0 = t0;
    if ((s32)t0 == 0) {
    v0 = (uptr)(((u8 *)"E1122631: mwPlyReleaseLp: handle is invalid."));
    MWSFSVM_Error((const char *)(uptr)v0);
    } else {
    v0 = arg0;
    t2 = ((u32)fn_12_3A36C((void *)v0));
    v0 = t2;
    if ((s32)t2 == 0) {
    v0 = (uptr)(((u8 *)"E1122641: mwPlySetLpFlg: handle is invalid."));
    MWSFSVM_Error((const char *)(uptr)v0);
    } else {
    v0 = (uptr)player->loader;
    fn_80056730(v0, 0);
    }
    v0 = arg0;
    t5 = ((u32)fn_12_3A36C((void *)v0));
    v0 = t5;
    if (((0) == ((s32)t5))) {
    v0 = (uptr)(((u8 *)"E1122635: mwPlyReleaseSeamless: handle is invalid."));
    MWSFSVM_Error((const char *)(uptr)v0);
    } else {
    v0 = arg0;
    t7 = ((u32)fn_12_3A36C((void *)v0));
    v0 = t7;
    if ((s32)t7 == 0) {
    v0 = (uptr)(((u8 *)"E1122642: mwPlyLinkStm: handle is invalid."));
    MWSFSVM_Error((const char *)(uptr)v0);
    } else {
    if ((s32)(u8)player->concat_play == 1) {
    player->concat_stopped = 1;
    }
    player->concat_play = 0;
    }
    }
    }
}
/* fzgx:end fn_12_346BC */

/* fzgx:begin fn_12_34798 */


void fn_12_34798(MwsPlayer *self, void *arg) {
    void (* fzgx_live)(SJ *);
    

    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error(((char *)"E1122630: mwPlyStartFnameLp: handle is invalid."));
        return;
    }
    if (arg == 0) {
        MWSFSVM_Error(((char *)"E10915A: mwPlyStartFnameLp: fname is NULL."));
        return;
    }

    fn_80056CD0(self->loader);
    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error(((char *)"E1122633: mwPlyEntryFname: handle is invalid."));
    } else if (arg == 0) {
        MWSFSVM_Error(((char *)"E10915B: mwPlyEntryFname: fname is NULL."));
    } else if (fn_800570DC(self->loader, arg) < 0) {
        self->status = 4;
        MWSFSVM_Error(((char *)"E204021: mwPlyEntryFname: Can't entry file'%s'"), arg);
    } else {
        self->entry_count += 1;
    }

    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error(((char *)"E1122641: mwPlySetLpFlg: handle is invalid."));
    } else {
        fn_80056730( (uptr)(void *)(self->loader), 1);
    }

    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error(((char *)"E1122634: mwPlyStartSeamless: handle is invalid."));
        return;
    }

    {
        MwsPlayer *module = (MwsPlayer *)(uptr)self;

        if (fn_12_3A36C((void *)self) == 0) {
            MWSFSVM_Error(((char *)"E1122642: mwPlyLinkStm: handle is invalid."));
        } else {
            int flag = self->concat_play;
            void *field = self->sfd;

            if (flag == 0 && fn_12_23280(field) != 0) {
                MWSFSVM_Error(((char *)"E99072101 mwPlyLinkStm: can't link stream"));
            }
            self->concat_play = 1;
        }

        fn_12_3916C(module, module->input_sj);
        fn_12_38DC8(module);
        LSC_Start(module->loader);
        if ((module->supply_sj) != 0) {
            fzgx_live = module->supply_sj->interface->reset;
            fzgx_live(module->supply_sj);
        }
        fn_12_3858C(module);
    }
}
/* fzgx:end fn_12_34798 */

/* fzgx:begin fn_12_3496C */


void fn_12_3496C(MwsPlayer *self, u32 arg) {
    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error("E1122641: mwPlySetLpFlg: handle is invalid.");
    } else {
        fn_80056730((uptr)self->loader, arg);
    }
}
/* fzgx:end fn_12_3496C */

/* fzgx:begin fn_12_349CC */




static inline void fn_12_349CC_inner(MwsPlayer *self) {
    void *p;
    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error("E1122642: mwPlyLinkStm: handle is invalid.");
        return;
    }
    p = self->sfd;
    if (self->concat_play == 0) {
        if (fn_12_23280(p) != 0) {
            MWSFSVM_Error("E99072101 mwPlyLinkStm: can't link stream");
        }
    }
    self->concat_play = 1;
}

void fn_12_349CC(MwsPlayer *self) {
    if (fn_12_3A36C((void *)self) == 0) {
        MWSFSVM_Error("E1122634: mwPlyStartSeamless: handle is invalid.");
        return;
    }
    fn_12_349CC_inner(self);
    fn_12_3916C(self, self->input_sj);
    fn_12_38DC8(self);
    LSC_Start(self->loader);
    if (self->supply_sj != 0) {
        self->supply_sj->interface->reset(self->supply_sj);
    }
    fn_12_3858C(self);
}
/* fzgx:end fn_12_349CC */

/* fzgx:begin fn_12_34AB0 */
/* --- rel/movie_module/fn_12_34AB0.c --- */


void fn_12_34AB0(MwsPlayer *self, void *arg) {
    if (fn_12_3A36C(self) == 0) {
        MWSFSVM_Error("E1122633: mwPlyEntryFname: handle is invalid.");
    } else if (arg == 0) {
        MWSFSVM_Error("E10915B: mwPlyEntryFname: fname is NULL.");
    } else if (fn_800570DC(self->loader, arg) < 0) {
        self->status = 4;
        MWSFSVM_Error("E204021: mwPlyEntryFname: Can't entry file'%s'", arg);
    } else {
        self->entry_count++;
    }
}
/* fzgx:end fn_12_34AB0 */
