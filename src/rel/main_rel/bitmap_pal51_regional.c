/* PAL (GFZP01) code-only regional fragments of rel/main_rel/bitmap.c (lot 51): the USA blocks whose only PAL difference is the assert line number (+6); file-scope data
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

/* fzgx:begin fn_1_47E54 */
void fn_1_47E54(s32 index) {
    s32 valid;

    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic(lbl_1_data_1A368, 0x192, lbl_1_data_1A374);
    }
    fn_1_465D0(lbl_1_data_FCD4[index].paths[lbl_801A66B4], 1);
}
/* fzgx:end fn_1_47E54 */

/* fzgx:begin fn_1_47EE4 */
void fn_1_47EE4(s32 index) {
    BitmapResource *object;
    s32 valid;

    object = &lbl_1_data_FCD4[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic(lbl_1_data_1A368, 0x1ae, lbl_1_data_1A374);
    }
    if (object->loaded == 0) {
        fn_1_47AD4(object, 0, 1, 1);
    }
}
/* fzgx:end fn_1_47EE4 */

/* fzgx:begin fn_1_47F74 */
void fn_1_47F74(s32 index) {
    BitmapResource *object;
    s32 valid;

    object = &lbl_1_data_FCD4[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic(lbl_1_data_1A368, 0x1bb, lbl_1_data_1A374);
    }
    if (object->loaded == 0) {
        fn_1_47AD4(object, 0, 0, 1);
    }
}
/* fzgx:end fn_1_47F74 */

/* fzgx:begin fn_1_48004 */
void fn_1_48004(s32 index, s32 image) {
    BitmapResource *entry;
    s32 valid;

    entry = &lbl_1_data_FCD4[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic(lbl_1_data_1A368, 0x1cb, lbl_1_data_1A374);
    }
    if (entry->loaded == 0) {
        if (image == 0) {
            if (index > 0xbb) {
                valid = 0;
            } else {
                valid = index >= 0;
            }
            if (valid == 0) {
                OSPanic(lbl_1_data_1A368, 0x1bb, lbl_1_data_1A374);
            }
            if (entry->loaded == 0) {
                fn_1_47AD4(entry, 0, 0, 1);
            }
        } else {
            fn_1_48418(image);
            fn_1_47AD4(entry, image, 0, 1);
        }
    }
}
/* fzgx:end fn_1_48004 */

/* fzgx:begin fn_1_48214 */
// Iterates texture records in a range, tearing down bitmap references and
// releasing dependent texture state.
void fn_1_48214(s32 index, s32 enabled) {
    int found;
    s32 n;
    s16 i;
    s16 end;
    BitmapResource *record;

    fn_8006FDEC();

    if (index == 0xbc) {
        i = 1;
        end = 0xbc;
    } else {
        s32 low;
        if (index >= 1) {
            low = index;
        } else {
            low = 1;
        }
        i = low;
        end = (index + 1);
    }

    record = &lbl_1_data_FCD4[i];

    while (i < end) {
        if (record->loaded != 0) {
            if (record->heap == 0) {
                fn_1_46B4(lbl_801A6410, record->images->textures,
                          (char *)lbl_1_data_1A368, 0x224);
                fn_1_46B4(lbl_801A6410, record->images,
                          (char *)lbl_1_data_1A368, 0x225);
                record->loaded = 0;
            } else {
                BitmapHeap *bitmap = &lbl_1_data_6CA0.slot[record->heap];

                fn_1_46B4(bitmap->handle, record->images->textures,
                          (char *)lbl_1_data_1A368, 0x229);
                fn_1_46B4(bitmap->handle, record->images,
                          (char *)lbl_1_data_1A368, 0x22a);
                record->loaded = 0;
                if (enabled == 0) {
                    found = 0;
                    for (n = 0; n < 0xbc; n++) {
                        BitmapResource *scan;
                        u8 sc;
                        u8 rc;

                        scan = &lbl_1_data_FCD4[n];
                        if (scan->loaded != 0) {
                            sc = scan->heap;
                            rc = record->heap;
                            if (sc == rc) {
                                found = 1;
                            }
                        }
                    }
                    if (found == 0) {
                        fn_1_484CC(record->heap);
                    }
                }
            }
        }
        i++;
        record++;
    }
}
/* fzgx:end fn_1_48214 */

/* fzgx:begin fn_1_48418 */
void fn_1_48418(int index) {
    BitmapHeap *obj = &lbl_1_data_6CA0.slot[index];
    int valid;
    if (index > 2) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic(lbl_1_data_1A368, 0x24e, lbl_1_data_1A390);
    }
    if (obj->handle == -1) {
        obj->base = (uptr)fn_1_45D0(lbl_801A6410, obj->size, (const char *)lbl_1_data_1A368, 0x256);
        obj->handle = fn_80008F88((void *)obj->base, (void *)(obj->base + obj->size));
    }
}
/* fzgx:end fn_1_48418 */

/* fzgx:begin fn_1_484CC */
// Releases a bitmap and invalidates dependent texture records.
void fn_1_484CC(s32 index) {
    BitmapResource *texture_record;
    s16 texture_index;
    BitmapHeap *bitmap_entry;

    bitmap_entry = &lbl_1_data_6CA0.slot[index];
    if (bitmap_entry->handle == -1) {
        return;
    }

    fn_8006FDEC();
    texture_index = 1;
    texture_record = &lbl_1_data_FCD4[1];
    while (texture_index < 188) {
        if (texture_record->loaded != 0 && texture_record->heap == index) {
            fn_1_48214(texture_index, 1);
        }
        texture_index++;
        texture_record++;
    }

    fn_80009064(bitmap_entry->handle);
    fn_1_46B4(lbl_801A6410, (void *)bitmap_entry->base,
              (char *)lbl_1_data_1A368, 0x26b);
    bitmap_entry->handle = -1;
}
/* fzgx:end fn_1_484CC */
