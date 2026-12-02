#include "types.h"
#include "sofdec/mwsfd.h"
#include "sofdec/mwsst.h"
#include "fzgx_run.h"

/* The messages of mwSfdPause and its siblings are addressed off lbl_12_rodata_2480 in retail's
 * contiguous string pool; on other targets each reaches the object it lands in. */
#define MWSPLY_MSG_A(access, off) FZGX_RUN_ADDR((access) + 0, (char *)lbl_12_rodata_24D8 + (off))
#define MWSPLY_MSG_B(access, off) FZGX_RUN_ADDR((access) + 0, (char *)lbl_12_rodata_2580 + (off))


struct MwsPauseMessages {
    char unknown_000[0x84];
    char invalid_handle[40];
    char pause_failed[35];
    char padding_0cf;
    char on[3];
    char padding_0d3;
    char off[4];
};

struct MovieModuleMessages {
    u8 unknown_000[0x84];
    char invalid_handle[0x28];
    char pause_failed[0x24];
    char on[3];
    char padding_0d3;
    char off[4];
    u8 unknown_0d8[0x28];
    char finalize_failed[0x4C];
    char start_failed[0x2C];
    char prepare_failed[0x2C];
    char state_failed[0x20];
    char no_player[0x40];
};



extern void MWSFSVM_Error(const void *, ...);
extern f64 lbl_12_rodata_24C8;
extern void fn_12_3A384(MwsPlayer *, u32, u32);
extern s32 fn_12_3A36C(void *object);
extern u8 lbl_12_rodata_24D8[128];
extern void *fn_12_39CA4(void *);
extern u8 lbl_12_rodata_2480[];
extern s32 fn_8004F818(s32 arg0, s32 arg1, char *arg2, u32 *arg3, u32 *arg4, u32 *arg5);
extern u32 fn_12_2D74C(u8 *base, int index, u32 *out);
extern u32 fn_12_38AD0(void);
extern s32 fn_12_38A0C(s32 arg);
extern int fn_12_2AF5C(SfdHandle *handle, int paused);
extern void fn_12_3A888(MwsPlayer *player);
extern char lbl_12_rodata_2558[39];
extern s32 fn_12_2B358(uptr arg0);
extern u8 lbl_12_rodata_2580[240];
extern void fn_12_3B540(void *);
extern void fn_12_34EB0(void *arg);
extern void fn_12_341E4(void *, s32);
extern void fn_80056CD0(void *);
extern u32 *fn_12_38DBC(void);
extern int MWSFCRE_ResetSfdHn(MwsPlayer *player);
extern void fn_12_3B2EC(void *);
extern void fn_12_33A14(void *);
extern void fn_12_353C4(void *);
extern s32 fn_12_35418(void *);
extern void fn_12_353FC(void *);
extern s32 fn_12_2AD88(uptr arg0);
extern void fn_12_3858C(void *);
extern SJ *fn_80057B9C(void *arg0, int arg1);

/* fzgx:begin fn_12_38DC8 */
/* --- rel/movie_module/fn_12_38D94.c --- */
/* --- rel/movie_module/fn_12_38D94.c --- */

/* --- rel/movie_module/fn_12_38DC8.c --- */

void fn_12_38DC8(MwsPlayer *arg0) {
    s32 temp_r5;

    temp_r5 = arg0->input_buffer_size;
    fn_12_3A384(arg0, (u32)((u32) (s32) ((*(f64 *)((u8 *)(&lbl_12_rodata_24C8) + 0)) * (f64) temp_r5)), (u32)temp_r5);
}
/* fzgx:end fn_12_38DC8 */

/* fzgx:begin fn_12_38E24 */
/* --- rel/movie_module/fn_12_38E24.c --- */



typedef void (*MwsUpdateFn)(MwsPlayer *, void *);

void fn_12_38E24(MwsPlayer *movie, s32 arg1, s32 arg2) {
    u32 value0;
    u32 value2;
    u32 value1;

    if (fn_12_3A36C(movie) == 0) {
        MWSFSVM_Error(lbl_12_rodata_24D8);
    } else {
        ((MwsUpdateFn)((void **)movie->interface)[15])(movie, fn_12_39CA4(movie));
        if (fn_8004F818(arg1, arg2, (char *)(void *)(movie->filename), &value0, &value1, &value2) == 0) {
            movie->file_offset = value0;
            movie->file_length = value1;
            movie->file_end_position = value2;
            movie->start_requested = 1;
        } else {
            MWSFSVM_Error((((u8 *)&lbl_12_rodata_2480)));
        }
        movie->start_requested = 1;
    }
}
/* fzgx:end fn_12_38E24 */

/* fzgx:begin mwSfdPause */










void mwSfdPause(MwsPlayer *player, int paused) {
    struct MwsPauseMessages *messages = &(*((struct MwsPauseMessages *)&lbl_12_rodata_2480));

    SfdHandle *sfd;
    int pause_status;
    if (fn_12_3A36C(player) == 0) {
        MWSFSVM_Error((MWSPLY_MSG_A(messages->invalid_handle, 0x2c)));
        return;
    }
    sfd = player->sfd;
    if (player->paused == 0 && paused == 0) {
        return;
    }
    if (((int)fn_12_38AD0()) == 1 && player->create.file_type == 1) {
        if (((int)fn_12_2D74C( (u8 *)(SfdHandle *)(sfd), 6, (u32 *)(int *)(&pause_status))) == 0) {
            if (pause_status == 1) {
                fn_12_3A888(player);
            }
        } else {
            fn_12_3A888(player);
        }
    }
    if (fn_12_2AF5C(sfd, paused) != 0) {
        fn_12_38A0C(-0x136);
        {
            const char *format = MWSPLY_MSG_A(messages->pause_failed, 0x54);
            const char *state = MWSPLY_MSG_A(messages->off, 0x7c);
            if (paused == 1) {
                state = MWSPLY_MSG_A(messages->on, 0x78);
            }
            MWSFSVM_Error(format, state);
        }
    }
    MWSST_Pause(&player->sound, paused);
    player->paused = paused;
}
/* fzgx:end mwSfdPause */

/* fzgx:begin fn_12_3901C */
/* --- rel/movie_module/fn_12_3901C.c --- */


void fn_12_3901C(MwsPlayer *module) {
    void *movie;

    if (fn_12_3A36C(module) == 0) {
        MWSFSVM_Error(lbl_12_rodata_2558);
    } else {
        movie = module->sfd;
        if (movie != 0) {
            fn_12_3A888( (MwsPlayer *)(void *)(module));
            module->status = 0;
            if (fn_12_2B358( (uptr)(void *)(movie)) != 0) {
                fn_12_38A0C(-0x134);
                MWSFSVM_Error(lbl_12_rodata_2580);
            }
            fn_12_3B540(&module->sound);
            movie = module->stream;
            if (movie != 0) {
                fn_12_34EB0(movie);
            }
        }
        fn_12_341E4(module, 0);
        module->entry_count = 0;
        fn_80056CD0(module->loader);
    }
}
/* fzgx:end fn_12_3901C */

/* fzgx:begin fn_12_390E4 */
/* --- rel/movie_module/fn_12_390E4.c --- */

void fn_12_390E4(MwsPlayer *module) {
    void *movie;

    movie = module->sfd;
    if (movie != 0) {
        fn_12_3A888( (MwsPlayer *)(void *)(module));
        module->status = 0;
        if (fn_12_2B358( (uptr)(void *)(movie)) != 0) {
            fn_12_38A0C(-0x134);
            MWSFSVM_Error(lbl_12_rodata_2580);
        }
        fn_12_3B540(&module->sound);
        movie = module->stream;
        if (movie != 0) {
            fn_12_34EB0(movie);
        }
    }
}
/* fzgx:end fn_12_390E4 */

/* fzgx:begin fn_12_3916C */



void fn_12_3916C(MwsPlayer *player, void *arg1) {
    u8 *messages = (u8 *)&lbl_12_rodata_2480;
    SfdHandle *sfd;
    s32 old;
    s32 pause_status;
    const char *state;

    if (fn_12_3A36C(player) == 0) {
        MWSFSVM_Error(MWSPLY_MSG_B((const char *)(messages + 0x120), 0x20));
        return;
    }
    sfd = player->sfd;
    if (sfd != 0) {
        fn_12_3A888( (MwsPlayer *)(void *)(player));
        player->status = 0;
        if (fn_12_2B358( (uptr)(void *)(sfd)) != 0) {
            fn_12_38A0C(-0x134);
            MWSFSVM_Error(MWSPLY_MSG_B((const char *)(messages + 0x100), 0x0));
        }
        fn_12_3B540(&player->sound);
        if (player->stream != 0) {
            fn_12_34EB0(player->stream);
        }
    }
    player->supply_sj = arg1;
    player->supply_mode = 2;
    player->supply_buffer = 0;
    player->supply_buffer_size = 0;
    player->supply_buffer_extra_size = 0;
    fn_12_38DBC();
    if (player->sfd != 0) {
        if (MWSFCRE_ResetSfdHn( (MwsPlayer *)(void *)(player)) != 0) {
            MWSFSVM_Error(MWSPLY_MSG_B((const char *)(messages + 0x14c), 0x4c));
            goto finish; /* shared exit: retail branches to the common finish block */
        }
        fn_12_3B2EC(player);
        fn_12_33A14(player);
        fn_12_353C4(player);
        if (fn_12_35418(player) != 0) {
            MWSFSVM_Error(MWSPLY_MSG_B((const char *)(messages + 0x178), 0x78));
            goto finish; /* shared exit: retail branches to the common finish block */
        }
        fn_12_353FC(player);
    }
    player->field_07C = 0;
    player->field_080 = 0;
    if (fn_12_2AD88((uptr)player->sfd) != 0) {
        fn_12_38A0C(-0x137);
        MWSFSVM_Error(MWSPLY_MSG_B((const char *)(messages + 0x1a4), 0xa4));
    }
    old = player->paused;
    if (fn_12_3A36C(player) == 0) {
        MWSFSVM_Error(MWSPLY_MSG_A((const char *)(messages + 0x84), 0x2c));
    } else {
        sfd = player->sfd;
        if (player->paused != 0 || old != 0) {
            if (((s32)fn_12_38AD0()) == 1 && player->create.file_type == 1) {
                if (((s32)fn_12_2D74C((u8 *)sfd, 6, (u32 *)&pause_status)) == 0) {
                    if (pause_status == 1) {
                        fn_12_3A888( (MwsPlayer *)(void *)(player));
                    }
                } else {
                    fn_12_3A888( (MwsPlayer *)(void *)(player));
                }
            }
            if (fn_12_2AF5C(sfd, old) != 0) {
                const char *state;
                const char *msg;
                fn_12_38A0C(-0x136);
                msg = MWSPLY_MSG_A((const char *)(messages + 0xac), 0x54);
                state = MWSPLY_MSG_A((const char *)(messages + 0xd4), 0x7c);
                if (old == 1) {
                    state = MWSPLY_MSG_A((const char *)(messages + 0xd0), 0x78);
                }
                MWSFSVM_Error(msg, state);
            }
            MWSST_Pause(&player->sound, (s8)old);
            player->paused = (s8)old;
        }
    }
    MWSST_Pause(&player->sound, 1);
    MWSST_StartSj(&player->sound);
    player->field_084 = 0;
    player->concat_stopped = 0;
    player->status = 1;
finish:
    fn_12_3858C(player);
}
/* fzgx:end fn_12_3916C */

/* fzgx:begin fn_12_393F0 */

void fn_12_393F0(MwsPlayer *module, void *arg0, int arg1) {
    SfdHandle * fzgx_live;
    struct MovieModuleMessages *messages = &(*((struct MovieModuleMessages *)&lbl_12_rodata_2480));
    int paused;
    int pause_status;
    SfdHandle *sfd;
    if (fn_12_3A36C(module) == 0) {
        MWSFSVM_Error(MWSPLY_MSG_B(messages->no_player, 0xc4));
        return;
    }
    fzgx_live = module->sfd;
    sfd = fzgx_live;
    if (sfd != 0) {
        fn_12_3A888( (MwsPlayer *)(void *)(module));
        module->status = 0;
        if (fn_12_2B358( (uptr)(void *)(sfd)) != 0) {
            fn_12_38A0C(-0x134);
            MWSFSVM_Error(MWSPLY_MSG_B(messages->finalize_failed, 0x0));
        }
        fn_12_3B540(&module->sound);
        if (module->stream != 0) {
            fn_12_34EB0(module->stream);
        }
    }
    module->memory_sj->interface->destroy(module->memory_sj);
    module->memory_sj = fn_80057B9C(arg0, arg1);
    module->supply_sj = module->memory_sj;
    module->memory_buffer = arg0;
    module->memory_buffer_size = arg1;
    fn_12_38DBC();
    if (module->sfd != 0) {
        if (MWSFCRE_ResetSfdHn((MwsPlayer *)module) != 0) {
            MWSFSVM_Error(MWSPLY_MSG_B(messages->start_failed, 0x4c));
            goto finish; /* Keep the verified branch to finish. */
        }
        fn_12_3B2EC(module);
        fn_12_33A14(module);
        fn_12_353C4(module);
        if (fn_12_35418(module) != 0) {
            MWSFSVM_Error(MWSPLY_MSG_B(messages->prepare_failed, 0x78));
            goto finish; /* Keep the verified branch to finish. */
        }
        fn_12_353FC(module);
    }
    module->field_07C = 0;
    module->field_080 = 0;
    if (fn_12_2AD88( (uptr)(void *)(module->sfd)) != 0) {
        fn_12_38A0C(-0x137);
        MWSFSVM_Error(MWSPLY_MSG_B(messages->state_failed, 0xa4));
    }
    paused = module->paused;
    if (fn_12_3A36C(module) == 0) {
        MWSFSVM_Error(MWSPLY_MSG_A(messages->invalid_handle, 0x2c));
    } else {
        fzgx_live = module->sfd;
        sfd = fzgx_live;
        if (module->paused == 0 && paused == 0) goto start_sound; /* Keep the verified branch to start_sound. */
        if (((s32)fn_12_38AD0()) == 1 && module->create.file_type == 1) {
            if (((int)fn_12_2D74C( (u8 *)(SfdHandle *)(sfd), 6, (u32 *)(int *)(&pause_status))) == 0) {
                if (pause_status == 1) {
                    fn_12_3A888( (MwsPlayer *)(void *)(module));
                }
            } else {
                fn_12_3A888( (MwsPlayer *)(void *)(module));
            }
        }
        if (fn_12_2AF5C(sfd, paused) != 0) {
            fn_12_38A0C(-0x136);
            {
                const char *format = MWSPLY_MSG_A(messages->pause_failed, 0x54);
                const char *state = MWSPLY_MSG_A(messages->off, 0x7c);
                if (paused == 1) {
                    state = MWSPLY_MSG_A(messages->on, 0x78);
                }
                MWSFSVM_Error(format, state);
            }
        }
        MWSST_Pause(&module->sound, paused);
        module->paused = paused;
    }
start_sound:
    MWSST_Pause(&module->sound, 1);
    MWSST_StartSj(&module->sound);
    module->field_084 = 0;
    module->concat_stopped = 0;
    module->status = 1;
finish:
    fn_12_3858C( (void *)(module));
}
/* fzgx:end fn_12_393F0 */
