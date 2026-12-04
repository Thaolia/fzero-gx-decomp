#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/font_info.h"
#include "rel/main_rel/rob_object.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
/* driver.h types these two by their retail size; fn_1_A96FC's block owns their definitions. */
#define lbl_1_data_35A70 fzgx_driver_h_lbl_1_data_35A70
#define lbl_1_bss_71674 fzgx_driver_h_lbl_1_bss_71674
#include "rel/main_rel/driver_pose.h"
#include "rel/main_rel/driver.h"
#undef lbl_1_data_35A70
#undef lbl_1_bss_71674
/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define DRIVER_C_PROLOGUE
#include "rel/main_rel/prog.h"
#include "psvec.h"
#include "rel/main_rel/car.h"
#include "rel/main_rel/motasglist.h"
#include "rel/main_rel/driver_model.h"
#include "fzgx_endian.h"
#include "dolphin/hw_regs.h"
#include "runtime/va_list.h"
#include "mathutil_lc.h"









struct fn_1_A7F84_lbl_801A6D00 {
    uptr unk_0;
};

struct fn_1_A7F84_lbl_1_rodata_4A28 {
    f32 unk_0;
};

typedef struct FnA8528Config {
    u8 pad_0c[0x0c];
    f32 unk_0c;
    u8 pad_10[0x0c];
    f32 unk_1c;
    u8 pad_20[0x0c];
    f32 unk_2c;
} FnA8528Config;

struct fn_1_A9868_lbl_1_rodata_4AA0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
};

struct FzgxCopy_88 { u32 words[22]; };

typedef struct FnA861CVehicle {
    u8 pad_0[8];
    f32 unk_8;
    u8 pad_c[0xa4 - 0xc];
    f32 unk_a4;
    u8 pad_a8[0xb0 - 0xa8];
    f32 unk_b0;
    u8 pad_b4[0xb8 - 0xb4];
    f32 unk_b8;
    u8 pad_bc[0xc0 - 0xbc];
    f32 unk_c0;
} FnA861CVehicle;

typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
    char *strings;
} Sig_fn_1_41488_Fn41488Data;

struct Sig_fn_800737E4_fn_800737E4_Arg0 {
    f32 unk_0;
    u8 pad_4[0x4];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x8];
    f32 unk_28;
    f32 unk_2C;
};

typedef struct {
    u8 kind;
    u8 callback;
    u8 flags;
    u8 pad3;
    s16 x;
    s16 y;
    s16 z;
    s16 padA;
    void *data;
} Fn1A9250Entry;

typedef struct {
    u8 pad_0[0x8];
    u32 unk_8;
} DriverAsset;


struct Sig_fn_80077B64_fn_80077B64_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
};

typedef struct FnA8834Vehicle {
    u8 pad_0[8];
    f32 unk_8;
    u8 pad_c[0xa4 - 0xc];
    f32 unk_a4;
    u8 pad_a8[0xb0 - 0xa8];
    f32 unk_b0;
    u8 pad_b4[0xc0 - 0xb4];
    f32 unk_c0;
    u8 pad_c4[0x1fc - 0xc4];
    f32 unk_1fc;
} FnA8834Vehicle;

struct fn_1_A9868_lbl_801A6D00 {
    u32 unk_0;
};

struct Sig_fn_80077B14_fn_80077B14_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x18];
    u32 unk_20;
};


typedef struct Sig_fn_80015EE8_Fn80015EE8Out {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
} Sig_fn_80015EE8_Fn80015EE8Out;


typedef union {
    u8 u8;
    f32 f32;
} PPCWGPipe;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;


typedef struct Resource {
#if FZGX_RETAIL_LAYOUT
    u8 pad_0[8];
#else
    u8 pad_0[0x10]; /* TexFile (avload.c): its header pointer widens */
#endif
    void *unk_8;
} Resource;

typedef struct {
#if FZGX_RETAIL_LAYOUT
    u8 pad_0[0x8];
    void *unk_8;
    u8 pad_C[0x4];
#else
    u8 pad_0[0x10]; /* TexFile (avload.c): its header pointer widens */
    void *unk_8;
    u8 pad_18[0x4];
#endif
    u32 unk_10;
} Fn1A75dcResult;

struct fn_1_A8270_Entry {
	u32 unk_0;
	uptr unk_4;
	uptr unk_8;
	u8 pad_C[0x18];
};


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_A7E60_Vec3;

typedef struct {
    u32 w[45];
} Unk_23800000;

typedef struct {
    u8 pad_00[0x1C];
    u16 unk_1C;
} Sig_fn_1_55628_Fn1_55628Object;

struct fn_1_A8270_Rec {
	u8 pad_0[4];
	u32 unk_4;
	u8 pad_8[0x16];
	u8 count;
};

typedef struct fn_1_8D210_car {
    f32 position[6];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
    u16 field_32;
    u32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3a;
    u8 pad_3b;
    u32 field_3c;
    u8 field_40;
    u8 pad_41[3];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} fn_1_8D210_car;

typedef s32 (*fn_1_8D210_callback)(u32);

typedef struct {
    u8 pad[0x15];
    u8 code;
} State;

typedef struct {
    u8 pad[4];
    State *state;
} fn_1_8E3A4_Object;

struct Sig_fn_800713E0_fn_800713E0_Entry {
    u8 pad_0[0x18];
    u16 count;
};

struct Sig_fn_800713E0_fn_800713E0_Arg0 {
    s32 count;
    u8 pad_4[0x4];
    struct Sig_fn_800713E0_fn_800713E0_Entry **entries;
};

typedef struct Fn195158Object Fn195158Object;

struct Fn195158Object {
    u8 unk_00[0x0C];
    f32 unk_0C;
    u8 unk_10[0x1C];
    f32 unk_2C;
    u8 unk_30[0x58];
    u8 unk_88[0x04];
};

typedef struct Fn195158Data Fn195158Data;

struct Fn195158Data {
    u8 unk_00[0x08];
    Fn195158Object *unk_08;
};

typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[0x8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} EventNode;

typedef struct {
    u8 pad0[0x1c];
    void *field_1c;
} CarObject;

typedef f32 fzgx_Mtx[3][4];

typedef struct Fn1967A8Resource Fn1967A8Resource;

struct Fn1967A8Resource {
    u8 unk_00;
    u8 unk_01[0x07];
    u32 unk_08;
    u8 unk_0C[0x10];
    u32 unk_1C;
};

typedef struct Fn196968Object Fn196968Object;

struct Fn196968Object {
    u8 unk_00[0x28];
    u32 unk_28;
    u8 unk_2C[0x144];
    void *unk_170;
    void *unk_174;
};

typedef struct Fn1969E8Owner Fn1969E8Owner;

struct Fn1969E8Owner {
    u8 unk_00[0x2C];
    u32 unk_2c;
    u8 unk_30[0x180];
    u32 unk_1b0;
    void *unk_1b4;
};

typedef struct Fn196BC0Object Fn196BC0Object;

struct Fn196BC0Object {
    u8 unk_00[0x30];
    void *value_30;
    u8 unk_34[0x19C];
    void *resource_1D0;
    void *resource_1D4;
};

typedef struct Fn196A68Object Fn196A68Object;

struct Fn196A68Object {
    u8 unk_00[0x34];
    u32 unk_34;
    u8 unk_38[0x1B8];
    void *unk_1F0;
    void *unk_1F4;
};

typedef struct CarR29 {
    u8 unk_00[0x14];
    f32 unk_14;
} CarR29;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;


typedef struct {
    u8 pad_00[2];
    s8 unk_02;
} Fn1_87448_Arg1;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;

typedef struct {
    s32 active;
    s32 entries[5];
} Fn1_8F494_Object;

typedef struct {
    u8 pad_0[0x148];
    u8 pad_148[0x20];
    u8 pad_168[0x40];
    u8 pad_1a8[0x20];
    u8 pad_1c8[0x20];
    u8 pad_1e8[0x20];
    u8 entries[0x14][0x20];
} Fn1_8F5A4_Object;

typedef struct Fn935E4Slot {
    u8 pad0[0xa];
    u16 field_a;
} Fn935E4Slot;

typedef struct Fn935E4Node {
    u8 pad0[0xa];
    u16 field_a;
    u8 pad_c[6];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    u8 pad27[1];
    Fn935E4Slot *field_28;
    u8 pad2c[8];
    Fn935E4Slot *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Fn935E4Node;

typedef DriverModelMtx A7B5C_Mtx;
typedef DriverModelVec3 fn_1_A7B5C_Vec3;
typedef DriverModel A7B5C_Obj;

typedef MotaSkel A7B5C_Src;

typedef struct { f32 x, y, z; } fzgx_Vec;

typedef DriverModel fn_1_A89B0_Obj;

typedef struct fn_1_A89B0_Arg1 {
    u8 pad_0[0x1FC];
    f32 unk_1FC;
} fn_1_A89B0_Arg1;

typedef struct DriverDesc {
    u8 pad_0[0x40];
    u32 unk_40;
    s32 unk_44;
    u32 unk_48;
} DriverDesc;


typedef void (*VIRetraceCallback)(u32 retraceCount);

typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;

#include "game/main_rel/car_types.h"
/* the three consecutive pointers at Car::unk_394 */
#define CAR_SLOT(c, i) (*(void **)((u8 *)(c) + (i) * (s32)sizeof(void *) + (uptr)&((Car *)0)->unk_394))
extern char *strcpy(char *dst, const char *src);
extern size_t strlen(const char *str);
extern u32 fn_1_451C(void);
extern int sprintf(char *s, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);
extern VIRetraceCallback fn_8001A78C(VIRetraceCallback callback);
extern VIRetraceCallback fn_8001A7D0(VIRetraceCallback callback);
extern void fn_1_3920(void);
extern s16 fn_1_12C930(s16 arg0);
extern s16 fn_1_12CCB0(s16 arg0, s16 arg1);
extern void *fn_1_14DD68(void *arg0);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_A7E60(s8 arg0, s8 arg1, DriverModel *object, s32 arg3, void *arg4);
extern u32 lbl_801A6410;
extern void *fn_1_D3884(void *name);
extern void fn_80006E10(const char *path);
struct TextureList;
extern u32 fn_80077D40(struct TextureList *arg0);
extern void *fn_80071470(void *, u32);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80071718(void *value);
extern void fn_1_A8270(DriverModel *self, s32 arg1);
extern void fn_1_A8528(void *arg0, void *arg1);
extern void fn_1_A7F84(void *arg0, u32 arg1);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006DD7C(void);
extern void lbl_8006DAEC(void);
extern void lbl_8006DFC4(void *pos);
extern void lbl_8006DB30(void);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_800711A8(void *value);
extern void OSReport(const char *msg, ...);
extern void lbl_8006E0A4(void *arg0);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_556B8(void *value);
extern void fn_80072558(void);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8F40(u8 arg0);
extern FnA8528Config *lbl_801A6D00;
extern void mathutil_mtxA_rotate_y(u32);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006D758(void);
extern void lbl_8006E14C(f32);
extern void mathutil_mtxA_rotate_x(u32);
extern void fn_1_12AB38(void *arg0);
extern CarR29 *fn_80071268(void *, void *);
extern void lbl_8006E1F0(void *, f32, f32, f32);
extern void *fn_1_12AC00(void *arg0);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(s32 value);
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_12A2C4(u32 value);
extern void fn_1_A7B5C(A7B5C_Obj *obj, A7B5C_Src *src, s8 kind, s8 type, fn_1_A7B5C_Vec3 *pos);
extern struct fn_1_A7F84_lbl_1_rodata_4A28 lbl_1_rodata_4A28;
extern void lbl_8006D91C(s16);
extern void lbl_8006D998(s16);
extern uptr fn_80077A18(void);
extern void lbl_8006D9D8(void *);
extern void fn_80077A20(struct fn_1_A8270_Rec *, void *);
extern void fn_1_55FC4(f32 scale);
extern f32 lbl_1_rodata_4A34[25];
extern Fn1A9250Entry lbl_1_bss_70658[];
extern void fn_1_A861C(DriverModel *cam, FnA861CVehicle *veh);
extern void fn_1_A8834(DriverModel *cam, FnA8834Vehicle *veh);
extern void fn_1_A9420(u8 value);
extern s32 fn_8008077C(char *buf, const char *format, __va_list args);
extern int fn_1_A948C(const char *str);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16 index);
extern void fn_1_520A0(void);
extern void fn_1_52088(void);
extern u32 lbl_1_bss_71658[6];
extern void fn_1_49714(f32 value1, f32 value2, f32 value3);
extern void fn_1_49680(f32 value1, f32 value2);
extern void fn_1_A93C4(u32 arg0);
extern void fn_1_4A0D8(const char *s);
extern void fn_1_520CC(void);
#include "font_color.h"
#include "fzgx_interior.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *value);
#endif
extern void fn_8006F6A8(void *arg0);
extern void fn_1_A89B0(fn_1_A89B0_Obj *obj, fn_1_A89B0_Arg1 *arg1, s32 side);
extern void fn_1_A943C(u32 arg0, u32 arg1);
extern void fn_1_A9464(u16 arg0, u16 arg1);
extern void fn_1_A942C(u8 value);
extern void fn_1_A96BC(void);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D668(void *);
extern void fn_1_44884(Vec3 *dir);
extern FontInfo lbl_1_data_1AEA8[];
extern char *strchr(const char *str, int c);
extern char *strrchr(const char *str, int c);

/* fzgx:begin fn_1_A7294 */
Obj_1_data_34348 lbl_1_data_34348 = {0x00, 0x01, 0x05, 0x07, 0x08, 0x0C, 0x0D, 0x10, 0x12, 0x17};

typedef struct {
    f32 x, y, z;
} fn_1_A7294_Vec3;


void fn_1_A7294(Car *arg0, u32 count) {
    Car *e;
    u32 i;
    s32 t;
    s32 j;
    s8 c;
    s8 v;
    void *vec;

    for (i = 0; i < count; i++) {
        e = arg0 + i;
        for (t = 0; t < 3; t++) {
            CAR_SLOT(e, t) = 0;
        }
    }

    e = arg0;
    for (i = 0; i < count; i++, e++) {
        c = e->kind;
        if (c < 0) {
            continue;
        }
        if (c == 0x22 || c == 0x27) {
            continue;
        }
        if (e->unk_390 & 0x100000) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (j == 0) {
                v = fn_1_12C930(c);
            } else {
                v = fn_1_12CCB0(c, (j - 1));
            }
            if (v >= 0) {
                if (!(c >= 0x29 && e->unk_3A0 != 0)) {
                    vec = 0;
                } else {
                    s16 k = e->unk_3A0[1].unk_0;
                    if (k >= 0x19 && k <= 0x31) {
                        vec = &lbl_1_data_35864[(k - 0x19) * 3];
                    } else {
                        vec = 0;
                    }
                }
                if (vec) {
                    fn_1_A7294_Vec3 tmp;
                    psvec_add(vec, fn_1_14DD68((void *)e->unk_3A0), &tmp);
                    vec = &tmp;
                }
                CAR_SLOT(e, j) = (void *)fn_1_4630(lbl_801A6410, sizeof(DriverModel), "driver.c", 0x9e);
                if (CAR_SLOT(e, j) != 0) {
                    fn_1_A7E60(c, v, CAR_SLOT(e, j), e->unk_324, vec);
                }
            }
        }
    }
}
/* fzgx:end fn_1_A7294 */

/* fzgx:begin fn_1_A744C */
static char driver_texture_format[] = "%s_100.tpl";
static char driver_texture_variant_format[] = "%s_100_cv%d.tpl";


typedef DriverModel Slot;


#pragma opt_common_subs off
static inline Slot * fn_1_A744C_array_read(Slot * *array, s32 index) { return array[index]; }
void fn_1_A744C(Car *entries, u32 count) {
    char buffer[128];
    s16 variant;
    s32 j;
    Car *subentry;
    s32 driver;
    char * lab_t0;
    s32 variantArg;
    s8 index;
    Slot *slot;
    Resource *resource;
    s32 variantChoice;
    u32 i;
    Car *entry;
    char * lab_t0_;
    fn_80006E10( (const char *)((uptr)"chara/"));
    for (i = 0, entry = entries; i < count; i++, entry = (Car *)((char *)entry + sizeof(Car))) {
        variant = entry->cv % 4;
        if (variant != 0) {
            subentry = entry;
            variantChoice = variant;
            variantArg = variant;
            driver = entry->kind;
            for (j = 0; j < 3; j++, subentry = (Car *)((char *)subentry + sizeof(void *))) {
                slot = fn_1_A744C_array_read((Slot **)&subentry->unk_394, 0);
                if (slot != 0) {
                    if (j == 0) {
                        index = fn_1_12C930(driver);
                    } else {
                        index = fn_1_12CCB0(driver, j - 1);
                    }
                    if (index >= 0) {
                        if (variantChoice == 0) {
                            lab_t0 = buffer;
                            lab_t0_ = lab_t0;
                            sprintf(lab_t0_, driver_texture_format, ((char **)lbl_1_data_20D1C)[index]);
                        } else {
                            lab_t0 = buffer;
                            lab_t0_ = lab_t0;
                            sprintf(lab_t0_, driver_texture_variant_format, ((char **)lbl_1_data_20D1C)[index], variantArg);
                        }
                        resource = fn_1_D3884(buffer);
                        fn_80008BA8(fn_80071470(slot->unk_108->unk_8, 0), fn_80071470(resource->unk_8, 0), fn_80077D40((struct TextureList *)resource));
                        fn_80071718(resource);
                    }
                }
            }
        }
    }
    fn_80006E10( (const char *)((uptr)".."));
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_A744C */

/* fzgx:begin fn_1_A75DC */
typedef Car Fn1A75dcObject;

typedef DriverModel Fn1A75dcEntry;  /* unk_108 lands past the widened unk_fc on LP64 (M-120) */

typedef struct {
    u8 pad_0[0x18];
    char unk_18[0xc];
    char unk_24[0x10];
    char unk_34[0x8];
    char unk_3c[0x10];
} Fn1A75dcData;



#pragma opt_propagation off
static inline void * fn_1_A75DC_read_pointer_(Fn1A75dcObject * owner) { return owner->unk_394; }
void fn_1_A75DC(Fn1A75dcObject *obj, s32 arg) {
    s32 i;
    Fn1A75dcObject *entry;
    s32 index;
    s16 lab_t1;
    struct { void * value; } other;
    Fn1A75dcResult *result;
    void *first_value;
    char buffer[0x80];

    fn_80006E10( (const char *)((uptr)"chara/"));
    index = obj->kind;
    entry = obj;
    i = 0;
    while (i < 3) {
        Fn1A75dcEntry *item = (Fn1A75dcEntry *)fn_1_A75DC_read_pointer_(entry);
        if (item != 0) {
            s8 slot;
            if (((0) == i)) {
                slot = fn_1_12C930(index);
            } else {
                lab_t1 = (i - 1);
                slot = fn_1_12CCB0(index, lab_t1);
            }
            if (slot >= 0) {
                /* WARNING: compiler-diff device, not original code: the no-op cast keeps MWCC's @N numbering */
                if ((sptr)arg == 0) {
                    sprintf(buffer, driver_texture_format,
                        ((char **)lbl_1_data_20D1C)[slot]);
                } else {
                    sprintf(buffer, driver_texture_variant_format,
                        ((char **)lbl_1_data_20D1C)[slot], arg);
                }
                result = fn_1_D3884(buffer);
                other.value = (void *)(uptr)fn_80077D40((struct TextureList *)result);
                first_value = fn_80071470(result->unk_8, 0);
                fn_80008BA8(fn_80071470(((Fn1A75dcResult *)item->unk_108)->unk_8, 0), first_value, (u32)(uptr)other.value);
                fn_80071718(result);
            }
        }
        i++;
        entry = (Fn1A75dcObject *)((u8 *)entry + sizeof(void *));
    }
    fn_80006E10( (const char *)((uptr)".."));
}

#pragma opt_propagation reset
/* fzgx:end fn_1_A75DC */

/* fzgx:begin fn_1_A7728 */
typedef DriverModel FnA7728Resource;

typedef Car FnA7728Object;
#define A7728_RES(o) ((FnA7728Resource *)((FnA7728Object *)(o))->unk_394)

void fn_1_A7728(FnA7728Object *objects) {
    u8 *object;
    s32 index;

    object = (u8 *)objects;
    index = 0;
    for (;;) {
        if (A7728_RES(object) != 0) {
            if (A7728_RES(object)->unk_108 != 0) {
                fn_80071718(A7728_RES(object)->unk_108);
                A7728_RES(object)->unk_108 = 0;
            }
            if (A7728_RES(object)->unk_104 != 0) {
                fn_800711A8(A7728_RES(object)->unk_104);
                A7728_RES(object)->unk_104 = 0;
            }
            fn_1_46B4(lbl_801A6410, A7728_RES(object), "driver.c", 0x115);
            ((FnA7728Object *)object)->unk_394 = 0;
        }
        index++;
        object += sizeof(void *);
        if (index >= 3) {
            break;
        }
    }
}
/* fzgx:end fn_1_A7728 */

/* fzgx:begin fn_1_A77DC */
typedef Car FnA77DCObject;

void fn_1_A77DC(FnA77DCObject *object) {
    s32 index;

    if (object->lod == 0 || object->lod == 1) {
        for (index = 0; index < 3; index++) {
            if (CAR_SLOT(object, index) != 0) {
                fn_1_A8528(CAR_SLOT(object, index), object->body);
            }
        }
    }
}
/* fzgx:end fn_1_A77DC */

/* fzgx:begin fn_1_A7854 */
typedef Car FnA7854Object;

void fn_1_A7854(FnA7854Object *object, s32 arg1) {
    FnA7854Object *cursor;
    s32 index;

    if (object->lod == 0 || object->lod == 1) {
        index = 0;
        cursor = object;
        do {
            if (CAR_SLOT(cursor, 0) != 0) {
                fn_1_A8270((DriverModel *)CAR_SLOT(cursor, 0), arg1);
            }
            index++;
            cursor = (FnA7854Object *)((u8 *)cursor + sizeof(void *));
        } while (index < 3);
    }
}
/* fzgx:end fn_1_A7854 */

/* fzgx:begin fn_1_A78CC */
void fn_1_A78CC(void) {
    uptr **table;
    s32 offset;
    s32 index;

    lbl_1_bss_6F638 = (uptr)fn_1_4630(lbl_801A6410, 0x2c * sizeof(uptr), "driver.c", 0x145);
    table = (uptr **)&lbl_1_bss_6F638;
    index = 0;
    offset = 0;
    do {
        *(uptr *)((u8 *)*table + offset) =
            (uptr)fn_1_4630(lbl_801A6410, sizeof(DriverModel), "driver.c", 0x147);
        index++;
        offset += sizeof(uptr);
    } while (index < 0x2c);
}
/* fzgx:end fn_1_A78CC */

/* fzgx:begin fn_1_A7968 */
void fn_1_A7968(void) {
    sptr **table;
    s32 offset;
    s32 index;

    table = (sptr **)&lbl_1_bss_6F638;
    offset = 0;
    index = 0;
    do {
        fn_1_A7E60(41, index, (DriverModel *)(*(sptr *)((u8 *)*table + offset)), -1, (0));
        index++;
        offset += sizeof(sptr);
    } while (index < 44);
}
/* fzgx:end fn_1_A7968 */

/* fzgx:begin fn_1_A79D8 */



void fn_1_A79D8(u32 arg0, DriverModelVec3 *arg1) {
    uptr *table = *(uptr **)&lbl_1_bss_6F638;
    DriverModel *obj = (DriverModel *)table[arg0];
    DriverModelVec3 old = obj->unk_114;

    obj->unk_114 = *arg1;
    fn_1_A8528(obj, 0);
    fn_1_A8270( (DriverModel *)(obj), (0));
    obj->unk_114 = old;
}
/* fzgx:end fn_1_A79D8 */

/* fzgx:begin fn_1_A7A70 */
void fn_1_A7A70(void) {
    s32 index;
    uptr *entries;

    for (index = 0; index < 0x2c; index++) {
        entries = (uptr *)lbl_1_bss_6F638;
        if (entries[index] != 0) {
            fn_1_46B4(lbl_801A6410, (void *)entries[index], "driver.c", 0x168);
            entries = (uptr *)lbl_1_bss_6F638;
            entries[index] = 0;
        }
    }

    if (lbl_1_bss_6F638 != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_6F638, "driver.c", 0x169);
        lbl_1_bss_6F638 = 0;
    }
}
/* fzgx:end fn_1_A7A70 */

/* fzgx:begin fn_1_A7B30 */
typedef struct FnA7B30Vector {
    s32 x;
    s32 y;
    s32 z;
} FnA7B30Vector;

void fn_1_A7B30(s32 index, FnA7B30Vector *out) {
    FnA7B30Vector *table = (FnA7B30Vector *)lbl_1_data_35864; *out = table[index - 25];
}
/* fzgx:end fn_1_A7B30 */

/* fzgx:begin fn_1_A7B5C */
typedef signed char s8;




typedef unsigned char u8;




typedef float f32;




typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 unk_3;
u8 unk_4;
u8 unk_5;
u8 unk_6;
u8 unk_7;
u8 unk_8;
u8 unk_9;
u8 pad_A[0x2];
} fn_1_A7B5C_Obj_1_data_34348;


typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
u8 pad_C[0x204];
} fn_1_A7B5C_Obj_1_data_343C4;
typedef struct {
u8 pad_0[0x48];
f32 unk_48;
f32 unk_4C;
f32 unk_50;
f32 unk_54;
f32 unk_58;
u8 pad_5C[0xF74];
} fn_1_A7B5C_Obj_1_data_345D4;





#pragma opt_propagation off

static inline void A7B5C_init(A7B5C_Obj *obj, s8 kind, s8 type, f32 unused) {
f32 negative;
f32 positive;
f32 zero;
zero = unused;
obj->unk_e0 = zero;
obj->unk_dc = zero;
obj->unk_e4 = zero;
obj->unk_d8 = zero;
obj->unk_120 = zero;
obj->unk_124 = zero;
obj->unk_128 = zero;
obj->unk_e8 = type;
obj->unk_e9 = (kind >= 0x29);
if (obj->unk_e9 != 0) {
if (type == 0x21) {
negative = -0.1f;
obj->unk_120 = zero;
obj->unk_124 = zero;
obj->unk_128 = negative;
} else if (type == 0x2a) {
positive = 0.1f;
obj->unk_120 = positive;
obj->unk_124 = zero;
obj->unk_128 = positive;
} else if (type == 0x2b) {
negative = -0.1f;
positive = 0.1f;
obj->unk_120 = negative;
obj->unk_124 = zero;
obj->unk_128 = positive;
} else if (type == 0x15) {
positive = 0.1f;
obj->unk_120 = zero;
obj->unk_124 = zero;
obj->unk_128 = positive;
} else if (type == 0x29) {
negative = -0.1f;
obj->unk_120 = zero;
obj->unk_124 = zero;
obj->unk_128 = negative;
}
}
}
void fn_1_A7B5C(A7B5C_Obj *obj, A7B5C_Src *src, s8 kind, s8 type, fn_1_A7B5C_Vec3 *pos) {
A7B5C_Mtx *parts;
fn_1_A7B5C_Obj_1_data_345D4 *entry;
s32 off;
s32 i;
A7B5C_init(obj, kind, type, 0.0f);
if (pos != ((void *)0) ) {
obj->unk_114 = *pos;
} else {
obj->unk_114 = ((fn_1_A7B5C_Vec3 *)&(*((fn_1_A7B5C_Obj_1_data_343C4 *)&lbl_1_data_343C4)))[type];
}
if (src != ((void *)0) ) {
parts = obj->parts;
for (i = 0; i < 10; i++, parts++) {
lbl_8006DD14(&src->entries[(s8)(&(*((fn_1_A7B5C_Obj_1_data_34348 *)&lbl_1_data_34348)).unk_0)[i]].mtx, parts);
}
obj->unk_c0 = src->entries[9].mtx[0][3];
obj->unk_c4 = src->entries[9].mtx[1][3];
obj->unk_c8 = src->entries[9].mtx[2][3];
obj->unk_cc = src->entries[14].mtx[0][3];
obj->unk_d0 = src->entries[14].mtx[1][3];
obj->unk_d4 = src->entries[14].mtx[2][3];
obj->unk_10c = src->entries[8].length;
obj->unk_110 = src->entries[9].length;
} else {
A7B5C_Mtx *defaultParts;
s32 j;
defaultParts = obj->parts;
for (j = 0; j < 10; j++, defaultParts++) {
fn_1_A7F84((void *)((uptr)&(*((fn_1_A7B5C_Obj_1_data_345D4 *)&lbl_1_data_345D4)) + type * 0x5c), j);
lbl_8006DB74(defaultParts);
}
entry = (fn_1_A7B5C_Obj_1_data_345D4 *)((u8 *)&(*((fn_1_A7B5C_Obj_1_data_345D4 *)&lbl_1_data_345D4)) + type * 0x5c);
obj->unk_c0 = entry->unk_48;
obj->unk_c4 = entry->unk_4C;
obj->unk_c8 = entry->unk_50;
obj->unk_cc = -entry->unk_48;
obj->unk_d0 = entry->unk_4C;
obj->unk_d4 = entry->unk_50;
obj->unk_10c = entry->unk_54;
obj->unk_110 = entry->unk_58;
}
lbl_8006DBAC(&obj->parts[1]);
lbl_8006DB74(&obj->mtx[0]);
lbl_8006DD7C();
lbl_8006DAEC();
lbl_8006DFC4(&obj->parts[3]);
lbl_8006DB74(&obj->mtx[1]);
lbl_8006DB30();
lbl_8006DAEC();
lbl_8006DFC4(&obj->parts[5]);
lbl_8006DB74(&obj->mtx[2]);
lbl_8006DB30();
lbl_8006DAEC();
lbl_8006DFC4(&obj->parts[2]);
lbl_8006DB74(&obj->mtx[3]);
lbl_8006DB30();
}
/* fzgx:end fn_1_A7B5C */

/* fzgx:begin fn_1_A7E60 */
typedef struct {
    u8 pad0[0x24];
    void *field_24;
} EventData;

typedef struct {
    u8 pad0[0x8];
    EventData *field_8;
    void *field_c;
} EventObject;

struct fn_1_7F954_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_7FA04_lbl_801A6410 {
    u32 unk_0;
};

typedef struct {
    u8 pad0[0x40];
    void *value;
} ResourceHolder;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} RawVec3;


typedef struct {
    u8 _pad_000[0x7c];
    Vec3 field_07c;
    u8 _pad_088[0xc4];
    Vec3 field_14c;
} Fn184644Object;


typedef struct Fn195158Object Fn195158Object;


struct TargetObj {
    char pad[0x60];
    char field_0x60[0xc];
    f32 field_0x6c;
    char pad2[0xc];
    f32 field_0x7c;
};

struct ModelItem {
    u32 flags;
    char pad[0x1c];
};

struct Model {
    char pad[0x18];
    u16 count;
    char pad2[0x26];
    struct ModelItem items[1];
};

typedef struct {
    u32 entries[41];
} FnTable;




typedef struct Fn195158Data Fn195158Data;





typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Node;


typedef struct {
    u8 pad0[0x24];
    void *field_24;
    f32 field_28;
    f32 field_2c;
} OutData;

typedef struct {
    u8 pad0[0x1c];
    Node *field_1c;
    u8 pad20[0x128];
    u16 field_148;
    u8 pad14a[6];
    OutData *field_150;
    void *field_154;
} Owner;

typedef struct Fn1967A8Resource Fn1967A8Resource;


typedef struct Fn196968Object Fn196968Object;


typedef struct Fn1969E8Owner Fn1969E8Owner;


typedef struct Fn196BC0Object Fn196BC0Object;


typedef struct Fn196A68Object Fn196A68Object;






typedef struct Sig_fn_1_41418_Fn41418Data {
    u32 count;
    char *strings;
} Sig_fn_1_41418_Fn41418Data;






typedef struct Sig_fn_1_97174_Fn197174Owner Sig_fn_1_97174_Fn197174Owner;

struct Sig_fn_1_97174_Fn197174Owner {
    u8 unk_00[0x14];
    u8 *base;
};

typedef struct fn_1_95238_lbl_801A6D00 {
    u32 unk_0;
} fn_1_95238_lbl_801A6D00;





// Initialize the selected car data and build its localized display values.
void fn_1_A7E60(s8 arg0, s8 arg1, DriverModel *object, s32 arg3, void *arg4) {
    char buffer[0x80];
    s32 index;
    char *format_value;

    index = arg1;
    object->unk_fc = ((void **)lbl_1_data_26B60)[index];
    object->unk_100 = ((s32 *)lbl_1_data_26C14)[index];

    if (arg3 != -1) {
        fn_1_12A2B8( (1));
        fn_1_12A2C4( (1));
        fn_1_12A2D0(arg3);
    } else {
        fn_1_12A2B8( (0));
    }

    fn_1_12AB38("chara");
    format_value = ((char **)lbl_1_data_20D1C)[index];
    sprintf(buffer, driver_texture_format, format_value);
    object->unk_108 = fn_1_12AC00(buffer);
    sprintf(buffer, "%s_100.gma", format_value);
    object->unk_104 = (void *)fn_1_12ADA0(buffer, object->unk_108);
    fn_1_12AB38("..");
    fn_1_12A2B8( (0));
    fn_1_12A2C4( (0));
    fn_1_A7B5C((A7B5C_Obj *)object, 0, arg0, arg1, arg4);
}
/* fzgx:end fn_1_A7E60 */

/* fzgx:begin fn_1_A7F84 */
void fn_1_A7F84(void *arg0, u32 arg1) {
    switch (arg1) {
    case 0:
        lbl_8006D91C(0U);
        mathutil_mtxA_rotate_y(0U);
        mathutil_mtxA_rotate_x((*(s16 *)(arg0)));
        return;
    case 1:
        lbl_8006D91C(0x4000U);
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 2)));
        mathutil_mtxA_rotate_x(0x4000U);
        return;
    case 2:
        lbl_8006D998(0x4000U);
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 4)));
        mathutil_mtxA_rotate_x(0U);
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = lbl_1_rodata_4A28.unk_0;
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 28));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 32));
        return;
    case 3:
        lbl_8006D998((*(s16 *)((u8 *)(arg0) + 10)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 8)));
        mathutil_mtxA_rotate_x((*(s16 *)((u8 *)(arg0) + 6)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (*(f32 *)((u8 *)(arg0) + 36));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 40));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 44));
        return;
    case 4:
        lbl_8006D998((*(s16 *)((u8 *)(arg0) + 16)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 14)));
        mathutil_mtxA_rotate_x((*(s16 *)((u8 *)(arg0) + 12)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (*(f32 *)((u8 *)(arg0) + 48));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 52));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 56));
        return;
    case 5:
        lbl_8006D998((s16) (-0x4000 - ((*(s16 *)((u8 *)(arg0) + 10)) + 0x4000)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 8)));
        mathutil_mtxA_rotate_x((s16) (-0x4000 - ((*(s16 *)((u8 *)(arg0) + 6)) + 0x4000)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (f32) -(*(f32 *)((u8 *)(arg0) + 36));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 40));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 44));
        return;
    case 6:
        lbl_8006D998((s16) (0x4000 - ((*(s16 *)((u8 *)(arg0) + 16)) - 0x4000)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 14)));
        mathutil_mtxA_rotate_x((s16) (0x4000 - ((*(s16 *)((u8 *)(arg0) + 12)) - 0x4000)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (f32) -(*(f32 *)((u8 *)(arg0) + 48));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 52));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 56));
        return;
    case 7:
        lbl_8006D91C(-0x4000U);
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 18)));
        mathutil_mtxA_rotate_x(-0x4000U);
        return;
    case 8:
        lbl_8006D998((s16) (0x4000 - ((*(s16 *)((u8 *)(arg0) + 24)) - 0x4000)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 22)));
        mathutil_mtxA_rotate_x((s16) (0x4000 - ((*(s16 *)((u8 *)(arg0) + 20)) - 0x4000)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (f32) -(*(f32 *)((u8 *)(arg0) + 60));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 64));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 68));
        return;
    case 9:
        lbl_8006D998((*(s16 *)((u8 *)(arg0) + 24)));
        mathutil_mtxA_rotate_y((*(s16 *)((u8 *)(arg0) + 22)));
        mathutil_mtxA_rotate_x((*(s16 *)((u8 *)(arg0) + 20)));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 12)) = (*(f32 *)((u8 *)(arg0) + 60));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 28)) = (*(f32 *)((u8 *)(arg0) + 64));
        (*(f32 *)(((*((struct fn_1_A7F84_lbl_801A6D00 *)&lbl_801A6D00)).unk_0) + 44)) = (*(f32 *)((u8 *)(arg0) + 68));
        /* fallthrough */
    default:
        return;
    }
}

/* retail data of this TU that follows the fn_1_A7F84 switch table */
f32 lbl_1_data_343C4[132] = {
    0.0f, 0.620000005f, 1.08500004f, 0.0f, 0.359999985f, -0.471500009f, 0.0f, 0.550000012f, 0.115000002f, 0.0f, 0.505000055f, 0.400000006f,
    0.0f, 0.525000036f, -1.01000011f, 0.0f, 0.630000055f, -1.28999996f, 0.0f, 0.430000037f, -0.665000021f, 0.0f, 0.435000002f, -0.610000014f,
    0.0f, 0.824999988f, -0.310000002f, 0.0f, 0.640000045f, 0.200000003f, 0.0f, 0.620000005f, -1.01999998f, 0.0f, 0.390000015f, -0.960000038f,
    0.0f, 0.730000019f, 0.462500006f, 0.0f, 0.484999985f, -0.300000012f, 0.0f, 0.630000055f, 0.0899999961f, 0.0f, 0.450000018f, 0.497500002f,
    0.0f, 0.584999979f, -0.207500011f, 0.0f, 0.61500001f, -0.174999997f, 0.0f, 1.0f, -0.660000026f, 0.0f, 0.930000007f, 1.03999996f,
    0.0f, 0.920000017f, 1.06000006f, 0.715000033f, 0.415000021f, 0.925000012f, 0.0f, 0.519999981f, 0.290000021f, 0.0f, 0.440000027f, -1.11500001f,
    0.0f, 0.375f, -0.270000011f, 0.0f, 0.75999999f, -0.0300000012f, 0.0f, 0.390000015f, -0.0200000014f, 0.0f, 0.730000019f, 0.0350000001f,
    0.0f, 0.850000024f, -0.0700000003f, 0.0f, 1.45500004f, 0.810000062f, 0.0f, 0.800000012f, -0.0649999976f, 0.0f, 0.650000036f, -0.189999998f,
    0.0f, 1.47500002f, 0.594999969f, 0.0f, 0.850000024f, -1.72000015f, 0.0f, 2.0f, 0.0f, 0.0f, 0.564999998f, -0.100000001f,
    0.0f, 0.650000036f, -0.725000024f, 0.0f, 0.699999988f, -0.920000017f, -0.290000021f, 0.699999988f, -0.290000021f, 0.0f, 2.0f, 0.0f,
    0.0f, 0.685000002f, -0.430000037f, -0.715000033f, 0.344999999f, 0.805000007f, 0.419999987f, 0.850000024f, -1.16999996f, -0.419999987f, 0.850000024f, -1.16999996f
};
struct DriverPoseTable lbl_1_data_345D4 = {{
    {{5461, -1075, 15645, -13470, 11405, -16668, 12909, 12235, 10276, 5461, 30492, 15819, 31839}, 0, {0.169620007f, 0.0167369992f, -0.167717993f, 0.0894490033f, -0.00279500009f, -0.169177994f, 0.0359259993f, -0.106301002f, -0.0657669976f, -0.111901f, -0.0617149994f, -0.129999995f, 0.0949999988f, -0.275000006f, 0.116534002f, 0.182986006f}},
    {{8192, -3896, 16027, -14526, 13427, -18654, 14973, 12457, 11016, 8192, 16456, 12371, 15714}, 0, {0.194105998f, 0.0676510036f, -0.0858609974f, 0.141558006f, 0.0672879964f, -0.0942799971f, 0.103479996f, -0.0665659979f, -0.0405000001f, -0.0659509972f, -0.0624210015f, -0.0724999979f, 0.142000005f, -0.178499997f, 0.139419004f, 0.120364003f}},
    {{3671, -2221, 15241, -15262, 10773, -16052, 12996, 14576, 12411, 3671, 19167, 15001, 19058}, 0, {0.219084993f, 0.0403360017f, -0.102678999f, 0.165886f, 0.0277309995f, -0.100231998f, 0.0890699998f, -0.101084001f, -0.0450000018f, -0.0923840031f, -0.031268999f, -0.0912249982f, 0.111561f, -0.239479005f, 0.150000006f, 0.140499994f}},
    {{6371, -2750, 15827, -13500, 14032, -18273, 13188, 14258, 8547, 6371, 20656, 13990, 22958}, 0, {0.206467003f, 0.0503359996f, -0.116365001f, 0.158429995f, 0.0436530001f, -0.120908998f, 0.133617997f, -0.0662890002f, -0.0432920009f, -0.064662002f, -0.0422200002f, -0.100000001f, 0.156000003f, -0.214499995f, 0.112799004f, 0.151342005f}},
    {{1820, 7354, 14002, -13730, 1486, -18495, 8161, 12639, 6008, 1820, 23371, 13641, 27127}, 0, {0.253385991f, -0.177284002f, -0.155598f, 0.192365006f, -0.176054999f, -0.190124005f, 0.0241299998f, -0.200693995f, -0.0700000003f, -0.0984819978f, -0.0173610002f, -0.142242f, 0.0552279986f, -0.352833986f, 0.173500001f, 0.162499994f}},
    {{2494, 5510, 12940, -14323, 9414, -16232, 8438, 14537, 7047, 2498, 22657, 15458, 22477}, 0, {0.180939004f, -0.122167997f, -0.137500003f, 0.137654006f, -0.0716419965f, -0.136012003f, 0.0354279988f, -0.20115f, -0.0649999976f, -0.103246003f, -0.0303569995f, -0.114703f, 0.0525059998f, -0.353726f, 0.165000007f, 0.155000001f}},
    {{6371, -2207, 15973, -12684, 10671, -18626, 4896, 14253, -451, 6371, 27066, 15782, 26882}, 0, {0.220495f, 0.0435150005f, -0.116148002f, 0.155943006f, 0.023976f, -0.129474998f, 0.0948880017f, -0.0784649998f, -0.0549999997f, -0.0608250014f, -0.0395339988f, -0.101101004f, 0.0936610028f, -0.215556994f, 0.119998001f, 0.140001997f}},
    {{8344, -6111, 12799, -22346, 15049, -27731, 18257, 12244, 12690, 8344, 21154, 12948, 25540}, 0, {0.190501004f, 0.115964003f, -0.136105999f, 0.115055002f, 0.0853440017f, -0.158304006f, 0.103417002f, -0.109399997f, -0.0590000004f, -0.0752430037f, -0.0767790005f, -0.125f, 0.193499997f, -0.338499993f, 0.196349993f, 0.248417005f}},
    {{1820, 681, 16249, -10185, 12250, -19847, 12604, 9545, 4061, 1820, -25893, 12156, -23798}, 0, {0.314157993f, -0.00468900008f, -0.213204995f, 0.217005f, 0.000662999984f, -0.238582999f, 0.143399999f, -0.185394004f, -0.119409002f, -0.0926470011f, -0.0137940003f, -0.125f, 0.189999998f, -0.344999999f, 0.201690003f, 0.201361999f}},
    {{7281, -3264, 15976, -14563, 12912, -19587, 9492, 15418, 4588, 7281, -19335, 15659, -19401}, 0, {0.191384003f, 0.0536199994f, -0.0964149982f, 0.129308999f, 0.0533969998f, -0.110436998f, 0.0850870013f, -0.0807989985f, -0.0401300006f, -0.0571490005f, -0.0446829982f, -0.100000001f, 0.0900000036f, -0.204999998f, 0.141987994f, 0.124736004f}},
    {{6917, -2798, 16239, -14075, 7124, -19455, 8163, 13854, 3775, 6917, 30330, 14708, 32200}, 0, {0.217846006f, 0.0526590012f, -0.115999997f, 0.148953006f, 0.0523490012f, -0.147872001f, 0.0438480005f, -0.0370219983f, -0.0549999997f, -0.0586730018f, -0.0426619984f, -0.100000001f, 0.0619710013f, -0.243893996f, 0.141598001f, 0.213110998f}},
    {{6371, -2366, 14843, -14868, 9130, -17551, 12678, 13568, 10468, 6371, 21380, 15063, 21161}, 0, {0.219606996f, 0.0412929989f, -0.0799999982f, 0.150994003f, 0.0461339988f, -0.0891010016f, 0.0700130016f, -0.0515160002f, -0.038536001f, -0.053727001f, -0.0345639996f, -0.0700000003f, 0.100000001f, -0.180000007f, 0.127186f, 0.133313f}},
    {{3276, -801, 12432, -14697, 9026, -17911, 5907, 15090, 3127, 3276, 26380, 15636, 27307}, 0, {0.2509f, 0.00882400014f, -0.109517001f, 0.188741997f, 0.011132f, -0.121103004f, 0.110188f, -0.0821060017f, -0.0472000018f, -0.0949729979f, -0.0232209992f, -0.0987069979f, 0.117109999f, -0.270125985f, 0.122466996f, 0.189475998f}},
    {{8192, -3213, 16071, -17695, 11475, -23584, 17652, 11301, 11475, 8192, 24369, 14500, 24668}, 0, {0.19461f, 0.0547229983f, -0.0975020006f, 0.117237002f, 0.0579460002f, -0.133943006f, 0.0731069967f, -0.0545510016f, -0.0390000008f, -0.0530340001f, -0.0494979993f, -0.104999997f, 0.129999995f, -0.174999997f, 0.126218006f, 0.136317f}},
    {{2730, -3550, 16257, -13395, 9802, -20820, 11368, 12538, 4787, 2730, -32298, 14652, -30740}, 0, {0.253114998f, 0.0804900005f, -0.123749003f, 0.190136999f, 0.0263289995f, -0.171564996f, 0.0845810026f, -0.132260993f, -0.0794349983f, -0.0957570001f, -0.0230630003f, -0.109999999f, 0.115000002f, -0.310000002f, 0.196415007f, 0.190543994f}},
    {{3640, -2549, 16202, -15180, 8834, -18691, 13059, 13821, 9942, 3640, -22253, 15522, -22441}, 0, {0.234108001f, 0.0696720034f, -0.102902003f, 0.151598006f, 0.0491340011f, -0.120504998f, 0.0733309984f, -0.0416189991f, -0.049927f, -0.0689850003f, -0.022442f, -0.100000001f, 0.102199003f, -0.182804003f, 0.121126004f, 0.145558f}},
    {{0, 8905, 13973, -11209, -370, -23397, 4822, 10538, -1266, 0, -23633, 15354, -23909}, 0, {0.193876997f, -0.200198993f, -0.115999997f, 0.141804993f, -0.145919994f, -0.221020997f, 0.00987899955f, -0.139942005f, -0.048827f, -0.0839660019f, 0.00249999994f, -0.140000001f, 0.0f, -0.270000011f, 0.168730006f, 0.153549001f}},
    {{2711, -1681, 16288, -14356, 9656, -15749, -4958, 15018, -5987, 2711, -27486, 14419, -26200}, 0, {0.212538004f, 0.0302579999f, -0.114895999f, 0.150797993f, 0.00486999983f, -0.110307999f, 0.0755470023f, -0.0953340009f, -0.0498900004f, -0.0707079992f, -0.0162140001f, -0.0960249975f, 0.0663110018f, -0.224427998f, 0.125397995f, 0.130208999f}},
    {{5825, -2072, 14107, -12677, 8584, -19506, 8849, 12566, 3308, 5825, 24896, 14523, 26545}, 0, {0.220474005f, 0.0448830016f, -0.115277998f, 0.154241994f, 0.0320530012f, -0.142195001f, 0.0670109987f, -0.0663700029f, -0.0526259989f, -0.0628099963f, -0.0362970009f, -0.0900000036f, 0.0841410011f, -0.209691003f, 0.134241998f, 0.153487995f}},
    {{7281, -2018, 14368, -13875, 14014, -14679, 10351, 15358, 9632, 7281, 19351, 13557, 21966}, 0, {0.246316999f, 0.0482610017f, -0.115845002f, 0.181674004f, 0.0509250015f, -0.109529004f, 0.143393993f, -0.116857998f, -0.0483639985f, -0.0866430029f, -0.0694269985f, -0.100000001f, 0.156000003f, -0.27700001f, 0.172209993f, 0.160919994f}},
    {{8192, -2258, 16189, -14852, 14569, -16690, 15510, 13176, 13735, 8192, 16355, 13624, 15568}, 0, {0.216167003f, 0.0425049998f, -0.0821280032f, 0.148185f, 0.0438480005f, -0.0828830004f, 0.122496001f, -0.102371f, -0.0432370007f, -0.0638109967f, -0.0602760017f, -0.0724999979f, 0.162499994f, -0.232500002f, 0.148460001f, 0.136535004f}},
    {{1820, -1297, 14630, -16446, 8173, -20218, 16545, 13481, 12749, 1820, 16819, 15372, 16792}, 0, {0.262077987f, 0.026176f, -0.0742029995f, 0.183272004f, 0.0238860007f, -0.107671f, 0.0963630006f, -0.0689010024f, -0.0483109988f, -0.111562997f, -0.0171329994f, -0.0900000036f, 0.144999996f, -0.25f, 0.131463006f, 0.188346997f}},
    {{3640, -2660, 16167, -12690, 9726, -16573, 7575, 13463, 4581, 3643, -28723, 15635, -29007}, 0, {0.232076004f, 0.0544990003f, -0.108471997f, 0.165081993f, 0.0348119996f, -0.109796003f, 0.0921360031f, -0.0635259971f, -0.0473200008f, -0.0689790025f, -0.0224610008f, -0.0784879997f, 0.106844999f, -0.183810994f, 0.122447997f, 0.125159994f}},
    {{3640, -2509, 16023, -12669, 8533, -19676, 5147, 13525, -744, 3640, 18589, 13411, 18280}, 0, {0.289835006f, 0.0640989989f, -0.131641999f, 0.203911006f, 0.0701500028f, -0.166018993f, 0.0986479968f, -0.0480690002f, -0.0521109998f, -0.0963319987f, -0.0323919989f, -0.115000002f, 0.0949999988f, -0.230000004f, 0.161982f, 0.188984007f}},
    {{8192, -4192, 16329, -15021, 10883, -21131, 13719, 13646, 7880, 8192, 32031, 15622, 32623}, 0, {0.209066004f, 0.0783609971f, -0.114895999f, 0.154345006f, 0.0438980013f, -0.141442999f, 0.100093998f, -0.0597929992f, -0.0549999997f, -0.0530340001f, -0.0494979993f, -0.115000002f, 0.125f, -0.194999993f, 0.119998001f, 0.140001997f}},
    {{7281, -3176, 15633, -12813, 14955, -11790, 14761, 13251, 15887, 7281, 19029, 13688, 20924}, 0, {0.217641994f, 0.0623660013f, -0.100911997f, 0.140896007f, 0.0651749969f, -0.0920680016f, 0.122129001f, -0.0853239968f, -0.0415420011f, -0.066990003f, -0.0558639988f, -0.0900000036f, 0.1655f, -0.225500003f, 0.151922002f, 0.146745995f}},
    {{2730, -2331, 15946, -10929, 8141, -19607, 8012, 11002, 1496, 2730, 25223, 15015, 24971}, 0, {0.357802987f, 0.0766950026f, -0.206695005f, 0.273739994f, 0.0734940022f, -0.251082987f, 0.134676993f, -0.0710669979f, -0.114738002f, -0.0706780031f, -0.0163449999f, -0.144999996f, 0.150000006f, -0.25999999f, 0.205442995f, 0.217218995f}},
    {{5461, -2281, 15308, -14169, 9376, -21319, 12332, 12696, 5882, 5461, 21995, 14773, 24270}, 0, {0.251823008f, 0.0478609987f, -0.115999997f, 0.176341996f, 0.0504550003f, -0.159127995f, 0.0920939967f, -0.068543002f, -0.0549999997f, -0.064038001f, -0.0340830013f, -0.115000002f, 0.119999997f, -0.209999993f, 0.152046993f, 0.150784999f}},
    {{3640, -1579, 16365, -11354, 7507, -21288, 8074, 11071, 411, 3640, 23600, 11676, 24484}, 0, {0.322304994f, 0.0597949997f, -0.154388994f, 0.249356002f, 0.0275679994f, -0.211498007f, 0.136985004f, -0.082930997f, -0.063000001f, -0.0892710015f, -0.0324900001f, -0.135000005f, 0.140000001f, -0.219999999f, 0.167627007f, 0.156999007f}},
    {{8192, -4004, 14088, -15870, 8559, -23414, 15832, 9211, 8551, 8192, 17851, 8573, 20859}, 0, {0.287378997f, 0.121100999f, -0.138653994f, 0.204652995f, 0.068986997f, -0.210860997f, 0.114263996f, -0.0551420003f, -0.056499999f, -0.0707070008f, -0.0707139969f, -0.126169994f, 0.204999998f, -0.206239998f, 0.169682994f, 0.195539996f}},
    {{5461, -1179, 15858, -13574, 11257, -16021, 4600, 14930, 2512, 5461, -23319, 13977, -22477}, 0, {0.239263996f, 0.0330430008f, -0.138513997f, 0.151957005f, 0.0278270002f, -0.135721996f, 0.0717730001f, -0.122048996f, -0.056499999f, -0.0866009966f, -0.0500020012f, -0.11434f, 0.0770249963f, -0.279013008f, 0.170000002f, 0.158500001f}},
    {{8192, -1951, 15812, -9920, 10118, -19397, 6795, 11945, -1292, 8192, 24792, 13494, 25580}, 0, {0.442488015f, 0.0642990023f, -0.215761006f, 0.343731999f, 0.0818580016f, -0.253843993f, 0.215581f, -0.113245003f, -0.113389999f, -0.0897919983f, -0.0862559974f, -0.160844997f, 0.204004005f, -0.319992989f, 0.236512005f, 0.226997003f}},
    {{4551, -521, 16341, -12784, 10878, -19319, 311, 14596, -5761, 4551, 22794, 13952, 23532}, 0, {0.204527006f, 0.0208560005f, -0.0844750032f, 0.155235007f, 0.00263300003f, -0.104236998f, 0.0868569985f, -0.119432002f, -0.0501599982f, -0.0667650029f, -0.0283739995f, -0.0850000009f, 0.075000003f, -0.25f, 0.141301006f, 0.132508993f}},
    {{5461, -3356, 15768, -18001, 8012, -27239, 19536, 12396, 9594, 5461, 16223, 14480, 16238}, 0, {0.152613997f, 0.0457900017f, -0.0677210018f, 0.0989670008f, 0.0295780003f, -0.100359999f, 0.0798380002f, -0.006972f, -0.0453100018f, -0.0202990007f, -0.0117189996f, -0.0850000009f, 0.100000001f, -0.0700000003f, 0.052604001f, 0.0679330006f}},
    {{7281, -2020, 14368, -17614, 12660, -17552, 18965, 14623, 18915, 7281, -17886, 16378, -17887}, 0, {0.201469004f, 0.0500999987f, -0.0913809985f, 0.118052997f, 0.0353679992f, -0.0964919999f, 0.0726210028f, -0.0872030035f, -0.0389400013f, -0.0825340003f, -0.0692489967f, -0.104999997f, 0.107000001f, -0.294999987f, 0.130820006f, 0.210793003f}},
    {{7281, -2344, 16024, -14214, 11377, -20086, 10361, 14552, 4802, 7281, 21815, 12562, 24157}, 0, {0.197175995f, 0.0422619991f, -0.0796009973f, 0.138424993f, 0.0247060005f, -0.0941160023f, 0.0992589965f, -0.0555119999f, -0.0341049992f, -0.0485609993f, -0.0407450013f, -0.0775000006f, 0.107500002f, -0.159999996f, 0.0904410034f, 0.106121004f}},
    {{8192, -2246, 16170, -16943, 14614, -18720, 16774, 13831, 14978, 8192, 16402, 13636, 15645}, 0, {0.174623996f, 0.0315690003f, -0.0685900003f, 0.111639f, 0.0356810018f, -0.073872f, 0.0884519964f, -0.103137001f, -0.0405000001f, -0.0659539998f, -0.0624179989f, -0.0700000003f, 0.116999999f, -0.218500003f, 0.140839994f, 0.118905999f}},
    {{1820, -2441, 16368, -14794, 9124, -18269, 9484, 14725, 6439, 1820, -27335, 15919, -27501}, 0, {0.167319f, 0.029259f, -0.0766649991f, 0.122718997f, 0.0384070016f, -0.0903899968f, 0.0476250015f, -0.0529600009f, -0.0363150015f, -0.0610839985f, -0.0082299998f, -0.0739549994f, 0.0592910014f, -0.178574994f, 0.119061001f, 0.127221003f}},
    {{910, -6428, 15099, -22007, 12958, -27669, 21023, 12262, 14795, 910, 30063, 14499, 30174}, 0, {0.162571996f, 0.0756089985f, -0.0640560016f, 0.059576001f, 0.0495489985f, -0.0990630016f, 0.0409570001f, -0.0667919964f, -0.0280850008f, -0.0591530018f, -0.00517399982f, -0.0900000036f, 0.100000001f, -0.209999993f, 0.122910999f, 0.155166999f}},
    {{910, 0, 15987, -20222, 11248, -31024, 24791, 13902, 13418, 910, -18385, 14812, -18647}, 0, {0.30895099f, -0.00361600006f, -0.0716750026f, 0.182082996f, 8.80000007e-05f, -0.121220998f, 0.173718005f, -0.093569003f, -0.111383997f, -0.0248269998f, -0.00222899998f, -0.115000002f, 0.194999993f, -0.185000002f, 0.106284998f, 0.0940809995f}},
    {{2912, -2254, 16372, -14387, 11186, -16873, 10250, 14666, 8067, 2912, 16384, 15150, 16384}, 0, {0.226503f, 0.0362510011f, -0.116148002f, 0.163525f, 0.0263689999f, -0.119312003f, 0.0961460024f, -0.0975850001f, -0.0549999997f, -0.0738670006f, -0.0185749996f, -0.100000001f, 0.115000002f, -0.25999999f, 0.141118005f, 0.164643005f}},
    {{2730, -631, 12767, 26894, 13525, 22320, 19803, 8138, 14440, 2730, -25985, 12741, -27213}, 0, {0.192351997f, 0.0231320001f, -0.0850299969f, 0.116706997f, 0.00974700041f, -0.0971380025f, 0.135636002f, -0.0701780021f, -0.0604289994f, -0.0469149984f, -0.00998600014f, -0.0850000009f, 0.200000003f, -0.135000005f, 0.0830240026f, 0.0921510011f}},
    {{5461, -3356, 15768, -18001, 8012, -27239, 19536, 12396, 9594, 5461, 16223, 14480, 16238}, 0, {0.152613997f, 0.0457900017f, -0.0677210018f, 0.0989670008f, 0.0295780003f, -0.100359999f, 0.0798380002f, -0.006972f, -0.0453100018f, -0.0202990007f, -0.0117189996f, -0.0850000009f, 0.100000001f, -0.0700000003f, 0.052604001f, 0.0679330006f}},
    {{5461, -3356, 15768, -18001, 8012, -27239, 19536, 12396, 9594, 5461, 16223, 14480, 16238}, 0, {0.152613997f, 0.0457900017f, -0.0677210018f, 0.0989670008f, 0.0295780003f, -0.100359999f, 0.0798380002f, -0.006972f, -0.0453100018f, -0.0202990007f, -0.0117189996f, -0.0850000009f, 0.100000001f, -0.0700000003f, 0.052604001f, 0.0679330006f}}
}};
u8 lbl_1_data_355A4[0xB0] = {
    0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x66U, 0x66U, 0x66U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x66U, 0x66U, 0x66U, 0x3FU, 0x4CU, 0xCCU, 0xCDU, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x26U, 0x66U, 0x66U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U
};
f32 lbl_1_data_35654[0x84] = {
    0.0f, 0.0399999991f, 0.00999999978f, 0.0f, 0.0f, -0.0399999991f, 0.0f, 0.0f, 0.0199999996f, 0.0f, 0.0f, -0.0199999996f,
    0.0f, 0.00999999978f, 0.119999997f, 0.0f, 0.00999999978f, 0.119999997f, 0.0f, 0.0299999993f, 0.00999999978f, 0.0f, 0.0199999996f, 0.0f,
    0.0f, -0.0299999993f, -0.00999999978f, 0.0f, 0.0399999991f, -0.00999999978f, 0.0f, 0.0399999991f, 0.0f, 0.0f, -0.00999999978f, -0.00999999978f,
    0.0f, -0.00999999978f, 0.0399999991f, 0.0f, -0.0199999996f, -0.0199999996f, 0.0f, 0.0f, 0.0199999996f, 0.0f, 0.00999999978f, -0.00999999978f,
    0.0f, 0.0599999987f, 0.0900000036f, 0.0f, 0.0299999993f, 0.0199999996f, 0.0f, 0.00999999978f, 0.0f, 0.0f, -0.0500000007f, 0.0f,
    0.0f, 0.0f, 0.0199999996f, 0.0f, 0.0f, -0.0599999987f, 0.0f, 0.0299999993f, 0.0f, 0.0f, -0.0199999996f, 0.0f,
    0.0f, -0.0299999993f, -0.0299999993f, 0.0f, 0.00999999978f, 0.0f, 0.0f, 0.00999999978f, 0.0f, 0.0f, 0.00999999978f, 0.0f,
    0.0f, -0.0299999993f, 0.0f, 0.0f, -0.0500000007f, -0.0299999993f, 0.0f, 0.0f, 0.0f, 0.0f, -0.0399999991f, 0.0f,
    0.0f, 0.0500000007f, 0.0399999991f, 0.0f, 0.0299999993f, -0.100000001f, 0.0f, 0.0199999996f, 0.0599999987f, 0.0f, 0.0199999996f, 0.0f,
    0.0f, 0.00999999978f, 0.0f, 0.0f, 0.0799999982f, 0.0f, 0.0f, 0.0299999993f, -0.0299999993f, 0.0f, -0.0399999991f, -0.0199999996f,
    0.0f, 0.00999999978f, 0.00999999978f, 0.0f, 0.0f, -0.0599999987f, 0.0f, 0.0299999993f, -0.100000001f, 0.0f, 0.0299999993f, -0.100000001f
};
f32 lbl_1_data_35864[0x4B] = {
    0.0f, 0.140000001f, 0.0900000036f, 0.0f, -0.0199999996f, 0.189999998f, 0.0f, 0.360000014f, -1.25999999f, 0.0f, 0.300000012f, 0.100000001f,
    0.0f, 0.49000001f, 0.109999999f, 0.0f, 0.0500000007f, 0.0199999996f, 0.0f, 0.25999999f, 0.0599999987f, 0.0f, 0.360000014f, 0.200000003f,
    0.0f, 0.219999999f, 0.0700000003f, 0.0f, 0.280000001f, 0.119999997f, 0.0f, 0.159999996f, 0.100000001f, 0.0f, 0.0399999991f, 0.140000001f,
    0.0f, 0.200000003f, 0.100000001f, 0.0f, 0.140000001f, 0.0f, 0.0f, 0.25999999f, 0.0299999993f, 0.0f, 0.140000001f, 0.100000001f,
    0.0f, 0.0599999987f, 0.140000001f, 0.0f, 0.300000012f, 0.219999999f, 0.0f, 0.300000012f, -0.349999994f, 0.0f, 0.400000006f, 0.119999997f,
    0.0f, 0.239999995f, 0.0799999982f, 0.0f, 0.239999995f, 0.0799999982f, 0.0f, 0.239999995f, 0.0799999982f, 0.0f, 0.119999997f, 0.109999999f,
    0.0f, 0.159999996f, -0.00999999978f
};
/* fzgx:end fn_1_A7F84 */

/* fzgx:begin fn_1_A8270 */
static inline s8 tab_index(s8 c) {
	const s8 *p = (const s8 *)&lbl_1_data_34348;
	s32 k;
	for (k = 0; k < 10; k++) {
		if (c == *p) {
			return k;
		}
		p++;
	}
	return 0;
}

#pragma opt_loop_invariants off
void fn_1_A8270(DriverModel *self, s32 arg1) {
	s32 i;
	uptr *out;
	void *unk_104;
	struct fn_1_A8270_Entry *ent;
	struct fn_1_A8270_Rec *rec;
	s32 ok;
    s32 lab_t0;

	unk_104 = self->unk_104;
	out = (uptr *)fn_80077A18();
	lbl_8006DAEC();
	for (i = 0; i < self->unk_100; i++) {
		ent = &((struct fn_1_A8270_Entry *)self->unk_fc)[i];
		rec = (struct fn_1_A8270_Rec *)fn_80071268( (void *)(unk_104), (void *)(ent->unk_4));
		if (rec != 0) {
			lbl_8006D9D8(&self->unk_f0);
			mathutil_mtxA_rotate_z(self->unk_ee);
			lab_t0 = self->unk_ea;
			mathutil_mtxA_rotate_y(lab_t0);
			mathutil_mtxA_rotate_x(self->unk_ec);
			if (self->unk_e9 != 0) {
				lbl_8006E0A4(&lbl_1_data_35654[self->unk_e8 * 3]);
			}
			if (self->unk_e9 != 0) {
				lbl_8006E14C(FZGX_BE_F32_LOAD(&((const f32 *)lbl_1_data_355A4)[self->unk_e8]));
			}
			ok = 1;
			if ((FZGX_BE32_LOAD(&rec->unk_4) & 0xC) != 0 && ent->unk_8 != 0) {
				s32 j;
				for (j = 0; j < rec->count; j++) {
					const s8 *str = (const s8 *)ent->unk_8;
					u8 c = str[j];
					s8 idx = tab_index(c);
					out[j] = (uptr)&self->parts[idx];
				}
			} else if ((FZGX_BE32_LOAD(&rec->unk_4) & 0xC) != 0) {
				fn_80077A20(rec, 0);
			} else {
				ok = 0;
			}
			if (ok != 0) {
				if (arg1 != 0) {
					lbl_8006E14C((lbl_1_rodata_4A34)[0]);
					fn_1_55FC4((lbl_1_rodata_4A34)[0]);
				}
				fn_80072558();
				fn_1_556B8( (struct fn_1_A8270_Rec *)(rec));
			}
		}
	}
	lbl_8006DB30();
}
#pragma opt_loop_invariants reset
/* fzgx:end fn_1_A8270 */

/* fzgx:begin fn_1_A8528 */



// Initializes the driver's state from the active configuration and shared systems.
void fn_1_A8528(void *arg0, void *arg1) {
    s16 orientation[3];
    void *driver_data;

    if (arg1 != 0) {
        driver_data = (u8 *)arg1 + 0x14c;
    } else {
        driver_data = lbl_801A6D00;
    }

    lbl_8006DAEC();
    lbl_8006DBAC(driver_data);
    lbl_8006E0A4(&((DriverModel *)arg0)->unk_114);
    lbl_8006E0A4(&((DriverModel *)arg0)->unk_120);
    fn_8006F6A8(orientation);

    ((DriverModel *)arg0)->unk_f0 = lbl_801A6D00->unk_0c;
    ((DriverModel *)arg0)->unk_f4 = lbl_801A6D00->unk_1c;
    ((DriverModel *)arg0)->unk_f8 = lbl_801A6D00->unk_2c;
    ((DriverModel *)arg0)->unk_ec = orientation[0];
    ((DriverModel *)arg0)->unk_ea = orientation[1];
    ((DriverModel *)arg0)->unk_ee = orientation[2];

    fn_1_A861C( (DriverModel *)(arg0), (FnA861CVehicle *)(arg1));
    fn_1_A8834( (DriverModel *)(arg0), (FnA8834Vehicle *)(arg1));
    fn_1_A89B0( (fn_1_A89B0_Obj *)(arg0), (fn_1_A89B0_Arg1 *)(arg1), 1);
    fn_1_A89B0( (fn_1_A89B0_Obj *)(arg0), (fn_1_A89B0_Arg1 *)(arg1), 0);
    lbl_8006DB30();
}
/* fzgx:end fn_1_A8528 */

/* fzgx:begin fn_1_A861C */
/* begin game/main_rel/driver_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_DRIVER_TYPES_H
#define GAME_MAIN_REL_DRIVER_TYPES_H

// Types (and the externs that name them) of driver.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).









/* begin game/main_rel/shared_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H

// Types that two or more main_rel TU type headers defined identically; one definition here so
// the TU headers can be included together. Hand-owned (librarian).







#endif  // GAME_MAIN_REL_SHARED_TYPES_H

/* end game/main_rel/shared_types.h */






#endif  // GAME_MAIN_REL_DRIVER_TYPES_H

/* end game/main_rel/driver_types.h */

extern void (*lbl_1_bss_7168C)(void);
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);

/* The TU's shared literal pool (lbl_1_rodata_4A28 .. +0x40) in retail order, so the
 * function's own literals dedupe onto retail's displacements. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime_a861c(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.0f;
    s = -0.1f;
    s = 0.1f;
    s = 5.0f;
    s = 0.5f;
    s = 50.0f;
    s = 10.0f;
    s = 57.2957763671875f;
    s = -10.0f;
    s = 0.2f;
    s = -30.0f;
    s = 1.8518518209457397f;
    s = -1.8518518209457397f;
    s = 4.166666507720947f;
    s = 25.0f;
    s = 30.0f;
    s = 182.04444885253906f;
}
#pragma section code_type ".text"

void fn_1_A861C(DriverModel *cam, FnA861CVehicle *veh)
{
    lbl_8006DBAC( (DriverModel *)(cam));
    if (veh == NULL) {
        cam->unk_e4 = 0.0f;
        cam->unk_dc = 0.0f;
        cam->unk_e0 = 0.0f;
    } else {
        f32 rad = -veh->unk_a4 / veh->unk_b0;
        f32 turn = 0.5f * (veh->unk_b8 / veh->unk_8);
        f32 yaw = (f32)(50.0f * turn) + (f32)(10.0f * (57.2957763671875f * rad));
        f32 roll = -10.0f * (turn + 57.2957763671875f * rad);
        f32 lift;
        f32 limit;
        s32 locked;

        lift = veh->unk_c0 / veh->unk_8;

        cam->unk_e4 += (f32)(0.2f * ((f32)(-30.0f * ((lift < -1.8518518209457397f ? -(1.8518518209457397f + lift) : 0.0f) / 4.166666507720947f)) - cam->unk_e4));

        locked = 0;
        if (cam->unk_e9 != 0) {
            u8 state = cam->unk_e8;
            if (state == 0x21 || state == 0x2a || state == 0x2b) {
                locked = 1;
            }
        }
        limit = locked ? 0.0f : 25.0f;
        if (yaw > limit) {
            yaw = limit;
        } else if (yaw < -limit) {
            yaw = -limit;
        }
        cam->unk_dc += (f32)(0.2f * (yaw - cam->unk_dc));

        if (roll > 30.0f) {
            roll = 30.0f;
        } else if (roll < -30.0f) {
            roll = -30.0f;
        }
        cam->unk_e0 += (f32)(0.2f * (roll - cam->unk_e0));
    }
    mathutil_mtxA_rotate_z((182.04444885253906f * cam->unk_e4));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * cam->unk_dc));
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * cam->unk_e0));
    lbl_8006DB74(&cam->parts[1]);
}
/* fzgx:end fn_1_A861C */

/* fzgx:begin fn_1_A8834 */
/* begin game/main_rel/driver_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_DRIVER_TYPES_H
#define GAME_MAIN_REL_DRIVER_TYPES_H

// Types (and the externs that name them) of driver.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).









/* begin game/main_rel/shared_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHARED_TYPES_H
#define GAME_MAIN_REL_SHARED_TYPES_H

// Types that two or more main_rel TU type headers defined identically; one definition here so
// the TU headers can be included together. Hand-owned (librarian).







#endif  // GAME_MAIN_REL_SHARED_TYPES_H

/* end game/main_rel/shared_types.h */






#endif  // GAME_MAIN_REL_DRIVER_TYPES_H

/* end game/main_rel/driver_types.h */

extern void (*lbl_1_bss_7168C)(void);
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);

/* The TU's shared literal pool (lbl_1_rodata_4A28 .. +0x58) in retail order, so the
 * function's own literals dedupe onto retail's displacements. */

void fn_1_A8834(DriverModel *cam, FnA8834Vehicle *veh) {
    lbl_8006DAEC();
    if (veh == NULL) {
        cam->unk_d8 = 0.0f;
    } else {
        f32 lateral;
        f32 speed;
        f32 yaw;
        f32 roll;

        lateral = -veh->unk_a4 / veh->unk_b0;
        speed = -veh->unk_c0 / veh->unk_8;
        speed = speed - 0.46296295523643494f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        speed = speed / 4.166666507720947f;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        yaw = 15.0f * (57.2957763671875f * lateral);
        speed = speed * (-30.0f * veh->unk_1fc);
        roll = yaw + speed;
        if (roll > 45.0f) {
            roll = 45.0f;
        } else if (roll < -45.0f) {
            roll = -45.0f;
        }
        cam->unk_d8 = cam->unk_d8 + (f32)(0.1f * (roll - cam->unk_d8));
    }
    lbl_8006DFC4(&cam->mtx[3]);
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (0.75f * cam->unk_dc)));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * cam->unk_e4));
    mathutil_mtxA_rotate_z((182.04444885253906f * cam->unk_d8));
    lbl_8006DB74(&cam->parts[2]);
    lbl_8006DB30();
}
/* fzgx:end fn_1_A8834 */

/* fzgx:begin fn_1_A89B0 */
/* primes the shared literal pool lbl_1_rodata_4A28 in retail order */

#define MTXA (mathutilData->mtxA)

/* Keep the source translation loads ordered before locked-cache writes. */
static inline void mtxA_set_translate(volatile fzgx_Vec *p) {
    MTXA[0][3] = p->x;
    MTXA[1][3] = p->y;
    MTXA[2][3] = p->z;
}

static inline void mtxA_translate_x(f32 scale) {
    f32 x;
    f32 y;
    f32 z;
    x = MTXA[0][0];
    y = MTXA[1][0];
    z = MTXA[2][0];
    x = x * scale + MTXA[0][3];
    y = y * scale + MTXA[1][3];
    z = z * scale + MTXA[2][3];
    MTXA[0][3] = x;
    MTXA[1][3] = y;
    MTXA[2][3] = z;
}
#pragma opt_propagation off
#pragma opt_lifetimes off

void fn_1_A89B0(fn_1_A89B0_Obj *obj, fn_1_A89B0_Arg1 *arg1, s32 side) {
    fzgx_Vec tip;
    fzgx_Vec dir;
    fzgx_Vec bend;
    fzgx_Vec mid;
    f32 tz;
    f32 ty;
    f32 tx;
    f32 a;
    f32 b;
    f32 scale;
    f32 *vec;
    fzgx_Vec *ofs;
    s32 j1;
    s32 j2;
    f32 *m2;
    f32 v;
    f32 r1sq;
    f32 x;
    f32 y;
    f32 r1;
    f32 lenDiff;
    f32 dist;
    f32 distsq;
    f32 tipz;
    f32 tipy;
    f32 delta;

    if (arg1 != NULL) {
        v = arg1->unk_1FC;
    } else {
        v = 0.0f;
    }
    if (side != 0) {
        vec = (f32 *)&obj->mtx[1];
        scale = 0.05f;
        ofs = (fzgx_Vec *)&obj->unk_c0;
        j1 = 3;
        j2 = 4;
        if (v > 0.0f) {
            a = v;
            b = 0.0f;
        } else {
            a = 0.0f;
            b = v;
        }
    } else {
        vec = (f32 *)&obj->mtx[2];
        scale = -0.05f;
        ofs = (fzgx_Vec *)&obj->unk_cc;
        j1 = 5;
        j2 = 6;
        if (v > 0.0f) {
            a = 0.0f;
            b = v;
        } else {
            a = v;
            b = 0.0f;
        }
    }

    lbl_8006DAEC();
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * b)));
    lbl_8006DFC4(vec);
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * a)));
    vec = (f32 *)&obj->parts[j1];
    lbl_8006DB74(vec);

    lbl_8006D758();
    /* Keep the source translation loads ordered before locked-cache writes. */
    tx = ofs->x;
    ty = ofs->y;
    tz = ofs->z;
    MTXA[0][3] = tx;
    MTXA[1][3] = ty;
    MTXA[2][3] = tz;
    mtxA_translate_x(scale);
    mathutil_mtxA_rotate_z((182.04445f * (-60.0f * v)));
    lbl_8006E0B4(-scale, 0.0f, 0.02f);
    psvec_set(&tip.x, MTXA[2][3], MTXA[1][3], MTXA[0][3]);
    m2 = (f32 *)&obj->parts[j2];
    lbl_8006DBAC(vec);

    tipy = tip.y;
    tipz = tip.z;
    distsq = tip.x;
    dir.x = delta = distsq - (*((fzgx_Mtx *)lbl_801A6D00))[0][3];
    distsq = (delta * delta);
    dir.y = delta = tipy - (*((fzgx_Mtx *)lbl_801A6D00))[1][3];
    distsq = delta * delta + distsq;
    dir.z = delta = tipz - (*((fzgx_Mtx *)lbl_801A6D00))[2][3];
    dist = lbl_8006D0B4(delta * delta + distsq);
    lbl_8006D668(&dir);
    fn_1_44884( (Vec3 *)(void *)(&dir));

    r1 = obj->unk_10c;
    r1sq = r1 * r1;
    lenDiff = r1sq - (obj->unk_110 * obj->unk_110);
    x = (lenDiff + (f32)(dist * dist)) / (2.0f * dist);
    if (r1 > x) {
        distsq = lbl_8006D0B4(r1sq - (f32)(x * x));
    } else {
        distsq = 0.0f;
        x = r1;
    }
    y = -distsq;
    lbl_8006E1F0(&bend, x, y, 0.0f);
    mid.x = vec[3] + bend.x;
    mid.y = vec[7] + bend.y;
    mid.z = vec[11] + bend.z;
    lbl_8006D668(&bend);
    fn_1_44884( (Vec3 *)(void *)(&bend));
    lbl_8006DB74(vec);

    bend.x = tip.x - mid.x;
    bend.y = tip.y - mid.y;
    bend.z = tip.z - mid.z;
    lbl_8006D668(&bend);
    fn_1_44884( (Vec3 *)(void *)(&bend));
    mtxA_set_translate(&mid);
    lbl_8006DB74(m2);
    lbl_8006DB30();
}
/* fzgx:end fn_1_A89B0 */

/* fzgx:begin fn_1_A8D4C */
u32 lbl_1_bss_6F640;

void fn_1_A8D4C(u32 retraceCount) {
    lbl_1_bss_6F640 += 1;
}
/* fzgx:end fn_1_A8D4C */

/* fzgx:begin fn_1_A8D64 */
void fn_1_A8D64(u32 retraceCount) {
    fn_1_3920();
}
/* fzgx:end fn_1_A8D64 */

/* fzgx:begin fn_1_A8D84 */
void fn_1_A8D84(void) {
    lbl_1_bss_6F640 = 0;
    fn_8001A78C(fn_1_A8D4C);
    fn_8001A7D0(fn_1_A8D64);
}
/* fzgx:end fn_1_A8D84 */

/* fzgx:begin fn_1_A8DC4 */
// Returns the current driver state handle.
u32 fn_1_A8DC4(void) {
    return lbl_1_bss_6F640;
}
/* fzgx:end fn_1_A8DC4 */

/* fzgx:begin fn_1_A8DD4 */
void fn_1_A8DD4(const char *format, ...) {
    char buffer[0x200];
    __va_list args;

    fn_1_A9420(0);
    fzgx_va_start(args, format);
    fn_8008077C(buffer, format, args);
    fn_1_A948C(buffer);
}
/* fzgx:end fn_1_A8DD4 */

/* fzgx:begin fn_1_A8E78 */
// fn_1_A8E78: Take an argument, call fn_1_A9420(0), then fn_1_A948C with original arg.

void fn_1_A8E78(const char *arg) {
    fn_1_A9420(0);
    fn_1_A948C(arg);
}
/* fzgx:end fn_1_A8E78 */

/* fzgx:begin fn_1_A8EB0 */
void fn_1_A8EB0(int arg0, int arg1) {
    fn_1_A9420(0);
    fn_1_A943C(arg0, arg1);
}
/* fzgx:end fn_1_A8EB0 */

/* fzgx:begin fn_1_A8EF8 */
// Reset the current selection before applying the two provided values.
void fn_1_A8EF8(u16 arg0, u16 arg1) {
    fn_1_A9420(0);
    fn_1_A9464(arg0, arg1);
}
/* fzgx:end fn_1_A8EF8 */

/* fzgx:begin fn_1_A8F40 */
// Reset the mode before forwarding the supplied value.
void fn_1_A8F40(u8 arg0) {
    fn_1_A9420(0);
    fn_1_A942C(arg0);
}
/* fzgx:end fn_1_A8F40 */

/* fzgx:begin fn_1_A8F78 */
void fn_1_A8F78(void) {
    fn_1_A9420(0);
    fn_1_A96BC();
}
#undef MTXA
/* fzgx:end fn_1_A8F78 */

/* fzgx:begin fn_1_A8FA0 noprologue */
#include "types.h"

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad_A[2];
    char *name;
} fn_1_A8FA0_Entry;

typedef struct {
    u8 pad_0[0xC];
    char *strPtr;
} fn_1_A8FA0_Header;

extern char *strcpy(char *, const char *);
extern size_t strlen(const char *);

/* fn_1_A8FA0__lbl_1_bss_6F648 heads a cluster of this TU's .bss objects addressed off one base */
#ifdef __MWERKS__
static fn_1_A8FA0_Header fn_1_A8FA0__lbl_1_bss_6F648;
static char fn_1_A8FA0__lbl_1_bss_6F648__fzgx_offset_10[0x1000];
static fn_1_A8FA0_Entry fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[0x100];
#else
#define fn_1_A8FA0__lbl_1_bss_6F648 (*(fn_1_A8FA0_Header *)&lbl_1_bss_6F648)
#define fn_1_A8FA0__lbl_1_bss_6F648__fzgx_offset_10 (lbl_1_bss_6F648.unk_10)
#define fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0 (*(fn_1_A8FA0_Entry (*)[0x100])lbl_1_bss_70658)
#endif
#ifdef __MWERKS__
static s32 fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_bss_71658);
#define fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0 (*(s32 *)(lbl_1_bss_71658__fzgx_owner + 0x0))
#endif

void fn_1_A8FA0(void) {
    s32 dup[0x100];
    s32 i;
    s32 n;
    size_t len;
    char *name;
    s32 j;

    fn_1_A8FA0__lbl_1_bss_6F648.strPtr = fn_1_A8FA0__lbl_1_bss_6F648__fzgx_offset_10;
    n = 0;
    for (i = 0; i < fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0; i++) {
        if (fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].unk_2 & 1) {
            name = fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].name;
            len = strlen(name);
            if (i != 0) {
                fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[n] = fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i];
                strcpy(fn_1_A8FA0__lbl_1_bss_6F648.strPtr, name);
            }
            fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[n].name = fn_1_A8FA0__lbl_1_bss_6F648.strPtr;
            n++;
            fn_1_A8FA0__lbl_1_bss_6F648.strPtr += len + 1;
        }
    }
    fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0 = n;

    for (i = n - 1; i >= 0; i--) {
        dup[i] = 0;
    }

    for (i = n - 1; i >= 1; i--) {
        if (dup[i] == 0) {
            for (j = i - 1; j >= 0; j--) {
                if (fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].unk_4 == fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[j].unk_4 &&
                    fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].unk_6 == fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[j].unk_6 &&
                    fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].unk_2 == fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[j].unk_2 &&
                    fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].unk_0 == fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[j].unk_0) {
                    dup[j] = 1;
                }
            }
        }
    }

    fn_1_A8FA0__lbl_1_bss_6F648.strPtr = fn_1_A8FA0__lbl_1_bss_6F648__fzgx_offset_10;
    n = 0;
    for (i = 0; i < fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0; i++) {
        if (dup[i] == 0) {
            len = strlen(fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].name);
            name = fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i].name;
            if (i != 0) {
                fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[n] = fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[i];
                strcpy(fn_1_A8FA0__lbl_1_bss_6F648.strPtr, name);
            }
            fn_1_A8FA0__lbl_1_bss_70658__fzgx_offset_0[n].name = fn_1_A8FA0__lbl_1_bss_6F648.strPtr;
            n++;
            fn_1_A8FA0__lbl_1_bss_6F648.strPtr += len + 1;
        }
    }
    fn_1_A8FA0__lbl_1_bss_71658__fzgx_offset_0 = n;
}
/* fzgx:end fn_1_A8FA0 */

/* fzgx:begin fn_1_A9250 */
void fn_1_A9250(int arg) {
    int i;

    fn_1_49410();
    fn_1_494DC((((u32 *)&lbl_1_data_35990))[(u8)arg]);
    fn_1_520A0();
    fn_1_52088();

    for (i = 0; i < (int)lbl_1_bss_71658[0]; i++) {
        if ((u8)arg == lbl_1_bss_70658[i].kind) {
            if (((lbl_1_bss_70658[i].flags >> 1) & 1) != 0) {
                fn_1_49714(
                    (lbl_1_bss_70658[i].x + lbl_1_bss_70658[i].z),
                    lbl_1_bss_70658[i].y,
                    lbl_1_bss_70658[i].x);
            } else {
                fn_1_49680(
                    (lbl_1_bss_70658[i].x + lbl_1_bss_70658[i].z),
                    lbl_1_bss_70658[i].y);
            }
            fn_1_A93C4(lbl_1_bss_70658[i].callback);
            fn_1_4A0D8( (const char *)(const u8 *)((lbl_1_bss_70658[i].data)));
        }
    }

    fn_1_49410();
    fn_1_520CC();
}
/* fzgx:end fn_1_A9250 */

/* fzgx:begin fn_1_A93C4 */
void fn_1_A93C4(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    s8 loc_8[8];
    v0 = ((arg0 & 0xC0) | 63);
    v1 = (((arg0 << 2) & 0xC0) | 63);
    v2 = (((arg0 << 4) & 0xC0) | 63);
    loc_8[4] = v0;
    loc_8[5] = v1;
    loc_8[6] = v2;
    loc_8[7] = (((arg0 & 0x3) << 6) | 63);
    *(u32 *)&loc_8[0] = *(u32 *)&loc_8[4];
    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)loc_8));
}
/* fzgx:end fn_1_A93C4 */

/* fzgx:begin fn_1_A9420 */
// Stores the current value in the driver's status byte.
void fn_1_A9420(u8 value) {
    lbl_1_bss_6F648.unk_0 = value;
}
/* fzgx:end fn_1_A9420 */

/* fzgx:begin fn_1_A942C */
// Stores the value in the driver's secondary byte-sized state field.
void fn_1_A942C(u8 value) {
    lbl_1_bss_6F648.unk_1 = value;
}
/* fzgx:end fn_1_A942C */

/* fzgx:begin fn_1_A943C */
extern void (*lbl_1_bss_7168C)(void);


struct fn_1_A943C_lbl_1_bss_6F648 {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x1];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
};

void fn_1_A943C(u32 arg0, u32 arg1) {
    u8 v0;
    v0 = (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_4 = arg0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_6 = arg1;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_8 = 0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2 = (v0 & 0xFFFFFFFD);
}
/* fzgx:end fn_1_A943C */

/* fzgx:begin fn_1_A9464 */
// Set the two values and mark the shared state as ready.
void fn_1_A9464(u16 arg0, u16 arg1) {
    u8 flags;

    flags = lbl_1_bss_6F648.unk_2;
    lbl_1_bss_6F648.unk_4 = arg0;
    lbl_1_bss_6F648.unk_6 = arg1;
    lbl_1_bss_6F648.unk_8 = 0;
    lbl_1_bss_6F648.unk_2 = flags | 2;
}
/* fzgx:end fn_1_A9464 */

/* fzgx:begin fn_1_A948C */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad_A[2];
    char *unk_C;
} fn_1_A948C_Header;

/* an entry of the font table lbl_1_data_1AEA8 */


/* the retail TU's .data and .bss objects this function uses, at their retail offsets, so MWCC addresses them
 * off one section base each */
#ifdef __MWERKS__
u32 fn_1_A9250__fzgx_obj_lbl_1_data_35990[3] = {3, 3, 0};
s32 fn_1_A9250__fzgx_obj_lbl_1_data_3599C = 1;
#else
#define fn_1_A9250__fzgx_obj_lbl_1_data_35990 lbl_1_data_35990
FZGX_OWNER(lbl_1_data_3599C);
#define fn_1_A9250__fzgx_obj_lbl_1_data_3599C (*(s32 *)(lbl_1_data_3599C__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
fn_1_A948C_Header fn_1_A9250__fzgx_obj_lbl_1_bss_6F648;
char fn_1_A9250__lbl_1_bss_6F648__fzgx_offset_10[0x1000];
fn_1_A948C_Header fn_1_A9250__fzgx_obj_lbl_1_bss_70658[0x100];
s32 fn_1_A9250__fzgx_obj_lbl_1_bss_71658;
s32 fn_1_A9250__lbl_1_bss_71658__fzgx_offset_4;
s32 fn_1_A9250__lbl_1_bss_71658__fzgx_offset_8;
#else
#define fn_1_A9250__fzgx_obj_lbl_1_bss_6F648 (*(fn_1_A948C_Header *)&lbl_1_bss_6F648)
#define fn_1_A9250__lbl_1_bss_6F648__fzgx_offset_10 (lbl_1_bss_6F648.unk_10)
#define fn_1_A9250__fzgx_obj_lbl_1_bss_70658 (*(fn_1_A948C_Header (*)[0x100])lbl_1_bss_70658)
FZGX_OWNER(lbl_1_bss_71658);
#define fn_1_A9250__fzgx_obj_lbl_1_bss_71658 (*(s32 *)(lbl_1_bss_71658__fzgx_owner + 0x0))
#define fn_1_A9250__lbl_1_bss_71658__fzgx_offset_4 (*(s32 *)(lbl_1_bss_71658__fzgx_owner + 0x4))
#define fn_1_A9250__lbl_1_bss_71658__fzgx_offset_8 (*(s32 *)(lbl_1_bss_71658__fzgx_owner + 0x8))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A948C_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A9250__fzgx_obj_lbl_1_data_35990[0];
    s = fn_1_A9250__fzgx_obj_lbl_1_data_3599C;
    s = fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_0;
    s = fn_1_A9250__lbl_1_bss_6F648__fzgx_offset_10[0];
    s = fn_1_A9250__fzgx_obj_lbl_1_bss_70658[0].unk_0;
    s = fn_1_A9250__fzgx_obj_lbl_1_bss_71658;
    s = fn_1_A9250__lbl_1_bss_71658__fzgx_offset_4;
    s = fn_1_A9250__lbl_1_bss_71658__fzgx_offset_8;
}
#pragma section code_type ".text"

/* opt_lifetimes off keeps end one variable across both assignments, so the size and the end pointer share
 * a register as in retail (addi r28,r3,1; add r28,r5,r28) */
#pragma opt_lifetimes off
int fn_1_A948C(const char *str) {
    char *end = (char *)strlen(str) + 1;
    char *dst = fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_C;
    s32 scale_x;
    s32 scale_y;
    s32 lines;
    fn_1_A948C_Header *p;

    end = dst + (uptr)end;

    if (fn_1_A9250__fzgx_obj_lbl_1_data_3599C == 0) {
        return 0;
    }
    if (end >= fn_1_A9250__lbl_1_bss_6F648__fzgx_offset_10 + sizeof(fn_1_A9250__lbl_1_bss_6F648__fzgx_offset_10)) {
        if (fn_1_A9250__lbl_1_bss_71658__fzgx_offset_4 == 0) {
            OSReport("[ERROR] print.c : all_str\n");
            fn_1_A9250__lbl_1_bss_71658__fzgx_offset_4 = 1;
        }
        return 0;
    }
    if (fn_1_A9250__fzgx_obj_lbl_1_bss_71658 + 1 >= 0x100) {
        if (fn_1_A9250__lbl_1_bss_71658__fzgx_offset_8 == 0) {
            OSReport("[ERROR] print.c : ps_comm\n");
            fn_1_A9250__lbl_1_bss_71658__fzgx_offset_8 = 1;
        }
        return 0;
    }
    fn_1_A9250__fzgx_obj_lbl_1_bss_70658[fn_1_A9250__fzgx_obj_lbl_1_bss_71658] = fn_1_A9250__fzgx_obj_lbl_1_bss_6F648;
    strcpy(dst, str);
    p = &fn_1_A9250__fzgx_obj_lbl_1_bss_6F648;
    fn_1_A9250__fzgx_obj_lbl_1_bss_71658++;
    fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_C = end;
    if ((p->unk_2 >> 1) & 1) {
        scale_x = lbl_1_data_1AEA8[fn_1_A9250__fzgx_obj_lbl_1_data_35990[fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_0]].width;
    } else {
        scale_x = 1;
    }
    if ((p->unk_2 >> 1) & 1) {
        scale_y = lbl_1_data_1AEA8[fn_1_A9250__fzgx_obj_lbl_1_data_35990[fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_0]].height;
    } else {
        scale_y = 1;
    }
    if (strrchr(str, '\n') != NULL) {
        fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_8 = scale_x * (strlen(strrchr(str, '\n')) - 1);
    } else {
        fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_8 += scale_x * strlen(str);
    }
    for (lines = 0; strchr(str, '\n') != NULL; lines++) {
        str = strchr(str, '\n') + 1;
    }
    fn_1_A9250__fzgx_obj_lbl_1_bss_6F648.unk_6 += lines * scale_y;
    return 1;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_A948C */

/* fzgx:begin fn_1_A96BC */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
uptr fn_1_A96BC__fzgx_obj_lbl_1_bss_6F648[4];
u32 fn_1_A96BC__lbl_1_bss_6F648__fzgx_offset_10[1024];
u32 fn_1_A96BC__fzgx_obj_lbl_1_bss_70658[1024];
u32 fn_1_A96BC__fzgx_obj_lbl_1_bss_71658[6];
#define FN_1_A96BC_BUF_SLOT fn_1_A96BC__fzgx_obj_lbl_1_bss_6F648[3]
#else
/* retail word 3 of the print header is its string cursor */
#define FN_1_A96BC_BUF_SLOT (*(uptr *)&lbl_1_bss_6F648.unk_C)
#define fn_1_A96BC__lbl_1_bss_6F648__fzgx_offset_10 (lbl_1_bss_6F648.unk_10)
FZGX_OWNER(lbl_1_bss_71658);
#define fn_1_A96BC__fzgx_obj_lbl_1_bss_71658 (*(u32 (*)[6])(lbl_1_bss_71658__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A96BC_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
#ifdef __MWERKS__
    s = fn_1_A96BC__fzgx_obj_lbl_1_bss_6F648[0];
    s = fn_1_A96BC__lbl_1_bss_6F648__fzgx_offset_10[0];
    s = fn_1_A96BC__fzgx_obj_lbl_1_bss_70658[0];
#endif
    s = fn_1_A96BC__fzgx_obj_lbl_1_bss_71658[0];
}
#pragma section code_type ".text"

void fn_1_A96BC(void) {
    fn_1_A96BC__fzgx_obj_lbl_1_bss_71658[0] = 0;
    FN_1_A96BC_BUF_SLOT = (uptr)fn_1_A96BC__lbl_1_bss_6F648__fzgx_offset_10;
}
/* fzgx:end fn_1_A96BC */

/* fzgx:begin fn_1_A96DC */
void fn_1_A96DC(void) {
    lbl_1_data_3599C.unk_0 = 1;
}
/* fzgx:end fn_1_A96DC */

/* fzgx:begin fn_1_A96EC */
// Clear the driver's first state field.
void fn_1_A96EC(void) {
    lbl_1_data_3599C.unk_0 = 0;
}
/* fzgx:end fn_1_A96EC */

/* fzgx:begin fn_1_A96FC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game_mode.h"

#ifndef DRIVER_C_PROLOGUE
typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;
#endif

extern u32 fn_1_451C(void);
extern int sprintf(char *buffer, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);

char *lbl_1_data_35A70[18] = {
    "advertise", "sel", "", "option", "test", "customize", "car_colchg", "acsetup", "movie",
    "story", "title", "testmode", "replay", "pilotpoint", "winning", "profile", "interview", "",
};

u32 lbl_1_bss_71670;
RelModule lbl_1_bss_71674;
void (*lbl_1_bss_7167C)(void);
void (*lbl_1_bss_71680)(void);
void (*lbl_1_bss_71684)(void);
void (*lbl_1_bss_71688)(void);
void (*lbl_1_bss_7168C)(void);

// Initialize the driver state and format its startup data.
void fn_1_A96FC(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, "fze.%s.rel", lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}
/* fzgx:end fn_1_A96FC */

/* fzgx:begin fn_1_A9764 noprologue */
void fn_1_A9764(void) {
    lbl_1_bss_7167C();
}
/* fzgx:end fn_1_A9764 */

/* fzgx:begin fn_1_A9790 noprologue */
void fn_1_A9790(void) {
    lbl_1_bss_71680();
}
/* fzgx:end fn_1_A9790 */

/* fzgx:begin fn_1_A97BC noprologue */
void fn_1_A97BC(void) {
    fn_1_A5C98(&lbl_1_bss_71674);
}
/* fzgx:end fn_1_A97BC */

/* fzgx:begin fn_1_A97E4 noprologue */
void fn_1_A97E4(void) {
    lbl_1_bss_71684();
}
/* fzgx:end fn_1_A97E4 */

/* fzgx:begin fn_1_A9810 noprologue */
void fn_1_A9810(void) {
    lbl_1_bss_71688();
}
/* fzgx:end fn_1_A9810 */

/* fzgx:begin fn_1_A983C noprologue */
void fn_1_A983C(void) {
    lbl_1_bss_7168C();
}
/* fzgx:end fn_1_A983C */
