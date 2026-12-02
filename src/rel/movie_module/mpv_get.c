#include "types.h"
#include "sofdec/mpv.h"
#include "sofdec/mpv_context.h"

extern s32 fn_12_CAB4(void *arg0);
extern u32 fn_12_A660(void *, s32);

/* fzgx:begin fn_12_A9C4 */

/* --- rel/movie_module/fn_12_A9C4.c --- */

int fn_12_A9C4(MPVContext_u1 *movie, void *out_a, void *out_b) {
    if (fn_12_CAB4(movie)) {
        return ((int)fn_12_A660(0, 0xff03020e));
    }

    *(u32 *)out_a = movie->link_flag_0;
    *(u32 *)out_b = movie->link_flag_1;
    return 0;
}
/* fzgx:end fn_12_A9C4 */

/* fzgx:begin fn_12_AA38 */

/* --- rel/movie_module/fn_12_AA38.c --- */
int fn_12_AA38(MPVContext_u1 *movie, void *out_a, void *out_b, void *out_c) {
    s32 scale;

    if (fn_12_CAB4(movie)) {
        return fn_12_A660(0, 0xff03020f);
    }

    *(u32 *)out_a = (u32)movie->vbv_buffer_units << 11;
    *(u32 *)out_b = movie->vbv_delay;
    scale = movie->bit_rate;

    if (scale == 0x3FFFF) {
        *(u32 *)out_c = -1;
    } else {
        *(s32 *)out_c =
            (movie->vbv_delay * scale) / 1800;
    }

    return 0;
}
/* fzgx:end fn_12_AA38 */

/* fzgx:begin fn_12_AB00 */
s32 fn_12_AB00(MPVContext_u1 *movie, u32 *out) {
    if (fn_12_CAB4(movie)) {
        return ((s32)fn_12_A660(0, 0xff03020d));
    }
    *out = movie->bit_rate;
    return 0;
}
/* fzgx:end fn_12_AB00 */

/* fzgx:begin fn_12_AB60 */

/* --- rel/movie_module/fn_12_AB60.c --- */

s32 fn_12_AB60(uptr arg0, uptr arg1) {
    u32 v0;
    u32 t0, t1;
    t0 = ((u32)fn_12_CAB4((MPVContext_u1 *)(uptr)(arg0)));
    v0 = t0;
    if ((s32)t0 != 0) {
    v0 = 0;
    t1 = fn_12_A660((void *)(uptr)v0, (0xFF030000 + 524));
    v0 = t1;
    } else {
    *(MPVPictureAttributes *)arg1 = ((MPVContext_u1 *)arg0)->condition_state.decoder.picture;
    v0 = 0;
    }
    return v0;
}
/* fzgx:end fn_12_AB60 */
