/* Previously matched Japan/PAL units of relocation.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel_module.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/relocation.h"

extern u32 lbl_1_bss_6F5C0;
#ifdef __MWERKS__
extern u8 lbl_1_bss_6F5C4[44];
#else
/* the stack of loaded modules: pointer slots (lbl_1_bss_6F5C0.c) */
extern void *lbl_1_bss_6F5C4[11];
#endif
extern u32 lbl_801A6410;
extern void OSUnlink(void *);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);

/* fzgx:begin fn_1_A5C98 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"

typedef struct Fn1A5C98Object {
    void *unk0;
    void *unk4;
    u8 pad8[0x30];
    void (*unk38)(void *);
} Fn1A5C98Object;

void fn_1_A5C98(Fn1A5C98Object *self) {
    uptr v1;
    if (self->unk0 != 0) {
        FZGX_MODULE_ENTRY(void (*)(void *), self->unk0, FZGX_MODULE_EPILOG,
                          ((Fn1A5C98Object *)self->unk0)->unk38)(self->unk0);
        OSUnlink(self->unk0);

#ifdef __MWERKS__
        v1 = (uptr)lbl_1_bss_6F5C4;
        v1 = (v1 + (lbl_1_bss_6F5C0 << 2));
#define FN_1_A5C98_NOT_TOP (*(u32 *)(v1 - 4) != (uptr)self)
#else
        /* The stack of loaded modules holds full pointers (lbl_1_bss_6F5C0.c). */
#define FN_1_A5C98_NOT_TOP (((void **)lbl_1_bss_6F5C4)[lbl_1_bss_6F5C0 - 1] != (void *)self)
#endif
        if (FN_1_A5C98_NOT_TOP) {
            OSPanic((const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x78, (*(char (*)[31])&lbl_1_data_34194));
        }

        lbl_1_bss_6F5C0--;

        if (self->unk4 != 0) {
            fn_1_46B4(lbl_801A6410, self->unk4, (const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x7b);
        }
        fn_1_46B4(lbl_801A6410, self->unk0, (const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x7c);

        self->unk0 = 0;
        self->unk4 = 0;
    }
}
#endif
/* fzgx:end fn_1_A5C98 */
