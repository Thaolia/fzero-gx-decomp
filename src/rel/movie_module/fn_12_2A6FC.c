#include "types.h"
#include "sofdec/sfd_mpv_defaults.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfmpv_work.h"


/* --- rel/movie_module/fn_12_2A6FC.c --- */
typedef struct MovieParams {
    u32 field0;
    u32 field1;
    u32 field2;
    u32 field3;
    u32 field4;
    u32 field5;
    u32 field6;
    s32 field7;
    u32 field8;
} MovieParams;

typedef struct MovieSize {
    uptr width;
    uptr height;
} MovieSize;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base.
 * Outside MWCC the range is the one object defined in sfd_mpv.c. */
#ifdef __MWERKS__
u32 lbl_12_bss_96A0;
uptr lbl_12_bss_96A0__fzgx_offset_4[16];
MovieSize lbl_12_bss_96A0__fzgx_offset_44;
MovieParams lbl_12_bss_96A0__fzgx_offset_4C;
#else
#define lbl_12_bss_96A0__fzgx_offset_4 (lbl_12_bss_96A0.buffers)
#define lbl_12_bss_96A0__fzgx_offset_44 (*(MovieSize *)lbl_12_bss_96A0.pair)
#define lbl_12_bss_96A0__fzgx_offset_4C (lbl_12_bss_96A0.info)
#endif

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_12_bss_96A0;
    s = *(u8 *)&lbl_12_bss_96A0__fzgx_offset_4;
    s = *(u8 *)&lbl_12_bss_96A0__fzgx_offset_44;
    s = *(u8 *)&lbl_12_bss_96A0__fzgx_offset_4C;
}
#pragma section code_type ".text"

#ifdef __MWERKS__
typedef MovieParams MovieDescription;
#else
typedef SfdMpvInfo MovieDescription;
#endif

void fn_12_2A6FC(MovieParams *arg0, MovieSize *arg1, uptr *arg2) {
    MovieDescription *params = &lbl_12_bss_96A0__fzgx_offset_4C;
    MovieSize *size = &lbl_12_bss_96A0__fzgx_offset_44;
    uptr *dst = lbl_12_bss_96A0__fzgx_offset_4;
    uptr *src = arg2;
    s32 i;

#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    lbl_12_bss_96A0__fzgx_offset_4C = *arg0;
    params->field4 = 0;
    params->field8 = 0;
#else
    /* the description holds addresses, so it is wider than the 9-word parameter block */
    params->field00 = arg0->field0;
    params->field04 = arg0->field1;
    params->field08 = arg0->field2;
    params->field0c = arg0->field3;
    params->buf0 = 0;
    params->field14 = arg0->field5;
    params->field18 = arg0->field6;
    params->count = arg0->field7;
    params->buf1 = 0;
#endif
    lbl_12_bss_96A0__fzgx_offset_44.width = (arg1->width + 31) & ~31;
    size->height = (arg1->height + 31) & ~31;

    for (i = 0; i < 16; i++) {
        if (i < arg0->field7) {
            dst[0] = (src[0] + 31) & ~31;
        } else {
            dst[0] = 0;
        }
        src++;
        dst++;
    }
}

/* --- rel/movie_module/fn_12_2A85C.c --- */
extern void fn_12_24970(void *arg0);
extern int fn_12_2D73C(void *arg0, int arg1);
extern int fn_12_2DEB0(void *arg0, int arg1, int arg2);
extern void fn_12_24950(void *arg0);

typedef struct MovieModule {
    unsigned char _pad0[0x48];
    int state;
} MovieModule;

int fn_12_2A85C(MovieModule *arg0) {
    unsigned char local[8];
    int matches;
    SfmpvFrame *entry;
    SfmpvFrame *previous;
    SfmpvFrame *current;
    int count;
    SfmpvWork *list;
    int choose;
    int result;

    fn_12_24970(local);
    list = SFD_MOVIE_MPV(arg0);
    previous = 0;
    current = 0;
    matches = 0;
    count = list->frame_count;
    entry = list->frames;
    for (; count > 0; count--) {
        if (entry->state == 2 || entry->state == 4) {
            matches++;
            if (current == 0) {
                choose = 1;
            } else if (current->display_time_value > entry->display_time_value) {
                choose = 1;
            } else {
                choose = 0;
            }
            if (choose) {
                previous = current;
                current = entry;
            } else {
                if (previous == 0) {
                    choose = 1;
                } else if (previous->display_time_value > entry->display_time_value) {
                    choose = 1;
                } else {
                    choose = 0;
                }
                if (choose) {
                    previous = entry;
                }
            }
        }
        entry++;
    }

    if (arg0->state != 4) {
        result = 0;
    } else if (matches <= 1) {
        result = 0;
    } else if (matches == 2 && list->field_7C == 0) {
        result = 0;
    } else if (fn_12_2D73C(arg0, 15) == 0) {
        result = 1;
    } else if (fn_12_2DEB0(arg0, previous->display_time_value, previous->display_time_scale) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    fn_12_24950(local);
    return result;
}
