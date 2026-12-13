/* PAL (GFZP01) code-only regional fragments of rel/main_rel/bitmap.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "dolphin/os/OSArena.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bitmap.h"
#include "rel/main_rel/loadfile.h"
#include "fzgx_endian.h"
extern s32 lbl_801A6410;
extern u32 lbl_801A66B4;
extern u8 lbl_1_bss_3E000[32];
extern uptr lbl_1_bss_3E020;
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A364[4];
extern char lbl_1_data_1A3AC[5];
#ifdef __MWERKS__
extern u8 lbl_1_data_19098[0x2F0];
extern u8 lbl_1_data_19FC4[0x2F0];
#else
/* the tables are 188 pointers (0x5E0 bytes on the host): read through the definition's type */
#include "rel/main_rel/data/lbl_1_data_19098.h"
#include "rel/main_rel/data/lbl_1_data_19FC4.h"
#endif
#ifndef __MWERKS__
/* the port's OSPanic never returns */
extern void OSPanic(const void *, ...) __attribute__((noreturn));
#else
extern void OSPanic(const void *, ...);
#endif
extern void fn_1_465D0(char *, s32);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern int fn_80008F88(void *start, void *end);
extern void fn_8006FDEC(void);
extern void fn_80009064(u32 value);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern void strcpy(void *arg0, void *arg1);
extern size_t strlen(const char *);
extern s32 strncmp(const char *, const char *, size_t);
extern u32 fn_1_12860(void *, void *);
extern u32 fn_1_12F78(const char *, void *);
extern void DCFlushRange(void *, u32);
typedef enum { GX_TF_I4, GX_TF_I8, GX_TF_IA4, GX_TF_IA8, GX_TF_RGB565, GX_TF_RGB5A3, GX_TF_RGBA8, GX_TF_CMPR=14 } GXTexFmt;
typedef struct { u32 dummy[8]; } GXTexObj;
typedef enum { GX_CLAMP, GX_REPEAT, GX_MIRROR, GX_MAX_TEXWRAPMODE } GXTexWrapMode;
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, GXTexFmt, GXTexWrapMode, GXTexWrapMode, u8);
extern void GXInvalidateTexAll(void);
s32 fn_1_47AD4(BitmapResource *arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_1_48214(s32 index, s32 enabled);
void fn_1_48418(int index);
void fn_1_484CC(s32 index);
void *fn_1_48730(u32 value);
void fn_1_4877C(void);
extern u8 lbl_1_bss_3E000[32];
extern u8 lbl_1_bss_3E000[32];

s32 fn_1_47AD4(BitmapResource *arg0,s32 arg1,s32 arg2,s32 arg3);
void fn_1_47E54(s32 index);
void fn_1_47EE4(s32 index);
void fn_1_47F74(s32 index);
void fn_1_48004(s32 index, s32 image);
void fn_1_4811C(int arg);
void fn_1_48140(int index);
void fn_1_48164(int value);
void fn_1_481E8(int arg0);
void fn_1_48214(s32 index, s32 enabled);
void fn_1_48418(int index);
void fn_1_484CC(s32 index);
u32 fn_1_485A8(s32 index);
void fn_1_485C8(u32 arg0);
void *fn_1_485E8(s32 index, s32 value);
u16 fn_1_48690(u32 unused);
u16 fn_1_486C4(u32 value);
u32 fn_1_486F8(u32 value);
void *fn_1_48730(u32 value);
void fn_1_4877C(void);
void fn_1_48780(void);

/* fzgx:begin fn_1_4811C */
void fn_1_4811C(int arg) {
    fn_1_48214(arg, 1);
}
/* fzgx:end fn_1_4811C */

/* fzgx:begin fn_1_48140 */
void fn_1_48140(int index) {
    fn_1_48214(index, 0);
}
/* fzgx:end fn_1_48140 */

/* fzgx:begin fn_1_48164 */
void fn_1_48164(int value) {
    s16 index;
    BitmapResource *entry;

    index = 1;
    entry = &lbl_1_data_FCD4[1];
    for (; index < 0xbc; index++, entry++) {
        if (entry->loaded != 0 && entry->heap == value) {
            fn_1_48214(index, 1);
        }
    }
}
/* fzgx:end fn_1_48164 */

/* fzgx:begin fn_1_481E8 */
void fn_1_481E8(int arg0) {
    fn_1_48214(arg0, 0);
    fn_1_4DDC0();
    fn_1_4F724();
}
/* fzgx:end fn_1_481E8 */

/* fzgx:begin fn_1_485A8 */
u32 fn_1_485A8(s32 index) {
    return lbl_1_data_FCD4[index].loaded != 0;
}
/* fzgx:end fn_1_485A8 */

/* fzgx:begin fn_1_485C8 */
void fn_1_485C8(u32 arg0) {
    lbl_1_bss_3E020 = (uptr)lbl_1_data_FCD4[arg0].images;
}
/* fzgx:end fn_1_485C8 */

/* fzgx:begin fn_1_485E8 */
void *fn_1_485E8(s32 index, s32 value) {
    s32 entry = 0;

    while (((s16 **)&lbl_1_data_19FC4)[index][entry] != -1) {
        if (((s16 **)&lbl_1_data_19FC4)[index][entry] == value) {
            strcpy(lbl_1_bss_3E024,
                        ((void ***)&lbl_1_data_19098)[index][entry]);
            return lbl_1_bss_3E024;
        }
        entry++;
    }

    strcpy(lbl_1_bss_3E024, lbl_1_data_1A3AC);
    return lbl_1_bss_3E024;
}
/* fzgx:end fn_1_485E8 */

/* fzgx:begin fn_1_48690 */
u16 fn_1_48690(u32 unused) {
    void *bitmap = fn_1_48730(unused);

    if (bitmap != 0) {
        return *(u16 *)((u8 *)bitmap + 8);
    }

    return 8;
}
/* fzgx:end fn_1_48690 */

/* fzgx:begin fn_1_486C4 */
u16 fn_1_486C4(u32 value) {
    void *bitmap = fn_1_48730(value);

    if (bitmap != 0) {
        return *(u16 *)((u8 *)bitmap + 0xA);
    }
    return 8;
}
/* fzgx:end fn_1_486C4 */

/* fzgx:begin fn_1_486F8 */
u32 fn_1_486F8(u32 value) {
    void *bitmap = fn_1_48730(value);

    if (bitmap != 0) {
        return *(u32 *)bitmap & 0x1F;
    }
    return 0;
}
/* fzgx:end fn_1_486F8 */

/* fzgx:begin fn_1_48730 */
void *fn_1_48730(u32 value) {
    u32 table_index = (value >> 8) & 0xffff;
    u32 slot_index = value & 0xff;
    BitmapResource *entry = &lbl_1_data_FCD4[table_index];

    if (entry != 0 && entry->loaded == 1 && entry->images != 0) {
        return &entry->images->info[(u8)slot_index];
    }
    return 0;
}
/* fzgx:end fn_1_48730 */

/* fzgx:begin fn_1_4877C */
void fn_1_4877C(void) {
}
/* fzgx:end fn_1_4877C */

/* fzgx:begin fn_1_48780 */
void fn_1_48780(void) {
    BitmapResource *obj;
    int i;

    obj = &lbl_1_data_FCD4[1];
    for (i = 1; i < 0xBC; i++) {
        if (obj->loaded != 0) {
            fn_1_47AD4(obj, obj->heap, 0, 0);
        }
        obj++;
    }
}
/* fzgx:end fn_1_48780 */
