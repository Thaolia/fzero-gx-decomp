#include "types.h"
#include "sofdec/sfx_handle.h"
#include "layout_check.h"

extern void fn_12_3D624(void);
extern void fn_12_4A18(void);
extern void fn_12_4938(void);
extern void fn_12_35F0(void);
extern void *memset(void *, int, u32);
extern void fn_12_48A0(SFXZObject *value);
extern void fn_12_354C(void *arg);
extern SFXZObject *fn_12_48C4(void);
extern void *fn_12_3570(void);
extern void fn_12_4934(void);
extern void fn_12_35EC(void);
extern void fn_12_49F8(void);

CHECK_OFFSET(SfxLibState, callback, 0x8);
CHECK_OFFSET(SfxLibState, value, 0xC);
CHECK_OFFSET(SfxLibState, unk_14, 0x14);
CHECK_OFFSET(SfxLibState, slots, 0x18);
CHECK_SIZE(SfxLibState, 0x4A8);
CHECK_OFFSET(SfxHandle, zobject, 0x20);
CHECK_OFFSET(SfxHandle, alpha, 0x2C);
CHECK_OFFSET(SfxHandle, table_compo, 0x34);
CHECK_OFFSET(SfxHandle, work_38, 0x38);
CHECK_OFFSET(SfxHandle, work_44, 0x44);
CHECK_OFFSET(SfxHandle, work_50, 0x50);
CHECK_OFFSET(SfxHandle, unk_58, 0x58);
CHECK_OFFSET(SfxHandle, unk_60, 0x60);
CHECK_SIZE(SfxHandle, 0x90);

/* The objects of this TU: .rodata 0x448 (the version string and the three error messages, one object: retail addresses
 * the messages as base + offset) and .bss 0x8..0x4C0. MWCC lays scalars initialised to 0 out in definition order, ahead of
 * the uninitialised objects (first-access order: the state, then the version pointer); `= {0}` would put the state in .data. */
const struct {
    char version[0x34];
    char init_hn[0x2C];
    char zhn[0x20];
    char ahn[0x20];
} lbl_12_rodata_448 = {
    "\nCRI SFX/GC Ver.1.24 Build:May  9 2003 15:19:50\n",
    "E201194: sfx_InitHn: work size is short.",
    "E201281: SfxZHn: can't create.",
    "E202011: SfxAHn: can't create.",
};
s32 lbl_12_bss_8 = 0;
u32 lbl_12_bss_C = 0;
SfxLibState lbl_12_bss_10;
const void *lbl_12_bss_4B8;
u32 lbl_12_bss_4BC;

/* fzgx:begin fn_12_307C */
/* --- rel/movie_module/fn_12_307C.c --- */

u32 fn_12_307C(void) {
    return lbl_12_bss_C;
}
/* fzgx:end fn_12_307C */

/* fzgx:begin fn_12_308C */
/* --- rel/movie_module/fn_12_308C.c --- */

u32 fn_12_308C(void) {
    return lbl_12_bss_10.unk_14;
}
/* fzgx:end fn_12_308C */

/* fzgx:begin fn_12_309C */
/* --- rel/movie_module/fn_12_309C.c --- */

void fn_12_309C(uptr a, uptr b, uptr c) {
    SfxErrorCallback callback;
    u32 count;
    void *value;

    callback = lbl_12_bss_10.callback;
    count = lbl_12_bss_10.error_count;
    value = lbl_12_bss_10.value;
    lbl_12_bss_10.error_count = count + 1;
    if (callback != 0) {
        callback(value, (void *)c);
    }
}
/* fzgx:end fn_12_309C */

/* fzgx:begin fn_12_30E8 */
/* --- rel/movie_module/fn_12_30E8.c --- */

void fn_12_30E8(SfxHandle *movie) {
    if (movie != 0) {
        SFXZObject *arg0 = movie->zobject;
        void *arg1 = movie->alpha;

        movie->active = 0;
        fn_12_48A0(arg0);
        fn_12_354C(arg1);
        lbl_12_bss_10.count--;
    }
}
/* fzgx:end fn_12_30E8 */

/* fzgx:begin fn_12_3148 */
/* --- rel/movie_module/fn_12_3148.c --- */
/* --- rel/movie_module/fn_12_3148.c --- */
/* Volatile preserves the retail reload after each address-field store. */
#define SFX_WORK(slot, member) (*(volatile uptr *)&(slot)->member)
static inline void report(const char *text) {
 SfxErrorCallback callback;
 u32 count;
 void *value;
 callback = lbl_12_bss_10.callback;
 count = lbl_12_bss_10.error_count;
 value = lbl_12_bss_10.value;
 lbl_12_bss_10.error_count = count + 1;
 if (callback != 0) callback(value, (void *)text);
}
static inline void destroy(SfxHandle *movie) {
 if (movie != 0) {
 SFXZObject *arg0 = movie->zobject;
 void *arg1 = movie->alpha;
 movie->active = 0;
 fn_12_48A0(arg0);
 fn_12_354C(arg1);
 lbl_12_bss_10.count--;
 }
}
static inline SfxHandle *find_slot(void) {
 SfxHandle *v1 = lbl_12_bss_10.slots;
 s32 v0;
 for (v0 = 0; v0 < (s32)lbl_12_bss_10.max_slots; v0++) {
 if ((s32)v1->active == 0) return v1;
 v1++;
 }
 return 0;
}
SfxHandle *fn_12_3148(uptr arg0, s32 arg1) {
 const char *p_lbl_12_rodata_448 = (const char *)&lbl_12_rodata_448;
 SfxHandle *v1 = find_slot();
 void *v2;
 if (v1 == 0) return v1;
 switch (arg1 >= 0x301f) {
 default:
 report(p_lbl_12_rodata_448 + 0x34);
 return 0;
 case 1:
 break;
 }
 memset(v1, 0, sizeof(SfxHandle));
 v1->stream_info = 0;
 v1->field_count = 0;
 v1->field_0c = 0;
 v1->unk_24 = 1;
 v1->unk_28 = 0;
 v1->table_compo = 0;
 SFX_WORK(v1, work_38) = (arg0 + 31) & ~31;
 SFX_WORK(v1, work_3c) = SFX_WORK(v1, work_38) + 0x400;
 SFX_WORK(v1, work_40) = SFX_WORK(v1, work_3c) + 0x400;
 SFX_WORK(v1, work_44) = SFX_WORK(v1, work_40) + 0x400;
 v1->work_50 = arg0;
 v1->work_size = arg1;
 v1->unk_60 = -1;
 v1->active = 1;
 v2 = fn_12_48C4();
 if (v2 == 0) {
 report(p_lbl_12_rodata_448 + 0x60);
 destroy(v1);
 return 0;
 }
 v1->zobject = v2;
 v2 = fn_12_3570();
 if (v2 == 0) {
 report(p_lbl_12_rodata_448 + 0x80);
 destroy(v1);
 return 0;
 }
 v1->alpha = v2;
 lbl_12_bss_10.count++;
 return v1;
}
/* fzgx:end fn_12_3148 */

/* fzgx:begin fn_12_33BC */
/* --- rel/movie_module/fn_12_33BC.c --- */
void fn_12_33BC(SfxErrorCallback a, void *b) {
    lbl_12_bss_10.callback = a;
    lbl_12_bss_10.value = b;
}
/* fzgx:end fn_12_33BC */

/* fzgx:begin fn_12_33D0 */
/* --- rel/movie_module/fn_12_33D0.c --- */

void fn_12_33D0(void) {
    if (lbl_12_bss_8 > 0) {
        fn_12_4934();
        fn_12_35EC();
        fn_12_49F8();
        lbl_12_bss_8--;
    }
}
/* fzgx:end fn_12_33D0 */

/* fzgx:begin fn_12_341C noprologue */
void fn_12_341C(void) {
    if (lbl_12_bss_8 < 1) {
        lbl_12_bss_4B8 = &lbl_12_rodata_448;
        memset(&lbl_12_bss_10, 0, sizeof(SfxLibState));
        lbl_12_bss_10.max_slots = 8;
        lbl_12_bss_10.unk_14 = 1;
        fn_12_3D624();
        fn_12_4A18();
        fn_12_4938();
        fn_12_35F0();
        lbl_12_bss_C = 0;
        lbl_12_bss_8++;
    }
}
/* fzgx:end fn_12_341C */
