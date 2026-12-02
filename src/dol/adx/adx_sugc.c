#include "types.h"
#include "fzgx_interior.h"

#ifdef __MWERKS__
extern u8 lbl_80091198__fzgx_offset_0[];
#else
FZGX_OWNER(lbl_80091198);
#define lbl_80091198__fzgx_offset_0 ((u8 *)(lbl_80091198__fzgx_owner + 0x0))
#endif
/* text pools: the char view is first and initialised in retail byte order (M-081), the u32 member keeps the alignment */
static const union { char v[0x3C]; u32 w[15]; } fzgx_pool_rodata_lbl_80091198 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    "\nADXGCSDK Ver.05Sep2002Patch2 Build:May  9 2003 17:11:18\n"
};
static void *const fzgx_pool_rodata_lbl_80091198_3C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_80091198__fzgx_offset_0
};
static const union { char v[4]; u32 w[1]; } fzgx_pool_rodata_lbl_80091198_40 = {"MFS"};  /* fzgx-allow: A1 retail data bytes and bindings */
static const union { char v[4]; u32 w[1]; } fzgx_pool_rodata_lbl_80091198_44 = {"GCD"};  /* fzgx-allow: A1 retail data bytes and bindings */

extern void fn_8005466C(void (*)(void *, const char *), uptr);
extern u8 *fn_8005A5A8(void);
extern void *fn_80056584(void);
extern void fn_80055304(char *, void *, void *);
extern void fn_800551D0(char *);
extern void fn_800565F0(u32, u32, u32, u32);
extern void fn_800474E4(const char *message);

void fn_8004ECF4(void *object, const char *message);

void fn_8004EC34(u32 *p) {
    /* retail keeps this dead load of f3c (lwz r0, 0x3c): a volatile read reproduces it */
    *(volatile u32 *)&(*(u32 *)(((u8 *)fzgx_pool_rodata_lbl_80091198_3C)));
    fn_8005466C(fn_8004ECF4, 0);
    fn_80055304((char *)&fzgx_pool_rodata_lbl_80091198_40, fn_8005A5A8, 0);
    fn_8005466C(fn_8004ECF4, 0);
    fn_80055304((char *)&fzgx_pool_rodata_lbl_80091198_44, fn_80056584, 0);
    fn_800551D0((char *)&(*(u32 *)(((u8 *)&fzgx_pool_rodata_lbl_80091198_44))));
    if (p) {
        fn_800565F0(0, 0, 0, *p);
    } else {
        fn_800565F0(0, 0, 0, 0);
    }
}

void fn_8004ECF4(void *object, const char *message) {
    fn_800474E4(message);
}
