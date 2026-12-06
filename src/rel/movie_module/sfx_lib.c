#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its private view of the state; the whole file uses SfxLibState */
#define SFX_LIB_C_PROLOGUE
#include "sofdec/sfx_handle.h"

#ifndef FZGX_TYPEDEF_MovieInner
#define FZGX_TYPEDEF_MovieInner
typedef struct MovieInner {
    u32 unk0;
    u32 unk4;
    u32 pad8[3];
    u32 unk14;
} MovieInner;
#endif
extern u8 lbl_12_rodata_448[160];
extern void fn_12_3D624(void);
extern void fn_12_4A18(void);
extern void fn_12_4938(void);
extern void fn_12_35F0(void);
extern void *memset(void *, int, u32);
extern u32 lbl_12_bss_C;
extern SfxLibState lbl_12_bss_10;
extern void fn_12_48A0(SFXZObject *value);
extern void fn_12_354C(void *arg);
extern SFXZObject *fn_12_48C4(void);
extern void *fn_12_3570(void);
extern s32 lbl_12_bss_8;
extern void fn_12_4934(void);
extern void fn_12_35EC(void);
extern void fn_12_49F8(void);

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
static inline void report(u8 *text) {
 SfxErrorCallback callback;
 u32 count;
 void *value;
 callback = lbl_12_bss_10.callback;
 count = lbl_12_bss_10.error_count;
 value = lbl_12_bss_10.value;
 lbl_12_bss_10.error_count = count + 1;
 if (callback != 0) callback(value, text);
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
 u8 *p_lbl_12_rodata_448 = lbl_12_rodata_448;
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
#include "types.h"

#ifndef FZGX_TYPEDEF_MovieInner
#define FZGX_TYPEDEF_MovieInner
typedef struct MovieInner {
    u32 unk0;
    u32 unk4;
    u32 pad8[3];
    u32 unk14;
} MovieInner;
#endif

extern u8 lbl_12_rodata_448[160];
extern void fn_12_3D624(void);
extern void fn_12_4A18(void);
extern void fn_12_4938(void);
extern void fn_12_35F0(void);
extern void *memset(void *, int, u32);

#if defined(__MWERKS__) && !defined(SFX_LIB_C_PROLOGUE)
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
s32 lbl_12_bss_8;
u32 lbl_12_bss_C;
MovieInner lbl_12_bss_10;
u32 fn_12_341C__lbl_12_bss_10__fzgx_offset_18[292];
const void *fn_12_341C__lbl_12_bss_10__fzgx_offset_4A8;
u32 fn_12_341C__lbl_12_bss_10__fzgx_offset_4AC;
u32 lbl_12_bss_4C0[42];
u32 lbl_12_bss_568[140];
u32 lbl_12_bss_798[258];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_12_bss_8;
    s = *(u8 *)&lbl_12_bss_C;
    s = *(u8 *)&lbl_12_bss_10;
    s = *(u8 *)&fn_12_341C__lbl_12_bss_10__fzgx_offset_18;
    s = *(u8 *)&fn_12_341C__lbl_12_bss_10__fzgx_offset_4A8;
    s = *(u8 *)&fn_12_341C__lbl_12_bss_10__fzgx_offset_4AC;
    s = *(u8 *)&lbl_12_bss_4C0;
    s = *(u8 *)&lbl_12_bss_568;
    s = *(u8 *)&lbl_12_bss_798;
}
#pragma section code_type ".text"
#define SFX_LIB_MAX_SLOTS lbl_12_bss_10.unk4
#define SFX_LIB_UNK_14 lbl_12_bss_10.unk14
#define SFX_LIB_CLEAR_SIZE 0x4a8
#else
/* One SfxLibState owns the whole range (its data unit defines it): the retail names of the
 * interior objects are its members. */
#define fn_12_341C__lbl_12_bss_10__fzgx_offset_4A8 lbl_12_bss_10.rodata
#define SFX_LIB_MAX_SLOTS lbl_12_bss_10.max_slots
#define SFX_LIB_UNK_14 lbl_12_bss_10.unk_14
#ifdef __MWERKS__
#define SFX_LIB_CLEAR_SIZE 0x4a8
#else
#define SFX_LIB_CLEAR_SIZE __builtin_offsetof(SfxLibState, rodata)
#endif
#endif

void fn_12_341C(void) {
    
    if (lbl_12_bss_8 < 1) {
        fn_12_341C__lbl_12_bss_10__fzgx_offset_4A8 = lbl_12_rodata_448;
        memset(&lbl_12_bss_10, 0, SFX_LIB_CLEAR_SIZE);
        SFX_LIB_MAX_SLOTS = 8;
        SFX_LIB_UNK_14 = 1;
        fn_12_3D624();
        fn_12_4A18();
        fn_12_4938();
        fn_12_35F0();
        lbl_12_bss_C = 0;
        lbl_12_bss_8++;
    }
}
/* fzgx:end fn_12_341C */
