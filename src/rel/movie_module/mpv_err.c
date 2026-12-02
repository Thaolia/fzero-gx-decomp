#include "types.h"
#include "sofdec/mpv_context.h"

extern uptr lbl_12_bss_4E60[6];
extern s32 fn_12_CAB4(void *arg0);

extern uptr lbl_12_bss_4E60[6];



__declspec(section ".data") uptr lbl_12_bss_4E60[6] __attribute__((aligned(32)));

/* fzgx:begin fn_12_A660 */
#define SKIP(n) do { bits += (n); if (bits >= 32) { bits -= 32; current = next << bits; next = *p++; } else current <<= (n); } while(0)
#define PEEK(n, dst) do { dst = current >> (32-(n)); if (bits > 32-(n)) dst |= next >> (64-(n)-bits); } while(0)
#define ONE(dst) do { dst = current >> 31; if (bits == 31) { current = next; next = *p++; bits = 0; } else { current <<= 1; bits++; } } while(0)

/* --- rel/movie_module/fn_12_A660.c --- */

typedef void (*MovieCallback)(void *);

s32 fn_12_A660(MPVContext_u1 *movie, s32 state) {
    if (movie == 0) {
        lbl_12_bss_4E60[2] = state;
        if (state != 0 && lbl_12_bss_4E60[0] != 0) {
            ((MovieCallback)lbl_12_bss_4E60[0])((void *)lbl_12_bss_4E60[1]);
        }
    } else {
        movie->error_info.first_error = state;
        if (state != 0 && movie->error_info.callback != 0) {
            movie->error_info.callback(movie->error_info.callback_object, state);
        }
    }
    return state;
}
/* fzgx:end fn_12_A660 */

/* fzgx:begin fn_12_A6E8 */
/* --- rel/movie_module/fn_12_A6E8.c --- */




static inline int MPVERR_SetCode(MPVContext_u1 *handle, int error) {
    if (handle == 0) {
        ((MPVErrorInfo *)&lbl_12_bss_4E60)->first_error = error;
        if (error != 0 && ((MPVErrorInfo *)&lbl_12_bss_4E60)->callback != 0) {
            ((MPVErrorInfo *)&lbl_12_bss_4E60)->callback(
                ((MPVErrorInfo *)&lbl_12_bss_4E60)->callback_object, error);
        }
    } else {
        handle->error_info.first_error = error;
        if (error != 0 &&
            handle->error_info.callback != 0) {
            handle->error_info.callback(
                handle->error_info.callback_object,
                error);
        }
    }
    return error;
}

int fn_12_A6E8(MPVContext_u1 *handle, MPVErrorCallback callback, void *object) {
    if (fn_12_CAB4((MPVContext_u1 *)(handle)) != 0) {
        return MPVERR_SetCode(0, 0xFF030203);
    }
    handle->error_info.callback = callback;
    handle->error_info.callback_object = object;
    return 0;
}
/* fzgx:end fn_12_A6E8 */

/* fzgx:begin fn_12_A774 */
/* --- rel/movie_module/fn_12_A774.c --- */
typedef struct fn_12_A774_MovieState {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
} fn_12_A774_MovieState;

void fn_12_A774(fn_12_A774_MovieState *movie) {
    movie->field_0 = 0;
    movie->field_4 = 0;
    movie->field_8 = 0;
    movie->field_c = 0;
    movie->field_10 = 0;
}
/* fzgx:end fn_12_A774 */

/* fzgx:begin fn_12_A790 */
void fn_12_A790(void) {
    lbl_12_bss_4E60[0] = 0;
    lbl_12_bss_4E60[1] = 0;
    lbl_12_bss_4E60[2] = 0;
    lbl_12_bss_4E60[3] = 0;
    lbl_12_bss_4E60[4] = 0;
}
#undef SKIP
#undef PEEK
#undef ONE
/* fzgx:end fn_12_A790 */
