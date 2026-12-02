#include "types.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/rob_size.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/archive.h"
#include "rel/main_rel/loadfile.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/memcard_task.h"
#include "rel/main_rel/archive_state.h"
#include "rel/main_rel/car_panel.h"
#include "game/main_rel/car_types.h"

/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define ARCHIVE_C_PROLOGUE






typedef unsigned char u8;



typedef signed short s16;

typedef struct {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} fn_1_12C0EC_FnData;

typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings; /* an offset from the table: fn_1_41488 reads it so on LP64 */
#endif
} Sig_fn_1_41488_Fn41488Data;

/* a view of Fn8E7D0Car (rob_car.h): rob_offsets.h places the members that move on LP64 */
typedef struct {
    u8 pad_0[ROB_VIEW_OFF(0x24, skel_motion)];
    Sig_fn_1_41488_Fn41488Data *strings;
} Fn12E0B8_Names;

typedef struct {
    u8 pad_0[ROB_VIEW_OFF(0x18, unk_18)];
    u32 flags;
    u8 pad_1C[ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x18, unk_18) - 4];
    u8 event[ROB_VIEW_OFF(0x8, part_unk_8)];
    Fn12E0B8_Names *names;
    u8 pad_154[FZGX_ROB_SIZE - ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x8, part_unk_8) - sizeof(void *)];
} Fn12E0B8_Car;
typedef char fzgx_fn_12E0B8_car_size_check_0[sizeof(Fn12E0B8_Car) == FZGX_ROB_SIZE ? 1 : -1];

typedef struct {
    u8 pad_0[2 * FZGX_ROB_SIZE];
} fn_1_12BB18_Car2;

typedef struct {
    u8 pad_0[0x4];
    s16 needed;
    u8 pad_6[0x8];
    s16 id;
    u8 pad_10[0x10];
} fn_1_12BB18_Slot;

typedef struct {
    fn_1_12BB18_Slot slots[4];
    u8 pad_80[0x18];
    u32 mask;
    u8 pad_9C[0x3];
    u8 level[4];
} fn_1_12BB18_Data;

typedef struct {
    s16 state;
    u8 pad_2[0x1A];
} fn_1_12BB18_State;

struct Table {
    s16 values[66];
};


typedef struct {
    u8 data[FZGX_ROB_SIZE];
} fn_1_12DAEC_Object;

struct fn_1_12B120_lbl_1_rodata_8178 {
    f64 unk_0;
};

typedef Car Car_12C110;

typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} Entry_12B664;

typedef struct {
    Entry_12B664 ents[4];
    u8 pad_80[0x14];
    u32 unk_94;
} Menu_12B664;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x1A];
} Slot_12B664;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x2];
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x17];
} Slot_12C110;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

typedef struct { s32 v[41]; } Tbl;

typedef struct MappingTable {
    s32 values[41];
} MappingTable;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Sig_fn_1_8F45C_Fn1_8F45C_Object;

typedef struct {
    u8 pad0[0x12]; u16 field_12; u8 pad14[0x12]; u8 field_26;
    void *field_28; u8 pad2c[8]; void *field_34; u8 pad38[0x14]; u8 field_4c;
} Sig_fn_1_933D8_Fn933D8Node;

typedef struct { u8 pad0[0x1c]; Sig_fn_1_933D8_Fn933D8Node *field_1c; } Sig_fn_1_933D8_Fn933D8Car;

typedef struct { u8 pad0[0x24]; void *field_24; } Sig_fn_1_933D8_Fn933D8Data;

typedef struct { u8 pad0[8]; Sig_fn_1_933D8_Fn933D8Data *field_8; void *field_c; } Sig_fn_1_933D8_Fn933D8Slot;

struct fn_1_12E468_Arg0 { u16 unk_0; };

typedef struct {
    s16 values[6];
} fn_1_12F028_Entry;

typedef struct {
    fn_1_12F028_Entry entries[11];
} EntryTable;

typedef Vec3 Vec;

/* the race progress record fn_1_8627C returns: the shared type, so host offsets follow its pointer slots */
typedef CarProgress Progress;

typedef struct {
    u32 flags;
} Pad;

struct fn_1_130B8C_p0 {
    u32 unk_0;
    f32 unk_4;
    u32 unk_8;
    u32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    f32 unk_1C;
};

struct fn_1_130B8C_p1 {
    u8 unk_0[0x68];
    f32 unk_68;
#if FZGX_RETAIL_LAYOUT
    u8 unk_6C[0x98];
#else
    u8 unk_6C[__builtin_offsetof(CarProgress, unk_104) - 0x6C]; /* CarProgress holds pointers before +0x104 */
#endif
    u16 unk_104;
    u8 unk_106[2];
    f32 unk_108;
};

typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 unk_14;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 pad_28[0xA];
    u8 mode;
} CpuBlock;

typedef struct {
    u32 flags;
    s16 id;
    s16 unk_6;
    u8 pad_8[0x74];
    Vec pos;
    u8 pad_88[0xF4];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[0x2FC];
    CpuBlock *ai;
} Machine;

typedef struct {
    u8 data[FZGX_ROB_SIZE];
} fn_1_12DAEC_2_Object;

typedef struct {
    s16 values[6];
} fn_1_12F028_2_Entry;

typedef struct {
    fn_1_12F028_2_Entry entries[11];
} fn_1_12F028_EntryTable;
#ifdef __MWERKS__
extern s32 lbl_1_bss_897A4;
extern s32 lbl_1_bss_897A8;
#endif
extern void OSPanic(const char *arg0, s32 arg1, ...);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern s32 fn_8006A480(void *arg0, void *arg1, void *arg2);
extern sptr fn_8006A998(void *arg0);
extern u32 fn_8006A9AC(void *arg0);
extern void *fn_1_12AC28(void *arg0, void **arg1, void **arg2);
extern void *fn_1_12ADC8(const char *path, void *texture, void **buffer, u32 *size);
extern s32 fn_1_12BB18(Fn12E0B8_Car *cars, fn_1_12BB18_Car2 *cars2, fn_1_12BB18_Data *data, fn_1_12BB18_State *states, s32 force);
extern void fn_1_8D168(void *arg);
extern void fn_1_14DB48(u32 *state, void *arg1, u32 arg2);
extern void fn_1_14DBCC(void *arg);
extern u32 fn_1_95120(void *arg);
extern const struct Table lbl_1_rodata_8230;
extern u32 lbl_801A66A0;
extern void fn_1_7B2E8(u32 course);
extern void fn_1_13C1A0(u8 *arg0);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_426C(u32 arg0);
extern void fn_1_7B4C0(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern int lbl_801A6410;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
#ifdef __MWERKS__
extern s32 lbl_1_bss_8CA44[10];
#endif
extern uptr fn_1_435C(uptr value);
extern void *fn_1_45D0(u32 arg0, u32 arg1, void *arg2, u32 arg3);
extern void fn_8006A9B4(void *arg0, void *arg1);
extern void fn_80006E10(const char *path);
extern void fn_1_12DAEC(fn_1_12DAEC_2_Object *objs, fn_1_12DAEC_2_Object *subObjs, u32 arg2, uptr owner, s32 *handles, s32 *subHandles, s32 tracked);
extern void fn_1_12C524(void *arg);
extern void fn_1_12C000(void *arg, s16 count);
extern void fn_1_8CED0(void *arg, u16 a, u16 b);
extern void fn_1_8D0A4(void *arg);
extern s16 fn_1_12C930(s16);
extern u8 lbl_1_data_20D1C[180];
extern u8 lbl_1_bss_8B4EC[128];
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dest, const char *src);
extern s32 fn_1_F89E4(u8 value);
extern u32 fn_1_12FD4(LoadFile *file, u8 *dst);
extern void DCFlushRange(void *arg0, u32 arg1);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void *fn_1_D38A4(void *data, void *base);
extern void *fn_1_D3884(void *name);
extern void *fn_1_D35B0(void *data, void *base, void *user);
extern void *fn_1_D358C(const char *path, void *texture);
extern void fn_1_A2D84(u32 arg0);
extern int fn_1_8623C(void);
extern void *fn_1_36AD0(void);
extern u32 fn_1_151BE8(s16 row, s16 col);
extern void fn_1_12C0EC(fn_1_12C0EC_FnData *arg);
extern u8 lbl_1_bss_A48[64];
extern int fn_1_4C10(void);
extern void fn_1_12E0B8(s16 slot, s16 id, Fn12E0B8_Car *car, Fn12E0B8_Car *others, s32 check, const char **names, u32 index);
extern void fn_1_12F150(s16 index, u32 value_100, u32 value_110);
extern s32 fn_1_467F4(void);
extern void fn_1_A5344(u8 value, s16 index);
extern void fn_1_12B664(s16 idx, Menu_12B664 *obj, Slot_12B664 *slots);
extern u32 fn_1_12F228(void);
extern void fn_1_12F1E8(s32 value);
extern void fn_1_12ECA8(s16 arg0, s16 arg1, void *arg2, void *arg3, void *arg4);
extern int fn_1_D6698(void);
extern int fn_1_D6690(void);
extern void fn_1_12F17C(void);
extern uptr fn_1_12F118(void);
extern void fn_1_12D354(s32 arg0, u32 arg1, void *arg2);
extern void fn_1_8F198(void *, s32, u32, u32);
extern void fn_1_8F45C(Fn1_8F45C_Object *obj, s32 idx, u32 mask, u32 mask2);
extern Tbl lbl_1_rodata_8180;
extern void fn_1_8F62C(void *car);
extern void fn_1_12CEA8(u32 arg0, u8 *arg1, u32 arg2, u32 arg3, s32 arg4);
extern void fn_1_8F494(void *);
extern EntryTable lbl_1_rodata_8338;
extern u8 lbl_1_data_2B0D4[112];
extern u8 fn_1_F8CF0(s32 shift);
extern uptr fn_1_8627C(s32 index);
extern void fn_1_130F98(void);
extern void fn_1_131000(void);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_AA6D8(s32 arg0, u8 arg1, void *arg2);
extern int sprintf(char *s, const char *format, ...);
extern uptr fn_1_12A4B0(LoadFile *arg0, s32 arg1, s32 arg2);
extern s32 fn_8006A3DC(void *, void *);
extern size_t strlen(const char *str);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern u32 lbl_1_rodata_8160[4];
extern f32 lbl_1_rodata_8170;
extern struct fn_1_12B120_lbl_1_rodata_8178 lbl_1_rodata_8178;
extern u32 __cvt_fp2unsigned(f64);
extern u16 fn_1_A5D88(void);
extern void fn_1_12BF7C(void *arg, s16 count, u32 a, u32 b);
extern void fn_1_12C110(Car_12C110 *cars, s16 arg1, s16 arg2);
extern void fn_1_12C47C(void *arg0, void *arg1, s32 arg2);
extern void fn_1_12D404(u8 *arg0, u8 *arg1, u32 arg2, uptr arg3, s32 *arg4, s32 (*arg5)[2], uptr arg6, u32 arg7, s32 arg8, const char **arg9, u32 arg10);
extern s32 fn_1_132488;
extern void fn_1_80058(s8 arg0, u8 *arg1);
extern void fn_1_80270(void *arg0, void *arg1);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_12AC00(void *arg0);
extern void *lbl_1_bss_6D82C;
extern void fn_80071718(void *arg);
extern int fn_1_41488(Sig_fn_1_41488_Fn41488Data *, const char *);
extern void fn_1_933D8(Fn12E0B8_Car *, void *, u16);
extern void fn_1_934CC(void *arg0, void *arg1, void *arg2);
extern u8 lbl_1_bss_8B5CC[32];
extern u8 fn_1_12E424(void *arg0, u8 *arg1);
extern int fn_1_12E468(struct fn_1_12E468_Arg0 *arg0, void *arg1);
extern s8 lbl_1_bss_9C[8];
extern u32 lbl_801A63C0;
extern void *fn_1_86254(int index);
extern void fn_1_130B8C(struct fn_1_130B8C_p0 *p0, struct fn_1_130B8C_p1 *p1);
extern void fn_1_C4ABC(Machine *car);
extern void * fn_1_E54A8(s16 type, s16 index);
extern u8 *fn_1_E5750(u8 *self);
extern u8 *fn_1_E5748(u8 *self);
extern f32 *fn_1_E5768(void *);
extern f32 fn_1_E57E4(void *base);
extern s16 fn_1_E5430(s16 index);
extern u32 fn_1_864E8(int index);
extern f32 fn_1_8652C(int index);
extern f32 lbl_8006D534(Vec *, Vec *);
extern f32 lbl_8006D0B4(f32);
extern f64 __fabs(f64);
extern int __abs(int);

/* The string block at lbl_1_data_40600 is a run of separate objects. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define ARCHIVE_FILE(base) ((base) + 8)
#define ARCHIVE_MSG(base, off) ((base) + (off))
#else
#define ARCHIVE_FILE(base) ((void)(base), (char *)lbl_1_data_40608)
#define ARCHIVE_MSG(base, off) ((void)(base), (char *)lbl_1_data_40614 + ((off) - 0x14))
#endif

#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define ARCHIVE_DATA_40A7C(base, off) ((base) + (off))
#else
/* Strings at lbl_1_data_40798 + 0x2E4 and up are lbl_1_data_40A7C. */
#define ARCHIVE_DATA_40A7C(base, off) ((void)(base), (char *)lbl_1_data_40A7C + ((off) - 0x2E4))
#endif

/* fzgx:begin fn_1_12A290 */
void *fn_1_12A290(s32 index) {
    if (index == -1) {
        return 0;
    }
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    return (void *)(uptr)(&lbl_1_bss_897AC.unk_0)[index * 27 + 26];
#else
    return (void *)((ArchiveEntry *)&lbl_1_bss_897AC)[index].data;
#endif
}
/* fzgx:end fn_1_12A290 */

/* fzgx:begin fn_1_12A2B8 */
void fn_1_12A2B8(u32 value) {
    lbl_1_bss_897A4 = value;
}
/* fzgx:end fn_1_12A2B8 */

/* fzgx:begin fn_1_12A2C4 */
void fn_1_12A2C4(u32 value) {
    lbl_1_bss_897A8 = value;
}
/* fzgx:end fn_1_12A2C4 */

/* fzgx:begin fn_1_12A2D0 */
// Store the selected entry when it is valid; otherwise report an invalid entry.
void fn_1_12A2D0(s32 value) {
    Obj_1_bss_897AC *entry;

    entry = (Obj_1_bss_897AC *)((u8 *)&lbl_1_bss_897AC + value * ARCHIVE_ENTRY_SIZE);
    if ((s32)entry->unk_0 == 1) {
        lbl_1_bss_897A0 = value;
    } else {

        OSPanic((char *)lbl_1_data_40608, 0x5d, lbl_1_data_40614);
    }
}
/* fzgx:end fn_1_12A2D0 */

/* fzgx:begin fn_1_12A32C */
u32 fn_1_12A32C(void *arg0) {
    return fn_1_12A350( (char *)(void *)(arg0), 0);
}
/* fzgx:end fn_1_12A32C */

/* fzgx:begin fn_1_12A350 */
u32 fn_1_12A350(char *name, u32 arg1)
{
    int i;
    char *d = (char *)&lbl_1_data_40600;
    u8 *base = (u8 *)&lbl_1_bss_897AC;
    LoadFile file;

    for (i = 0; i < 64; i++) {
        if (*(s32 *)(base + i * ARCHIVE_ENTRY_SIZE) == 0) {
            lbl_1_bss_897A0 = i;
            goto found; /* skip panic when a free slot exists */
        }
    }
    OSPanic(ARCHIVE_FILE(d), 0x7f, ARCHIVE_MSG(d, 0x38));
found:
    if (fn_1_45730(name, &file) == 1) {
        int len = strlen(name);
        u32 flag;
        if (len >= 3 && strncmp(&name[len - 3], ARCHIVE_MSG(d, 0x58), 3) == 0) {
            flag = 1;
        } else {
            flag = 0;
        }
        if (fn_8006A3DC(((void *)fn_1_12A4B0(&file, flag, arg1)), (u8 *)&lbl_1_bss_897AC + lbl_1_bss_897A0 * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF) == 0) {
            OSPanic(ARCHIVE_FILE(d), 0x94, ARCHIVE_MSG(d, 0x5c));
        }
    } else {
        OSPanic(ARCHIVE_FILE(d), 0x97, ARCHIVE_MSG(d, 0x84));
    }
    {
        u32 *s = &lbl_1_bss_897A0;
        u32 slot = *s;
        *(u32 *)((u8 *)&lbl_1_bss_897AC + slot * ARCHIVE_ENTRY_SIZE) = 1;
        return slot;
    }
}
/* fzgx:end fn_1_12A350 */

/* fzgx:begin fn_1_12A4B0 */
typedef struct fn_1_12A4B0_ArchiveEntry {
    u8 pad[ARCHIVE_DATA_OFF];
    uptr data;
} fn_1_12A4B0_ArchiveEntry;



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
u32 fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A4;
#else
#define fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0 (*(s32 *)(lbl_1_bss_897A0__fzgx_owner + 0x0))
#define fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A4 (*(u32 *)(lbl_1_bss_897A4__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_897A8;
#endif
#ifdef __MWERKS__
u8 fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC[1];
u8 fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1;
u16 fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_2;
u32 fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_4[1732];
u32 fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1B14[8];
u32 fn_1_12A4B0__fzgx_obj_lbl_1_bss_8B2E0[48];
#else
#define fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC (*(u8 (*)[1])(lbl_1_bss_897AC__fzgx_owner + 0x0))
#define fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1 (*(u8 *)(lbl_1_bss_897AC__fzgx_owner + 0x1))
#define fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_2 (*(u16 *)(lbl_1_bss_897AC__fzgx_owner + 0x2))
#define fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_4 (*(u32 (*)[1732])(lbl_1_bss_897AC__fzgx_owner + 0x4))
#define fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1B14 (*(u32 (*)[8])(lbl_1_bss_897AC_TAIL + 0x14))
FZGX_OWNER(lbl_1_bss_8B2E0);
#define fn_1_12A4B0__fzgx_obj_lbl_1_bss_8B2E0 (*(u32 (*)[48])(lbl_1_bss_8B2E0__fzgx_owner + 0x0))
#endif
u32 fn_1_12A4B0__fzgx_obj_lbl_1_bss_8B3A0[83];

#pragma section code_type ".fzgxpool"
static void fn_1_12A4B0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
    s = *(u8 *)&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A4;
    s = *(u8 *)&lbl_1_bss_897A8;
    s = *(u8 *)&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC;
    s = fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1;
    s = *(u8 *)&fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_2;
    s = *(u8 *)&fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_4;
    s = *(u8 *)&fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1B14;
    s = *(u8 *)&fn_1_12A4B0__fzgx_obj_lbl_1_bss_8B2E0;
    s = *(u8 *)&fn_1_12A4B0__fzgx_obj_lbl_1_bss_8B3A0;
}
#pragma section code_type ".text"

#pragma opt_common_subs off
uptr fn_1_12A4B0(LoadFile *arg0, s32 arg1, s32 arg2) {
    sptr tmp2;
    char *strings;
    fn_1_12A4B0_ArchiveEntry * e_2;
    u32 size;
    void *hp;
    fn_1_12A4B0_ArchiveEntry *e;
    u8 *slot;
    uptr tmp;
    void * lab_t0;

    
    strings = (char *)&lbl_1_data_40600;

    if (arg1 != 0) {
        u32 aligned;

        if (fn_1_458A0(arg0, fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1B14, 0x20, 0) < 0) {
            OSPanic(ARCHIVE_FILE(strings), 0xB9, ARCHIVE_MSG(strings, 0xA8));
        }
        /* The archive header stores two little-endian 32-bit words. */
        hp = &fn_1_12A4B0__lbl_1_bss_897AC__fzgx_offset_1B14[0];
        (void)__lwbrx(hp, 0);
        size = __lwbrx(hp, 4);
        aligned = (size + 0x1F) & ~0x1F;
        if (arg2 != 0) {
            tmp = (uptr)fn_1_45D0(lbl_801A6410, aligned, ARCHIVE_FILE(strings), 0xC1);
            tmp2 = (uptr)fn_1_45D0(lbl_801A6410, aligned, ARCHIVE_FILE(strings), 0xC2);
            e = (fn_1_12A4B0_ArchiveEntry *)(&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC);
            e += fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
            *(uptr *)((u8 *)e + ARCHIVE_DATA_OFF) = tmp2;
            fn_1_46B4(lbl_801A6410, (void *)tmp, (const char *)(ARCHIVE_FILE(strings)), 0xC3);
        } else {
            tmp = (uptr)fn_1_45D0(lbl_801A6410, aligned, ARCHIVE_FILE(strings), 0xC5);
            e = (fn_1_12A4B0_ArchiveEntry *)(&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC);
            e += fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
            *(uptr *)((u8 *)e + ARCHIVE_DATA_OFF) = tmp;
        }
        if (fn_1_45850(arg0) == 0) {
            OSPanic(ARCHIVE_FILE(strings), 0xD2, ARCHIVE_MSG(strings, 0xD0));
            return 0;
        }
        slot = ((&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC[0]) + ARCHIVE_DATA_OFF);
        fn_1_12FD4(arg0, (u8 *)*(uptr *)(slot + fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0 * ARCHIVE_ENTRY_SIZE));
        lab_t0 = *(void **)(slot + fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0 * ARCHIVE_ENTRY_SIZE);
        DCFlushRange(lab_t0, aligned);
    } else {
        u32 aligned;

        aligned = ((u32)fn_1_45B2C(arg0) + 0x1F) & ~0x1F;
        tmp = (uptr)fn_1_45D0(lbl_801A6410, (aligned + 0x1F) & ~0x1F, ARCHIVE_FILE(strings), 0xF2);
        e = (fn_1_12A4B0_ArchiveEntry *)(&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC);
        e += fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
        *(uptr *)((u8 *)e + ARCHIVE_DATA_OFF) = tmp;
        if (fn_1_458A0(arg0, *(void **)((u8 *)e + ARCHIVE_DATA_OFF), aligned, 0) < 0) {
            OSPanic(ARCHIVE_FILE(strings), 0xF5, ARCHIVE_MSG(strings, 0xF8));
        }
        fn_1_45850(arg0);
    }

    e_2 = (fn_1_12A4B0_ArchiveEntry *)(&fn_1_12A4B0__fzgx_obj_lbl_1_bss_897AC);
    e_2 += fn_1_12A4B0__fzgx_obj_lbl_1_bss_897A0;
    return *(uptr *)((u8 *)e_2 + ARCHIVE_DATA_OFF);
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_12A4B0 */

/* fzgx:begin fn_1_12A6D8 */
uptr fn_1_12A6D8(void *arg0) {
    u8 local[0x10];
    if (fn_8006A480((u8 *)&lbl_1_bss_897AC + lbl_1_bss_897A0 * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF, arg0, local) != 0) {
        return fn_8006A998(local);
    }
    return 0;
}
/* fzgx:end fn_1_12A6D8 */

/* fzgx:begin fn_1_12A734 */
typedef struct fzgx_elem_lbl_1_bss_897AC {
s32 state;
u8 pad_4[0x64];
uptr handle;
} fzgx_elem_lbl_1_bss_897AC;


#ifdef __MWERKS__
fzgx_elem_lbl_1_bss_897AC fn_1_12A734__fzgx_obj_lbl_1_bss_897AC[0x40];
#else
#define fn_1_12A734__fzgx_obj_lbl_1_bss_897AC (*(fzgx_elem_lbl_1_bss_897AC (*)[64])(lbl_1_bss_897AC__fzgx_owner + 0x0))
#endif
void fn_1_12A734(s32 idx) {
if (fn_1_12A734__fzgx_obj_lbl_1_bss_897AC[idx].state == 1) {
fn_1_46B4(*(u32 *)&lbl_801A6410, (void *)fn_1_12A734__fzgx_obj_lbl_1_bss_897AC[idx].handle, (((char *)&lbl_1_data_40608)), 0x145);
fn_1_12A734__fzgx_obj_lbl_1_bss_897AC[idx].state = 0;
} else {
OSPanic((((char *)&lbl_1_data_40608)), 0x149, (((char *)&lbl_1_data_40720)));
}
}
/* fzgx:end fn_1_12A734 */

/* fzgx:begin fn_1_12A7C4 */
typedef struct {
    s32 count;
    s32 loaded;
    u32 unk_8;
    u8 entries[1];
} fn_1_12A7C4_ArchiveState;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_1_12A7C4__fzgx_obj_lbl_1_bss_897A0;
#else
#define fn_1_12A7C4__fzgx_obj_lbl_1_bss_897A0 (*(s32 *)(lbl_1_bss_897A0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_1_12A7C4__lbl_1_bss_897A4;
s32 fn_1_12A7C4__lbl_1_bss_897A8;
#else
#define fn_1_12A7C4__lbl_1_bss_897A4 (*(s32 *)(lbl_1_bss_897A4__fzgx_owner + 0x0))
#define fn_1_12A7C4__lbl_1_bss_897A8 (*(s32 *)(lbl_1_bss_897A8__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_1_12A7C4__fzgx_obj_lbl_1_bss_897AC[1];
u8 fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_1;
u16 fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_2;
u32 fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_4[1740];
u32 fn_1_12A7C4__fzgx_obj_lbl_1_bss_8B2E0[48];
#else
#define fn_1_12A7C4__fzgx_obj_lbl_1_bss_897AC (*(u8 (*)[1])(lbl_1_bss_897AC__fzgx_owner + 0x0))
#define fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_1 (*(u8 *)(lbl_1_bss_897AC__fzgx_owner + 0x1))
#define fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_2 (*(u16 *)(lbl_1_bss_897AC__fzgx_owner + 0x2))
#define fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_4 (*(u32 (*)[1740])(lbl_1_bss_897AC__fzgx_owner + 0x4))
FZGX_OWNER(lbl_1_bss_8B2E0);
#define fn_1_12A7C4__fzgx_obj_lbl_1_bss_8B2E0 (*(u32 (*)[48])(lbl_1_bss_8B2E0__fzgx_owner + 0x0))
#endif
u32 fn_1_12A7C4__fzgx_obj_lbl_1_bss_8B3A0[83];

#pragma section code_type ".fzgxpool"
static void fn_1_12A7C4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_12A7C4__fzgx_obj_lbl_1_bss_897A0;
    s = *(u8 *)&fn_1_12A7C4__lbl_1_bss_897A4;
    s = *(u8 *)&fn_1_12A7C4__lbl_1_bss_897A8;
    s = *(u8 *)&fn_1_12A7C4__fzgx_obj_lbl_1_bss_897AC;
    s = fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_1;
    s = *(u8 *)&fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_2;
    s = *(u8 *)&fn_1_12A7C4__lbl_1_bss_897AC__fzgx_offset_4;
    s = *(u8 *)&fn_1_12A7C4__fzgx_obj_lbl_1_bss_8B2E0;
    s = *(u8 *)&fn_1_12A7C4__fzgx_obj_lbl_1_bss_8B3A0;
}
#pragma section code_type ".text"

s32 fn_1_12A7C4(const char *path, void *dest, u32 size) {
    u8 *entries;
    void *result;
    u8 work[12];
    LoadFile info;

    

    if (fn_1_12A7C4__lbl_1_bss_897A4 != 0) {
        s32 count = fn_1_12A7C4__fzgx_obj_lbl_1_bss_897A0;
        entries = fn_1_12A7C4__fzgx_obj_lbl_1_bss_897AC;
        if (fn_8006A480(entries + count * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF, (void *)path, work) != 0) {
            result = ((void *)fn_8006A998(work));
        } else {
            result = 0;
        }
        if (result != 0) {
            fn_80008BA8(dest, result, size);
        } else {
            return 0;
        }
    } else {
        if (fn_1_45730(path, &info) != 0) {
            s32 aligned;
            aligned = (fn_1_45B2C(&info) + 0x1F) & ~0x1F;
            fn_1_458A0(&info, dest, aligned, 0);
            fn_1_45850(&info);
        }
    }

    return 1;
}
/* fzgx:end fn_1_12A7C4 */

/* fzgx:begin fn_1_12A8A4 */
typedef struct fn_1_12A8A4_ArchiveState {
    s32 count;
    s32 loaded;
    u8 pad[ARCHIVE_TABLE_PAD];
    u8 entries[1];
} fn_1_12A8A4_ArchiveState;

#pragma opt_propagation off
s32 fn_1_12A8A4(uptr arg0, void *arg1) {
    u8 *entries;
    sptr result;
    u8 work[12];
    LoadFile info;
    fn_1_12A8A4_ArchiveState *state;

    state = (fn_1_12A8A4_ArchiveState *)&lbl_1_bss_897A0;

    if (state->loaded != 0) {
        s32 count = state->count;
        entries = state->entries;
        if (fn_8006A480(entries + count * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF,
                        (void *)arg0, work) != 0) {
            result = fn_8006A998(work);
        } else {
            result = 0;
        }
        *(void **)arg1 = (void *)result;
        if (*(void **)arg1 == 0) {
            return 0;
        }
    } else {
        if (fn_1_45730((const char *)arg0, &info) != 0) {
            s32 aligned;
            aligned = (fn_1_45B2C(&info) + 0x1F) & ~0x1F;
            *(void **)arg1 = (void *)fn_1_45D0((*(u32 *)&lbl_801A6410), aligned,
                                       lbl_1_data_40608, 0x188);
            fn_1_458A0(&info, *(void **)arg1, aligned, 0);
            fn_1_45850(&info);
        } else {
            OSPanic((char *)lbl_1_data_40608, 0x18C, lbl_1_data_40750);
        }
    }

    return 1;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_12A8A4 */

/* fzgx:begin fn_1_12A9BC */
typedef struct fn_1_12A9BC_ArchiveState {
    s32 count;
    s32 loaded;
    u8 pad[ARCHIVE_TABLE_PAD];
    u8 entries[1];
} fn_1_12A9BC_ArchiveState;


#pragma opt_propagation off
s32 fn_1_12A9BC(void *arg0, void *arg1) {
    u8 *entries;
    sptr result;
    s32 ok = 1;
    u8 work[12];
    LoadFile info;
    fn_1_12A9BC_ArchiveState *state;

    state = (fn_1_12A9BC_ArchiveState *)&lbl_1_bss_897A0;

    if (state->loaded != 0) {
        s32 count = state->count;
        entries = state->entries;
        if (fn_8006A480(entries + count * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF,
                        arg0, work) != 0) {
            result = fn_8006A998(work);
        } else {
            result = 0;
        }
        *(void **)arg1 = (void *)result;
        if (*(void **)arg1 == 0) {
            ok = 0;
        }
    } else {
        if (fn_1_45730(arg0, &info) != 0) {
{
    s32 aligned;
            aligned = (fn_1_45B2C(&info) + 0x1F) & ~0x1F;
            *(void **)arg1 = (void *)fn_1_45D0((*(u32 *)&lbl_801A6410), aligned,
                                       lbl_1_data_40608, 0x1AC);
            fn_1_458A0(&info, *(void **)arg1, aligned, 0);
}
            fn_1_45850(&info);
        } else {
            ok = 0;
        }
    }

    return ok;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_12A9BC */

/* fzgx:begin fn_1_12AAC8 */
u32 fn_1_12AAC8(void *arg0) {
    u8 local_8[0x18];
    u8 *obj;

    obj = (u8 *)&lbl_1_bss_897AC + lbl_1_bss_897A0 * ARCHIVE_ENTRY_SIZE + ARCHIVE_FILE_OFF;
    if (fn_8006A480(obj, arg0, local_8) == 0) {
        OSPanic((char *)lbl_1_data_40608, 0x1BE, lbl_1_data_4076C);
    }
    return fn_8006A9AC(local_8);
}
/* fzgx:end fn_1_12AAC8 */

/* fzgx:begin fn_1_12AB38 */
struct fn_1_12AB38_state {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    ArchiveTable table;
};

#pragma opt_propagation off
void fn_1_12AB38(void *arg0) {
    struct fn_1_12AB38_state *state =
        (struct fn_1_12AB38_state *)&lbl_1_bss_897A0;

    if (state->unk_4 != 0) {
        u8 *entry = (u8 *)&state->table;
        u32 index = state->unk_0;
        fn_8006A9B4(((ARCHIVE_FILE_OFF) + ((index * ARCHIVE_ENTRY_SIZE) + entry)), arg0);
        if (state->unk_8 != 0) {
            fn_80006E10(arg0);
        }
    } else {
        fn_80006E10(arg0);
    }
}


#pragma opt_propagation reset
/* fzgx:end fn_1_12AB38 */

/* fzgx:begin fn_1_12ABB4 */
// Register the archive table only on its first use.
void fn_1_12ABB4(void *archive) {
    if (lbl_1_bss_897A4 == 0) {
        fn_1_46B4(lbl_801A6410, (void *)archive, (const char *)lbl_1_data_40608, 0x1e0);
    }
}
/* fzgx:end fn_1_12ABB4 */

/* fzgx:begin fn_1_12AC00 */
void *fn_1_12AC00(void *arg0) {
    return fn_1_12AC28(arg0, 0, 0);
}
/* fzgx:end fn_1_12AC00 */

/* fzgx:begin fn_1_12AC28 */
typedef struct fn_1_12AC28_ArchiveEntry {
    u8 field_0[ARCHIVE_FILE_OFF];
    u8 data[ARCHIVE_FILE_SIZE];
    uptr handle;
} fn_1_12AC28_ArchiveEntry;

typedef struct fn_1_12AC28_ArchiveState {
    s32 count;
    s32 ready;
    s32 fallback;
    fn_1_12AC28_ArchiveEntry entries[1];
} fn_1_12AC28_ArchiveState;

typedef struct fn_1_12AC28_bss_897AC {
    fn_1_12AC28_ArchiveEntry entries[1];
    u8 pad_6C[0x1ac8];
} fn_1_12AC28_bss_897AC;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_1_12AC28__fzgx_obj_lbl_1_bss_897A0;
#else
#define fn_1_12AC28__fzgx_obj_lbl_1_bss_897A0 (*(s32 *)(lbl_1_bss_897A0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_1_12AC28__lbl_1_bss_897A4;
s32 fn_1_12AC28__lbl_1_bss_897A8;
#else
#define fn_1_12AC28__lbl_1_bss_897A4 (*(s32 *)(lbl_1_bss_897A4__fzgx_owner + 0x0))
#define fn_1_12AC28__lbl_1_bss_897A8 (*(s32 *)(lbl_1_bss_897A8__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
fn_1_12AC28_bss_897AC fn_1_12AC28__fzgx_obj_lbl_1_bss_897AC;
u32 fn_1_12AC28__fzgx_obj_lbl_1_bss_8B2E0[48];
#else
#define fn_1_12AC28__fzgx_obj_lbl_1_bss_897AC (*(fn_1_12AC28_bss_897AC *)(lbl_1_bss_897AC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_8B2E0);
#define fn_1_12AC28__fzgx_obj_lbl_1_bss_8B2E0 (*(u32 (*)[48])(lbl_1_bss_8B2E0__fzgx_owner + 0x0))
#endif
u32 fn_1_12AC28__fzgx_obj_lbl_1_bss_8B3A0[83];

#pragma section code_type ".fzgxpool"
static void fn_1_12AC28_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_12AC28__fzgx_obj_lbl_1_bss_897A0;
    s = *(u8 *)&fn_1_12AC28__lbl_1_bss_897A4;
    s = *(u8 *)&fn_1_12AC28__lbl_1_bss_897A8;
    s = *(u8 *)&fn_1_12AC28__fzgx_obj_lbl_1_bss_897AC;
    s = *(u8 *)&fn_1_12AC28__fzgx_obj_lbl_1_bss_8B2E0;
    s = *(u8 *)&fn_1_12AC28__fzgx_obj_lbl_1_bss_8B3A0;
}
#pragma section code_type ".text"

void *fn_1_12AC28(void *arg0, void **arg1, void **arg2) {
    void *ret;
    void *lookup;
    void *archive;
    u8 info1[12];
    u8 info2[12];

    
    if (fn_1_12AC28__lbl_1_bss_897A4 != 0) {
        if (fn_8006A480(((fn_1_12AC28_ArchiveEntry *)(fn_1_12AC28__fzgx_obj_lbl_1_bss_897AC.entries))[fn_1_12AC28__fzgx_obj_lbl_1_bss_897A0].data, arg0, info1) != 0) {
            lookup = (void *)fn_8006A998(info1);
        } else {
            lookup = 0;
        }
        archive = lookup;
        if (lookup != 0) {
            if (arg1 != 0 && arg2 != 0) {
                if (fn_8006A480(((fn_1_12AC28_ArchiveEntry *)(fn_1_12AC28__fzgx_obj_lbl_1_bss_897AC.entries))[fn_1_12AC28__fzgx_obj_lbl_1_bss_897A0].data, arg0, info2) == 0) {
                    OSPanic((char *)lbl_1_data_40608, 0x1be, lbl_1_data_4076C);
                }
                *arg2 = (void *)(uptr)fn_8006A9AC(info2);
                if (*arg2 != 0) {
                    *arg1 = fn_1_4630(lbl_801A6410, (s32)(uptr)*arg2,
                        (const char *)lbl_1_data_40608, 0x1fc);
                    fn_80008BA8(*arg1, lookup, (u32)(uptr)*arg2);
                    archive = *arg1;
                }
                ret = fn_1_D38A4(archive, 0);
            } else {
                ret = fn_1_D38A4(lookup, 0);
            }
        } else if (fn_1_12AC28__lbl_1_bss_897A8 != 0) {
            ret = fn_1_D3884(arg0);
        } else {
            ret = 0;
        }
    } else {
        ret = fn_1_D3884(arg0);
    }
    return ret;
}
/* fzgx:end fn_1_12AC28 */

/* fzgx:begin fn_1_12ADA0 */
sptr fn_1_12ADA0(void *arg0, void *arg1) {
    return (sptr)fn_1_12ADC8(arg0, arg1, 0, 0);
}
/* fzgx:end fn_1_12ADA0 */

/* fzgx:begin fn_1_12ADC8 */
struct fn_1_12ADC8_Obj_897AC {
    u8 pad_0[ARCHIVE_FILE_OFF];
    u8 body[ARCHIVE_FILE_SIZE];
    uptr handle;
};

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A0;
s32 fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A4;
s32 fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A8;
struct fn_1_12ADC8_Obj_897AC fn_1_12ADC8__fzgx_obj_lbl_1_bss_897AC[64];
u8 fn_1_12ADC8__lbl_1_bss_897AC__fzgx_offset_1B00[0x34];
#else
#define fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A0 (*(u32 *)(lbl_1_bss_897A0__fzgx_owner + 0x0))
#define fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A4 (*(s32 *)(lbl_1_bss_897A4__fzgx_owner + 0x0))
#define fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A8 (*(s32 *)(lbl_1_bss_897A8__fzgx_owner + 0x0))
#define fn_1_12ADC8__fzgx_obj_lbl_1_bss_897AC (*(struct fn_1_12ADC8_Obj_897AC (*)[64])(lbl_1_bss_897AC__fzgx_owner + 0x0))
#define fn_1_12ADC8__lbl_1_bss_897AC__fzgx_offset_1B00 (*(u8 (*)[52])lbl_1_bss_897AC_TAIL)
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_12ADC8_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A0;
    s = fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A4;
    s = fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A8;
    s = fn_1_12ADC8__fzgx_obj_lbl_1_bss_897AC[0].body[0];
    s = fn_1_12ADC8__lbl_1_bss_897AC__fzgx_offset_1B00[0];
}
#pragma section code_type ".text"

void *fn_1_12ADC8(const char *path, void *texture, void **buffer, u32 *size) {
    u32 loc_14[3];
    u32 loc_8[3];
    uptr v0;
    uptr v26;

    if (fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A4 != 0) {
        if (fn_8006A480(fn_1_12ADC8__fzgx_obj_lbl_1_bss_897AC[fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A0].body, (void *)path, loc_14) != 0) {
            v0 = fn_8006A998(loc_14);
        } else {
            v0 = 0;
        }
        v26 = v0;
        if (v0 != 0) {
            if ((buffer != 0) && (size != 0)) {
                if (fn_8006A480(fn_1_12ADC8__fzgx_obj_lbl_1_bss_897AC[fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A0].body, (void *)path, loc_8) == 0) {
                    OSPanic((char *)lbl_1_data_40608, 0x1BE, lbl_1_data_4076C);
                }
                *size = fn_8006A9AC(loc_8);
                if (*size != 0) {
                    *buffer = fn_1_4630(lbl_801A6410, *size, (const char *)lbl_1_data_40608, 0x22A);
                    fn_80008BA8(*buffer, (void *)v0, *size);
                    v26 = (uptr)*buffer;
                }
                return fn_1_D35B0((void *)v26, NULL, texture);
            }
            return fn_1_D35B0((void *)v0, NULL, texture);
        }
        if (fn_1_12ADC8__fzgx_obj_lbl_1_bss_897A8 != 0) {
            return fn_1_D358C(path, texture);
        }
        return 0;
    }
    return fn_1_D358C(path, texture);
}
/* fzgx:end fn_1_12ADC8 */

/* fzgx:begin fn_1_12AF50 */
u32 fn_1_12AF50(u32 value) {
    u32 old_value = lbl_1_data_40600;
    lbl_1_data_40600 = value;
    return old_value;
}
/* fzgx:end fn_1_12AF50 */

/* fzgx:begin fn_1_12AF64 */
u32 fn_1_12AF64(void) {
    u32 value;

    value = lbl_1_data_40600;
    lbl_1_data_40600 = -1;
    return value;
}
/* fzgx:end fn_1_12AF64 */

/* fzgx:begin fn_1_12AF7C */
typedef struct {
    u8 pad_0[0x81A8];
    u32 unk_81A8[3][2];
} Fn_1_12AF7CData;

#define LD (((Fn_1_12AF7CData *)fn_1_36AD0())[i].unk_81A8[k][l])

void fn_1_12AF7C(void) {
    u32 tbl[4];
    s16 g, r;
    u32 b;
    s16 a;
    s16 i, k, l, j;

    tbl[0] = lbl_1_rodata_8160[0];
    tbl[1] = lbl_1_rodata_8160[1];
    tbl[2] = lbl_1_rodata_8160[2];
    tbl[3] = lbl_1_rodata_8160[3];
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                for (l = 0; l < 1; l++) {
                    a = LD & 0xFF;
                    r = (u8)((tbl[j] >> 24) + (LD >> 24));
                    g = (u8)(((tbl[j] >> 16) & 0xFF) + ((LD >> 16) & 0xFF));
                    b = ((tbl[j] >> 8) & 0xFF) + ((LD >> 8) & 0xFF);
                    ((u32 (*)[4][3][1])&lbl_1_bss_8B2E0.unk_0)[i][j][k][l] =
                        a | ((r << 24) | (g << 16) | ((b << 8) & 0xFF00));
                }
            }
        }
    }
}
/* fzgx:end fn_1_12AF7C */

/* fzgx:begin fn_1_12B120 */
typedef struct {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} Sig_fn_1_12C0EC_FnData;




/* the leading members of game.c's GameLink (lbl_1_bss_26C70); pointer members keep their place on LP64 */
typedef struct ArchiveGameLink {
    u32 unk_0;
    u8 *unk_4;
    u8 *unk_8;
    void *unk_C;
    void *unk_10;
    s16 unk_14;
    s16 unk_16;
    u32 unk_18;
    u8 *unk_1C;
    u8 *unk_20;
    u8 *unk_24;
    s32 unk_28;
    s32 unk_2C;
    u32 unk_30;
    u32 unk_34;
} ArchiveGameLink;

#define LINK ((ArchiveGameLink *)arg0)

void fn_1_12B120(u8 *arg0, void *arg1, void *arg2, s32 *arg3, void *arg4, s32 *arg5) {
    s32 *var_r31;
    s16 var_r31_2;
    u32 temp_r24;
    void *var_r23;
    s32 var_r22;
    s16 var_r21;

    var_r31 = arg3;
    var_r23 = arg4;
    var_r21 = 0;
    var_r22 = 0;
    while (var_r21 < 4) {
        (*var_r31) = -1;
        (*(s32 *)(var_r23)) = -1;
        (*(s32 *)((u8 *)(var_r23) + 4)) = -1;
        fn_1_12C0EC( (fn_1_12C0EC_FnData *)((Sig_fn_1_12C0EC_FnData *)((LINK->unk_1C) + var_r22)));
        var_r31 = (s32 *)((u8 *)(var_r31) + 4);
        var_r23 = ((u8 *)(var_r23) + 8);
        var_r22 += 0x1C;
        var_r21 += 1;
            }
    if (!(lbl_1_bss_8B3A0.unk_94 & 0x80000000)) {
        var_r31_2 = 4;
        if (lbl_1_bss_8B3A0.unk_94 & 0x20000000) {
            var_r31_2 = 1;
        } else if (lbl_1_bss_8B3A0.unk_94 & 0x40000) {
            var_r31_2 = 2;
        }
        if (lbl_1_bss_8B3A0.unk_94 & 0x40000000) {
            temp_r24 = ((*(f32 *)(&lbl_1_rodata_8170)) / var_r31_2);
            fn_1_12BF7C(LINK->unk_20, var_r31_2, (fn_1_A5D88() / var_r31_2), temp_r24);
            fn_1_12BF7C(((u8 *)(LINK->unk_20) + sizeof(CarPanel)), 3, (fn_1_A5D88() >> 2U) & 0x3FFF, 0x78U);
        } else if (var_r31_2 == 4) {
            fn_1_12BF7C(LINK->unk_20, var_r31_2, 0xA0U, 0x78U);
        } else if (var_r31_2 == 2) {
            fn_1_12BF7C(LINK->unk_20, var_r31_2, 0x1A0U, 0xC0U);
        } else {
            fn_1_12BF7C(LINK->unk_20, var_r31_2, 0x230U, 0x190U);
        }
        if (var_r31_2 == 4) {
            fn_1_12BF7C(LINK->unk_24, var_r31_2, 0xA0U, 0x8CU);
        } else if (var_r31_2 == 2) {
            fn_1_12BF7C(LINK->unk_24, var_r31_2, 0x1A0U, 0xC0U);
        } else {
            fn_1_12BF7C(LINK->unk_24, var_r31_2, 0x280U, 0x18CU);
        }
        fn_1_12C110( (Car_12C110 *)LINK->unk_C, LINK->unk_16, LINK->unk_14);
        fn_1_12C47C(LINK->unk_10, (((void *)fn_1_12F118())), LINK->unk_14);
        fn_1_12D404(LINK->unk_4, LINK->unk_8, LINK->unk_18, (uptr)arg1, arg3, (s32 (*)[2])(arg4), (u32)LINK->unk_28, LINK->unk_30, (s32)LINK->unk_34, (const char **)&lbl_1_data_407BC, 3U);
    }
    fn_1_435C( (uptr)(void *)(arg2));
    (*arg5) = fn_1_3F8C( (char *)((uptr)(&(*((u32 *)&lbl_1_data_40A7C)))), (void *)((uptr)(&fn_1_132488)), (void *)(u8 *)(arg0), LINK->unk_2C);
    fn_1_12F1E8(0x1E0);
    lbl_1_bss_8B3A0.unk_129 = 1;
}
#undef LINK
/* fzgx:end fn_1_12B120 */

/* fzgx:begin fn_1_12B3BC */
typedef struct {
    u8 pad_0[0x4];
    void *unk_4;
    void *unk_8;
#if FZGX_RETAIL_LAYOUT
    u8 pad_C[0x10];
#else
    u8 pad_C[0x18]; /* GameLink (game.c) holds pointers at +0xC and +0x10 */
#endif
    void *unk_1C;
} FnObj;

s32 fn_1_12B3BC(void *arg0, void *arg1, void *arg2, s32 *arg3, void *arg4, s32 *arg5, s32 arg6) { return fn_1_12BB18( (Fn12E0B8_Car *)(void *)(((FnObj *)arg0)->unk_4), (fn_1_12BB18_Car2 *)(void *)(((FnObj *)arg0)->unk_8), (fn_1_12BB18_Data *)(void *)(&lbl_1_bss_8B3A0), (fn_1_12BB18_State *)(void *)(((FnObj *)arg0)->unk_1C), arg6);
}
/* fzgx:end fn_1_12B3BC */

/* fzgx:begin fn_1_12B3F8 */
struct fn_1_12B3F8_Arg5 {
    u32 unk_0;
};
struct fn_1_12B3F8_lbl_1_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
};


#define LINK ((ArchiveGameLink *)arg0)
void fn_1_12B3F8(void *arg0, void *arg1, void *arg2, s32 *arg3, void *arg4, s32 *arg5) {
    s16 var_r30;

    if ((*arg5) != -1) {
        fn_1_435C((uptr)arg2);
        fn_1_426C((*arg5));
        (*arg5) = -1;
    }
    if (!(((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x80000000)) {
        var_r30 = 4;
        fn_1_12DAEC( (fn_1_12DAEC_2_Object *)((fn_1_12DAEC_Object *)(LINK->unk_4)), (fn_1_12DAEC_2_Object *)((fn_1_12DAEC_Object *)(LINK->unk_8)), LINK->unk_18, (uptr)arg1, arg3, (s32 *)arg4, LINK->unk_34);
        fn_1_12C524( LINK->unk_C);
        if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x20000000) {
            var_r30 = 1;
        } else if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x40000) {
            var_r30 = 2;
        }
        if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x40000000) {
            fn_1_12C000(LINK->unk_24, 4);
        } else {
            fn_1_12C000(LINK->unk_24, var_r30);
        }
        fn_1_12C000(LINK->unk_20, var_r30);
    }
}
#undef LINK
/* fzgx:end fn_1_12B3F8 */

/* fzgx:begin fn_1_12B4EC */
struct fn_1_12B4EC_Ent {
u8 b;
u8 pad[3];
u32 v[1];
};
struct Blk {
u8 pad[0x81A4];
struct fn_1_12B4EC_Ent e[3];
u8 pad2[4];
};




void fn_1_12B4EC(s16 arg0, s16 arg1) {
struct Blk *p;
s16 i;
s16 j;
u8 k;
p = (struct Blk *)fn_1_36AD0() + arg0;
k = arg1 % 4;
for (i = 0; i < 3; i++) {
for (j = 0; j < 1; j++) {
p->e[i].v[j] = fn_1_151BE8(p->e[i].b, k + j);
}
}
}
/* fzgx:end fn_1_12B4EC */

/* fzgx:begin fn_1_12B5B4 */
typedef struct {
    u32 unk_0;
    u32 pad_4;
} Fn_1_12B5B4Entry;

typedef struct {
    u8 pad_0[0x81A8];
    Fn_1_12B5B4Entry unk_81A8[3];
} Fn_1_12B5B4Data;

#pragma opt_unroll_loops off
void fn_1_12B5B4(s16 arg0, s16 arg1)
{
    Fn_1_12B5B4Data* data = (Fn_1_12B5B4Data*)fn_1_36AD0() + arg0;
    s16 i = 0;
    while (i < 3) {
        data->unk_81A8[i].unk_0 =
            ((u32 (*)[4][3])&lbl_1_bss_8B2E0.unk_0)[arg0][(s16)(arg1 % 4)][i];
        i++;
    }
}
#undef LD
/* fzgx:end fn_1_12B5B4 */

/* fzgx:begin fn_1_12B664 */
typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u32 unk_4[1];
} Pair_12B664;

typedef struct {
    u8 pad_0[0x81A4];
    Pair_12B664 pairs[3];
    u8 pad_81BC[0x4];
} Big_12B664;

#define WRAP(v) ((v) > 3 ? 0 : ((v) < 0 ? 3 : (v)))

typedef struct fn_1_12B664_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
    u8 pad_98[0xb4];
} fn_1_12B664_bss_8B3A0;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
fn_1_12B664_bss_8B3A0 fn_1_12B664__fzgx_obj_lbl_1_bss_8B3A0;
#else
FZGX_OWNER(lbl_1_bss_8B3A0);
#define fn_1_12B664__fzgx_obj_lbl_1_bss_8B3A0 (*(fn_1_12B664_bss_8B3A0 *)(lbl_1_bss_8B3A0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_1_12B664__lbl_1_bss_8B4EC[128];
#else
FZGX_OWNER(lbl_1_bss_8B4EC);
#define fn_1_12B664__lbl_1_bss_8B4EC (*(u8 (*)[128])(lbl_1_bss_8B4EC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_12B664__fzgx_obj_lbl_1_bss_8B56C[24];
#else
FZGX_OWNER(lbl_1_bss_8B56C);
#define fn_1_12B664__fzgx_obj_lbl_1_bss_8B56C (*(u32 (*)[24])(lbl_1_bss_8B56C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_1_12B664__lbl_1_bss_8B5CC[32];
#else
FZGX_OWNER(lbl_1_bss_8B5CC);
#define fn_1_12B664__lbl_1_bss_8B5CC (*(u8 (*)[32])(lbl_1_bss_8B5CC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_12B664__fzgx_obj_lbl_1_bss_8B5EC;
#else
FZGX_OWNER(lbl_1_bss_8B5EC);
#define fn_1_12B664__fzgx_obj_lbl_1_bss_8B5EC (*(uptr *)(lbl_1_bss_8B5EC__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_12B664_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_12B664__fzgx_obj_lbl_1_bss_8B3A0;
    s = *(u8 *)&fn_1_12B664__lbl_1_bss_8B4EC;
    s = *(u8 *)&fn_1_12B664__fzgx_obj_lbl_1_bss_8B56C;
    s = *(u8 *)&fn_1_12B664__lbl_1_bss_8B5CC;
    s = *(u8 *)&fn_1_12B664__fzgx_obj_lbl_1_bss_8B5EC;
}
#pragma section code_type ".text"

void fn_1_12B664(s16 idx, Menu_12B664 *obj, Slot_12B664 *slots)
{
    u32 mask;
    s16 sel;
    s16 old;
    s16 i;
    s16 j;
    s16 k;
    s32 t;
    s32 n;
    Big_12B664 *big;
    u32 *src;
    u8 c;
    struct { s16 value; } m;
    u16 *buttons;

    if (obj->unk_94 & 0x02000000) {
        return;
    }
    mask = 0;
    
    if (fn_1_12B664__fzgx_obj_lbl_1_bss_8B3A0.unk_94 & 0x40000000) {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->ents[idx].unk_14;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        buttons = &lbl_1_bss_9F8[0].unk_0;
        buttons += (s32)idx * 10;
        if ((*(buttons += 5) >> 4) & 1) {
            t = sel + 1;
            sel = WRAP(t);
            fn_1_A2D84(0xA9010000);
        } else if ((*buttons >> 5) & 1) {
            t = sel - 1;
            sel = WRAP(t);
            fn_1_A2D84(0xA9010000);
        }
    } else {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->ents[idx].unk_14;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        old = sel;
        buttons = &lbl_1_bss_9F8[0].unk_0;
        buttons += (s32)idx * 10;
        if ((*(buttons += 9) >> 8) & 1) {
            t = sel + 1;
            sel = WRAP(t);
        }
        if ((*buttons >> 9) & 1) {
            t = sel - 1;
            sel = WRAP(t);
        }
        if (sel != old) {
            fn_1_A2D84(0xA9010000);
        }
    }

    if (fn_1_12B664__fzgx_obj_lbl_1_bss_8B3A0.unk_94 & 0x00800000) {
        for (j = 0; (t = j) <= 3; j++) {
            for (k = 0; k < 4; k++) {
                if (k != idx) {
                    if (slots[k].unk_0 == 2 || slots[k].unk_0 == 1) {
                        if (obj->ents[k].unk_E == obj->ents[idx].unk_E) {
                            n = obj->ents[k].unk_14;
                            if (n == (1 << t)) {
                                mask |= (1 << t);
                            }
                        }
                    }
                }
            }
        }
        if (mask & (1 << sel)) {
            for (i = 0; (t = i) <= 3; i++) {
                if (!(mask & (1 << t))) {
                    sel = i;
                    break;
                }
            }
        }
    }

    if (obj->ents[idx].unk_E == 0x31) {
        n = (s16)(fn_1_8623C());
        big = (Big_12B664 *)fn_1_36AD0();
        c = sel % 4;
        {
            struct { s16 value; } outer;
            for (outer.value = 0; outer.value < 3; outer.value++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big[n].pairs[outer.value].unk_4[m.value] = fn_1_151BE8(big[n].pairs[outer.value].unk_0, c + m.value);
                }
            }
        }
    } else if (obj->ents[idx].unk_E > 0x28) {
        if (obj->unk_94 & 0x40000000) {
            n = (s16)(fn_1_8623C());
            big = (Big_12B664 *)fn_1_36AD0();
            big += n;
            src = ((u32 (*)[4][3])&lbl_1_bss_8B2E0)[n][(s16)(sel % 4)];
            for (k = 0; k < 3; k++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big->pairs[k].unk_4[m.value] = src[k];
                }
            }
        } else {
            big = (Big_12B664 *)fn_1_36AD0();
            big += idx;
            src = ((u32 (*)[4][3])&lbl_1_bss_8B2E0)[idx][(s16)(sel % 4)];
            for (k = 0; k < 3; k++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big->pairs[k].unk_4[m.value] = src[k];
                }
            }
        }
    }
    obj->ents[idx].unk_14 = 1 << sel;
}
#undef WRAP
/* fzgx:end fn_1_12B664 */

/* fzgx:begin fn_1_12BB18 */
typedef struct {
    u8 pad_0[0x8];
    /* re-read at every test: the pad state is refreshed asynchronously */
    volatile u16 held;
    u8 pad_A[0x6];
    u16 repeat;
    u16 trigger;
} fn_1_12BB18_Input;

typedef struct {
    s8 x;
    u8 pad_1[0xF];
} fn_1_12BB18_Stick;

#define FN_1_12BB18_INPUT ((fn_1_12BB18_Input *)&lbl_1_bss_9F8)
#define FN_1_12BB18_STICK ((fn_1_12BB18_Stick *)lbl_1_bss_A48)
#define FN_1_12BB18_BIT(v, n) (((v) >> (n)) & 1)

s32 fn_1_12BB18(Fn12E0B8_Car *cars, fn_1_12BB18_Car2 *cars2, fn_1_12BB18_Data *data,
                fn_1_12BB18_State *states, s32 force) {
    s16 i;
    s16 id;
    s8 delta;
    s32 level;
    s8 x;
    fn_1_12BB18_State *st;
    Fn12E0B8_Car *car;
    fn_1_12BB18_Car2 *car2;
    s16 count;

    count = 0;
    if (fn_1_4C10() != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        st = &states[i];
        car = &cars[i];
        car2 = &cars2[i];
        id = data->slots[i].id;
        if (id == -1) {
            continue;
        }
        if (st->state == 0) {
            if (__rlwnm(data->mask, (i + 1) & 31, 31, 31) &&
                FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 9) &&
                (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000) || (lbl_1_bss_8B3A0.unk_94 & 0x4000))) {
                if (lbl_1_bss_960 == 1) {
                    fn_1_A2D84(0xA9010200);
                }
                return -1;
            }
            fn_1_12E0B8(i, id, car, (Fn12E0B8_Car *)car2, 1, (const char **)lbl_1_data_407BC, 3);
        } else {
            lbl_1_bss_8B3A0.unk_129 = 0;
            if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 9) &&
                (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000) || (lbl_1_bss_8B3A0.unk_94 & 0x4000))) {
                fn_1_12E0B8(i, id, car, (Fn12E0B8_Car *)car2, 0, (const char **)lbl_1_data_407BC, 3);
                fn_1_12C0EC((fn_1_12C0EC_FnData *)st);
                fn_1_A2D84(0xA9010200);
                fn_1_12F150(i, 8, 0);
            } else if (st->state == 2) {
                if (force != 0 || fn_1_467F4() == 0) {
                    count++;
                }
                continue;
            } else if (st->state == 1) {
                if (!(lbl_1_bss_8B3A0.unk_94 & 0x80000000)) {
                    if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8) &&
                        (force != 0 || fn_1_467F4() == 0)) {
                        st->state = 2;
                    }
                } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8)) {
                    st->state = 2;
                }
                if (st->state == 2) {
                    count++;
                }
                continue;
            }
        }

        x = FN_1_12BB18_STICK[i].x;
        if (__abs(x) == 72) {
            delta = (x < 0) ? -3 : 3;
        } else if (__abs(x) > 60) {
            delta = (x < 0) ? -2 : 2;
        } else if (__abs(x) > 40) {
            delta = (x < 0) ? -1 : 1;
        } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].trigger, 0)) {
            delta = -1;
        } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].trigger, 1)) {
            delta = 1;
        } else {
            delta = 0;
        }
        level = data->level[i] + delta;
        (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].repeat, 0)) {
            level = (&lbl_1_bss_8B3A0.unk_9F)[i] - 1;
            (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        }
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].repeat, 1)) {
            level = (&lbl_1_bss_8B3A0.unk_9F)[i] + 1;
            (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        }
        fn_1_A5344((&lbl_1_bss_8B3A0.unk_9F)[i], i);
        fn_1_12B664(i, (Menu_12B664 *)data, (Slot_12B664 *)st);
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8) || (s32)fn_1_12F228() != 0) {
            if (st->state == 0) {
                fn_1_12F1E8(0);
                st->state = 1;
                fn_1_12ECA8(i, id, car, car2, st);
                fn_1_12F150(i, 7, 1);
                if ((u8)fn_1_D6698() || !(u8)fn_1_D6690()) {
                    fn_1_A2D84(0xA9010100);
                }
            }
        }
    }
    if (count >= data->slots[0].needed) {
        fn_1_12F17C();
        return 1;
    }
    return 0;
}
#undef FN_1_12BB18_INPUT
#undef FN_1_12BB18_STICK
#undef FN_1_12BB18_BIT
/* fzgx:end fn_1_12BB18 */

/* fzgx:begin fn_1_12BF7C */
typedef struct {
    u8 pad[0x94];
    u32 unk94;
} GlobalState;

void fn_1_12BF7C(void *arg, s16 count, u32 a, u32 b) {
    u8 *p;
    s16 i;

    if (((*(GlobalState *)&lbl_1_bss_8B3A0).unk94 & 0x80000000) == 0) {
        p = arg;
        i = 0;
        while (i < count) {
            fn_1_8CED0(p, a, b);
            fn_1_8D0A4(p);
            p += sizeof(CarPanel);
            i++;
        }
    }
}
/* fzgx:end fn_1_12BF7C */

/* fzgx:begin fn_1_12C000 */
void fn_1_12C000(void *arg, s16 count) {
    u8 *p;
    s16 i;

    p = arg;
    i = 0;
    while (i < count) {
        fn_1_8D168(p);
        p += sizeof(CarPanel);
        i++;
    }
}
/* fzgx:end fn_1_12C000 */

/* fzgx:begin fn_1_12C060 */
typedef struct fn_1_12C060_FnData fn_1_12C060_FnData;

struct fn_1_12C060_FnData {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u8 (*unkC)(fn_1_12C060_FnData *, u32);
    u32 unk10;
    s32 (*unk14)(fn_1_12C060_FnData *, u32);
    u32 unk18;
};

s32 fn_1_12C060(fn_1_12C060_FnData *arg) {
    if (arg->unk8 == 0) {
        return 0;
    }
    if (arg->unkC(arg, arg->unk10) == 1) {
        arg->unk8 = 0;
        arg->unk4 = 0;
        return arg->unk14(arg, arg->unk18);
    }
    arg->unk4++;
    return 0;
}
/* fzgx:end fn_1_12C060 */

/* fzgx:begin fn_1_12C0EC */
void fn_1_12C0EC(fn_1_12C0EC_FnData *arg) {
    arg->unk18 = 0;
    arg->unk14 = 0;
    arg->unk10 = 0;
    arg->unkC = 0;
    arg->unk8 = 0;
    arg->unk4 = 0;
    arg->unk0 = 0;
}
/* fzgx:end fn_1_12C0EC */

/* fzgx:begin fn_1_12C110 */
/* the menu state's four 0x20-byte player entries (+0xE: machine) */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} Entry_12C110;

typedef struct {
    Entry_12C110 ents[4];
    u8 pad_80[0x14];
    u32 unk_94;
} Menu_12C110;

/* 0x81C0-byte records returned by fn_1_12F118 */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x819C];
    u8 unk_81A0;
    u8 pad_81A1[0x1F];
} Rec_12C110;

/* the 0x24-byte block fn_1_80058 fills */

/* 0x440-byte records indexed by the slot */


void fn_1_12C110(Car_12C110 *cars, s16 arg1, s16 arg2) {
    u8 *archive_data = lbl_1_data_40798;
    s16 found;
    s16 j;
    Slot_12C110 slot;
    Car_12C110 *car;
    Menu_12C110 *menu;
    s16 i;
    Rec_12C110 *recs;
    s16 k;
    s16 id;

    recs = ((Rec_12C110 *)fn_1_12F118());
    for (i = 0; i < 41; i++) {
        found = -1;
        for (j = 0; j < 4; j++) {
            id = ((Menu_12C110 *)&lbl_1_bss_8B3A0)->ents[j].unk_E;
            if (id == i) {
                found = i;
                break;
            }
        }
        if (found != -1) {
            fn_1_80058(found, (u8 *)(Slot_12C110 *)(&slot));
            slot.unk_8 = 0;
            slot.unk_8 |= 1 << arg1;
            slot.unk_4 = 1 << arg2;
            car = &cars[found];
            if (car->unk_324 != -1) {
                fn_1_12A2D0(car->unk_324);
                fn_1_12A2B8(1);
            }
            fn_1_12AB38(ARCHIVE_DATA_40A7C(archive_data, 0x2FC));
            if (lbl_1_bss_6D82C == NULL) {
                lbl_1_bss_6D82C = fn_1_12AC00(ARCHIVE_DATA_40A7C(archive_data, 0x308));
            }
            fn_1_80270( (void *)(Slot_12C110 *)(&slot), (void *)(Car_12C110 *)(car));
            fn_1_12AB38(ARCHIVE_DATA_40A7C(archive_data, 0x318));
            fn_1_12A2B8(0);
        }
    }

    menu = (Menu_12C110 *)&lbl_1_bss_8B3A0;
    if (menu->unk_94 & 0x02000000) {
        return;
    }
    for (i = 0; i < 41; i++) {
        found = -1;
        if (menu->unk_94 & 0x40000000) {
            if (menu->ents[0].unk_E == i) {
                found = i;
            }
            if (menu->ents[0].unk_E > 40 && (recs[fn_1_8623C()].unk_0 & 0x80000000) &&
                !(recs[fn_1_8623C()].unk_0 & 0x40000000) && i == recs[fn_1_8623C()].unk_81A0) {
                found = i;
            }
            for (j = 1; j < 4; j++) {
                id = ((Menu_12C110 *)&lbl_1_bss_8B3A0)->ents[j].unk_E;
                if (id == i || i == 4 || i == 5 || i == 6 || i == 2) {
                    found = i;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                id = ((Menu_12C110 *)&lbl_1_bss_8B3A0)->ents[j].unk_E;
                if (id == i) {
                    found = i;
                    break;
                }
                if (id > 40 && (recs[j].unk_0 & 0x80000000) &&
                    !(recs[j].unk_0 & 0x40000000) && i == recs[j].unk_81A0) {
                    found = i;
                    break;
                }
            }
        }
        if (found != -1) {
            fn_1_80058(found, (u8 *)(Slot_12C110 *)(&slot));
            slot.unk_8 = 0;
            for (k = 0; k < 4; k++) {
                slot.unk_8 |= 1 << (arg1 + k);
            }
            slot.unk_4 = 0;
            fn_1_12AB38(ARCHIVE_DATA_40A7C(archive_data, 0x2FC));
            fn_1_80270( (void *)(Slot_12C110 *)(&slot), (void *)(Car_12C110 *)(&cars[found]));
            fn_1_12AB38(ARCHIVE_DATA_40A7C(archive_data, 0x318));
        }
    }
}
/* fzgx:end fn_1_12C110 */

/* fzgx:begin fn_1_12C47C */
void fn_1_12C47C(void *arg0, void *arg1, s32 arg2) {
    void *entry;
    void *obj;
    u32 mask;
    s16 i;

    if ((lbl_1_bss_8B3A0.unk_94 & 0x02000000) != 0) {
        return;
    }
    entry = arg1;
    obj = arg0;
    i = 0;
    mask = 1 << arg2;
    while (i < 4) {
        if (((*(u32 *)entry & ((u32)1 << 31)) != 0) &&
            ((*(u32 *)entry & ((u32)1 << 30)) != 0)) {
            fn_1_14DB48( (u32 *)(void *)(entry), obj, mask);
        }
        entry = (u8 *)entry + 0x81c0;
        obj = (u8 *)obj + 0xa20;
        i++;
    }
}
/* fzgx:end fn_1_12C47C */

/* fzgx:begin fn_1_12C524 */
/* a field of the Car at byte pointer p */
#define CAR_AT(T, p, member) (*(T *)((u8 *)(p) + (uptr)&((Car *)0)->member))
void fn_1_12C524(void *arg) {
    struct { s16 value; } j;
    u8 *q;
    u8 *p;
    s16 i;
    p = arg;
    i = 0;
    while (i < 41) {
        if (CAR_AT(s8, p, kind) >= 0 && CAR_AT(s8, p, kind) <= 40) {
            j.value = 0;
            q = p;
            while (j.value < 4) {
                if (CAR_AT(s16, p, cv) % 4 != j.value) {
                    if (CAR_AT(struct Sig_fn_80071718_fn_80071718_Arg0 *, q, tex)) {
                        fn_80071718( (void *)(struct Sig_fn_80071718_fn_80071718_Arg0 *)(CAR_AT(struct Sig_fn_80071718_fn_80071718_Arg0 *, q, tex)));
                        CAR_AT(struct Sig_fn_80071718_fn_80071718_Arg0 *, q, tex) = 0;
                    }
                }
                q += sizeof(void *);
                j.value++;
            }
        }
        p += sizeof(Car);
        i++;
    }
}
/* fzgx:end fn_1_12C524 */

/* fzgx:begin fn_1_12C5E4 */
typedef Car fn_1_12C5E4_FnData;


void fn_1_12C5E4(fn_1_12C5E4_FnData *arg) {
    fn_1_12C5E4_FnData *base;
    struct { s16 value; } outer;
    fn_1_12C5E4_FnData *p;
    struct { s16 value; } inner;
    fn_1_12C5E4_FnData *q;
    void *zero;
    s8 tmp_ra2;

    base = arg;
    outer.value = 0;
    p = base;
    zero = 0;
    while (outer.value < 0x29) {
        tmp_ra2 = p->kind;
        if (tmp_ra2 >= 0 && tmp_ra2 <= 0x28) {
            inner.value = 0;
            q = p;
            while (inner.value < 4) {
                if ((p->cv % 4) != inner.value && q->tex[inner.value] != 0) {
                    fn_80071718(q->tex[inner.value]);
                    q->tex[inner.value] = zero;
                }
                inner.value++;
            }
        }
        p++;
        outer.value++;
    }
    fn_80008BEC(base, 0, (uptr)(41 * sizeof(fn_1_12C5E4_FnData)));
}
/* fzgx:end fn_1_12C5E4 */

/* fzgx:begin fn_1_12C6BC */
void fn_1_12C6BC(void *arg) {
    u8 *p;
    s16 i;

    p = arg;
    i = 0;
    while (i < 9) {
        fn_1_14DBCC(p);
        p += 0xa20;
        i++;
    }
}
/* fzgx:end fn_1_12C6BC */

/* fzgx:begin fn_1_12C710 */
s16 fn_1_12C710(int arg) {
    s16 i;

    switch (arg) {
    case 0x15:
    case 0x29:
        return 0x15;
    case 0x21:
    case 0x2a:
    case 0x2b:
        return 0x21;
    }

    i = 0;
    while (i < 0x29) {
        if (arg == fn_1_12C930(i)) {
            return i;
        }
        i++;
    }
    return -1;
}
/* fzgx:end fn_1_12C710 */

/* fzgx:begin fn_1_12C7B8 */
typedef struct {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819a];
    u8 value;
    u8 pad_a1[0x1f];
} fn_1_12C7B8_FnEntry;


s16 fn_1_12C7B8(s16 arg) {
    fn_1_12C7B8_FnEntry *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = ((void *)fn_1_12F118());
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].value;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].value;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    }

    return 6;
}
/* fzgx:end fn_1_12C7B8 */

/* fzgx:begin fn_1_12C930 */
typedef struct Record {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819A];
    u8 mapping;
    u8 pad81A1[0x1F];
} Record;

s16 fn_1_12C930(s16 arg0) {
    MappingTable table = (*((MappingTable *)&lbl_1_rodata_8180));
    Record *records;
    s16 index;
    if (arg0 < 0)
        return 1;
    if (arg0 < 41) {
        index = arg0;
    } else {
        records = ((void *)fn_1_12F118());
        if (!records) {
            index = 6;
            goto done; /* Common table lookup. */
        }
        if (records != (Record *)fn_1_36AD0()) {
            s32 id = arg0;
            for (index = 0; index < 9; index++) {
                if (records[index].id == id) {
                    index = records[index].mapping;
                    goto done; /* Common table lookup. */
                }
            }
        } else {
            if (arg0 >= 50 && arg0 <= 53) {
                index = records[arg0 - 50].mapping;
                goto done; /* Common table lookup. */
            }
            if (arg0 >= 54 && arg0 <= 57) {
                index = records[arg0 - 54].mapping;
                goto done; /* Common table lookup. */
            }
            {
                s16 j;
                for (j = 0; j < 4; j++) {
                    if (records[j].id == arg0) {
                        index = records[j].mapping;
                        goto done; /* Common table lookup. */
                    }
                }
            }
        }
        index = 6;
    }
done:
    return table.values[index];
}
/* fzgx:end fn_1_12C930 */

/* fzgx:begin fn_1_12CB04 */
typedef struct {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819a];
    u8 value;
    u8 pad_a1[0x1f];
} fn_1_12CB04_FnEntry;


static inline s16 fn_1_12CB04_inline(s16 arg) {
    fn_1_12CB04_FnEntry *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = ((void *)fn_1_12F118());
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].value;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].value;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    }

    return 6;
}

s32 fn_1_12CB04(s16 arg) {
    switch (fn_1_12CB04_inline(arg)) {
    case 0x15:
        return 1;
    case 0x21:
        return 2;
    }

    return 0;
}
/* fzgx:end fn_1_12CB04 */

/* fzgx:begin fn_1_12CCB0 */
typedef struct {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819a];
    u8 value;
    u8 pad_a1[0x1f];
} fn_1_12CCB0_FnEntry;

static inline s16 fn_1_12CCB0_kind(s16 arg) {
    fn_1_12CCB0_FnEntry *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = (fn_1_12CCB0_FnEntry *)fn_1_12F118();
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].value;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].value;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    }

    return 6;
}

s16 fn_1_12CCB0(s16 arg0, s16 arg1) {
    switch (fn_1_12CCB0_kind(arg0)) {
    case 0x15:
        switch (arg1) {
        case 0:
            return 0x29;
        default:
            return -1;
        }
    case 0x21:
        switch (arg1) {
        case 0:
            return 0x2a;
        case 1:
            return 0x2b;
        }
        return -1;
    }
    return -1;
}
/* fzgx:end fn_1_12CCB0 */

/* fzgx:begin fn_1_12CEA8 */
typedef struct {
    u8 pad_0[5];
    u8 id;
    u8 pad_6[0x819A];
    u8 kind;
    u8 pad_81a1[0x1f];
} fn_1_12CEA8_Entry;

static inline u32 fn_1_12CEA8_get_kind(u32 arg0) {
    fn_1_12CEA8_Entry *base;
    s16 i;
    if ((s16)arg0 < 41)
        return arg0;
    base = (fn_1_12CEA8_Entry *)fn_1_12F118();
    if (!base)
        return 6;
    if ((u8 *)base != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if ((s16)arg0 == base[i].id)
                return base[i].kind;
        }
    } else {
        if ((s16)arg0 >= 50 && (s16)arg0 <= 53)
            return base[(s16)arg0 - 50].kind;
        if ((s16)arg0 >= 54 && (s16)arg0 <= 57)
            return base[(s16)arg0 - 54].kind;
        for (i = 0; i < 4; i++) {
            if ((s16)arg0 == base[i].id)
                return base[i].kind;
        }
    }
    return 6;
}

static inline s16 fn_1_12CEA8_get_item(u32 arg0, s16 i) {
    switch ((s16)fn_1_12CEA8_get_kind(arg0)) {
    case 21:
        switch (i) {
        case 0: return 41;
        default: return -1;
        }
    case 33:
        switch (i) {
        case 0: return 42;
        case 1: return 43;
        default: return -1;
        }
    default: return -1;
    }
}

static inline s16 fn_1_12CEA8_get_count(u32 arg0) {
    switch ((s16)fn_1_12CEA8_get_kind(arg0)) {
    case 21: return 1;
    case 33: return 2;
    default: return 0;
    }
}

#pragma opt_dead_assignments off
void fn_1_12CEA8(u32 arg0, u8 *arg1, u32 arg2, u32 arg3, s32 arg4) {
    u8 *v9;
    u32 v1;
    u32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    u8 *v7;
    u32 v8;
    s16 v0;
    s16 item;
    v0 = arg0;
    v1 = v0 - 50;
    v2 = 0x81c0;
    v3 = v1 * v2;
{
    s32 fzgx_loop_v5_2101;
    v4 = (v0 - 54) * v2;
    fzgx_loop_v5_2101 = 0;
    v6 = v2;
    v7 = arg1;
    v8 = 0;
    v9 = arg1;
    while ((s16)fzgx_loop_v5_2101 < fn_1_12CEA8_get_count(arg0)) {
        item = fn_1_12CEA8_get_item(arg0, fzgx_loop_v5_2101);
        if (item != -1) {
            if (arg4) {
                fn_1_12D354(item, arg2, (void *)v9);
                fn_1_8F198((void *)v9, item, arg2, arg3);
            } else {
                fn_1_8F45C((Fn1_8F45C_Object *)v9, item, arg2, arg3);
            }
        }
        v9 += FZGX_ROB_SIZE;
        fzgx_loop_v5_2101++;
    }
    v5 = fzgx_loop_v5_2101;
}
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_12CEA8 */

/* fzgx:begin fn_1_12D254 */
u8 *fn_1_12D254(s32 arg0, s32 arg1) {
    char *base;
    void *value;

    base = (*(char (*)[9])&lbl_1_data_40798);
    value = ((void **)lbl_1_data_20D1C)[arg0];
    strcpy((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x324));
    strcat((char *)lbl_1_bss_8B4EC, value);
    strcat((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x330));

    switch (arg1) {
    case 0x40000000:
        strcat((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x338));
        break;
    case 0x20000000:
        strcat((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x340));
        break;
    case 0x10000000:
        strcat((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x348));
        break;
    }

    strcat((char *)lbl_1_bss_8B4EC, ARCHIVE_DATA_40A7C(base, 0x350));
    return lbl_1_bss_8B4EC;
}
/* fzgx:end fn_1_12D254 */

/* fzgx:begin fn_1_12D354 */
// Registers an object in the first available archive slot and reports overflow.
void fn_1_12D354(s32 arg0, u32 arg1, void *arg2) {
    char *archive_data = (char *)lbl_1_data_40798;
    u32 slot;

    if (arg2 == 0) {
        OSPanic(ARCHIVE_DATA_40A7C(archive_data, 0x358), 0x388, ARCHIVE_DATA_40A7C(archive_data, 0x368));
    }

    for (slot = 0; slot < 12; slot++) {
        if ((&lbl_1_bss_8B56C.unk_0)[slot * 2] == 0) {
            (&lbl_1_bss_8B56C.unk_0)[slot * 2] = (uptr)arg2;
            (&lbl_1_bss_8B56C.unk_0)[slot * 2 + 1] = 0;
            return;
        }
    }

    OSPanic(ARCHIVE_DATA_40A7C(archive_data, 0x358), 0x394, ARCHIVE_DATA_40A7C(archive_data, 0x390));
}
/* fzgx:end fn_1_12D354 */

/* fzgx:begin fn_1_12D404 noprologue */
/* noprologue: the retail callers of fn_1_12E0B8 disagree on its first parameter (an s32 here,
 * an s16 in fn_1_12BB18), so this block keeps its own declarations */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/rob_size.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/archive.h"

#ifndef ARCHIVE_C_PROLOGUE
typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;

typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings; /* an offset from the table: fn_1_41488 reads it so on LP64 */
#endif
} Sig_fn_1_41488_Fn41488Data;


/* a view of Fn8E7D0Car (rob_car.h): rob_offsets.h places the members that move on LP64 */
typedef struct {
    u8 pad_0[ROB_VIEW_OFF(0x24, skel_motion)];
    Sig_fn_1_41488_Fn41488Data *strings;
} Fn12E0B8_Names;

typedef struct {
    u8 pad_0[ROB_VIEW_OFF(0x18, unk_18)];
    u32 flags;
    u8 pad_1C[ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x18, unk_18) - 4];
    u8 event[ROB_VIEW_OFF(0x8, part_unk_8)];
    Fn12E0B8_Names *names;
    u8 pad_154[FZGX_ROB_SIZE - ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x8, part_unk_8) - sizeof(void *)];
} Fn12E0B8_Car;
typedef char fzgx_fn_12E0B8_car_size_check_1[sizeof(Fn12E0B8_Car) == FZGX_ROB_SIZE ? 1 : -1];

typedef struct { s32 v[41]; } Tbl;
extern Tbl lbl_1_rodata_8180;
#endif


#ifdef __MWERKS__
u8 fn_1_12D404__lbl_1_data_40798[] = "SEL_WAIT";
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_40798);
#define fn_1_12D404__lbl_1_data_40798 (*(u8 (*)[9])(lbl_1_data_40798__fzgx_owner + 0x0))
#endif
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_C[] = "SEL_WAIT_01";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_18[] = "SEL_WAIT_02";
u32 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_24[3] = { 0, 0, 0 };
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_30[] = "NON";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_34[] = "MASTER RECV";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_40[] = "MASTER SEND";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_4C[] = "SLAVE SEND";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_58[] = "SLAVE RECV";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_64[] = "INIT";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_6C[] = "TEST";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_74[] = "TESTEND";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_7C[] = "SETUP";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_84[] = "SETUP_DONE";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_90[] = "SETUP_COUNTER";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_A0[] = "SETUP_CNT_DONE";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_B0[] = "UNLINK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_B8[] = "COIN";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_C0[] = "ENTRY_WAIT";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_CC[] = "CHALLENGER";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_D8[] = "CHALLENGER_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_E8[] = "ENTRY";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_F0[] = "ENTRY_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_FC[] = "SINGLECHECK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_108[] = "SINGLECHECK_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_118[] = "COURSE";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_120[] = "COURSE_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_12C[] = "COURSE_DATA";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_138[] = "COURSE_DATA_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_148[] = "MACHINE";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_150[] = "MACHINE_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_15C[] = "CONFIG";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_164[] = "CONFIG_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_170[] = "COUNTERADJUST";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_180[] = "LINKWAIT";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_18C[] = "LINKWAITOK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_198[] = "LINKSEL";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1A0[] = "LINKDELIVERYSTART";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1B4[] = "LINKDELIVERY";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1C4[] = "LINKDELIVERYOK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1D4[] = "LINKSELOK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1E0[] = "COURSEVIEW";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1EC[] = "COURSEVIEW_OK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_1FC[] = "LINKREQ";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_204[] = "LINKSTANDBY";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_210[] = "LINKOK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_218[] = "LINK";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_220[] = "PAUSE";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_228[] = "ERROR";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_230[0xB4] = {0};
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_2E4[] = "SelS_MachineConfigDisp";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_2FC[] = "vehicle/";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_308[] = "carcmntex.tpl";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_318[] = "..";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_31C[] = "RobExec";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_324[] = "/chara/arc/";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_330[] = "_sel";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_338[] = "_3000";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_340[] = "_1000";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_348[] = "_500";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_350[] = ".arc.lz";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_358[] = "sel_static.c";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_368[] = "sels_rob_arc_alloc: Pointer is NULL.\n";
u8 fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_390[] = "sels_rob_arc_alloc: load_rob is full.\n";

struct fn_1_12D404_Copy160 { u32 a[41]; };
typedef struct {
    u8 pad_0[5];
    u8 unk_5;
    u8 pad_6[0x819A];
    u8 unk_81A0;
    u8 pad_81A1[0x1F];
} fn_1_12D404_Record;
extern void *fn_1_36AD0(void);
extern void fn_1_8F198(void *, s32, u32, u32);
extern void fn_1_8F62C(void *car);
#ifndef ARCHIVE_C_PROLOGUE
extern void *fn_1_12F118(void);
extern void fn_1_8F45C(Fn1_8F45C_Object *, u32, u32, u32);
extern uptr fn_1_435C(uptr);
extern s32 fn_1_3F8C(const char *, void (*)(void), void *, u32);
extern void fn_1_12CEA8(s16, u8 *, u32, u32, s32);
extern void fn_1_12E0B8(s32, s16, Fn12E0B8_Car *, Fn12E0B8_Car *, s32, const char **, u32);
extern void OSPanic(const char *, int, const char *, ...);
#endif

static inline s16 fn_1_12D404_base(s16 id) {
    fn_1_12D404_Record *p;
    s16 i;
    if (id < 41) return id;
    p = (fn_1_12D404_Record *)fn_1_12F118();
    if (!p) return 6;
    if ((u8 *)p != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (p[i].unk_5 == id) return p[i].unk_81A0;
        }
    } else {
        if (id >= 50 && id <= 53) return p[id - 50].unk_81A0;
        if (id >= 54 && id <= 57) return p[id - 54].unk_81A0;
        for (i = 0; i < 4; i++) {
            if (p[i].unk_5 == id) return p[i].unk_81A0;
        }
    }
    return 6;
}
static inline s16 fn_1_12D404_value(s16 id) {
    struct fn_1_12D404_Copy160 loc_8;
    loc_8 = *(struct fn_1_12D404_Copy160 *)&lbl_1_rodata_8180;
    if (id < 0) return 1;
    return loc_8.a[fn_1_12D404_base(id)];
}
static inline s16 fn_1_12D404_sub(s16 id, s16 n) {
    switch (fn_1_12D404_base(id)) {
    case 21:
        switch(n) {
        case 0: return 41;
        default: return -1;
        }
    case 33:
        switch(n) {
        case 0: return 42;
        case 1: return 43;
        default: return -1;
        }
    default: return -1;
    }
}
static inline s16 fn_1_12D404_count(s16 id) {
    switch (fn_1_12D404_base(id)) {
    case 21: return 1;
    case 33: return 2;
    default: return 0;
    }
}
static inline void fn_1_12D404_alloc(void *p, u8 *data) {
    s32 i;
    if (!p) OSPanic((char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_358, 0x388, (char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_368);
    for (i = 0; i < 12; i++) {
        if (!((Obj_1_bss_8B56C *)((u8 *)&lbl_1_bss_8B56C + i * 8))->unk_0) {
            ((Obj_1_bss_8B56C *)((u8 *)&lbl_1_bss_8B56C + i * 8))->unk_0 = (uptr)p;
            ((Obj_1_bss_8B56C *)((u8 *)&lbl_1_bss_8B56C + i * 8))->unk_4 = 0;
            return;
        }
    }
    OSPanic((char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_358, 0x394, (char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_390);
}

static inline void fn_1_12D404_children(s16 v6, u8 *arg1, s32 (*arg5)[2], uptr arg6, uptr arg3, s32 v1, s32 j) {
            for (j = 0; (s16)j < fn_1_12D404_count(v6); j++) {
                if (fn_1_12D404_sub(v6, j) != -1) {
                    fn_1_435C(arg3);
                    arg5[v1][j] = fn_1_3F8C((char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_31C, (void (*)(void))fn_1_8F62C, arg1 + v1 * (2 * FZGX_ROB_SIZE) + j * FZGX_ROB_SIZE, arg6);
                }
            }

}
void fn_1_12D404(u8 *arg0, u8 *arg1, u32 arg2, uptr arg3, s32 *arg4, s32 (*arg5)[2], uptr arg6, u32 arg7, s32 arg8, const char **arg9, u32 arg10) {
    s32 bss_offset;
    u8 *p0;
    s32 *p4;
    u8 *p1;
    s32 (*p5)[2];
    uptr saved_arg6;
    u32 v12;
    u8 *p_lbl_1_bss_8B3A0;
    u8 *p_lbl_1_data_40798;
    void *v0;
    s32 v1;
    s16 v6;
    s32 value;
    p_lbl_1_bss_8B3A0 = (u8 *)&lbl_1_bss_8B3A0;
    p_lbl_1_data_40798 = (u8 *)&fn_1_12D404__lbl_1_data_40798;
    v0 = p_lbl_1_bss_8B3A0;
    bss_offset = 0;
    p0 = arg0;
    p4 = arg4;
    p1 = arg1;
    p5 = arg5;
    saved_arg6 = arg6;
    arg6 = arg3;
    v1 = 0;

    while ((s16)v1 < 4) {
        v6 = ((Obj_1_bss_8B3A0 *)((u8 *)&lbl_1_bss_8B3A0 + bss_offset))->unk_C[0].unk_2;
        v12 = arg2;
        if (v6 != -1) {
            if (v6 == 33 && arg2 > 0x10000000) {
                if (lbl_1_bss_960 == 2 || arg2 != 0x80000000) v12 >>= 1;
            }
            if (v6 == 21 && v12 > 0x10000000) {
                if (lbl_1_bss_960 == 2 || v12 != 0x80000000) v12 >>= 1;
            }
            value = fn_1_12D404_value(v6);
            if (arg8) {
                fn_1_12D404_alloc(p0, p_lbl_1_data_40798);
                fn_1_8F198(p0, value, v12, arg7);
            } else {
                fn_1_8F45C((Fn1_8F45C_Object *)(p0), value, v12, arg7);
            }
            fn_1_435C(arg6);
            *p4 = fn_1_3F8C((char *)fn_1_12D404__fzgx_pool_lbl_1_data_40798__fzgx_offset_31C, (void (*)(void))fn_1_8F62C, p0, saved_arg6);
            fn_1_12CEA8(v6, p1, v12, arg7, arg8);
            fn_1_12D404_children(v6, p1, p5, saved_arg6, arg6, 0, 0);
            fn_1_12E0B8(v1, v6, (Fn12E0B8_Car *)(p0), (Fn12E0B8_Car *)(p1), 0, arg9, 1);
        }

        bss_offset += 0x20;
        p0 += FZGX_ROB_SIZE;
        p4++;
        p1 += (2 * FZGX_ROB_SIZE);
        p5++;
        v1++;
    }
}
/* fzgx:end fn_1_12D404 */

/* fzgx:begin fn_1_12DAEC */
/* 0x20-byte slots overlaying lbl_1_bss_8B3A0 */
typedef struct {
    u8 pad_0[0xE];
    s16 id;
    u8 pad_10[0x10];
} fn_1_12DAEC_Slot;

/* 12 key/handle pairs at lbl_1_bss_8B56C */
typedef struct {
    void *key;
    s32 handle;
} fn_1_12DAEC_Handle;

typedef struct {
    u8 pad_0[5];
    u8 id;
    u8 pad_6[0x81A0 - 6];
    u8 kind;
    u8 pad_81A1[0x81C0 - 0x81A1];
} fn_1_12DAEC_Ent;

#define FN_1_12DAEC_HANDLES ((fn_1_12DAEC_Handle *)&lbl_1_bss_8B56C)

/* strings: file name at +0x358, assert messages at +0x3B8 / +0x3E0 */
static inline s32 fn_1_12DAEC_find(u8 *strings, void *key) {
    int i;

    if (key == NULL) {
        OSPanic((char *)(ARCHIVE_DATA_40A7C(strings, 0x358)), 0x39D, (const char *)(ARCHIVE_DATA_40A7C(strings, 0x3B8)));
    }
    for (i = 0; i < 12; i++) {
        if (FN_1_12DAEC_HANDLES[i].key == key) {
            return FN_1_12DAEC_HANDLES[i].handle;
        }
    }
    return -1;
}

static inline void fn_1_12DAEC_clear(u8 *strings, void *key) {
    int i;

    if (key == NULL) {
        OSPanic((char *)(ARCHIVE_DATA_40A7C(strings, 0x358)), 0x3B2, (const char *)(ARCHIVE_DATA_40A7C(strings, 0x3E0)));
    }
    for (i = 0; i < 12; i++) {
        if (FN_1_12DAEC_HANDLES[i].key == key) {
            FN_1_12DAEC_HANDLES[i].key = NULL;
            FN_1_12DAEC_HANDLES[i].handle = -1;
            return;
        }
    }
}

static inline void fn_1_12DAEC_release_object(u8 *strings, fn_1_12DAEC_2_Object *obj, s32 tracked) {
    if (tracked) {
        if (fn_1_12DAEC_find(strings, obj) != -1) {
            fn_1_8F494(obj);
            fn_1_12DAEC_clear(strings, obj);
        }
    } else {
        fn_1_8F494(obj);
    }
}

static inline void fn_1_12DAEC_release_handle(uptr owner, s32 *handle) {
    if (*handle != -1) {
        fn_1_435C(owner);
        fn_1_426C(*handle);
        *handle = -1;
    }
}

static inline s16 fn_1_12DAEC_kind(s16 id) {
    fn_1_12DAEC_Ent *ents;
    s16 i;

    if (id < 0x29) {
        return id;
    }
    ents = (fn_1_12DAEC_Ent *)fn_1_12F118();
    if (ents == NULL) {
        return 6;
    }
    if ((u8 *)ents != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (id == ents[i].id) {
                return ents[i].kind;
            }
        }
    } else if (id >= 0x32 && id <= 0x35) {
        return ents[id - 0x32].kind;
    } else if (id >= 0x36 && id <= 0x39) {
        return ents[id - 0x36].kind;
    } else {
        for (i = 0; i < 4; i++) {
            if (id == ents[i].id) {
                return ents[i].kind;
            }
        }
    }
    return 6;
}

static inline s16 fn_1_12DAEC_count(s16 id) {
    switch (fn_1_12DAEC_kind(id)) {
    case 21:
        return 1;
    case 33:
        return 2;
    default:
        return 0;
    }
}

#pragma opt_lifetimes off
void fn_1_12DAEC(fn_1_12DAEC_2_Object *objs, fn_1_12DAEC_2_Object *subObjs, u32 arg2, uptr owner, s32 *handles, s32 *subHandles, s32 tracked) {
    struct { fn_1_12DAEC_Slot *value; } slot;
    s32 *handle;
    fn_1_12DAEC_2_Object *obj0;
    s32 *subHandle;
    fn_1_12DAEC_2_Object *subObj;
    s16 i;
    u8 *strings;
    struct { fn_1_12DAEC_2_Object *value; } obj;
    s16 n_2;
    struct { s16 value; } j;
    s16 id;
    s16 n;
    s32 *h;

    strings = lbl_1_data_40798;
    slot.value = (fn_1_12DAEC_Slot *)&lbl_1_bss_8B3A0;
    handle = handles;
    obj0 = objs;
    subHandle = subHandles;
    subObj = subObjs;
    for (i = 0; i < 4; i++) {
        id = slot.value->id;
        if (id != -1) {
            fn_1_12DAEC_release_handle(owner, handle);
            fn_1_12DAEC_release_object(strings, obj0, tracked);

            n = fn_1_12DAEC_count(id);
            h = subHandle;
            for (j.value = 0; j.value < n; j.value++) {
                fn_1_12DAEC_release_handle(owner, h);
                h++;
            }

            n_2 = fn_1_12DAEC_count(id);
            obj.value = subObj;
            for (j.value = 0; j.value < n_2; j.value++) {
                fn_1_12DAEC_release_object(strings, obj.value, tracked);
                obj.value++;
            }
        }
        slot.value++;
        handle++;
        obj0++;
        subHandle += 2;
        subObj += 2;
    }
}

#pragma opt_lifetimes reset
#undef FN_1_12DAEC_HANDLES
/* fzgx:end fn_1_12DAEC */

/* fzgx:begin fn_1_12E0B8 */
typedef unsigned short u16;
typedef struct {
u8 pad_0[0x19];
u8 unk_19;
} fn_1_12E0B8_Obj_1_bss_8B3A0_AtA4;
typedef struct {
s16 unk_0;
u8 pad_2[0x2];
s16 unk_4;
u8 pad_6[0x2];
s16 unk_8;
u8 pad_A[0x4];
s16 unk_E;
u8 pad_10[0x4];
u8 unk_14;
u8 pad_15[0x19];
s16 unk_2E;
u8 pad_30[0x5C];
s16 unk_8C;
u8 pad_8E[0x2];
s16 unk_90;
s16 unk_92;
u32 unk_94;
u8 pad_98[0x6];
u8 unk_9E;
u8 unk_9F;
u8 pad_A0[0x4];
fn_1_12E0B8_Obj_1_bss_8B3A0_AtA4 *unk_A4;
u8 pad_A8[0x8];
s16 unk_B0;
s16 unk_B2;
u8 pad_B4[0xC];
s16 unk_C0;
s16 unk_C2;
u8 pad_C4[0xC];
s16 unk_D0;
s16 unk_D2;
u8 pad_D4[0xC];
u32 unk_E0;
u32 unk_E4;
u32 unk_E8;
u32 unk_EC;
u32 unk_F0;
u32 unk_F4;
u32 unk_F8;
u32 unk_FC;
u32 unk_100;
u32 unk_104;
u32 unk_108;
u32 unk_10C;
u32 unk_110;
u32 unk_114;
u32 unk_118;
u32 unk_11C;
u32 unk_120;
u32 unk_124;
u8 unk_128;
u8 unk_129;
u8 pad_12A[0x2];
s16 unk_12C;
s16 unk_12E;
s16 unk_130;
s16 unk_132;
s16 unk_134;
s16 unk_136;
s16 unk_138;
s16 unk_13A;
s16 unk_13C;
u8 pad_13E[0x2];
u32 unk_140;
u8 pad_144[0x2];
s16 unk_146;
s16 unk_148;
u8 pad_14A[0x2];
} fn_1_12E0B8_Obj_1_bss_8B3A0;






typedef struct {
u8 pad_0[0x5];
u8 id;
u8 pad_6[0x81A0 - 0x6];
u8 kind;
u8 pad_81A1[0x81C0 - 0x81A1];
} Fn12E0B8_Entry;






static inline s16 fn_1_12E0B8_kind(s16 id) {
Fn12E0B8_Entry *entries;
s16 j;
if (id < 0x29) {
return id;
}
entries = (Fn12E0B8_Entry *)fn_1_12F118();
if (entries == ((void *)0) ) {
return 6;
}
if (entries != (Fn12E0B8_Entry *)fn_1_36AD0()) {
for (j = 0; j < 9; j++) {
if (id == entries[j].id) {
return entries[j].kind;
}
}
} else {
if (id >= 0x32 && id <= 0x35) {
return entries[id - 0x32].kind;
}
if (id >= 0x36 && id <= 0x39) {
return entries[id - 0x36].kind;
}
for (j = 0; j < 4; j++) {
if (id == entries[j].id) {
return entries[j].kind;
}
}
}
return 6;
}
static inline s16 fn_1_12E0B8_count(s16 id) {
switch (fn_1_12E0B8_kind(id)) {
case 0x15:
return 1;
case 0x21:
return 2;
default:
return 0;
}
}
static inline u32 fn_1_12E0B8_pick(s16 slot, Fn12E0B8_Car *car, const char **names, u32 index, fn_1_12E0B8_Obj_1_bss_8B3A0 *mgr) {
u8 table8[8] = { 0, 0, 0, 1, 0, 0, 0, 2 };
u8 table3[3] = { 1, 0, 2 };
u32 cnt;
if ((u8)index == 1) {
index = fn_1_41488(car->names->strings, names[0]);
} else {
do {
if (mgr->unk_94 & 0x40000000) {
index = fn_1_41488(car->names->strings, names[table3[FZGX_BE32_LOAD(&((u32 *)lbl_1_data_40BA0)[slot]) % 3]]);
cnt = FZGX_BE32_LOAD(&((u32 *)lbl_1_data_40BA0)[slot]) + 1;
FZGX_BE32_STORE(&((u32 *)lbl_1_data_40BA0)[slot], (cnt > 3) ? 0 : cnt);
} else {
index = fn_1_41488(car->names->strings, names[table8[FZGX_BE32_LOAD(&((u32 *)lbl_1_data_40BA0)[slot]) % 8]]);
cnt = FZGX_BE32_LOAD(&((u32 *)lbl_1_data_40BA0)[slot]) + 1;
FZGX_BE32_STORE(&((u32 *)lbl_1_data_40BA0)[slot], (cnt > 8) ? 0 : cnt);
}
} while (index == 0xFFFFFFFF);
}
return index;
}
void fn_1_12E0B8(s16 slot, s16 id, Fn12E0B8_Car *car, Fn12E0B8_Car *others, s32 check, const char **names, u32 index) {
fn_1_12E0B8_Obj_1_bss_8B3A0 *mgr;
s16 i;
if (id == -1 || car == ((void *)0) ) {
return;
}
mgr = &(*((fn_1_12E0B8_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0));
if (mgr->unk_94 & 0x80000000) {
return;
}
if (check == 1) {
if ((s32)fn_1_95120(car->event) == 0) {
return;
}
}
index = fn_1_12E0B8_pick(slot, car, names, index, mgr);
fn_1_933D8(car, car->event, index);
car->flags &= 0x7FFFFFFF;
for (i = 0; i < fn_1_12E0B8_count(id); i++) {
fn_1_933D8(&others[i], others[i].event, index);
others[i].flags &= 0x7FFFFFFF;
}
}
/* fzgx:end fn_1_12E0B8 */

/* fzgx:begin fn_1_12E424 */
// Reports whether the archive state is active, otherwise querying the supplied entry.
u8 fn_1_12E424(void *arg0, u8 *arg1) {
    if (lbl_1_bss_8B3A0.unk_94 & (1u << 31)) {
        return 1;
    }
    return fn_1_95120(arg1 + ROB_VIEW_OFF(0x148, unk_148));
}
/* fzgx:end fn_1_12E424 */

/* fzgx:begin fn_1_12E468 */
struct fn_1_12E468_Copy160 { u32 a[40]; };
struct fn_1_12E468_Table { s32 a[41]; };
typedef struct CarData { u8 pad0[ROB_VIEW_OFF(0x24, skel_motion)]; void *unk_24; } CarData;
typedef struct Car_12E468 { /* a view of Fn8E7D0Car (rob_car.h), placed by rob_offsets.h */
    u8 pad0[ROB_VIEW_OFF(0x18, unk_18)]; u32 unk_18;
    u8 pad1c[ROB_VIEW_OFF(0x88, unk_88) - ROB_VIEW_OFF(0x18, unk_18) - 4]; s32 unk_88;
    u8 pad8c[ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x88, unk_88) - 4]; u8 unk_148[ROB_VIEW_OFF(0x8, part_unk_8)];
    CarData *unk_150; u8 pad154[FZGX_ROB_SIZE - ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x8, part_unk_8) - sizeof(void *)];
} Car_12E468;
typedef char fzgx_car_12E468_size_check[sizeof(Car_12E468) == FZGX_ROB_SIZE ? 1 : -1];
typedef struct Cars { Car_12E468 *first; Car_12E468 *extra; } Cars;


typedef struct TypeRecord {
    u8 pad0[5]; u8 id;
    u8 pad6[0x819a]; u8 type; u8 pad81a1[0x1f];
} TypeRecord;
static inline s16 resolve(s16 id) {
    TypeRecord *data;
    s16 i;
    if (id < 41) return id;
    data = ((void *)fn_1_12F118());
    if (!data) return 6;
    if (data != (TypeRecord *)fn_1_36AD0()) {
        for (i=0; i<9; i++) {
            if (id == data[i].id) return data[i].type;
        }
    } else {
        if (id >= 50 && id <= 53) return data[id-50].type;
        if (id >= 54 && id <= 57) return data[id-54].type;
        for (i=0; i<4; i++) {
            if (id == data[i].id) return data[i].type;
        }
    }
    return 6;
}
static inline s16 map_type(s16 id) {
    struct fn_1_12E468_Table table = *(struct fn_1_12E468_Table *)(((u8 *)&lbl_1_rodata_8180));
    if (id < 0) return 1;
    return table.a[resolve(id)];
}
static inline s16 reverse_type(s32 type) {
    s16 i;
    switch (type) {
    case 21: case 41: return 21;
    case 33: case 42: case 43: return 33;
    default:
        for (i=0; i<41; i++) {
            if (type == map_type(i)) return i;
        }
        return -1;
    }
}
static inline s16 count_extra(s32 type) {
    switch (resolve(reverse_type(type))) {
    case 21: return 1;
    case 33: return 2;
    default: return 0;
    }
}
int fn_1_12E468(struct fn_1_12E468_Arg0 *arg0, void *arg1) {
    uptr v0;
    s32 v1;
    s32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    uptr v6;
    u32 v7;
    Cars *cars = arg1;
    s16 i;
    int name;
    if ((lbl_1_bss_8B3A0.unk_94 & ~0x7FFFFFFF) == 0) {
        arg0->unk_0 = 2;
        if (lbl_1_bss_960 == 2) {
            v0 = (uptr)cars->first;
            *(u32 *)((u8 *)v0 + 24) = (*(u32 *)((u8 *)v0 + 24) | 0x80000000);
            v1 = 0;
            v2 = 0;
            v3 = 0;
            v4 = 0;
            v5 = 0;
            v6 = v0;
            v7 = 0;
            for (i=0; i<count_extra(cars->first->unk_88); i++) {
                cars->extra[i].unk_18 |= 0x80000000;
            }
        } else {
            name = fn_1_41488(cars->first->unk_150->unk_24, (const char *)&lbl_1_data_40BB0);
            fn_1_933D8( (Fn12E0B8_Car *)cars->first, (void *)&cars->first->unk_148, name);
            for (i=0; i<count_extra(cars->first->unk_88); i++) {
                fn_1_933D8( (Fn12E0B8_Car *)&cars->extra[i], (void *)&cars->extra[i].unk_148, name);
            }
        }
    } else arg0->unk_0 = 2;
    return 0;
}
/* fzgx:end fn_1_12E468 */

/* fzgx:begin fn_1_12ECA8 */
struct fn_1_12E468_Arg0;

typedef struct {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819a];
    u8 value;
    u8 pad_a1[0x1f];
} fn_1_12ECA8_FnEntry;


static inline s16 fn_1_12ECA8_lookup(s16 arg) {
    fn_1_12ECA8_FnEntry *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = ((void *)fn_1_12F118());
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].value;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].value;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    }

    return 6;
}


static inline s16 fn_1_12ECA8_map(s16 arg) {
    switch (fn_1_12ECA8_lookup(arg)) {
    case 0x15:
        return 1;
    case 0x21:
        return 2;
    }

    return 0;
}

void fn_1_12ECA8(s16 arg0, s16 arg1, void *arg2, void *arg3, void *arg4) {
    struct { void * value; } scan;
    s16 index;
    void *table;
    s16 count;
    void *p;
    s32 tmp_ra1;

    table = &lbl_1_data_40BB8;

    tmp_ra1 = lbl_1_bss_8B3A0.unk_94;

    if ((tmp_ra1 & 0x80000000) == 0) {
        fn_1_934CC(arg2, (u8 *)arg2 + ROB_VIEW_OFF(0x148, unk_148), table);
        index = arg1;
        p = *(void **)((u8 *)arg2 + ROB_VIEW_OFF(0x148, unk_148) + ROB_VIEW_OFF(0x8, part_unk_8));
        *(u16 *)((u8 *)p + ROB_VIEW_OFF(0x40, skel_anim)) |= 1;
        count = 0;
        scan.value = arg3;
        while (count < fn_1_12ECA8_map(index)) {
            fn_1_934CC(scan.value, (u8 *)scan.value + ROB_VIEW_OFF(0x148, unk_148), table);
            p = *(void **)((u8 *)scan.value + ROB_VIEW_OFF(0x148, unk_148) + ROB_VIEW_OFF(0x8, part_unk_8));
            scan.value = (((FZGX_ROB_SIZE) + ((u8 *)scan.value)));
            count++;
            *(u16 *)((u8 *)p + ROB_VIEW_OFF(0x40, skel_anim)) |= 1;
        }
    }

    p = lbl_1_bss_8B5CC + (arg0 << 3);
    *(void **)p = arg2;
    *(void **)((u8 *)p + 4) = arg3;
    *(void **)((u8 *)arg4 + 0xc) = (void *)fn_1_12E424;
    *(void **)((u8 *)arg4 + 0x10) = arg2;
    *(void **)((u8 *)arg4 + 0x14) = (void *)fn_1_12E468;
    *(void **)((u8 *)arg4 + 0x18) = p;
    *(u8 *)((u8 *)arg4 + 8) = 1;
    *(u32 *)((u8 *)arg4 + 4) = 0;
}
/* fzgx:end fn_1_12ECA8 */

/* fzgx:begin fn_1_12EF24 */
s16 fn_1_12EF24(s16 row, s16 column) {
    struct Table table = lbl_1_rodata_8230;
    return *(s16 *)((u8 *)table.values + row * 12 + column * 2);
}
/* fzgx:end fn_1_12EF24 */

/* fzgx:begin fn_1_12EF80 */
void fn_1_12EF80(s16 value, s16 *row, s16 *column)
{
    s16 table[11][6] = {
        { -1, -1, -1, -1, -1, -1 },
        { 1, 16, 26, 8, 5, -1 },
        { 14, 7, 11, 13, 3, -1 },
        { 15, 10, 29, 9, 27, -1 },
        { 24, 25, 17, 21, 28, -1 },
        { 31, 32, 33, 34, 35, 36 },
        { 36, 31, 32, 33, 34, 35 },
        { 82, 54, 55, 56, 57, 58 },
        { 81, 85, 86, 87, 88, 89 },
        { 1, 8, 7, 5, -1, -1 },
        { 16, -1, -1, -1, -1, -1 },
    };
    s16 i;
    s16 j;

    *row = -1;
    *column = -1;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 6; j++) {
            if (value == table[i][j]) {
                *row = i;
                *column = j;
                return;
            }
        }
    }
}
/* fzgx:end fn_1_12EF80 */

/* fzgx:begin fn_1_12F028 */
s16 fn_1_12F028(s16 value) {
    EntryTable table;
    s16 count;
    s16 i;

    table = lbl_1_rodata_8338;
    count = 0;
    if (value == 5) {
        i = 0;
        while (i < 6) {
            if (fn_1_F89E4(i) != 0) {
                count++;
            }
            i++;
        }
    } else {
        i = 0;
        while (i < 6) {
            if (table.entries[value].values[i] != -1) {
                count++;
            }
            i++;
        }
    }
    return count;
}
/* fzgx:end fn_1_12F028 */

/* fzgx:begin fn_1_12F10C */
void fn_1_12F10C(void *value) {
    lbl_1_bss_8B5EC = (uptr)value;
}
/* fzgx:end fn_1_12F10C */

/* fzgx:begin fn_1_12F118 */
uptr fn_1_12F118(void) {
    return lbl_1_bss_8B5EC;
}
/* fzgx:end fn_1_12F118 */

/* fzgx:begin fn_1_12F128 */
// Stores the current global value in the indexed archive slot.
void fn_1_12F128(s16 index) {
    lbl_1_bss_8B3A0.unk_E0[index] = lbl_801A66A0;
}
/* fzgx:end fn_1_12F128 */

/* fzgx:begin fn_1_12F150 */
// Store the timestamp and two values for one archive entry.
void fn_1_12F150(s16 index, u32 value_100, u32 value_110) {
    lbl_1_bss_8B3A0.unk_F0[index] = lbl_801A66A0;
    lbl_1_bss_8B3A0.unk_100[index] = value_100;
    lbl_1_bss_8B3A0.unk_110[index] = value_110;
}
/* fzgx:end fn_1_12F150 */

/* fzgx:begin fn_1_12F17C */
void fn_1_12F17C(void) {
    lbl_1_bss_8B3A0.unk_120 = lbl_801A66A0;
}
/* fzgx:end fn_1_12F17C */

/* fzgx:begin fn_1_12F194 */
// Reset the archived state counters and values.
void fn_1_12F194(void) {
    lbl_1_bss_8B3A0.unk_120 = 0;
    lbl_1_bss_8B3A0.unk_F0[0] = 0;
    lbl_1_bss_8B3A0.unk_100[0] = 0;
    lbl_1_bss_8B3A0.unk_110[0] = 0;
    lbl_1_bss_8B3A0.unk_E0[0] = 0;
    lbl_1_bss_8B3A0.unk_F0[1] = 0;
    lbl_1_bss_8B3A0.unk_100[1] = 0;
    lbl_1_bss_8B3A0.unk_110[1] = 0;
    lbl_1_bss_8B3A0.unk_E0[1] = 0;
    lbl_1_bss_8B3A0.unk_F0[2] = 0;
    lbl_1_bss_8B3A0.unk_100[2] = 0;
    lbl_1_bss_8B3A0.unk_110[2] = 0;
    lbl_1_bss_8B3A0.unk_E0[2] = 0;
    lbl_1_bss_8B3A0.unk_F0[3] = 0;
    lbl_1_bss_8B3A0.unk_100[3] = 0;
    lbl_1_bss_8B3A0.unk_110[3] = 0;
    lbl_1_bss_8B3A0.unk_E0[3] = 0;
}
/* fzgx:end fn_1_12F194 */

/* fzgx:begin fn_1_12F1E8 */
void fn_1_12F1E8(s32 value) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return;
    }

    if (value == 0) {
        lbl_1_bss_8B3A0.unk_124 = -1;
    } else {
        lbl_1_bss_8B3A0.unk_124 = value;
    }
    lbl_1_bss_8B3A0.unk_128 = 0;
}
/* fzgx:end fn_1_12F1E8 */

/* fzgx:begin fn_1_12F228 */
u32 fn_1_12F228(void) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return 0;
    }
    return lbl_1_bss_8B3A0.unk_124 == -1;
}
/* fzgx:end fn_1_12F228 */

/* fzgx:begin fn_1_12F258 */
s32 fn_1_12F258(void) {
    s32 value = lbl_1_bss_8B3A0.unk_124;

    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return -1;
    }
    if (value < 0) {
        return -1;
    }
    return value;
}
/* fzgx:end fn_1_12F258 */

/* fzgx:begin fn_1_12F28C */
void fn_1_12F28C(void *arg0, s32 *task, s32 priority, u8 *arg3) {
    fn_1_7B2E8(*arg3);
    fn_1_435C((uptr)arg0);
    *task = fn_1_3F8C((char *)lbl_1_data_40BC0, (void *)fn_1_13C1A0, arg3, priority);
}
/* fzgx:end fn_1_12F28C */

/* fzgx:begin fn_1_12F308 */
// fn_1_12F308: empty in retail (single blr).
void fn_1_12F308(void) {
}
/* fzgx:end fn_1_12F308 */

/* fzgx:begin fn_1_12F30C */
// Resets the active archive entry before advancing archive processing.
void fn_1_12F30C(void *arg0, s32 *task) {
    if (*task != -1) {
        fn_1_435C((uptr)arg0);
        fn_1_426C(*task);
        *task = -1;
    }
    fn_1_7B4C0();
}
/* fzgx:end fn_1_12F30C */

/* fzgx:begin fn_1_12F358 */
struct fn_1_12F358_state {
    u8 pad_0[0x9E];
    u8 unk_9E;
    u8 tail_9F[0xAD];
};
struct fn_1_12F358_entry {
    u8 pad_0[8];
    u16 unk_8;
    u8 pad_A[0xA];
};


#ifdef __MWERKS__
u32 fn_1_12F028__fzgx_obj_lbl_1_bss_8B2E0[48];
#else
FZGX_OWNER(lbl_1_bss_8B2E0);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B2E0 (*(u32 (*)[48])(lbl_1_bss_8B2E0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
struct fn_1_12F358_state fzgx_obj_lbl_1_bss_8B3A0;
#else
FZGX_OWNER(lbl_1_bss_8B3A0);
#define fzgx_obj_lbl_1_bss_8B3A0 (*(struct fn_1_12F358_state *)(lbl_1_bss_8B3A0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_12F028__fzgx_obj_lbl_1_bss_8B4EC[32];
#else
FZGX_OWNER(lbl_1_bss_8B4EC);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B4EC (*(u32 (*)[32])(lbl_1_bss_8B4EC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_12F028__fzgx_obj_lbl_1_bss_8B56C[24];
#else
FZGX_OWNER(lbl_1_bss_8B56C);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B56C (*(u32 (*)[24])(lbl_1_bss_8B56C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_12F028__fzgx_obj_lbl_1_bss_8B5CC[8];
u32 fn_1_12F028__fzgx_obj_lbl_1_bss_8B5EC;
u8 fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0;
u8 fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1;
#else
FZGX_OWNER(lbl_1_bss_8B5CC);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B5CC (*(u32 (*)[8])(lbl_1_bss_8B5CC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_8B5EC);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B5EC (*(uptr *)(lbl_1_bss_8B5EC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_8B5F0);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0 (*(u8 *)(lbl_1_bss_8B5F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_8B5F1);
#define fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1 (*(u8 *)(lbl_1_bss_8B5F1__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void prime_native_selection_bss(void) {
    void *volatile sink; /* Native BSS object order for the measured shared section base. */
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B2E0;
    sink = &fzgx_obj_lbl_1_bss_8B3A0;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B4EC;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B56C;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B5CC;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B5EC;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0;
    sink = &fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1;
}
#pragma section code_type ".text"
static inline u32 fn_1_12F358_flags(struct fn_1_12F358_state *state) {
    struct fn_1_12F358_entry *inputs = (void *)&lbl_1_bss_9F8;
    u32 index = state->unk_9E;
    return (inputs[index].unk_8 >> 4) & 1;
}

void fn_1_12F358(u16 arg0) {
    u8 *selection_types;
    s32 v0;
    s32 lab_t0;
    v0 = (s16)arg0;
    selection_types = lbl_1_data_2B0D4;
    if ((selection_types[v0] == 1 || selection_types[v0] == 17) && fn_1_F8CF0(0)) {
        if (fn_1_12F358_flags(&fzgx_obj_lbl_1_bss_8B3A0)) {
            if ((fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0 = (fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0 != 1))) {
                lab_t0 = 0xA9010100;
                fn_1_A2D84(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                fn_1_A2D84(lab_t0);
            }
        }
    } else {
        fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F0 = 0;
    }
    if (selection_types[v0] == 4 && fn_1_F8CF0(1)) {
        if (fn_1_12F358_flags(&fzgx_obj_lbl_1_bss_8B3A0)) {
            if ((fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1 = (fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1 != 1))) {
                lab_t0 = 0xA9010100;
                fn_1_A2D84(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                fn_1_A2D84(lab_t0);
            }
        }
    } else {
        fn_1_12F028__fzgx_obj_lbl_1_bss_8B5F1 = 0;
    }
    return;
}
/* fzgx:end fn_1_12F358 */

/* fzgx:begin fn_1_12F4A8 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.0f;
    s = 0.5f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 40.0;
    s = 0.30000001192092896f;
    s = -0.41999998688697815f;
    s = 0.8399999737739563f;
    s = -0.22499999403953552f;
    s = 0.15000000596046448f;
    s = 0.3499999940395355f;
    s = 0.023148147389292717f;
    s = -0.10000000149011612f;
    s = 2.0f;
    s = 9.999999747378752e-06f;
    s = 10.0f;
    s = 0.05000000074505806f;
    s = 1000.0f;
    s = 50.0f;
    s = 3000.0f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.15000000596046448;
    s = 20.0f;
    s = 5.0f;
    s = 0.800000011920929f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table6[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.4000000059604645;
    s = 600.0f;
    s = 0.6000000238418579f;
    s = 1.2999999523162842f;
    s = -0.47999998927116394f;
    s = 0.47999998927116394f;
    s = 1.5f;
    s = 1.75f;
    s = 1.2000000476837158f;
    d = 1.3;
    s = 0.01666666753590107f;
    s = -0.125f;
    s = 0.125f;
    s = 0.10000000149011612f;
    s = 2.5f;
    s = -0.44999998807907104f;
    s = 0.44999998807907104f;
    s = 100.0f;
    s = -0.05000000074505806f;
    s = 800.0f;
    s = 0.949999988079071f;
    s = 500.0f;
    d = 10.0;
    s = -0.4000000059604645f;
    s = 0.4000000059604645f;
    s = 120.0f;
    s = 40.0f;
    d = 1000.0;
    s = -0.3799999952316284f;
    s = 0.7599999904632568f;
    d = 0.3499999940395355;
    s = 0.25f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0;
    d = 0.02;
    d = 1.0099999904632568;
    d = 1.0199999809265137;
    s = 1.0499999523162842f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0299999713897705;
    d = 50.0;
    d = 25.0;
    d = 1.100000023841858;
    d = 0.05;
    s = -2.0f;
}
static const u32 fn_1_12F4A8_fzgx_pool_table12[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_12F4A8_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_12F4A8_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 5.0;
    d = 4503601774854144.0;
}
#pragma section code_type ".text"


/* the CPU block of a machine (+0x484) */


/* a machine progress record (fn_1_8627C) */


typedef struct {
    f32 unk_0;
    f32 unk_4;
} LaneEntry;



static inline void vec_cross(Vec *a, Vec *b, Vec *out) {
    f32 ax, ay, az, bx, by, bz;
    f32 x, y, z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;
    x = ay * bz;
    y = az * bx;
    z = ax * by;
    x -= az * by;
    y -= ax * bz;
    z -= ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 vec_dist2(Vec *a, Vec *b) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 bx;
    f32 by;
    f32 bz;
    dx = a->x;
    dy = a->y;
    dz = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;
    dx -= bx;
    dy -= by;
    dz -= bz;
    d = dx * dx;
    d += dy * dy;
    d += dz * dz;
    return d;
}

static inline f32 vec_len2(Vec *v) {
    f32 d;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    d = x * x;
    d += y * y;
    d += z * z;
    return d;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
static inline f64 mind(f64 a, f64 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void cpu_pedals(CpuBlock *ai, f32 brake, f32 accel) {
    ai->unk_10 = brake;
    ai->throttle = accel;
}

static inline void predict_base(Machine *m, Progress *self, f32 factor, Vec *scaled, Vec *out) {
    psvec_scale(&self->unk_50, factor * m->unk_17C, scaled);
    psvec_add(&m->pos, scaled, out);
}

static inline f32 progress_ratio(Progress *self) {
    f32 position = self->unk_108;
    return position / self->unk_68;
}

#pragma opt_propagation off
/* WARNING: compiler-diff device, not original code: keeps the dead pedal compare in the case 5-8 header
 * (see there) until register allocation. Removing this pragma, removing the dead compare, or removing
 * both leaves 27 aligned word errors with the current source and recorded compiler settings. */
#pragma opt_dead_assignments off
void fn_1_12F4A8(Machine *m) {
    CpuBlock *ai;
    Progress *self;
    s8 level;
    Pad *pad;
    Progress *leader;
    Progress *second;
    u8 found;
    s32 i;
    void *obj;
    f32 selfRatio;
    f32 leaderRatio;
    f32 r;
    f32 dot;
    f32 lensq;
    f32 len2;
    f32 pos;
    f32 saved;
    f32 lim;
    s32 ahead29;
    s32 near29;
    s32 near2_29;
    s16 savedId;
    s32 j;
    s32 near;
    s32 far;
    s32 near30;
    s32 near2_30;
    s32 ahead30;
    s16 savedId30;
    f64 d;
    Vec base;
    Vec scaled;
    Vec ofs;
    Vec pt;
    Vec diff;
    Vec cross;
    f32 lookScale; /* compiler-diff device locals, see the case 5-8 header */
    s32 pedalCmp;

    level = lbl_1_bss_9C[1];
    self = ((Progress *)fn_1_8627C(m->id));
    ai = m->ai;
    pad = ((Pad *)fn_1_86254(0));
    leader = ((Progress *)fn_1_8627C(0));

    switch (ai->mode) {
    case 1:
        cpu_pedals(ai, 1.0f, 0.0f);
        ai->lateral = 0.0f;
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 2:
        cpu_pedals(ai, 0.0f, 0.5f);
        ai->lateral = 0.0f;
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 3:
        near = __fabs(leader->unk_F8 - self->unk_F8) < 40.0;
        ai->unk_10 = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            ai->throttle = 0.3f;
            ai->lateral = -0.42f + (f32)(0.84f * ((m->id >> 1) & 1));
        } else {
            ai->throttle = 0.3f;
            ai->lateral = -0.225f + (f32)(0.15f * (m->id % 4));
        }
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 4:
        ai->flags &= ~1;
        ai->flags |= 0x10;
        fn_1_C4ABC(m);
        ai->flags &= ~0x10;
        ai->throttle *= 0.35f;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        found = 0;
        /* WARNING: compiler-diff device, not original code: the look-ahead constant remains in a local
         * to preserve the early-load register order. The identity helper and speed copy are gone;
         * prediction and the progress ratio now use real arithmetic helpers. Passing the literal
         * directly or moving it into predict_base still changes the retail register allocation. */
        lookScale = 0.023148148f;
        predict_base(m, self, lookScale, &scaled, &base);
        selfRatio = progress_ratio(self);
        leaderRatio = leader->unk_108 / leader->unk_68;
        ai->unk_10 = 0.0f;
        /* WARNING: compiler-diff device, not original code: a dead float compare between the two pedal stores.
         * Kept alive by `#pragma opt_dead_assignments off`, its mfcr is a scheduling barrier during the first
         * schedule (retail loads the 1.0 for throttle only after the look-ahead point is stored); the compare
         * is deleted after register allocation, which also forces the second schedule retail shows. Nothing of
         * it reaches the object code. The honest form is `cpu_pedals(ai, 0.0f, 1.0f);`. */
        pedalCmp = ai->unk_10 < ai->throttle;
        ai->throttle = 1.0f;
        ai->unk_24 = 0.0f;
        ai->lateral = -0.1f;
        for (i = 0; i < fn_1_E5430(2); i++) {
            obj = fn_1_E54A8(2, i);
            psvec_scale(((Vec *)fn_1_E5750( (u8 *)(void *)(obj))), 2.0f, &ofs);
            psvec_add(((Vec *)fn_1_E5748( (u8 *)(void *)(obj))), &ofs, &pt);
            pt.y = 0.00001f + base.y;
            lensq = vec_dist2(&pt, &base);
            r = 10.0f + (f32)(fn_1_E57E4(obj) * *fn_1_E5768(obj));
            if (lensq < r * r) {
                psvec_sub(&pt, &base, &diff);
                vec_cross(&self->unk_5C, &self->unk_50, &cross);
                dot = lbl_8006D534(&cross, &diff);
                len2 = vec_len2(&diff);
                r -= lbl_8006D0B4(len2 * (1.0f - dot * dot / len2));
                pos = self->unk_108 / self->unk_68;
                if (dot < 0.0f) {
                    ai->lateral = pos - r / self->unk_68;
                } else {
                    ai->lateral = pos + r / self->unk_68;
                }
                pos = self->unk_108 / self->unk_68;
                if (dot < 0.0f) {
                    ai->lateral = pos - r / self->unk_68;
                } else {
                    ai->lateral = pos + r / self->unk_68;
                }
                found = 1;
                ai->throttle = 1.0f + (f32)(0.05f * (ai->mode - 5));
            }
        }
        switch (ai->mode) {
        case 5:
            if (((m->unk_17C < 1000.0f && !found) || leader->unk_F8 > self->unk_F8 - 50.0f) &&
                self->unk_F8 < 3000.0f) {
                m->flags |= 0x40;
            }
            if (self->unk_F8 < 1000.0f) {
                ai->lateral = self->unk_108 / self->unk_68;
            }
        case 6:
            if (__fabs(selfRatio - leaderRatio) < 0.15f &&
                self->unk_F8 - leader->unk_F8 < 20.0f * (s32)(((pad->flags >> 5) & 1) + 1) && !found &&
                self->unk_F8 > 5.0f + leader->unk_F8 && !(m->flags & 0x20) && !level &&
                (pad->flags & 0x20008)) {
                m->flags |= 8;
            }
            if (ai->mode == 5) {
                ai->throttle = 0.8f + (f32)(0.05f * level);
            } else if ((!found && __fabs(self->unk_108 / self->unk_68) < 0.4f) || (pad->flags & 0x20028)) {
                if (m->unk_17C > 600.0f && leader->unk_F8 < self->unk_F8) {
                    ai->throttle = 0.5f;
                } else if (!found) {
                    ai->throttle = 1.0f;
                    m->flags |= 0x40;
                } else {
                    ai->throttle = 0.5f;
                    if (m->unk_17C > 600.0f) {
                        ai->unk_10 = 1.0f;
                    }
                }
            } else {
                ai->throttle = 0.6f;
            }
            break;
        case 7:
        case 8:
            ai->throttle = 1.3f;
            break;
        }
        ai->lateral = CLAMP(ai->lateral, -0.48f, 0.48f);
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        f32 prev;
        prev = ai->unk_24;
        ai->unk_10 = 0.0f;
        ai->flags &= ~1;
        switch (ai->mode) {
        case 14:
            ai->flags |= 0x10;
        case 13:
            ai->flags |= 8;
        case 12:
            ai->flags |= 4;
        }
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        if (ai->mode == 9) {
            ai->throttle *= 1.5f;
        } else if (ai->mode == 10) {
            ai->throttle *= 1.75f;
        } else if (ai->mode == 11) {
            ai->throttle *= 2.0f;
        } else {
            ai->throttle *= 1.2f;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        ai->flags &= ~4;
        ai->flags &= ~8;
        ai->flags &= ~0x10;
        break;
    }
    case 15:
    case 16:
    case 17: {
        f32 frac;
        frac = 1.0f;
        for (j = 0; j < 30; j++) {
            if (fn_1_864E8(j) & 0x880) {
                frac -= 0.016666668f;
            }
        }
        second = ((Progress *)fn_1_8627C(1));
        lim = (((LaneEntry *)&lbl_1_data_40BD8))[m->id].unk_0 / self->unk_68;
        ai->lateral = leader->unk_108 / leader->unk_68;
        ai->lateral = CLAMP(ai->lateral, -0.125f, 0.125f);
        ai->lateral += lim;
        if (self->unk_104 > 0x400 && self->unk_104 < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->unk_104 > 0x8000 && self->unk_104 < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        if (ai->mode == 17) {
            ai->lateral *= 2.5f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f + 0.1f * lim, 0.45f + 0.1f * lim);
        ai->unk_10 = 0.0f;
        if (m->id == 1 || ai->mode != 15) {
            if (pad->flags & 0x20) {
                ai->throttle = 1.3f;
            } else if (self->unk_F8 - leader->unk_F8 >
                       frac * (2.0f * ((((LaneEntry *)&lbl_1_data_40BD8))[0].unk_4 - (((LaneEntry *)&lbl_1_data_40BD8))[1].unk_4))) {
                ai->throttle = 0.6f;
            } else {
                ai->throttle = 0.8f;
            }
        } else if (fn_1_864E8(1) & 0x880) {
            ai->throttle = 1.3f;
            if (__abs((leader->unk_F8 - self->unk_F8)) < 5.0f) {
                ai->lateral = leader->unk_108 / leader->unk_68;
            }
        } else {
            ai->throttle = ((second->unk_F8 - self->unk_F8) -
                            ((((LaneEntry *)&lbl_1_data_40BD8))[m->id].unk_4 - (((LaneEntry *)&lbl_1_data_40BD8))[1].unk_4)) / 5.0f;
        }
        if (ai->throttle > 1.3) {
            ai->throttle = 1.3f;
        } else if (ai->throttle < 0.0f) {
            ai->throttle = 0.0f;
            ai->unk_10 = 100.0f * -ai->throttle;
        }
        if (second->unk_F8 - leader->unk_F8 < frac * ((((LaneEntry *)&lbl_1_data_40BD8))[0].unk_4 - (((LaneEntry *)&lbl_1_data_40BD8))[1].unk_4)) {
            m->flags |= 0x40;
        }
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    }
    case 18:
    case 19: {
        f32 laneOfs;
        second = ((Progress *)fn_1_8627C(1));
        laneOfs = (((LaneEntry *)&lbl_1_data_40BD8))[m->id].unk_0 / self->unk_68;
        ai->lateral = leader->unk_108 / leader->unk_68;
        ai->unk_10 = 0.0f;
        ai->throttle = 10.0f + leader->unk_F8 - self->unk_F8;
        if (ai->throttle > 1.3) {
            ai->throttle = 1.3f;
        } else if (ai->throttle < 0.0f) {
            if (ai->mode == 19) {
                if (ai->throttle > -0.05f) {
                    m->flags |= 8;
                }
                ai->throttle = 0.8f;
                if (m->unk_17C > 800.0f) {
                    ai->unk_10 = 1.0f;
                }
            } else {
                r = 0.95f * fn_1_8652C(0);
                if (fn_1_8652C(m->id) > r && fn_1_8652C(m->id) > 600.0f) {
                    ai->throttle = 0.0f;
                    ai->unk_10 = 100.0f * -ai->throttle;
                } else if (ai->throttle > -0.1f &&
                           (s32)(((lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB) >> 16) & 7) < level * 2 + 1) {
                    m->flags |= 8;
                } else {
                    ai->throttle = 0.8f;
                }
            }
            if (fn_1_8652C(m->id) < 500.0f) {
                ai->throttle = 0.8f;
            }
        }
        if (ai->mode == 18 && self->unk_F8 > second->unk_F8) {
            ai->throttle = 0.5f;
            if (m->unk_17C > 500.0f) {
                ai->unk_10 = 1.0f;
            }
        }
        if (__fabs(self->unk_F8 - leader->unk_F8) > 10.0) {
            ai->lateral += laneOfs;
        }
        ai->lateral = CLAMP(ai->lateral, -0.4f, 0.4f);
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    }
    case 20:
        near = __fabs(leader->unk_F8 - self->unk_F8) < 120.0f - (f32)(40.0f * level);
        far = __fabs(leader->unk_F8 - self->unk_F8) > 1000.0;
        ai->unk_10 = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            if (m->unk_17C > 500.0f) {
                ai->unk_10 = 0.5f;
            }
            ai->throttle = 0.6f;
            ai->lateral = -0.38f + (f32)(0.76f * ((m->id >> 1) & 1));
        } else {
            ai->lateral = -0.225f + (f32)(0.15f * (m->id % 4));
            if (far) {
                ai->throttle = 0.5f;
            } else {
                ai->throttle = 1.0f;
            }
        }
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 21:
    case 22:
    case 23:
        savedId = m->unk_6;
        ai->flags &= ~1;
        ai->flags |= 0x10;
        m->unk_6 = m->id;
        fn_1_C4ABC(m);
        m->unk_6 = savedId;
        ai->flags &= ~0x10;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 24:
        if (__fabs(self->unk_108 / self->unk_68) < 0.35f) {
            ai->throttle = 0.25f;
        } else {
            cpu_pedals(ai, 1.0f, 0.0f);
        }
        ai->lateral = -0.38f + (f32)(0.76f * ((m->id >> 1) & 1));
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 25: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.0 + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 26: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.01f + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 27: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.02f + (f64)(0.02 * level);
        if (leader->unk_F8 > self->unk_F8 - 100.0f) {
            ai->throttle *= 1.05f;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 28: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.03f + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 29:
        ahead29 = leader->unk_F8 > self->unk_F8;
        d = __fabs(leader->unk_F8 - self->unk_F8);
        near29 = d < 50.0;
        near2_29 = d < 25.0;
        ai->unk_10 = 0.0f;
        if ((ahead29 && !near2_29) || (!ahead29 && !near29)) {
            saved = ai->unk_24;
            ai->flags &= ~1;
            ai->unk_24 = 0.0f;
            fn_1_C4ABC(m);
            ai->throttle *= 1.1f + (f64)(0.05 * level);
            ai->throttle = mind(ai->throttle, 1.3);
            ai->unk_24 = saved;
            ai->flags |= 1;
            break;
        }
        if (m->flags & 8) {
            ai->throttle = 1.3f;
            ai->lateral = leader->unk_108 / leader->unk_68;
        } else if (ahead29) {
            m->flags |= 8;
            ai->throttle = 1.3f;
            ai->lateral = leader->unk_108 / leader->unk_68;
        } else if (near29 && !near2_29) {
            m->flags |= 8;
            ai->throttle = 0.8f;
            ai->lateral = leader->unk_108 / leader->unk_68;
        } else {
            ai->throttle = 1.3f;
            ai->lateral = -2.0f * leader->unk_108 / leader->unk_68;
        }
        if (self->unk_104 > 0x400 && self->unk_104 < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->unk_104 > 0x8000 && self->unk_104 < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
        fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        break;
    case 30:
    case 31:
    case 32:
    case 33: {
        f32 prev;
        prev = ai->unk_24;
        savedId30 = m->unk_6;
        ahead30 = leader->unk_F8 > self->unk_F8 - 5.0f;
        d = __fabs(leader->unk_F8 - self->unk_F8);
        near30 = d < 10.0;
        near2_30 = d < 5.0;
        cpu_pedals(ai, 0.0f, ai->throttle);
        ai->flags &= ~1;
        ai->flags |= 0xC;
        m->unk_6 = 6;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        m->unk_6 = savedId30;
        switch (ai->mode) {
        case 33:
            ai->flags |= 0x10;
        case 30:
            ai->throttle *= 2.0f;
            break;
        case 31:
            ai->throttle *= 1.5f;
            break;
        case 32:
            ai->throttle *= 0.8f;
            if (m->unk_17C > 800.0f) {
                ai->unk_10 = 1.0f;
            }
            break;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        if (near2_30) {
            m->flags |= 0x20;
        } else if (near30 && ai->mode != 33) {
            ai->lateral = leader->unk_108 / leader->unk_68;
            if (ahead30) {
                m->flags |= 0x20020;
            } else {
                m->flags |= 8;
            }
            ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
            fn_1_130B8C( (struct fn_1_130B8C_p0 *)(CpuBlock *)(ai), (struct fn_1_130B8C_p1 *)(Progress *)(self));
        }
        if (m->speed < 50.0f) {
            m->flags &= ~0x20;
        }
        break;
    }
    }
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#undef CLAMP
/* fzgx:end fn_1_12F4A8 */

/* fzgx:begin fn_1_130B8C */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.0f;
    s = 0.5f;
}
static const u32 fn_1_130B8C_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 40.0;
    s = 0.30000001192092896f;
    s = -0.41999998688697815f;
    s = 0.8399999737739563f;
    s = -0.22499999403953552f;
    s = 0.15000000596046448f;
    s = 0.3499999940395355f;
    s = 0.023148147389292717f;
    s = -0.10000000149011612f;
    s = 2.0f;
    s = 9.999999747378752e-06f;
    s = 10.0f;
    s = 0.05000000074505806f;
    s = 1000.0f;
    s = 50.0f;
    s = 3000.0f;
}
static const u32 fn_1_130B8C_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.15000000596046448;
    s = 20.0f;
    s = 5.0f;
    s = 0.800000011920929f;
}
static const u32 fn_1_130B8C_fzgx_pool_table6[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.4000000059604645;
    s = 600.0f;
    s = 0.6000000238418579f;
    s = 1.2999999523162842f;
    s = -0.47999998927116394f;
    s = 0.47999998927116394f;
    s = 1.5f;
    s = 1.75f;
    s = 1.2000000476837158f;
    d = 1.3;
    s = 0.01666666753590107f;
    s = -0.125f;
    s = 0.125f;
    s = 0.10000000149011612f;
    s = 2.5f;
    s = -0.44999998807907104f;
    s = 0.44999998807907104f;
    s = 100.0f;
    s = -0.05000000074505806f;
    s = 800.0f;
    s = 0.949999988079071f;
    s = 500.0f;
    d = 10.0;
    s = -0.4000000059604645f;
    s = 0.4000000059604645f;
    s = 120.0f;
    s = 40.0f;
    d = 1000.0;
    s = -0.3799999952316284f;
    s = 0.7599999904632568f;
    d = 0.3499999940395355;
    s = 0.25f;
}
static const u32 fn_1_130B8C_fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0;
    d = 0.02;
    d = 1.0099999904632568;
    d = 1.0199999809265137;
    s = 1.0499999523162842f;
}
static const u32 fn_1_130B8C_fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0299999713897705;
    d = 50.0;
    d = 25.0;
    d = 1.100000023841858;
    d = 0.05;
    s = -2.0f;
}
static const u32 fn_1_130B8C_fzgx_pool_table12[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 5.0;
    d = 4503601774854144.0;
    s = -1.0f;
    s = 2048.0f;
    s = 0.20000000298023224f;
}
static const u32 fn_1_130B8C_fzgx_pool_table14[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_130B8C_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_130B8C_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

void fn_1_130B8C(struct fn_1_130B8C_p0 *p0, struct fn_1_130B8C_p1 *p1) {
    f32 v;
    struct { f32 value; } c;
    u16 t;

    p0->unk_14 = 10.0f * (p0->unk_1C - p1->unk_108 / p1->unk_68);
    v = p0->unk_14;
    if (v < -1.0f) {
        c.value = -1.0f;
    } else if (v > 1.0f) {
        c.value = 1.0f;
    } else {
        c.value = v;
    }
    p0->unk_14 = c.value;
    t = p1->unk_104;
    if (t <= 0x8000) {
        v = t / 2048.0f;
    } else if (t > 0x8000) {
        v = -(f32)(0x10000 - t) / 2048.0f;
    } else {
        v = 0.0f;
    }
    if ((p0->unk_0 >> 1) & 1) {
        p0->unk_4 = p0->unk_4 + (f32)(0.2f * (v - p0->unk_4));
    } else {
        p0->unk_4 = v;
    }
}
/* fzgx:end fn_1_130B8C */

/* fzgx:begin fn_1_130C84 */
struct fn_1_130C84_State {
 u32 flags; f32 steering; u8 pad8[4]; f32 c; f32 d; f32 e; u8 pad18[4]; f32 offset; u8 pad20[0x12]; u8 mode;
};
struct fn_1_130C84_Object {
 u8 pad0[4]; s16 id; u8 pad6[0xd6]; f32 dc; u8 pade0[0x3a4]; struct fn_1_130C84_State *state;
};
void fn_1_130C84(struct fn_1_130C84_Object *obj) {
    f32 fzgx_live_;
    f32 fzgx_live;
 CarProgress *racer;
 u16 raw;
 struct fn_1_130C84_State *state;
 f32 offset;
 f32 angle;
 CarProgress *player;
 racer = (CarProgress *)fn_1_8627C(obj->id);
 player = (CarProgress *)fn_1_8627C(0);
 state = obj->state;
 state->offset = 0.0f;
 switch (state->mode) {
 case 0x22: offset = 0.0f; break;
 case 0x23: offset = 4.0f / racer->unk_84; break;
 case 0x24: { f32 value = 4.0f; offset = -value / racer->unk_84; } break;
 }
 state->offset += offset;
 state->d = 0.0f;
 state->c = 0.5f;
 obj->dc = 0.0f;
 switch (state->mode) {
 case 0x23:
 case 0x24:
 fzgx_live = player->unk_F8 - 3.0f - racer->unk_F8;
 { f32 factor = 0.25f; state->c = fzgx_live * factor; }
 if (state->c > 0.52f) state->c = 0.52f;
 if (state->c < 0.45f) state->c = 0.45f;
 break;
 }
 if (state->c > 1.3) state->c = 1.3f;
 else if (state->c < 0.0f) {
 state->c = 0.0f;
 state->d = 100.0f * -state->c;
 }
 fzgx_live_ = racer->unk_108;
 state->e = 10.0f * (state->offset - fzgx_live_ / racer->unk_68);
 state->e = state->e < -1.0f ? -1.0f : state->e > 1.0f ? 1.0f : state->e;
 raw = racer->unk_104;
 if (raw <= 0x8000) angle = raw / 2048.0f;
 else if (raw > 0x8000) angle = -(f32)(0x10000 - raw) / 2048.0f;
 else angle = 0.0f;
 if (((1) & ((state->flags >> 1)))) state->steering = state->steering + (f32)(0.2f * (angle - state->steering));
 else state->steering = angle;
}
/* fzgx:end fn_1_130C84 */

/* fzgx:begin fn_1_130EE8 noprologue */
#include "types.h"
#include "rel/main_rel/memcard_task.h"

struct fn_1_130EE8_lbl_1_bss_8CA40 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
};

extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
#ifndef ARCHIVE_C_PROLOGUE
#ifdef __MWERKS__
extern struct fn_1_130EE8_lbl_1_bss_8CA40 lbl_1_bss_8CA40;
#endif
extern uptr fn_1_435C(uptr);
extern u32 lbl_1_data_40E7C;
extern u32 lbl_1_data_40E90;
#endif
extern void fn_1_130F98(void);
extern void fn_1_131000(void);

void fn_1_130EE8(uptr arg0, uptr arg1) {
    MemcardTask *p_lbl_1_bss_8CA40;
    u32 t1, t3;
    p_lbl_1_bss_8CA40 = &MEMCARD_TASK;
    p_lbl_1_bss_8CA40->unk_0 = -1;
    p_lbl_1_bss_8CA40->unk_4 = -1;
    p_lbl_1_bss_8CA40->unk_8 = -1;
    p_lbl_1_bss_8CA40->unk_C = 0;
    p_lbl_1_bss_8CA40->unk_10 = 0;
    p_lbl_1_bss_8CA40->unk_14 = 0;
    p_lbl_1_bss_8CA40->unk_18 = 0;
    p_lbl_1_bss_8CA40->unk_1C = arg0;
    p_lbl_1_bss_8CA40->unk_20 = arg1;
    fn_1_435C(arg0);
    t1 = fn_1_3F8C((char *)&lbl_1_data_40E7C, (void *)fn_1_130F98, 0, 8);
    p_lbl_1_bss_8CA40->unk_24 = t1;
    fn_1_435C(arg1);
    t3 = fn_1_3F8C((char *)&lbl_1_data_40E90, (void *)fn_1_131000, 0, 8);
    p_lbl_1_bss_8CA40->unk_28 = t3;
}
/* fzgx:end fn_1_130EE8 */

/* fzgx:begin fn_1_130F98 */
// Promote a pending archive operation, then invoke its selected handler.
void fn_1_130F98(void) {
    if (lbl_1_bss_8CA44[0] >= 0) {
        s32 pending_operation = lbl_1_bss_8CA44[0];

        lbl_1_bss_8CA44[0] = -1;
        lbl_1_bss_8CA40 = pending_operation;
    }

    {
        s32 operation = lbl_1_bss_8CA40;

        if (operation >= 0) {
            ((void (**)(void))lbl_1_data_40D50)[operation]();
        }
    }
}
/* fzgx:end fn_1_130F98 */

/* fzgx:begin fn_1_131000 */
// fn_1_131000: empty in retail (single blr).
void fn_1_131000(void) {
}
/* fzgx:end fn_1_131000 */

/* fzgx:begin fn_1_131004 */
void fn_1_131004(void) {
    MemcardTask *state = &MEMCARD_TASK;

    fn_1_435C(state->unk_1C);
    fn_1_426C(state->unk_24);
    fn_1_435C(state->unk_20);
    fn_1_426C(state->unk_28);
}
/* fzgx:end fn_1_131004 */

/* fzgx:begin fn_1_131050 */
void fn_1_131050(void *value, u32 state) {
    MemcardTask *data = &MEMCARD_TASK;
    s32 previous;

    if (value == 0) {
        return;
    }

    previous = data->unk_0;
    data->unk_C = (uptr)value;
    data->unk_8 = state;
    data->unk_2C = state;

    if (previous == -1) {
        data->unk_4 = 2;
    }
}
/* fzgx:end fn_1_131050 */

/* fzgx:begin fn_1_131084 */
void fn_1_131084(void *arg0, u32 arg1) {
    MemcardTask *p_lbl_1_bss_8CA40;
    p_lbl_1_bss_8CA40 = &MEMCARD_TASK;
    if (arg0 == 0) { return; }
{
    u32 v0;
    v0 = p_lbl_1_bss_8CA40->unk_0;
    p_lbl_1_bss_8CA40->unk_10 = (uptr)arg0;
    p_lbl_1_bss_8CA40->unk_8 = arg1;
    p_lbl_1_bss_8CA40->unk_2C = arg1;
    if ((s32)v0 != -1) { return; }
}
    p_lbl_1_bss_8CA40->unk_4 = 4;
}
/* fzgx:end fn_1_131084 */

/* fzgx:begin fn_1_1310B8 */
#pragma peephole off
void fn_1_1310B8(void) {
    MemcardTask *state;
    u32 status;

    state = &MEMCARD_TASK;
    status = state->unk_0;
    if ((s32)status != -1) {
        return;
    }
    state->unk_4 = 0;
    state->unk_8 = 0;
    state->unk_2C = 0;
}
#pragma peephole reset
/* fzgx:end fn_1_1310B8 */

/* fzgx:begin fn_1_1310E0 */
s32 fn_1_1310E0(void) {
    return lbl_1_bss_8CA40 != -1;
}
/* fzgx:end fn_1_1310E0 */

/* fzgx:begin fn_1_1310FC */
void fn_1_1310FC(void) {
    MemcardTask *ptr = &MEMCARD_TASK;

    if (ptr->unk_8 == -1) {
        ptr->unk_0 = -1;
    } else {
        fn_1_C2454();
        ptr->unk_4 = 1;
        ptr->unk_30 = 0;
    }
}
/* fzgx:end fn_1_1310FC */

/* fzgx:begin fn_1_131154 */
void fn_1_131154(void) {
    if (fn_1_C24A4() == 0 && fn_1_B7C00() == 0) {
        lbl_1_bss_8CA40 = -1;
    }
}
/* fzgx:end fn_1_131154 */

/* fzgx:begin fn_1_131194 noprologue */
#include "types.h"
#include "rel/main_rel/memcard_card.h"
#include "dolphin/os/OSTime.h"
#include "rel/main_rel/memcard_task.h"

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    uptr unk_0C;
    u8 pad_10[8];
    uptr unk_18;
    u8 pad_1C[0x18];
    char unk_34[0x1C];
} MemcardState;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} CalTime;

#if !defined(ARCHIVE_C_PROLOGUE) && defined(__MWERKS__)
extern MemcardState lbl_1_bss_8CA40;
#endif
extern u8 lbl_1_data_40D50[0x20];
extern int lbl_801A6410;

#ifndef ARCHIVE_C_PROLOGUE
extern void OSPanic(const char *arg0, s32 arg1, const char *arg2, ...);
#endif
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
extern void fn_1_AA6D8(s32 arg0, u8 arg1, void *arg2);
extern int sprintf(char *dst, const char *fmt, ...);

/* The memory-card strings at lbl_1_data_40D50 + 0x154 and up are lbl_1_data_40EA4. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define ARCHIVE_DATA_40EA4(base, off) ((base) + (off))
#else
extern u8 lbl_1_data_40EA4[0x54];
#define ARCHIVE_DATA_40EA4(base, off) ((void)(base), (char *)lbl_1_data_40EA4 + ((off) - 0x154))
#endif

void fn_1_131194(void) {
    u8 *data = (u8 *)&lbl_1_data_40D50;
    MemcardTask *state = &MEMCARD_TASK;
    CalTime cal;
    MemcardRequest request;
    void *buf;

    if (state->unk_C == 0) {
        state->unk_0 = -1;
        state->unk_8 = -1;
        state->unk_C = 0;
        OSPanic((const char *)ARCHIVE_DATA_40EA4(data, 0x154), 0xF5, (const char *)ARCHIVE_DATA_40EA4(data, 0x168));
    } else if (state->unk_8 == -1) {
        state->unk_0 = -1;
    } else {
        buf = fn_1_4630(lbl_801A6410, 0x20700, (const char *)ARCHIVE_DATA_40EA4(data, 0x154), 0xFF);
        state->unk_18 = (uptr)buf;
        fn_80008BA8(buf, (void *)state->unk_C, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), (OSCalendarTime *)&cal);
        fn_80008BEC(&request, 0, sizeof(request));
        request.unk_4 = 0;
        request.unk_0 = 3;
        request.unk_C = (void *)state->unk_18;
        request.unk_8 = &state->unk_34[0];
        sprintf(&state->unk_34[0], (const char *)ARCHIVE_DATA_40EA4(data, 0x18C), cal.unk_14 % 100, cal.unk_10 + 1, cal.unk_0C, cal.unk_08, cal.unk_04);
        fn_1_AA6D8(0, state->unk_8, &request);
        state->unk_4 = 3;
    }
}
/* fzgx:end fn_1_131194 */
