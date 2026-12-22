#include "types.h"
#include "dol/avfile.h"

typedef s32 (*fn_80006D1C_Fn0)(DVDFileInfo *, void *, s32, s32);
extern s32 DVDReadPrio(DVDFileInfo *, void *, s32, s32, s32);
extern s32 DVDOpen(const char *, DVDFileInfo *);
extern s32 DVDFastOpen(s32, DVDFileInfo *);
extern s32 DVDClose(DVDFileInfo *);
extern s32 DVDReadAsyncPrio(DVDFileInfo *, void *, s32, s32, DVDCallback, s32);
extern BOOL DVDChangeDir(char *);
extern s32 DVDConvertPathToEntrynum(const char *);
extern void OSPanic(const char *, int, const char *, ...);
extern char *strcpy(void *, const void *);
extern size_t strlen(const char *);
extern s32 strncmp(const char *, const char *, size_t);
extern char *strcat(char *, const char *);
extern char *strncpy(char *, const char *, size_t);
extern int strcmp(const char *, const char *);

extern char lbl_801220C0[];
extern char lbl_801220CC[17];
extern char lbl_801220E0[16];
extern char lbl_801220F0[20];
extern u8 lbl_80122104[0x9C];
extern u8 lbl_8015BD40[256];
extern char lbl_801A63F8[2];
extern char lbl_801A63FC[3];
extern u32 lbl_801A66F8;
extern u32 lbl_801A66FC;
extern char **lbl_801A6700;
extern u32 lbl_801A6704;
extern uptr lbl_801A6708[2];

void fn_80006BDC(const char *fmt, ...);
u32 fn_80006C4C(s32 arg0, AvFile *arg1);

void fn_80006B4C(DVDFileInfo *arg0, void *arg1, s32 arg2, s32 arg3) {
    DVDReadPrio(arg0, arg1, arg2, arg3, 2);
}

s32 fn_80006B70(const char *path, AvFile *file) {
    fn_80006BDC(lbl_801220C0, path);
    fn_80006BDC((const char *)&lbl_801220CC);
    file->kind = 0;
    return DVDOpen(path, &file->info);
}

void fn_80006BDC(const char *fmt, ...) {
}

u32 fn_80006C2C(s32 arg0, AvFile *arg1) {
    return fn_80006C4C(arg0, arg1);
}

u32 fn_80006C4C(s32 arg0, AvFile *arg1) {
    u32 result = 0;

    if (arg0 < 0) {
        return 0;
    }

    fn_80006BDC((const char *)&lbl_801220E0, arg0);
    if ((arg0 & 0x7fff0000) == 0) {
        fn_80006BDC((const char *)&lbl_801220CC);
        result = DVDFastOpen(arg0, &arg1->info);
        if (result != 0) {
            arg1->kind = 0;
        }
    }

    return result;
}

s32 fn_80006CE4(AvFile *file) {
    s32 result;

#ifndef __MWERKS__
    /* retail returns this unset for a handle that is not a DVD file */
    result = 0;
#endif

    if ((s32)file->kind != 1) {
        result = DVDClose(&file->info);
    }
    return result;
}

s32 fn_80006D1C(AvFile *file, void *dest, s32 size, s32 offset) {
    s32 result;

#ifndef __MWERKS__
    /* retail returns this unset for a handle that is not a DVD file */
    result = 0;
#endif

    if ((s32)file->kind != 1) {
        fn_80006BDC((const char *)&lbl_801220F0, dest);
        result = ((fn_80006D1C_Fn0)lbl_801A6708[0])(&file->info, dest, size, offset);
    }
    fn_80006BDC((const char *)&lbl_80122104, result);
    return result;
}

/* result is returned unchanged for a handle that is not a DVD file */
s32 fn_80006DAC(AvFile *file, void *dest, s32 size, s32 offset, DVDCallback callback,
                uptr result) {
    if ((s32)file->kind != 1) {
        result = DVDReadAsyncPrio(&file->info, dest, size, offset, callback, 2);
    }
#ifndef __MWERKS__
    /* callers pass a code address as the sentinel: keep a non-zero result when its low 32 bits are 0 */
    if (result != 0 && (s32)result == 0) {
        return 1;
    }
#endif
    return result;
}

u32 fn_80006DE8(AvFile *arg0) {
    if ((s32)arg0->kind == 1) {
        return (uptr)arg0;
    }
    return arg0->info.length;
}

void *fn_80006DFC(AvFile *object) {
    if ((s32)object->kind != 1) {
        object = (AvFile *)(uptr)object->info.startAddr;
    }
    return object;
}

void fn_80006E10(const char *path) {
    u8 *p_lbl_8015BD40;
    u8 *v0;
    s32 v2;

    v0 = (u8 *)path;
    DVDChangeDir((char *)path);
    p_lbl_8015BD40 = lbl_8015BD40;
    while (*v0 != 0) {
        if (*v0 == '/') {
            for (v2 = 1; v2 < strlen((const char *)v0) + 1; v2++) {
                if (v0[v2] != '/') {
                    strcpy(lbl_8015BD40, &v0[v2 - 1]);
                    v0 += v2;
                    break;
                }
            }
        } else if (strncmp((const char *)v0, lbl_801A63FC, 2) == 0) {
            for (v2 = strlen((const char *)lbl_8015BD40) - 1; v2 >= 0; v2--) {
                if (lbl_8015BD40[v2] == '/') {
                    lbl_8015BD40[v2] = 0;
                    v0 += 2;
                    break;
                }
            }
            if (lbl_8015BD40[0] == 0) {
                strcpy(lbl_8015BD40, lbl_801A63F8);
            }
        } else {
            if (lbl_8015BD40[0] != '/' || p_lbl_8015BD40[1] != 0) {
                strcat((char *)lbl_8015BD40, lbl_801A63F8);
            }
            strcat((char *)lbl_8015BD40, (const char *)v0);
            v0 += strlen((const char *)v0);
        }
        if (p_lbl_8015BD40[0] != '/' || p_lbl_8015BD40[1] != 0) {
            v2 = strlen((const char *)lbl_8015BD40) - 1;
            if (lbl_8015BD40[v2] == '/') {
                lbl_8015BD40[v2] = 0;
            }
        }
    }
}

void fn_80006FE0(char *buf, u32 size) {
    strncpy(buf, (const char *)lbl_8015BD40, size);
}

/* Retail reads these strings as lbl_801220C0 + offset (adjacent in its link); they are lbl_80122104. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define AVFILE_STR(str, off) ((str) + (off))
#else
#define AVFILE_STR(str, off) ((void)(str), (char *)lbl_80122104 + ((off) - 0x44))
#endif

s32 fn_8000700C(const char *path) {
    char *str;
    char buf[0x88];
    s32 result;
    s32 i;

    str = lbl_801220C0;
    if (lbl_801A66F8 == 0) {
        result = DVDConvertPathToEntrynum(path);
    } else {
        if (lbl_801A6704 == 0) {
            OSPanic(AVFILE_STR(str, 0x58), 749, AVFILE_STR(str, 0x80));
        }
        if (path[0] == '/') {
            for (i = 1; i < strlen(path) + 1; i++) {
                if (path[i] != '/') {
                    strcpy(buf, &path[i - 1]);
                    break;
                }
            }
        } else {
            strcpy(buf, (const char *)lbl_8015BD40);
            if (lbl_8015BD40[0] != '/' || lbl_8015BD40[1] != 0) {
                strcat(buf, lbl_801A63F8);
            }
            strcat(buf, path);
        }
        fn_80006BDC(AVFILE_STR(str, 0xa0), path);
        fn_80006BDC(AVFILE_STR(str, 0xb0), lbl_8015BD40);
        fn_80006BDC(AVFILE_STR(str, 0xc0), buf);
        i = 0;
        result = -1;
        for (; i < (s32)lbl_801A66FC; i++) {
            if (strcmp(lbl_801A6700[i], buf) == 0) {
                result = i | 0x7FFF0000;
                break;
            }
        }
        fn_80006BDC(AVFILE_STR(str, 0xd0), buf, result | 0x7FFF0000);
    }
    return result;
}
