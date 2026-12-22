#include "types.h"
#include "rel/main_rel/globals.h"
#include "fzgx_layout.h"
#include "fzgx_endian.h"

typedef struct RelocData {
    u32 count;
    u32 values[1];
} RelocData;

/* A motion file (.mta) starts with this table: the name count (bit 31 set once relocated), then
 * count + 1 offsets from the start of the file: the name strings, then one per animation.
 * Retail relocates them in place into pointers; a 64-bit host keeps them as offsets. */
typedef struct StringTable {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings;
#endif
} StringTable;

extern sptr fn_1_48B0(u32 size, u32 align);
extern uptr fn_80070DE0(uptr callback);
extern void *fn_1_D3884(char *path);
extern void *fn_1_D358C(const char *path, void *texture);
extern void fn_1_465D0(char *path, u32 flag);
extern void fn_800711A8(Obj_1_bss_38458_Target *model);
extern void fn_80071718(void *texture);
extern int sprintf(char *buffer, const char *format, ...);
extern s32 DVDConvertPathToEntrynum(char *path);
extern u32 strlen(const char *s);
extern int strcmp(const char *a, const char *b);
extern u32 lbl_801A6CE0;

char *lbl_1_data_66A0[8] = {
    "init/ptnfz",
    "init/sel",
    "init/race",
    "init/custom",
    "init/operation",
    "init/operation_us",
    "init/story",
    NULL,
};

uptr lbl_1_bss_38450;
uptr lbl_1_bss_38454;
Obj_1_bss_38458_Target *lbl_1_bss_38458;
uptr lbl_1_bss_3845C;
uptr lbl_1_bss_38460[7];
s32 lbl_1_bss_3847C[7];
void *lbl_1_bss_38498[7];
uptr lbl_1_bss_384B4;

void fn_1_41134(u32 index, char *name);
void fn_1_411D4(u32 index, char *name);
void fn_1_412A0(u32 index);

/* fzgx:begin fn_1_40F54 */
// Initializes the related game state with the standard allocation size.
sptr fn_1_40F54(u32 size) {
    return fn_1_48B0(size, 0x20);
}
/* fzgx:end fn_1_40F54 */

/* fzgx:begin fn_1_40F78 */
// Initializes the shared resource handles when the subsystem is enabled.
void fn_1_40F78(void) {
    uptr previous;
    void *decoded_data;
    if ((lbl_801A6CE0 & 1) == 0) {
        lbl_1_bss_38450 = 0;
        lbl_1_bss_38454 = 0;
        return;
    }
    previous = fn_80070DE0((uptr)fn_1_40F54);
    decoded_data = fn_1_D3884("init/common.tpl");
    lbl_1_bss_38450 = (uptr)decoded_data;
    lbl_1_bss_38454 = (uptr)fn_1_D358C("init/common.gma", decoded_data);
    fn_80070DE0(previous);
}
/* fzgx:end fn_1_40F78 */

/* fzgx:begin fn_1_4100C */
// Initializes both shared data blocks with their default state.
void fn_1_4100C(void) {
    fn_1_465D0("init/efcmdl.tpl", 1);
    fn_1_465D0("init/efcmdl.gma", 1);
}
/* fzgx:end fn_1_4100C */

/* fzgx:begin fn_1_41048 */
void fn_1_41048(void) {
    void *value;
    if (lbl_1_bss_38458 == 0) {
        value = fn_1_D3884("init/efcmdl.tpl");
        lbl_1_bss_3845C = (uptr)value;
        lbl_1_bss_38458 = (Obj_1_bss_38458_Target *)fn_1_D358C("init/efcmdl.gma", value);
    }
}
/* fzgx:end fn_1_41048 */

/* fzgx:begin fn_1_410A0 */
void fn_1_410A0(void) {
    if (lbl_1_bss_38458 != 0) {
        fn_800711A8(lbl_1_bss_38458);
        lbl_1_bss_38458 = 0;
    }
    if (lbl_1_bss_3845C != 0) {
        fn_80071718((void *)lbl_1_bss_3845C);
        lbl_1_bss_3845C = 0;
    }
}
/* fzgx:end fn_1_410A0 */

/* fzgx:begin fn_1_41104 */
// Forwards the selected message entry to the formatter.
void fn_1_41104(u32 index) {
    fn_1_41134(index, lbl_1_data_66A0[index]);
}
/* fzgx:end fn_1_41104 */

/* fzgx:begin fn_1_41134 */
// Format the value with each registered template and publish both results.
void fn_1_41134(u32 index, char *name) {
    char buffer[128];
    sprintf(buffer, "%s.tpl", name);
    fn_1_465D0(buffer, 1);
    sprintf(buffer, "%s.gma", name);
    fn_1_465D0(buffer, 1);
}
/* fzgx:end fn_1_41134 */

/* fzgx:begin fn_1_411A4 */
// Forwards the indexed message entry to the follow-up handler.
void fn_1_411A4(u32 index) {
    fn_1_411D4(index, lbl_1_data_66A0[index]);
}
/* fzgx:end fn_1_411A4 */

/* fzgx:begin fn_1_411D4 */
void fn_1_411D4(u32 index, char *name) {
    char tpl_path[128];
    char gma_path[128];
    s32 entry;
    sprintf(gma_path, "%s.gma", name);
    entry = DVDConvertPathToEntrynum(gma_path);
    if (lbl_1_bss_38460[index] == 0 || lbl_1_bss_3847C[index] != entry) {
        fn_1_412A0(index);
        lbl_1_bss_3847C[index] = entry;
        sprintf(tpl_path, "%s.tpl", name);
        lbl_1_bss_38498[index] = fn_1_D3884(tpl_path);
        lbl_1_bss_38460[index] = (uptr)fn_1_D358C(gma_path, lbl_1_bss_38498[index]);
    }
}
/* fzgx:end fn_1_411D4 */

/* fzgx:begin fn_1_412A0 */
void fn_1_412A0(u32 index) {
    if (lbl_1_bss_38498[index] != 0) {
        fn_80071718(lbl_1_bss_38498[index]);
    }
    if (lbl_1_bss_38460[index] != 0) {
        fn_800711A8((Obj_1_bss_38458_Target *)lbl_1_bss_38460[index]);
    }
    lbl_1_bss_38498[index] = 0;
    lbl_1_bss_38460[index] = 0;
    lbl_1_bss_3847C[index] = -1;
}
/* fzgx:end fn_1_412A0 */

/* fzgx:begin fn_1_41328 */
#if !FZGX_RETAIL_LAYOUT
/* Host conversion of a motion file, once, in place (the disc data is big-endian). Layout of one
 * animation, as fn_1_4270C reads it: u16 frame count, u16 bone count, then per bone a u16 channel
 * mask and 2 unused bytes, and for each of the 9 mask bits (3 groups of translation/rotation/scale
 * axes), when set: u16 key count, 2 unused bytes, count 0x10-byte keys {u16 flags, u16 frame,
 * f32 value, f32 tanIn, f32 tanOut}. Every field is turned into a native value; the byte
 * arrays (names) are untouched. */
static void mota_native16(u8 *p) {
    u16 v = FZGX_BE16_LOAD(p);
    __builtin_memcpy(p, &v, sizeof v);
}

static void mota_native32(u8 *p) {
    u32 v = FZGX_BE32_LOAD(p);
    __builtin_memcpy(p, &v, sizeof v);
}

/* Sizes of the heap blocks the file loaders (fn_1_12A8A4, fn_1_12A9BC, fn_1_9D420) filled, by start
 * address: the host parses a motion or skeleton file in place and its counts and offsets are the file's own
 * words, so a damaged or truncated file must not make a parse or an allocation run past the block. Every
 * loader that feeds such a parser notes its block right after loading; a note evicts the entries whose
 * range it overlaps (the block of an older entry was freed and its address handed out again), so a stale
 * size never answers for a new block. The ring holds more than the cached .skl/.mta of a stage (5 + 5). */
#define MOTA_BLOCKS 32
static struct {
    const void *base;
    u32 size;
} mota_blocks[MOTA_BLOCKS];
static unsigned mota_block_next;

void fzgx_mota_note_block(const void *base, u32 size) {
    uptr lo = (uptr)base;
    uptr hi = lo + size;
    unsigned slot = MOTA_BLOCKS;
    unsigned i;

    for (i = 0; i < MOTA_BLOCKS; i++) {
        uptr entry_lo = (uptr)mota_blocks[i].base;

        if (mota_blocks[i].base != NULL && entry_lo < hi && lo < entry_lo + mota_blocks[i].size) {
            mota_blocks[i].base = NULL;
            mota_blocks[i].size = 0;
        }
        if (mota_blocks[i].base == NULL && slot == MOTA_BLOCKS) {
            slot = i;
        }
    }
    if (slot == MOTA_BLOCKS) {
        slot = mota_block_next++ % MOTA_BLOCKS;
    }
    mota_blocks[slot].base = base;
    mota_blocks[slot].size = size;
}

/* Size of the block that starts at base (0 = no loader noted it). */
u32 fzgx_noted_block_size(const void *base) {
    unsigned i;

    for (i = 0; i < MOTA_BLOCKS; i++) {
        if (mota_blocks[i].base == base) {
            return mota_blocks[i].size;
        }
    }
    return 0;
}

static int mota_unknown_reported;

/* A parse that finds no noted block runs unbounded: say so once, it means a loader does not note. */
static void mota_unknown(const char *what) {
    extern void OSReport(const char *format, ...);

    if (!mota_unknown_reported) {
        mota_unknown_reported = 1;
        OSReport("mta: %s has no noted block size, its parse is not bounded\n", what);
    }
}

/* Bone count of the .skl file at file: its own word, capped by what its noted block can hold (no cap, and a
 * report, when no loader noted the block). One bone is 0x30 bytes and a NUL-terminated name, so (size - 4) / 0x31 never undercounts what
 * fn_1_4247C's per-bone check accepts. The loader's allocation and fn_1_4247C both ask here. */
u32 fzgx_skl_bone_count(const void *file) {
    u32 count = FZGX_BE16_LOAD(file);
    u32 block = fzgx_noted_block_size(file);
    u32 fit;

    if (block == 0) {
        mota_unknown("skeleton");
        return count;
    }
    fit = block < 4 ? 0 : (block - 4) / 0x31;
    return count < fit ? count : fit;
}

static int mota_reported;

static void mota_overrun(const char *what) {
    extern void OSReport(const char *format, ...);

    if (!mota_reported) {
        mota_reported = 1;
        OSReport("mta: %s past its block, conversion stopped there\n", what);
    }
}

/* Converts the animation at p, which may use at most room bytes; returns the bytes it uses, or 0
 * when it would run past room (the fields up to there are converted, nothing is written beyond). */
static size_t mota_native_anim(u8 *p, size_t room) {
    u8 *start = p;
    u32 bones;
    u32 bone;

    if (room < 4) {
        return 0;
    }
    bones = FZGX_BE16_LOAD(p + 2);
    mota_native16(p);
    mota_native16(p + 2);
    p += 4;
    for (bone = 0; bone < bones; bone++) {
        u32 mask;
        u32 channel;

        if (room - (size_t)(p - start) < 4) {
            return 0;
        }
        mask = FZGX_BE16_LOAD(p);
        mota_native16(p);
        p += 4;
        for (channel = 0; channel < 9; channel++) {
            if (mask & 1) {
                u32 count;
                u32 key;

                if (room - (size_t)(p - start) < 4) {
                    return 0;
                }
                count = FZGX_BE16_LOAD(p);
                mota_native16(p);
                p += 4;
                if ((room - (size_t)(p - start)) / 0x10 < count) {
                    return 0;
                }
                for (key = 0; key < count; key++) {
                    mota_native16(p);
                    mota_native16(p + 2);
                    mota_native32(p + 4);
                    mota_native32(p + 8);
                    mota_native32(p + 12);
                    p += 0x10;
                }
            }
            mask >>= 1;
        }
    }
    return (size_t)(p - start);
}
#endif

void fn_1_41328(RelocData *data) {
#if FZGX_RETAIL_LAYOUT
    u32 *values = data->values;
    u32 count = data->count;
    u32 i = 0;

    if (count & ((u32)1 << 31)) {
        return;
    }

    for (i = 0; i <= count; i++) {
        values[i] += (uptr)data;
    }

    data->count |= ((u32)1 << 31);
#else
    u32 count = FZGX_BE32_LOAD(&data->count);
    size_t size = fzgx_noted_block_size(data);
    size_t done_end = 0;
    size_t from = 0;
    u32 i;

    if (count & ((u32)1 << 31)) {
        return;
    }
    if (size == 0) {
        mota_unknown("motion file");
    }
    if (size != 0 && ((size_t)count + 2) * 4 > size) {
        mota_overrun("offset table");
        return;
    }

    for (i = 0; i <= count; i++) {
        mota_native32((u8 *)&data->values[i]);
    }
    /* Animations in ascending offset order: two names may share one (converted once), and one that
     * starts inside an already converted one is never converted again. Each may use only the bytes
     * up to the next animation (the last one up to the end of the block when it is known). */
    for (;;) {
        size_t start = 0;
        size_t next = 0;
        size_t used;
        int found = 0;

        for (i = 1; i <= count; i++) {
            size_t v = data->values[i];

            if (v < from || (found && v >= start)) {
                continue;
            }
            start = v;
            found = 1;
        }
        if (!found) {
            break;
        }
        from = start + 1;
        for (i = 1; i <= count; i++) {
            if (data->values[i] > start && (next == 0 || data->values[i] < next)) {
                next = data->values[i];
            }
        }
        if (next == 0 || (size != 0 && next > size)) {
            next = size != 0 ? size : (size_t)-1 / 2;
        }
        if (start >= next) {
            mota_overrun("animation offset");
            continue;
        }
        if (start < ((size_t)count + 2) * 4 || start < done_end) {
            continue;
        }
        used = mota_native_anim((u8 *)data + start, next - start);
        if (used == 0) {
            mota_overrun("animation");
            continue;
        }
        done_end = start + used;
    }

    FZGX_BE32_STORE(&data->count, count | ((u32)1 << 31));
#endif
}
/* fzgx:end fn_1_41328 */

/* fzgx:begin fn_1_41418 */
char *fn_1_41418(StringTable *table, u32 index) {
#if FZGX_RETAIL_LAYOUT
    u32 count = table->count & 0x7fffffff;
    char *str = table->strings;
#else
    u32 count;
    char *str;

    if (table == NULL) {  /* fn_1_961F0 clears a part's resource when its car is torn down; the callers read the name unchecked */
        return (char *)"";
    }
    count = FZGX_BE32_LOAD(&table->count) & 0x7fffffff;
    str = (char *)table + table->strings;
#endif

    if (index >= count) {
#ifdef __MWERKS__
        return 0;
#else
        /* every caller hands the result to str*() or "%s" unchecked; retail reads low memory there, the host must not read NULL */
        return (char *)"";
#endif
    }

    while (index != 0) {
        str += strlen(str) + 1;
        index -= 1;
    }

    return str;
}
/* fzgx:end fn_1_41418 */

/* fzgx:begin fn_1_41488 */
int fn_1_41488(StringTable *table, const char *value) {
#if FZGX_RETAIL_LAYOUT
    u32 count = table->count & 0x7fffffff;
    char *str = table->strings;
#else
    u32 count = FZGX_BE32_LOAD(&table->count) & 0x7fffffff;
    char *str = (char *)table + table->strings;
#endif
    u32 index = 0;

    while (index < count) {
        if (strcmp(value, str) == 0) {
            return index;
        }
        str += strlen(str) + 1;
        index += 1;
    }

    return -1;
}
/* fzgx:end fn_1_41488 */
