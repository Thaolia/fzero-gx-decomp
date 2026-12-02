#include "types.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfmpv_work.h"

/* --- rel/movie_module/fn_12_2A9DC.c --- */
extern void fn_12_24970(void *);
extern void fn_12_24950(void *);

SfmpvFrame *fn_12_2A9DC(void *movie, int *result) {
    SfmpvFrame *best;
    int selected;
    SfmpvFrame *entry;
    SfmpvWork *manager;
    int count;
    int i;
    int scratch;
    int replace;

    fn_12_24970(&scratch);
    manager = SFD_MOVIE_MPV(movie);
    best = 0;
    selected = 0;
    count = manager->frame_count;
    entry = manager->frames;
    *result = 0;
    for (i = 0; i < count; i++) {
        if (entry->state == 2 || entry->state == 4) {
            selected++;
            if (best == 0) {
                replace = 1;
            } else if (best->display_time_value > entry->display_time_value) {
                replace = 1;
            } else {
                replace = 0;
            }
            if (replace) {
                best = entry;
            }
        }
        entry++;
    }
    if (selected == 1) {
        if (manager->field_7C != 0) {
            *result = 1;
        } else if (manager->field_80 == 0) {
            best = 0;
        }
    }
    fn_12_24950(&scratch);
    return best;
}

/* --- rel/movie_module/fn_12_2AAD4.c --- */
SfmpvFrame *fn_12_2AAD4(SfmpvFrame *frame) {
    if (frame == 0) { return frame; }
    if (frame->state == 4) {
    frame->state = 2;
    return frame;
    }
    frame->state = 0;
    return frame;
}

/* --- rel/movie_module/fn_12_2AB00.c --- */
SfmpvFrame *fn_12_2AB00(SfmpvFrame *frame) {
    if (frame == 0) { return frame; }
    if (frame->state == 4) {
    frame->state = 3;
    return frame;
    }
    frame->state = 0;
    return frame;
}

/* --- rel/movie_module/fn_12_2AB2C.c --- */
void fn_12_2AB2C(SfmpvFrame *frame) {
    if (frame != 0) {
        frame->state = 4;
    }
}

/* --- rel/movie_module/fn_12_2AB40.c --- */
void fn_12_2AB40(SfmpvFrame *frame) {
    if (frame != 0) {
        frame->state = 2;
    }
}

/* --- rel/movie_module/fn_12_2AB54.c --- */
void fn_12_2AB54(SfmpvFrame *frame) {
    if (frame != 0) {
        frame->state = 0;
    }
}

/* --- rel/movie_module/fn_12_2AB68.c --- */
struct MovieContext {
    u32 words[2];
};

SfmpvFrame *fn_12_2AB68(void *movie) {
    struct MovieContext context;
    int i;
    SfmpvWork *list;
    SfmpvFrame *entry;
    int count;

    fn_12_24970(&context);
    list = SFD_MOVIE_MPV(movie);
    count = list->frame_count;
    entry = list->frames;
    i = 0;
    while (i < count) {
        if (entry->state == 0) {
            entry->state = 1;
            break;
        }
        i++;
        entry++;
    }
    if (i == count) {
        entry = 0;
    }
    fn_12_24950(&context);
    return entry;
}

/* --- rel/movie_module/fn_12_2ABF0.c --- */
int fn_12_2ABF0(void *movie) {
    SfmpvWork *state;
    SfmpvFrame *entry;
    int count;
    int result;
    u8 value[8];

    fn_12_24970(value);
    state = SFD_MOVIE_MPV(movie);
    result = 0;
    count = state->frame_count;
    entry = state->frames;
    while (count > 0) {
        if (entry->state == 2 || entry->state == 4) {
            result++;
        }
        entry++;
        count--;
    }
    if (state->field_7C == 1 && result == 0) {
        result = -1;
    }
    fn_12_24950(value);
    return result;
}

/* --- rel/movie_module/fn_12_2AC80.c --- */
void fn_12_2AC80(void *movie, int value) {
    SFD_MOVIE_MPV(movie)->field_80 = value;
}

/* --- rel/movie_module/fn_12_2AC8C.c --- */
int fn_12_2AC8C(void *module) {
    return SFD_MOVIE_MPV(module)->field_7C;
}

/* --- rel/movie_module/fn_12_2AC98.c --- */
void fn_12_2AC98(void *module) {
    SFD_MOVIE_MPV(module)->field_7C = 1;
}
