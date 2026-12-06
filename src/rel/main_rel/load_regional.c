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
