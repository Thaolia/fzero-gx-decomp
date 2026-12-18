/* Previously matched Japan/PAL units of load.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"




extern s32 fn_1_45E84(s32);
extern s32 fn_8000700C(const char *path);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
/* the colour is passed by value (GXColor / a 4-byte record) */
struct fn_800371F8_Color { u8 r, g, b, a; };

/* fzgx:begin fn_1_46A60 */
void fn_1_46A60(void) {
    fn_1_46A8C(lbl_1_bss_3DCDC.start);
}
/* fzgx:end fn_1_46A60 */

/* fzgx:begin fn_1_46A8C */
/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
typedef struct {
    u32 type;
    u32 value;
    u32 unk_8;
} Entry;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 unk_8[0x4010];
    Entry entries[0x200];
} State;


u32 fn_1_46A8C(u32 value) {
    State *base;
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    Entry *entry;

    base = (State *)&lbl_1_bss_384C0;
    arg = value;
    initial = base->unk_0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)base->unk_4 == next) {
        return -1;
    }

    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }

    entry = base->entries;
    entry += base->unk_0;
    base->unk_0 = next;
    entry->type = 0xb;
    entry->value = arg;

    return current;
}
#else
u32 fn_1_46A8C(u32 value) {
    s32 next;
    s32 current;
    u32 initial;
    u32 arg;
    LoadCommand *entry;

    arg = value;
    initial = lbl_1_bss_384C0.unk_0;
    next = initial + 1;
    current = initial;
    if (next >= 0x200) {
        next = 0;
    }

    if ((s32)lbl_1_bss_384C4 == next) {
        return -1;
    }

    if (arg < fn_1_46EC8() || arg > fn_1_46ED8()) {
        arg = fn_1_46EC8();
    }

    entry = &lbl_1_bss_384D8.commands[lbl_1_bss_384C0.unk_0];
    lbl_1_bss_384C0.unk_0 = next;
    entry->type = 0xb;
    entry->arg0 = arg;

    return current;
}
#endif
/* fzgx:end fn_1_46A8C */

/* fzgx:begin fn_1_45CD8 */
int fn_1_45CD8(int index) {
    s32 j;

    for (j = 0; j < 0x400; j++) {
        index++;
        if (lbl_1_bss_384D8.entries[index].flags == 0) {
            return index;
        }
        if (index >= 0x400) {
            index = 0;
        }
    }

    return index;
}
/* fzgx:end fn_1_45CD8 */

/* fzgx:begin fn_1_45D78 */
int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode) {
    u32 limit;
    LoadEntry *entry;
    u32 i;
    u32 total;
    u32 end;

    limit = start + size;
    entry = lbl_1_bss_384D8.entries;
    total = -1;
    for (i = 0; i < 0x400; i++, entry++) {
        if (entry->flags != 0) {
            if (entry->addr < limit) {
                end = entry->addr + entry->size;
                if (end > start) {
                    if (mode == 0 && (entry->flags & 0x10000000) != 0) {
                        if (out_end != 0) {
                            *out_end = end;
                        }
                        return 0;
                    }
                    entry->flags = 0;
                    if (total == (u32)-1) {
                        total = 0;
                    }
                    total += entry->size;
                }
            }
        }
    }
    return total;
}
/* fzgx:end fn_1_45D78 */

/* fzgx:begin fn_1_45E84 */
s32 fn_1_45E84(s32 value) {
    value += 1;
    if (value >= 0x200) {
        value = 0;
    }
    return value;
}
/* fzgx:end fn_1_45E84 */

/* fzgx:begin fn_1_46C70 */
s32 fn_1_46C70(const char *path) {
    s32 value;
    s32 i;
    LoadEntry *entry;

    value = fn_8000700C(path);
    if (value == -1) {
        return -1;
    }

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400; ) {
        if (entry->flags != 0 && entry->id == value) {
            return entry->addr;
        }
        i++;
        entry++;
    }
    return -1;
}
/* fzgx:end fn_1_46C70 */

/* fzgx:begin fn_1_46DC4 */
s32 fn_1_46DC4(const char *path) {
    LoadEntry *entry;
    s32 count;
    s32 i;
    s32 value;

    count = 0;
    value = fn_8000700C(path);
    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 1024; i++, entry++) {
        if ((entry->flags & 0x10000000) != 0 &&
            entry->id == value) {
            entry->flags &= ~0x10000000;
            count++;
        }
    }
    return count;
}
/* fzgx:end fn_1_46DC4 */

/* fzgx:begin fn_1_46EA8 */
void fn_1_46EA8(u32 value) {
    lbl_1_bss_3DD28.mode = value;
}
/* fzgx:end fn_1_46EA8 */

/* fzgx:begin fn_1_46EB4 */
void fn_1_46EB4(u32 value, u32 value2) {
    lbl_1_bss_3DCDC.start = value;
    lbl_1_bss_3DFF4.end = value2;
}
/* fzgx:end fn_1_46EB4 */

/* fzgx:begin fn_1_46EC8 */
// Returns the current load-state value.
u32 fn_1_46EC8(void) {
    return lbl_1_bss_3DCDC.start;
}
/* fzgx:end fn_1_46EC8 */

/* fzgx:begin fn_1_46ED8 */
u32 fn_1_46ED8(void) {
    return lbl_1_bss_3DFF4.end;
}
/* fzgx:end fn_1_46ED8 */

/* fzgx:begin fn_1_45730 noprologue */
#include "types.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"
#include "fzgx_endian.h"

#ifndef FZGX_LOAD_464BC_TYPES /* the same prologue is repeated per block: one definition per whole-file compile */
#define FZGX_LOAD_464BC_TYPES
typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

/* the archive handle fn_8006A3DC fills (Fn8006A3DCResult), as fn_1_464BC reads it */
typedef struct Fn464BCObject {
    void *unk_00;
    Fn464BCEntry *unk_04;
    void *unk_08;
    u32 unk_0C;
    u8 *unk_10;
} Fn464BCObject;

typedef struct Fn8006A3DCResult {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;
#endif

extern s32 fn_1_45E84(s32);
extern LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadEntry *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern s32 fn_80006C2C(s32 arg0, AvFile *arg1);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006CE4(AvFile *);
#include "rel/main_rel/load_devices.h"
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *path, LoadEntry **out);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern s32 fn_80006D1C(AvFile *arg0, void *dest, s32 size, s32 offset);
extern void fn_1_45A58(uptr arg0);
extern void *fn_80006DFC(AvFile *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(char *buf, u32 size);
extern s32 fn_8006A554(void *, void *);
#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *name, u32 size);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern uptr lbl_1_bss_958[2];
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_8007245C(u32 value);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

s32 fn_1_45730(const char *path, LoadFile *result) {
    LoadEntry *entry;
    s32 status;
    int i;

    status = fn_1_45E98(path, &entry);
    if (status >= 0) {
        result->kind = 1;
        result->entry = *entry;
        return 1;
    }

    if (status < 0) {
        status = fn_8000700C(path);
    }
    if (status < 0) {
        return 0;
    }

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400; i++) {
        if ((entry->flags & 0x40000000) != 0 &&
            (entry->flags & 0x08000000) == 0 &&
            entry->id == status) {
            result->kind = 1;
            result->entry = *entry;
            return 1;
        }
        entry++;
    }

    result->kind = 0;
    return fn_80006C2C(status, &result->file);
}
/* fzgx:end fn_1_45730 */

/* fzgx:begin fn_1_45850 noprologue */
#include "types.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"
#include "fzgx_endian.h"

#ifndef FZGX_LOAD_464BC_TYPES /* the same prologue is repeated per block: one definition per whole-file compile */
#define FZGX_LOAD_464BC_TYPES
typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

/* the archive handle fn_8006A3DC fills (Fn8006A3DCResult), as fn_1_464BC reads it */
typedef struct Fn464BCObject {
    void *unk_00;
    Fn464BCEntry *unk_04;
    void *unk_08;
    u32 unk_0C;
    u8 *unk_10;
} Fn464BCObject;

typedef struct Fn8006A3DCResult {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;
#endif

extern s32 fn_1_45E84(s32);
extern LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadEntry *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern s32 fn_80006C2C(s32 arg0, AvFile *arg1);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006CE4(AvFile *);
#include "rel/main_rel/load_devices.h"
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *path, LoadEntry **out);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern s32 fn_80006D1C(AvFile *arg0, void *dest, s32 size, s32 offset);
extern void fn_1_45A58(uptr arg0);
extern void *fn_80006DFC(AvFile *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(char *buf, u32 size);
extern s32 fn_8006A554(void *, void *);
#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *name, u32 size);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern uptr lbl_1_bss_958[2];
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_8007245C(u32 value);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

s32 fn_1_45850(LoadFile *file) {
    switch (file->kind) {
    case 1:
        return 1;
    case 0:
    default:
        return fn_80006CE4(&file->file);
    }
}
/* fzgx:end fn_1_45850 */

/* fzgx:begin fn_1_45890 noprologue */
// Clear the load-state flag before starting a new load.
void fn_1_45890(void) {
    lbl_1_bss_384D0.busy = 0;
}
/* fzgx:end fn_1_45890 */

/* fzgx:begin fn_1_458A0 noprologue */
static inline void set_load_flag(void) {
    lbl_1_bss_384D0.busy = 1;
}

#pragma opt_propagation off
s32 fn_1_458A0(LoadFile *file, void *dest, u32 size, u32 offset) {
    ARQRequest req;
    struct { u32 value; } len;
    struct { u32 value; } lab_t1;
    len.value = size;
    switch (file->kind) {
    case 1:
        set_load_flag();
        lab_t1.value = len.value;
        DCInvalidateRange(dest, lab_t1.value);
        ARQPostRequest(&req, 0, 1, 1, file->entry.addr + offset, (uptr)dest, len.value, (ARQCallback)fn_1_45890);
        while (fn_1_45AD4() != 0) {
            fn_1_D3214();
            LOAD_WAIT_PUMP();
        }
        return len.value;
    default:
        return fn_80006D1C(&file->file, dest, size, offset);
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_458A0 */

/* fzgx:begin fn_1_45AD4 noprologue */
#include "types.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "sdk_addresses.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"
#include "fzgx_endian.h"

#ifndef FZGX_LOAD_464BC_TYPES /* the same prologue is repeated per block: one definition per whole-file compile */
#define FZGX_LOAD_464BC_TYPES
typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

/* the archive handle fn_8006A3DC fills (Fn8006A3DCResult), as fn_1_464BC reads it */
typedef struct Fn464BCObject {
    void *unk_00;
    Fn464BCEntry *unk_04;
    void *unk_08;
    u32 unk_0C;
    u8 *unk_10;
} Fn464BCObject;

typedef struct Fn8006A3DCResult {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;
#endif

extern s32 fn_1_45E84(s32);
extern LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadEntry *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern s32 fn_80006C2C(s32 arg0, AvFile *arg1);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006CE4(AvFile *);
#include "rel/main_rel/load_devices.h"
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *path, LoadEntry **out);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern s32 fn_80006D1C(AvFile *arg0, void *dest, s32 size, s32 offset);
extern void fn_1_45A58(uptr arg0);
extern void *fn_80006DFC(AvFile *arg);
extern void fn_1_3BDC(u32 arg0);
extern void fn_8000659C(void);
extern u32 lbl_1_bss_384C4;
extern u32 fn_1_46A8C(u32 value);
extern u32 lbl_1_bss_3DCD8;
extern void fn_1_47EE4(s32 index);
extern void fn_1_485C8(u32 arg0);
extern void fn_1_48140(int index);
extern void fn_1_4DDC0(void);
extern void fn_1_4F724(void);
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(char *buf, u32 size);
extern s32 fn_8006A554(void *, void *);
#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *name, u32 size);
extern void OSReport(const char *msg, ...);
extern u32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern uptr lbl_1_bss_958[2];
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072864(u32 arg0);
extern void fn_8007245C(u32 value);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

// Reports whether loading is already active or any load slot is occupied.
int fn_1_45AD4(void) {
    s8 i;

    if (lbl_1_bss_384D0.busy != 0) {
        return 1;
    }

    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_3DCE4.pending[i] != 0) {
            return 1;
        }
    }

    return 0;
}
/* fzgx:end fn_1_45AD4 */

/* fzgx:begin fn_1_45B2C noprologue */
s32 fn_1_45B2C(LoadFile *file) {
    s32 result;
    switch (file->kind) {
    case 1:
        result = file->entry.size;
        break;
    default:
        result = fn_80006DE8(&file->file);
        break;
    }
    return result;
}
/* fzgx:end fn_1_45B2C */

/* fzgx:begin fn_1_45B68 noprologue */
u32 fn_1_45B68(LoadFile *file) {
    switch (file->kind) {
    case 1:
        return file->entry.addr;
    default:
        return (u32)(uptr)fn_80006DFC(&file->file);
    }
}
/* fzgx:end fn_1_45B68 */

/* fzgx:begin fn_1_45BA4 noprologue */
void fn_1_45BA4(s32 value) {
    fn_1_D3214();
    lbl_1_bss_384C8 = value & (value >> 31);
}
/* fzgx:end fn_1_45BA4 */

/* fzgx:begin fn_1_45BE0 noprologue */
void fn_1_45BE0(void) {
    lbl_1_bss_384C8 = 0;
}
/* fzgx:end fn_1_45BE0 */

/* fzgx:begin fn_1_45E98 noprologue */
#include "types.h"
#ifndef __MWERKS__
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "rel/main_rel/load_devices.h"
struct Fn8006A3DCResult;
extern int fn_1_45AD4(void);
#endif

/* Non-owning view of load.c BSS, through its buffer pointer at +0x586c.
 * Individual retail objects retain their definitions and ownership.
 * Compiled with the rest of the file, load.h's declaration is the one in scope. */
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/load.h"

extern void fn_1_D3214(void);
extern void fn_1_45890(void);
extern void DCInvalidateRange(void *, u32);
#include "dolphin/arq.h"
typedef ARQCallback fn_1_45E98_ARQCallback;
typedef ARQRequest fn_1_45E98_ARQRequest;
typedef struct {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} fn_1_45E98_ArcHeader;
typedef struct {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} fn_1_45E98_ArcHandle;
extern s32 fn_8006A3DC(void *header, struct Fn8006A3DCResult *result);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80006FE0(char *buf, u32 size);
extern char *strcat(char *dest, const char *src);
extern s32 fn_8006A554(void *, void *);
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} fn_1_45E98_Entry;
#ifdef __MWERKS__
static inline int is_busy(u8 *base) {
    s8 n;
    if (*(s32 *)(base + 0x10) != 0) return 1;
    for (n = 0; n < 16; n++) {
        if (((s32 *)(base + 0x5824))[n] != 0) return 1;
    }
    return 0;
}
#endif

#ifdef __MWERKS__
extern u8 fn_1_451E4__fzgx_offset_104[];
extern u8 fn_1_451E4__fzgx_offset_110[];
extern u8 fn_1_451E4__fzgx_offset_11C[];
extern u8 fn_1_451E4__fzgx_offset_128[];
extern u8 fn_1_451E4__fzgx_offset_26C[];
extern u8 fn_1_451E4__fzgx_offset_298[];
extern u8 fn_1_451E4__fzgx_offset_39C[];
extern u8 fn_1_451E4__fzgx_offset_3D8[];
extern u8 fn_1_451E4__fzgx_offset_534[];
extern u8 fn_1_451E4__fzgx_offset_64[];
extern u8 fn_1_451E4__fzgx_offset_78[];
extern u8 fn_1_451E4__fzgx_offset_A0[];
extern u8 fn_1_451E4__fzgx_offset_C0[];
extern u8 fn_1_451E4__fzgx_offset_EC[];
extern u8 fn_1_451E4__fzgx_offset_F8[];
#else
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_104 ((u8 *)(fn_1_451E4__fzgx_owner + 0x104))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_110 ((u8 *)(fn_1_451E4__fzgx_owner + 0x110))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_11C ((u8 *)(fn_1_451E4__fzgx_owner + 0x11C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_128 ((u8 *)(fn_1_451E4__fzgx_owner + 0x128))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_26C ((u8 *)(fn_1_451E4__fzgx_owner + 0x26C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_298 ((u8 *)(fn_1_451E4__fzgx_owner + 0x298))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_39C ((u8 *)(fn_1_451E4__fzgx_owner + 0x39C))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_3D8 ((u8 *)(fn_1_451E4__fzgx_owner + 0x3D8))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_534 ((u8 *)(fn_1_451E4__fzgx_owner + 0x534))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_64 ((u8 *)(fn_1_451E4__fzgx_owner + 0x64))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_78 ((u8 *)(fn_1_451E4__fzgx_owner + 0x78))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_A0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xA0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_C0 ((u8 *)(fn_1_451E4__fzgx_owner + 0xC0))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_EC ((u8 *)(fn_1_451E4__fzgx_owner + 0xEC))
FZGX_OWNER(fn_1_451E4);
#define fn_1_451E4__fzgx_offset_F8 ((u8 *)(fn_1_451E4__fzgx_owner + 0xF8))
#endif
static struct {char view[0x4C]; void *jt[15];} fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename = {{0x6C, 0x6F, 0x61, 0x64, 0x2E, 0x63, 0x00, 0x00, 0x63, 0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x6F, 0x70, 0x65, 0x6E, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x0A, 0x00, 0x00, 0x00, 0x63, 0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x72, 0x65, 0x61, 0x64, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x0A, 0x00, 0x00, 0x00, 0x41, 0x52, 0x41, 0x4D, 0x20, 0x61, 0x72, 0x63, 0x68, 0x69, 0x76, 0x65, 0x20, 0x65, 0x78, 0x74, 0x65, 0x6E, 0x64, 0x20, 0x65, 0x72, 0x72, 0x6F, 0x72, 0x00, 0x00, 0x00}, {(void *)fn_1_451E4__fzgx_offset_534, (void *)fn_1_451E4__fzgx_offset_EC, (void *)fn_1_451E4__fzgx_offset_F8, (void *)fn_1_451E4__fzgx_offset_104, (void *)fn_1_451E4__fzgx_offset_110, (void *)fn_1_451E4__fzgx_offset_11C, (void *)fn_1_451E4__fzgx_offset_128, (void *)fn_1_451E4__fzgx_offset_26C, (void *)fn_1_451E4__fzgx_offset_298, (void *)fn_1_451E4__fzgx_offset_39C, (void *)fn_1_451E4__fzgx_offset_3D8, (void *)fn_1_451E4__fzgx_offset_A0, (void *)fn_1_451E4__fzgx_offset_78, (void *)fn_1_451E4__fzgx_offset_C0, (void *)fn_1_451E4__fzgx_offset_64}}; /* fzgx-allow: A1 measured pool bytes and bindings */
static char fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message[0x14] = {0x6E, 0x6F, 0x74, 0x20, 0x61, 0x72, 0x63, 0x68, 0x69, 0x76, 0x65, 0x20, 0x66, 0x69, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00}; /* fzgx-allow: A1 measured pool bytes and bindings */
static s8 fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path[0x10] = {0x2F, 0x00, 0x00, 0x00, 0x4E, 0x6F, 0x74, 0x20, 0x41, 0x52, 0x41, 0x4D, 0x20, 0x41, 0x72, 0x63}; /* fzgx-allow: A1 measured pool bytes and bindings */

/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
s32 fn_1_45E98(const char *path, struct LoadEntry **out) {
    u8 *base;
    s32 n;
    s32 i;
    s32 result;
    fn_1_45E98_ArcHeader *hdr;
    fn_1_45E98_ARQRequest arq;
    char buf[256];
    fn_1_45E98_Entry *tab;
    u32 key;
    fn_1_45E98_Entry *e;
    s32 tmp_call3;

    base = (u8 *)&lbl_1_bss_384C0;

    e = (fn_1_45E98_Entry *)(base + 0x18);
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->unk_0 & 0x04000000) != 0) {
            while (is_busy(base)) fn_1_D3214();
            *(u32 *)(base + 0x10) = 1;
            DCInvalidateRange((*(void **)(base + 0x586c)), e->unk_C);
            ARQPostRequest((struct ARQRequest *)&arq, 0, 1, 1, e->unk_8, *(uptr *)(base + 0x586c), e->unk_C, (fn_1_45E98_ARQCallback)fn_1_45890);
            while (is_busy(base)) fn_1_D3214();
            hdr = *(fn_1_45E98_ArcHeader **)(base + 0x586c);
{
    fn_1_45E98_ArcHandle res;
            tmp_call3 = fn_8006A3DC(hdr, (struct Fn8006A3DCResult *)&res);
            if (!tmp_call3) {
                OSPanic(fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename.view, 0x370, fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message);
            }
            fn_80006FE0(buf, 0xff);
            strcat(buf, (const char *)fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path);
            strcat(buf, path);
            result = fn_8006A554(&res, buf);
}
            if (result > 0) {
                key = e->unk_8 + *(u32 *)(*(u8 **)(base + 0x586c) + hdr->data_offset + result * 12 + 4);
                tab = (fn_1_45E98_Entry *)(base + 0x18);
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->unk_0 & 0x48000000) == 0x48000000 && tab->unk_8 == key) {
                        *out = (struct LoadEntry *)tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#else
s32 fn_1_45E98(const char *path, struct LoadEntry **out) {
    s32 n;
    s32 i;
    s32 result;
    fn_1_45E98_ArcHeader *hdr;
    ARQRequest arq;
    char buf[256];
    LoadEntry *tab;
    u32 key;
    LoadEntry *e;
    fn_1_45E98_ArcHandle res;

    e = lbl_1_bss_384D8.entries;
    result = -1;
    for (i = 0; i < 0x400 && result == -1; i++, e++) {
        if ((e->flags & 0x04000000) != 0) {
            while (fn_1_45AD4()) { fn_1_D3214(); LOAD_WAIT_PUMP(); }
            lbl_1_bss_384D0.busy = 1;
            DCInvalidateRange((void *)lbl_1_bss_3DD28.buffer, e->size);
            ARQPostRequest(&arq, 0, 1, 1, e->addr, lbl_1_bss_3DD28.buffer, e->size, (ARQCallback)fn_1_45890);
            while (fn_1_45AD4()) { fn_1_D3214(); LOAD_WAIT_PUMP(); }
            hdr = (fn_1_45E98_ArcHeader *)lbl_1_bss_3DD28.buffer;
            if (!fn_8006A3DC(hdr, (struct Fn8006A3DCResult *)&res)) {
                OSPanic(fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_filename.view, 0x370, fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_message);
            }
            fn_80006FE0(buf, 0xff);
            strcat(buf, (const char *)fn_1_45E98__fzgx_pool_native_lbl_1_data_6730_path);
            strcat(buf, path);
            result = fn_8006A554(&res, buf);
            if (result > 0) {
                key = e->addr + FZGX_BE32_LOAD((u8 *)lbl_1_bss_3DD28.buffer + FZGX_BE32_FIELD(hdr->data_offset) + result * 12 + 4);
                tab = lbl_1_bss_384D8.entries;
                for (n = 0; n < 0x400; n++, tab++) {
                    if ((tab->flags & 0x48000000) == 0x48000000 && tab->addr == key) {
                        *out = tab;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#endif
#ifndef __MWERKS__
/* the strings of the static pool view above, under the retail name other blocks use */
char fn_1_45E98__lbl_1_data_6730[0x4C] __asm__("lbl_1_data_6730") =
    "load.c\0\0cannot open file\n\0\0\0cannot read file\n\0\0\0ARAM archive extend error\0\0";
#endif
/* fzgx:end fn_1_45E98 */

/* fzgx:begin fn_1_469BC noprologue */
#include "types.h"
#ifndef __MWERKS__
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/load.h"
#endif

#ifndef REL_MAIN_REL_LOAD_H
extern u32 lbl_1_bss_384C0[];
#endif

// Clears invalid entries in the load table and mirrors its first value.
/* WARNING: compiler-diff device, not original code: the MWCC body reads load.c's .bss as one block
   off lbl_1_bss_384C0 (retail addresses it off one base register); the objects are separate
   elsewhere, so the other compilers name them. */
#ifdef __MWERKS__
void fn_1_469BC(void) {
    u32 *base;
    u32 *entry;
    int i;

    base = (u32 *)&lbl_1_bss_384C0;
    entry = base + 6;
    for (i = 0; i < 0x400;) {
        if (entry[0] == ((u32)1 << 31)) {
            entry[0] = 0;
            base[0x1606] = entry[2];
        }
        i++;
        entry += 4;
    }
    base[1] = base[0];
}
#else
void fn_1_469BC(void) {
    LoadEntry *entry;
    int i;

    entry = lbl_1_bss_384D8.entries;
    for (i = 0; i < 0x400;) {
        if (entry->flags == ((u32)1 << 31)) {
            entry->flags = 0;
            lbl_1_bss_3DCD8 = entry->addr;
        }
        i++;
        entry++;
    }
    lbl_1_bss_384C4 = lbl_1_bss_384C0.unk_0;
}
#endif
/* fzgx:end fn_1_469BC */
