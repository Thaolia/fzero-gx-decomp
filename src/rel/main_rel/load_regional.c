/* Previously matched Japan/PAL units of load.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/load_state.h"
#include "rel/main_rel/load.h"
#include "dolphin/dvd.h"
#include "sdk_addresses.h"




typedef struct Fn464BCEntry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn464BCEntry;

typedef struct Fn464BCObject {
    u8 unk_00[4];
    Fn464BCEntry *unk_04;
    u8 unk_08[8];
    u8 *unk_10;
} Fn464BCObject;

typedef struct fn_1_45BF0_LoadEntry {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
} fn_1_45BF0_LoadEntry;

typedef struct {
    u8 pad_0[8];
    u32 aram;
    u32 end;
} LoadArchive;

typedef struct {
    void *header;
    void *data;
    void *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Fn8006A3DCResult;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCHeader {
    u32 magic;
    u32 data_offset;
    u32 unk_8;
    u32 table_offset;
} Sig_fn_8006A3DC_Fn8006A3DCHeader;

typedef struct Sig_fn_8006A3DC_Fn8006A3DCResult {
    void *header, *data, *table;
    u32 count;
    void *end;
    u32 unk_14;
    u32 unk_18;
} Sig_fn_8006A3DC_Fn8006A3DCResult;
extern s32 fn_1_45E84(s32);
extern fn_1_45BF0_LoadEntry *fn_1_45BF0(u32 size);
extern void fn_1_45BE0(void);
extern void fn_1_45BA4(s32);
extern void fn_1_451D4(void);
extern int fn_1_46144(LoadArchive *archive, s32 locked, s32 named);
extern void *memset(void *, int, u32);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 fn_1_45E98(const char *arg0, void *arg1);
extern s32 fn_8000700C(const char *path);
extern void DCInvalidateRange(void *, u32);
extern void fn_1_45890(void);
extern void fn_1_D3214(void);
extern int fn_1_45AD4(void);
extern void fn_1_45A58(uptr arg0);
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
extern u8 lbl_1_bss_3E024[52];
extern char lbl_1_data_1A3AC[5];
extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern char *strcat(char *dest, const char *src);
extern void fn_1_48004(s32 index, s32 image);
extern int fn_1_45D78(u32 start, u32 size, u32 *out_end, s32 mode);
extern int fn_1_45CD8(int);
extern s32 fn_8006A3DC(void *header, Fn8006A3DCResult *result);
extern void fn_80006FE0(char *arg0, u32 arg1);
extern s32 fn_8006A554(void *, void *);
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
extern u32 fn_1_46EC8(void);
extern u32 fn_1_46ED8(void);
extern void fn_1_464BC(Fn464BCObject *object, u32 index, void *arg2, u32 arg3);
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
/* the colour is passed by value (GXColor / a 4-byte record) */
struct fn_800371F8_Color { u8 r, g, b, a; };
extern void fn_800371F8(s32, struct fn_800371F8_Color);
extern void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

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
    initial = lbl_1_bss_384C0;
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

    entry = &lbl_1_bss_384D8.commands[lbl_1_bss_384C0];
    lbl_1_bss_384C0 = next;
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
