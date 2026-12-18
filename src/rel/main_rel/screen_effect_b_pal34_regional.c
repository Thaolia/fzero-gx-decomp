/* PAL (GFZP01) code-only regional fragments of rel/main_rel/screen_effect_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_object.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "gcmf_be.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"
#include "font.h"
#include "fpscr.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/screen_fade.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/burner_fx_entry.h"
/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
u32 flags;
s32 count;
void *entries;
} Sig_fn_1_7A67C_EffectTable;
struct fn_1_7A240_lbl_1_rodata_3278 {
u8 pad_0[0x54];
f32 unk_54;
u8 pad_58[0x18];
f32 unk_70;
u8 pad_74[0xC];
f32 unk_80;
u8 pad_84[0x28];
f32 unk_AC;
f32 unk_B0;
};
typedef struct {
u8 pad_0[0x8];
u8 unk_8[0xC];
f32 unk_14;
} EffectObj;
typedef struct {
u8 pad_0[0x2C];
f32 unk_2C;
} CameraLike;
typedef struct {
f32 x;
f32 y;
f32 z;
} Fn183D28Vec3;
typedef struct { u8 r, g, b, a; } fzgx_pool_Color;
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;
typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;
typedef struct { u8 unk_00[8]; u32 unk_08,unk_0C,unk_10; f32 unk_14; } Sig_fn_1_556F8_Fn1_556F8Object;
typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;
typedef struct Sig_fn_80036070_Fn80036070Data {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 scaled_value;
    u8 pad_10[4];
    u32 value_14;
    u8 pad_18[7];
    u8 enabled;
} Sig_fn_80036070_Fn80036070Data;
typedef struct fn_1_7B558_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_1_7B558_Vec3;
typedef struct {
    u8 unk00[0x2c];
    f32 value;
} GlobalData;
typedef struct {
    u8 pad[0x30];
    f32 mtx[3][4];
} Cam_801A6D00;
typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} EffectTable;
typedef struct fn_1_7AA50_Key {
    u32 unk_0;
    f32 time;
    u8 pad_8[0xC];
} fn_1_7AA50_Key;
/* The model-list table fn_1_1384C walks (Fn1_1384C_List **, ended by a null entry): every field is one entry, so d is
 * pointer-wide too, or its walk reads d and the padding after it as one pointer. */
typedef struct {
    sptr a;
    uptr b;
    uptr c;
    uptr d;
} LoadArgs;
typedef char LoadArgs_has_no_padding[(sizeof(LoadArgs) == 4 * sizeof(uptr)) ? 1 : -1];
typedef struct MapEntry {
    s32 data;
    u32 name;
} MapEntry;
typedef struct {
    s32 count;
    u32 pad4;
    struct MapEntry *entries;
} MapList;
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8[3];
    f32 unk_14;
} fn_1_7B2E8_Model;
typedef struct {
    s32 unk_0;
    u32 unk_4;
    struct {
        u32 unk_0; /* 32-bit handle of the model, see FZGX_MMU_ADDR */
        u32 unk_4; /* 32-bit handle of the name */
    } *unk_8;
} fn_1_7B2E8_List;
extern sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern u32 fn_1_56018(s32 enable);
extern sptr fn_1_7A648(EffectManager *manager);
extern u32 lbl_8006DAEC(void);
extern u32 lbl_8006DBE4(void);
extern u32 lbl_8006DCA4(void);
extern void mathutil_mtxA_rotate_x(s16 angle);
extern void mathutil_mtxA_rotate_y(s16 angle);
extern void fn_1_556F8(Sig_fn_1_556F8_Fn1_556F8Object *);
extern void fn_1_5575C(Sig_fn_1_5575C_Fn1_5575CObject *);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern void fn_80072558(void);
extern void lbl_8006DC20(void);
extern void lbl_8006DFE8(void *mtx);
extern void lbl_8006E0A4(const void *translation);
extern void lbl_8006E13C(void *);
extern void mathutil_mtxA_rotate_z(s16 angle);
extern void fn_1_4E638(s32 arg);
extern s32 fn_8006FDEC(void);
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006E1B0(void *arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14D5C(int arg0, int arg1);
extern void fn_1_46EA8(u32 value);
extern void fn_1_12620(s32 arg0);
extern s32 fn_1_46DC4(sptr value);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
extern void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80036070(const Sig_fn_80036070_Fn80036070Data *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void fn_8006F120(Vec3 *arg0, Vec3 *arg1);
extern f32 fn_8006F774(f32 arg0, f32 arg1);
extern CameraLike *lbl_801A6D00;
extern s8 camera_get_state(void);
extern u8 fn_1_5348(void);
extern s32 fn_1_58C4(void);
extern void fn_1_550A8(void);
extern void fn_1_7926C(s32);
extern void fn_1_550E0(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_80038F10(f32* out);
extern void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
extern void GXGetProjectionv(f32* out);
extern void fn_80072270(f32 *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern void fn_1_7AA50(f32 time);
extern void fn_1_7E8F4(void);
#ifdef __MWERKS__
extern void fzgx_pool_sink_p(void *);
extern void fzgx_pool_sink_f(f32);
#endif
extern f32 fn_1_9E14C(s32 count, void *keys, f32 t);
extern void lbl_8006D7DC(void *);
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_bss_384B4;
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *textures);
extern u32 fn_80077BD4(void *maps);
extern void fn_1_13B98(s32 course, s32 initModels);
extern void fn_1_F6A8(void);
extern void fn_1_9AABC(int mode);
extern void fn_1_1384C(void *);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fzgx_touch(const void *);
extern void fn_1_7B4C0(void);
extern void *fn_1_D38C4(void *name);
extern void *fn_1_D35D4(void *name, void *user);
extern char *strstr(const char *str, const char *needle);
extern u32 lbl_801A66A0;
extern s8 fn_1_A5DC4(void);
extern u32 __cvt_fp2unsigned(f64);
extern void fn_1_A71CC(void);
extern f32 lbl_8006D188(s16);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern f32 lbl_8006D21C(s32);
extern f32 lbl_8006D668(void *);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(void *value);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_556B8(void *value);
extern void fn_1_A722C(void);
extern s16 fn_1_6B48(s32 index);
extern s32 fn_1_6F84(void);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern void fn_1_7A6B4(void);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_1_7A9B8(void);
extern void fn_1_862D4(int index, Vec3 *out);
extern f32 fn_1_A71AC(void);
extern void *fn_1_7A67C(EffectTable *table);
typedef struct ScreenFxEntry {
    s8 key;
    s8 type;
    u8 pad_2[2];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} ScreenFxEntry;
/* The objects of this TU, in retail order. MWCC lays zero initialised objects out in definition order
 * (uninitialised ones follow their first use), so every scalar carries `= 0`. */
#ifdef __MWERKS__
extern const ScreenFxEntry lbl_1_rodata_3278[5];
#else
static const ScreenFxEntry lbl_1_rodata_3278[5] = {
    { 4, 5, { 0, 0 }, -200.0f, 1000.0f, 0x00, 0x6E, 0x96, 0 },
    { 8, 5, { 0, 0 }, -200.0f, 2000.0f, 0x0A, 0x0A, 0x28, 0 },
    { 7, 4, { 0, 0 }, 0.0f, 3000.0f, 0x17, 0x1A, 0x1D, 0 },
    { 12, 2, { 0, 0 }, 0.0f, 820.0f, 0x6E, 0x78, 0x79, 0 },
    { -1, 4, { 0, 0 }, 0.0f, 100.0f, 0, 0, 0, 0 },
};
#endif
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_BE_BYTES(a, b, c, d) a, b, c, d
#else
#define FZGX_BE_BYTES(a, b, c, d) d, c, b, a
#endif
#include "rel/main_rel/data/lbl_1_data_1DEF0.h"
/* .data 0x1dcf0 size 0x4 */
extern char lbl_1_data_1DCF0[4]; /* .data 0x1dcf4 size 0xc */
extern char lbl_1_data_1DCF4[12]; /* .data 0x1dd00 size 0xc */
extern char lbl_1_data_1DD00[12]; /* .data 0x1dd0c size 0xb */
extern char lbl_1_data_1DD0C[11]; /* .data 0x1dd18 size 0xb */
extern char lbl_1_data_1DD18[11]; /* .data 0x1dd24 size 0x5 */
extern char lbl_1_data_1DD24[5]; /* .data 0x1dd2c size 0x5 */
extern char lbl_1_data_1DD2C[5]; /* .data 0x1dd34 size 0x8 */
extern char lbl_1_data_1DD34[8]; /* .data 0x1dd3c size 0x6 */
extern char lbl_1_data_1DD3C[6]; /* .data 0x1dd44 size 0xb */
extern char lbl_1_data_1DD44[11]; /* .data 0x1dd50 size 0xe */
extern char lbl_1_data_1DD50[14]; /* .data 0x1dd60 size 0xf */
extern char lbl_1_data_1DD60[15]; /* .data 0x1dd70 size 0x7 */
extern char lbl_1_data_1DD70[7]; /* .data 0x1dd78 size 0x5 */
extern char lbl_1_data_1DD78[5]; /* .data 0x1dd80 size 0xb */
extern char lbl_1_data_1DD80[11]; /* .data 0x1dd8c size 0xb */
extern char lbl_1_data_1DD8C[11]; /* .data 0x1dd98 size 0xe */
extern char lbl_1_data_1DD98[14]; /* .data 0x1dda8 size 0x6 */
extern char lbl_1_data_1DDA8[6]; /* .data 0x1ddb0 size 0x9 */
extern char lbl_1_data_1DDB0[9]; /* .data 0x1ddbc size 0xc */
extern char lbl_1_data_1DDBC[12]; /* .data 0x1ddc8 size 0xf */
extern char lbl_1_data_1DDC8[15]; /* .data 0x1ddd8 size 0x7 */
extern char lbl_1_data_1DDD8[7]; /* .data 0x1dde0 size 0xa */
extern char lbl_1_data_1DDE0[10]; /* .data 0x1ddec size 0xc */
extern char lbl_1_data_1DDEC[12]; /* .data 0x1ddf8 size 0xf */
extern char lbl_1_data_1DDF8[15]; /* .data 0x1de08 size 0x8 */
extern char lbl_1_data_1DE08[8]; /* .data 0x1de10 size 0xb */
extern char lbl_1_data_1DE10[11]; /* .data 0x1de1c size 0x7 */
extern char lbl_1_data_1DE1C[7]; /* .data 0x1de24 size 0xa */
extern char lbl_1_data_1DE24[10]; /* .data 0x1de30 size 0xe */
extern char lbl_1_data_1DE30[14]; /* .data 0x1de40 size 0x9 */
extern char lbl_1_data_1DE40[9]; /* .data 0x1de4c size 0xb */
extern char lbl_1_data_1DE4C[11]; /* .data 0x1de58 size 0x8 */
extern char lbl_1_data_1DE58[8]; /* .data 0x1de60 size 0x12 */
extern char lbl_1_data_1DE60[18]; /* .data 0x1de74 size 0xd */
extern char lbl_1_data_1DE74[13]; /* .data 0x1de84 size 0xf */
extern char lbl_1_data_1DE84[15]; /* .data 0x1de94 size 0xa */
extern char lbl_1_data_1DE94[10]; /* .data 0x1dea0 size 0xb */
extern char lbl_1_data_1DEA0[11]; /* .data 0x1deac size 0xe */
extern char lbl_1_data_1DEAC[14]; /* .data 0x1debc size 0x8 */
extern char lbl_1_data_1DEBC[8]; /* .data 0x1dec4 size 0xc */
extern char lbl_1_data_1DEC4[12]; /* .data 0x1ded0 size 0x7 */
extern char lbl_1_data_1DED0[7]; /* .data 0x1ded8 size 0x5 */
extern char lbl_1_data_1DED8[5]; /* .data 0x1dee0 size 0x6 */
extern char lbl_1_data_1DEE0[6]; /* .data 0x1dee8 size 0x6 */
extern char lbl_1_data_1DEE8[6]; /* .data 0x1def0 size 0xb4 */
extern Data_lbl_1_data_1DEF0 lbl_1_data_1DEF0; /* .data 0x1dfa4 size 0xc */
extern Obj_1_data_1DFA4 lbl_1_data_1DFA4; /* .data 0x1dfb0 size 0x508 */
extern Obj_1_data_1DFB0 lbl_1_data_1DFB0;
/* dtk sees one 0x20-byte object here, retail reaches lbl_1_bss_6D601 as a byte at the section base + 1 (no object address in between):
 * separate objects. 6D602 and 6D604 are never accessed; they only fill the 0x20 bytes (an u8[0x1E] would be aligned to 4 and move the rest). */
extern u8 lbl_1_bss_6D600;
extern u8 lbl_1_bss_6D601;
extern u16 lbl_1_bss_6D602;
extern u32 lbl_1_bss_6D604[7];
CHECK_OFFSET(ScreenFadeState, prev, 0x60);
CHECK_OFFSET(ScreenFadeState, next, 0xC0);
CHECK_OFFSET(ScreenFadeState, preset, 0x120);
CHECK_OFFSET(ScreenFadeState, idle, 0x138);
CHECK_SIZE(ScreenFadeState, 0x150);
#ifdef __MWERKS__
extern ScreenFx lbl_1_bss_6D620[4];
extern ScreenFx lbl_1_bss_6D680[4];
extern ScreenFx lbl_1_bss_6D6E0[4];
extern ScreenFx lbl_1_bss_6D740;
extern ScreenFx lbl_1_bss_6D758;
#else
/* outside MWCC the five retail objects 6D620..6D758 are one block: fn_1_789E8 and fn_1_79948 walk them off one base */
ScreenFadeState screen_fade __attribute__((aligned(32)));
#define lbl_1_bss_6D620 (screen_fade.cur)
#define lbl_1_bss_6D680 (screen_fade.prev)
#define lbl_1_bss_6D6E0 (screen_fade.next)
#define lbl_1_bss_6D740 (screen_fade.preset)
#define lbl_1_bss_6D758 (screen_fade.idle)
#endif
extern uptr lbl_1_bss_6D770;
extern uptr lbl_1_bss_6D774;
extern void *lbl_1_bss_6D778;
extern f32 lbl_1_bss_6D77C[4];
extern f32 lbl_1_bss_6D78C[3];
extern s32 lbl_1_bss_6D798;
extern u32 lbl_1_bss_6D79C;
extern u32 lbl_1_bss_6D7A0;

#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
void fn_1_789AC(void);
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H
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
} RawVec3; /* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
#endif  // GAME_VEC3_H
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
typedef struct {
    u32 entries[41];
} FnTable;
typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;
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
typedef struct Fn196A68Object Fn196A68Object; /* game/vec3.h: inlined above */
typedef struct {
    u8 pad_0[0x400];
    u8 mtx[0x70];
    u8 mtx2[0x30];
} CamObj;
typedef struct {
    u8 pad_0[0x118];
    u32 unk_118;
    u32 unk_11C;
    u8 pad_120[0x20];
    s32 unk_140;
    f32 unk_144;
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
} CarSound;
typedef struct {
    u32 flags;
    u8 pad_4[0x498];
    CarSound *sound;
} fn_1_85F90_Car;
extern void fn_1_41F58(Fn1967A8Resource *arg0, s32 arg1, void (*arg2)(void), void *arg3); /* retail takes (obj, idx, mask, mask2) (fn_1_8F198 passes all four); non-prototype until fn_1_8F45C passes its own four through */
#endif  // GAME_MAIN_REL_CAR_TYPES_H
typedef struct {
    s8 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    s8 unk_F;
    s32 unk_10;
} ScreenFadeKey; /* A key plus the preset it is heading to, interpolated over 32 frames. */
typedef struct ScreenFadeChannel {
    ScreenFadeKey key;
    struct ScreenFadeChannel *src;
} ScreenFadeChannel; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
static inline int fade_more(u32 channel, s32 *arg) {
    u32 count = fn_1_58C4();
    *arg = channel;
    return channel < count;
}
void fn_1_789E8(void);
void fn_1_78EBC(void);
void fn_1_79100(void);
typedef struct {
    u32 unk_0;
    u32 unk_4;
} ScreenEffectEntry;
#define SCREEN_EFFECT_ENTRY_NAME(e) ((const u8 *)FZGX_MMU_ADDR((e).unk_4))
typedef struct {
    s32 count;
    u8 pad_4[0x4];
    ScreenEffectEntry *entries;
} ScreenEffectTable;
void fn_1_791B0(void);
typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;
extern const u32 fn_1_7926C_color[1];
#define fn_1_7926C_tex_count() FZGX_BE16_LOAD((u8 *)lbl_1_bss_6D778 + 0x18)
#define fn_1_7926C_tex_base() ((u8 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)lbl_1_bss_6D778 + 0x24)))
void fn_1_7926C(s32 arg0);
#undef fn_1_7926C_color
#undef fn_1_7926C_tex_count
#undef fn_1_7926C_tex_base
void fn_1_79654(void);
void fn_1_79810(void);
static inline void fx_reset(ScreenFx *e) {
    e->active = 0;
    e->type = 5;
    e->unk_4 = 0.0f;
    e->unk_8 = 100.0f;
    e->unk_C = 0;
    e->unk_D = 0;
    e->unk_E = 0;
}
static inline void fx_lookup(ScreenFx *e, s32 key) {
    const ScreenFxEntry *ent;

    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->active = 1;
            e->type = ent->type;
            e->unk_4 = ent->unk_4;
            e->unk_8 = ent->unk_8;
            e->unk_C = ent->unk_C;
            e->unk_D = ent->unk_D;
            e->unk_E = ent->unk_E;
        }
    }
}
void fn_1_79948(void);
typedef struct {
    u32 type;
    BurnerFxName unk04;
    void *resource;
    f32 threshold;
} EffectNode;
typedef struct {
    u8 unk00[0x14];
    f32 scale;
} EffectData;
typedef struct {
    u8 unk00[0x8];
    f32 angle;
} EffectResult;
static inline f32 fn_1_79C88_operand(f32 left, f32 right) { return left * right; }
sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
typedef BurnerFxFrame fn_1_79E54_EffectEntry;
void *fn_1_79E54(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale);
typedef BurnerFxFrame fn_1_7A240_EffectEntry;
#if !FZGX_RETAIL_LAYOUT
Sig_fn_1_7A67C_EffectTable *fn_1_7A240_data_table(const Sig_fn_1_7A67C_EffectTable *src, Sig_fn_1_7A67C_EffectTable *dst, BurnerFxFrame *frames);
#endif
void *fn_1_7A240(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, Sig_fn_1_7A67C_EffectTable *arg3, f32 scale);
sptr fn_1_7A648(EffectManager *manager);
typedef BurnerFxFrame fn_1_7A67C_EffectEntry;
void *fn_1_7A67C(EffectTable *table);
typedef struct fn_1_7A6B4_Curve {
    u32 count;
    void *keys;
} fn_1_7A6B4_Curve;
typedef struct fn_1_7A6B4_Anim {
    fn_1_7A6B4_Curve rot[3];
    fn_1_7A6B4_Curve pos[3];
} fn_1_7A6B4_Anim;
void fn_1_7A6B4(void);
typedef struct {
    u8 pad_0[0x2c];
    u8 reset_data[0x60];
    u8 load_data[0x14];
} fn_1_7A9B8_ScreenEffectEntry;
void fn_1_7A9B8(void);
typedef struct fn_1_7AA50_Curve {
    u32 count;
    fn_1_7AA50_Key *keys;
} fn_1_7AA50_Curve;
void fn_1_7AA50(f32 time);
#ifdef __MWERKS__
#define fn_1_7B2E8_CENTER(m) ((m)->unk_8)
#else
extern f32 fn_1_7B2E8_center_copy[3];
static inline f32 *fn_1_7B2E8_center(fn_1_7B2E8_Model *m) {
    fn_1_7B2E8_center_copy[0] = FZGX_BE_F32_LOAD(&m->unk_8[0]);
    fn_1_7B2E8_center_copy[1] = FZGX_BE_F32_LOAD(&m->unk_8[1]);
    fn_1_7B2E8_center_copy[2] = FZGX_BE_F32_LOAD(&m->unk_8[2]);
    return fn_1_7B2E8_center_copy;
}
#define fn_1_7B2E8_CENTER(m) fn_1_7B2E8_center(m)
#endif
#define fn_1_7B2E8_list ((fn_1_7B2E8_List *)lbl_1_bss_6D774)
void fn_1_7B2E8_bounds(void);
#include "dolphin/types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"
#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H
typedef struct {
    u8 pad_0[0xA0];
    u32 unk_A0;  // 1 loads, 0 stores
    u8 pad_A4[0x10];
    u32 unk_B4;  // 1 loads, 0 stores
    u8 pad_B8[0x24];
    u32 unk_DC;  // 9 loads, 1 stores
    u32 unk_E0;  // 3 loads, 1 stores
    u8 pad_E4[0x20];
    u32 unk_104;  // 1 loads, 1 stores
    u8 unk_108;  // 1 loads, 1 stores
    u8 pad_109[0x757];
} Obj_1_bss_6C8EC;
extern Obj_1_bss_6C8EC lbl_1_bss_6C8EC;
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;  // 1 loads, 0 stores
    u8 pad_8[0x50];
} Obj_1_data_1D960;
extern Obj_1_data_1D960 lbl_1_data_1D960;
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 unk_1;  // 2 loads, 1 stores
    u8 pad_2[0x1E];
} Obj_1_bss_6D600; /* Non-owning section view; the original member objects keep their definitions. */
extern u8 lbl_1_data_1DAC0[0x44];
#ifndef FZGX_TYPEDEF_Obj_1_bss_3BE4_Target
#define FZGX_TYPEDEF_Obj_1_bss_3BE4_Target
typedef struct {
    u32 unk_0;  // 3 loads, 3 stores
    u8 pad_4[0x4];
    f32 unk_8;  // 1 loads, 4 stores
    f32 unk_C;  // 1 loads, 4 stores
    f32 unk_10;  // 1 loads, 4 stores
    f32 unk_14;  // 0 loads, 4 stores
    f32 unk_18;  // 0 loads, 4 stores
    f32 unk_1C;  // 0 loads, 4 stores
    s16 unk_20;  // 2 loads, 4 stores
    s16 unk_22;  // 2 loads, 4 stores
    s16 unk_24;  // 2 loads, 4 stores
    s16 unk_26;  // 1 loads, 4 stores
    s16 unk_28;  // 1 loads, 4 stores
    s16 unk_2A;  // 1 loads, 4 stores
    u8 pad_2C[0x6C];
    f32 unk_98;  // 0 loads, 3 stores
    u32 unk_9C;  // 3 loads, 3 stores
} Obj_1_bss_3BE4_Target;
#endif
extern Obj_1_bss_3BE4_Target *lbl_1_bss_3BE4;
typedef struct {
    u16 unk_0;  // 1 loads, 1 stores
    u16 unk_2;  // 1 loads, 1 stores
    u16 unk_4;  // 1 loads, 1 stores
    u8 pad_6[0x2];
    u32 unk_8;  // 3 loads, 1 stores
    u32 unk_C;  // 3 loads, 1 stores
    u32 unk_10;  // 2 loads, 1 stores
    u16 unk_14;  // 4 loads, 3 stores
    u16 unk_16;  // 5 loads, 4 stores
} Obj_1_bss_6D7A8;
extern Obj_1_bss_6D7A8 lbl_1_bss_6D7A8;
typedef struct {
    u8 pad_0[0x5];
    u8 unk_5;  // 3 loads, 0 stores
    u8 pad_6[0x102];
} Obj_1_data_1D9B8;
extern Obj_1_data_1D9B8 lbl_1_data_1D9B8;
typedef struct {
    u8 unk_0;  // 2 loads, 3 stores
    u8 pad_1[0x5B];
} Obj_1_bss_6D14C;
extern Obj_1_bss_6D14C lbl_1_bss_6D14C;
extern f32 lbl_1_data_4;
extern u32 lbl_1_bss_6C8D8;
extern u32 lbl_1_bss_6C8E4;
extern u32 lbl_1_bss_6C8E8;
extern u8 lbl_1_data_1E558[0x34];
extern u8 lbl_1_data_1DB9C[0x24];
extern u8 jumptable_1_data_1DBC0[0x94];
typedef struct {
    f32 unk_0;  // 1 loads, 0 stores
    u8 pad_4[0x504];
} Obj_1_data_1DFB0;
extern Obj_1_data_1DFB0 lbl_1_data_1DFB0;
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    u32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u32 unk_10;  // 1 loads, 0 stores
    u32 unk_14;  // 1 loads, 0 stores
    u32 unk_18;  // 1 loads, 0 stores
    u32 unk_1C;  // 1 loads, 0 stores
    u32 unk_20;  // 1 loads, 0 stores
    u32 unk_24;  // 1 loads, 0 stores
    u32 unk_28;  // 1 loads, 0 stores
    u32 unk_2C;  // 1 loads, 0 stores
    u32 unk_30;  // 1 loads, 0 stores
} Obj_1_data_1E5C0;
extern Obj_1_data_1E5C0 lbl_1_data_1E5C0;
extern u8 lbl_1_data_1E4B8[0xA0];
extern u8 jumptable_1_data_1DB04[0x98];
extern u8 lbl_1_data_1DC80[0x48];
extern u8 jumptable_1_data_1DCC8[0x28];
#endif  // REL_MAIN_REL_SCREEN_EFFECT_H
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
    sptr a;
    uptr b;
    uptr c;
    uptr d;
} LoadArgs;
typedef char LoadArgs_has_no_padding[(sizeof(LoadArgs) == 4 * sizeof(uptr)) ? 1 : -1];
#endif
typedef struct {
    u32 unk_0;
    u32 busy;
    s16 course;
    u8 pad_A[2];
} CourseState;
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
    s32 count;
    u32 pad4;
    struct MapEntry *entries;
} MapList;
typedef struct MapEntry {
    s32 data;
    u32 name;
} MapEntry;
#endif
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_bss_384B4;
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_8006FDEC(void);
#endif
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern int sprintf(char *, const char *, ...);
extern void *fn_1_D3A4C(void *);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern MapList *fn_1_D3768(void *, void *);
#endif
extern u32 fn_80077D40(void *textures);
extern u32 fn_80077BD4(void *maps);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_1_13B98(u32, u32);
#endif
extern void fn_1_F6A8(void);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_1_9AABC(u32);
#endif
extern void fn_1_1384C(void *);
extern void fn_80008BEC(void *, int, u32);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern void fn_1_79948(void);
extern void fn_1_9A1E8(void);
#define fn_1_7ACDC_loaded() lbl_1_bss_6D601
#define fn_1_7ACDC_textures() (*(void **)&lbl_1_bss_6D770)
#define fn_1_7ACDC_maps() (*(MapList **)&lbl_1_bss_6D774)
#define fn_1_7ACDC_map() (*(void **)&lbl_1_bss_6D778)
#define fn_1_7ACDC_name(n) ((const u8 *)FZGX_MMU_ADDR(n))
#define fn_1_7ACDC_set_map(v) (fn_1_7ACDC_map() = (void *)FZGX_MMU_ADDR(v))
#define fn_1_7ACDC_texture_size() lbl_1_bss_6D798
#define fn_1_7ACDC_map_size() lbl_1_bss_6D79C
static inline void fn_1_7ACDC_find_map(MapList *maps) {
    s32 off;
    s32 i;
    for (i = 0, off = 0; i < maps->count; off += sizeof(struct MapEntry), i++) {
        const u8 *name = fn_1_7ACDC_name(((struct MapEntry *)((u8 *)maps->entries + off))->name);
        if (name[0] == 'C' && name[3] == '_' && name[4] == 'M' &&
            name[5] == 'A' && name[6] == 'P' && name[7] == 0) {
            fn_1_7ACDC_set_map(maps->entries[i].data);
            return;
        }
    }
}
void fn_1_7ACDC(u32 course);
s16 fn_1_7B054(void);
uptr fn_1_7B064(void);
u8 fn_1_7B074(void);
void fn_1_7B084(int object, int value);
void fn_1_7B184(s32 arg);
void fn_1_7B218(s32 enabled);
typedef struct {
    f32 unk_0;
    u32 unk_4;
    s16 unk_8;
} fn_1_7B2E8_State;
void fn_1_7B2E8(u32 course);
extern char lbl_1_data_1E544[];
extern char lbl_1_data_1E548[];
void fn_1_7B4C0(void);
typedef struct fn_1_7B558_List {
    u32 count;
    u32 pad_4;
    struct {
        u32 model; /* 32-bit handle, see FZGX_MMU_ADDR */
        u32 name;  /* 32-bit handle */
    } *entries;
} fn_1_7B558_List; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
typedef struct fn_1_7B558_Camera {
    u8 pad_0[0xD4];
    fn_1_7B558_Vec3 dir;
} fn_1_7B558_Camera;
extern struct { fn_1_7B558_Camera *cam; } lbl_801A66CC;
void fn_1_7B558_models(sptr arg1);
void fn_1_7B558(s32 arg0, sptr arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);

/* fzgx:begin fn_1_78EBC */
void fn_1_78EBC(void) {
    Obj_1_bss_3BE0_Target **v0;
    u8 *v13;
    u32 v4;
    uptr v3;
    ColiObject *v1;
    u32 v11;
    ColiModelEntry **v10;
    ColiEffectPlace *v18;
    Obj_1_data_2A7E0 *v2;
    uptr v14;
    struct { u32 value; } v19;
    f32 v6,v16,v20;
    if(lbl_1_data_1DFA4.unk_8 != -1) {
        v0=&lbl_1_bss_3BE0;
        if(*v0) {
            v1=COLI_HDR->objects;
            v3=(uptr)lbl_1_bss_3BE4;
            v2=&lbl_1_data_2A7E0;
            v4=0;
            while(v4 < (*v0)->unk_18) {
                if(v4==0) lbl_8006DCA4();
                else lbl_8006DFE8((void *)(v3+44));
                fn_80072558();
                v10=v1->unk_E0;
                v11=0;
                while(v11 < (u32)v1->count_E0) {
                    v14=fn_1_7A648((EffectManager *)*v10);
                    if(v14) {
                        if(v1->unk_110[0].first || v1->unk_110[0].second || v1->unk_110[1].first || v1->unk_110[1].second) {
                            v20=0.016666668f;
{
    s32 v12;
                            v13=(u8 *)v1; v12=0;
                            do {
                                f32 *v15=*(f32 **)(v13+LAYOUT_OFFSETOF(ColiObject, unk_110));
                                if(v15) {
                                    v16=v20*v2->unk_1C;
                                    fn_1_5616C(v12,v15[0]*v16,v15[1]*v16);
                                }
                                v12++; v13+=sizeof(void *);
                            }while(v12<4);
}
                            fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                            fn_1_56018(0);
                        } else fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                    }
                    v11++; v10++;
                }
                v18=((ColiHeader *)*v0)->objects[v4].unk_D8;
                lbl_8006DAEC();
                v19.value=0;
                while(v19.value < (u32)((ColiHeader *)*v0)->objects[v4].count_D8) {
                    lbl_8006DBE4();
                    lbl_8006E0A4(&v18->pos);
                    mathutil_mtxA_rotate_z(v18->rz);
                    mathutil_mtxA_rotate_y(v18->ry);
                    mathutil_mtxA_rotate_x(v18->rx);
                    lbl_8006E13C(&v18->scale);
                    v6=v18->scale.x>v18->scale.y?v18->scale.x:v18->scale.y;
                    v20=v18->scale.z>v6?v18->scale.z:v6;
                    fn_1_55FC4(v20);
                    {uptr v8=fn_1_79C88((EffectManager *)v18->effect,0,0,v20);
                    if(v8) fn_1_5575C((Sig_fn_1_5575C_Fn1_5575CObject *)v8);}
                    v19.value++; v18++;
                }
                lbl_8006DC20();
                v4++; v3+=160; v1++;
            }
        }
    }
}
/* fzgx:end fn_1_78EBC */

/* fzgx:begin fn_1_79654 */
void fn_1_79654(void) {
    f32 mtx[3][4];
    f32 proj[6];
    f32 vp[7];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 mode;
    u32 i;
    s8 state;
    struct { s32 value; } flag;

    if ((lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9) && lbl_1_bss_6D778 != 0) {
        mode = 0;
        state = camera_get_state();
        if (state == 0) {
            if ((((u32 *)&lbl_1_data_3D544)[0] >> 23) & 1) {
                mode = 1;
            }
        } else if (state == 7 || (state == 6 && fn_1_5348() == 4)) {
            for (i = 0; i < fn_1_58C4(); i++) {
                if ((((u32 *)&lbl_1_data_3D544)[i] >> 23) & 1) {
                    mode = fn_1_58C4();
                }
            }
        }
        if (mode == 1 || (u8)(mode - 3) <= 1) {
            lbl_8006DD14(((Cam_801A6D00 *)lbl_801A6D00)->mtx, mtx);
            fn_80038F10(proj);
            GXGetScissor(&a, &b, &c, &d);
            GXGetProjectionv(vp);
            fn_1_550A8();
            flag.value = 1;
            if (!((u8)(mode - 3) <= 1)) {
                flag.value = 0;
            }
            fn_1_7926C(flag.value);
            fn_1_550E0();
            fn_80072270(vp);
            fn_80074188(a, b, c, d);
            fn_80038EEC(proj[0], proj[1], proj[2], proj[3], proj[4], proj[5]);
            lbl_8006DD14(mtx, ((Cam_801A6D00 *)lbl_801A6D00)->mtx);
        }
    }
}
/* fzgx:end fn_1_79654 */

/* fzgx:begin fn_1_79810 */
void fn_1_79810(void) {
    u32 source_flags;
    Obj_1_bss_3BE4_Target *dst;
    ColiObject *src;
    s32 i;

    i = 0;
    dst = lbl_1_bss_3BE4;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    src = COLI_HDR->objects;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        source_flags = dst->unk_9C;
        fn_80008BEC(dst, 0, 0xa0);
        dst->unk_9C = source_flags;
        dst->unk_8 = src->x;
        dst->unk_C = src->y;
        dst->unk_10 = src->z;
        dst->unk_14 = src->x - src->ox;
        dst->unk_18 = src->y - src->oy;
        dst->unk_1C = src->z - src->oz;
        dst->unk_20 = src->rx;
        dst->unk_22 = src->ry;
        dst->unk_24 = src->rz;
        dst->unk_26 = src->rx;
        dst->unk_28 = src->ry;
        dst->unk_2A = src->rz;
        lbl_8006D758();
        lbl_8006DB74((u8 *)dst + 0x2c);
        lbl_8006E0C8(&src->ox);
        lbl_8006DB74((u8 *)dst + 0x5c);
        if (src->extra != 0) {
            dst->unk_98 = src->extra->unk_C;
        }
        source_flags = src->flags;
        dst->unk_0 |= source_flags;
        i++;
        src++;
        dst = (Obj_1_bss_3BE4_Target *)((u8 *)dst + 0xa0);
    }
}
/* fzgx:end fn_1_79810 */

/* fzgx:begin fn_1_7A648 */
sptr fn_1_7A648(EffectManager *manager) {
    return fn_1_79C88(manager, 0, 0, 1.0f);
}
/* fzgx:end fn_1_7A648 */

/* fzgx:begin fn_1_7A67C */
void *fn_1_7A67C(EffectTable *table) {
    s32 index;
    fn_1_7A67C_EffectEntry *entry;

    index = table->count - 1;
    if ((table->flags & 1) != 0) {
        index--;
    }
    if ((table->flags & 0x40) != 0) {
        index -= 2;
    }
    entry = (fn_1_7A67C_EffectEntry *)table->entries;
    entry += index;
    return entry->unk_8;
}
/* fzgx:end fn_1_7A67C */

/* fzgx:begin fn_1_7A6B4 */
void fn_1_7A6B4(void) {
    Obj_1_bss_3BE0_Target **manager;
    Obj_1_bss_3BE4_Target *dst;
    ColiObject *src;
    s32 i;
    fn_1_7A6B4_Anim *anim;
    f32 t;
    f32 len;

    manager = &lbl_1_bss_3BE0;
    dst = lbl_1_bss_3BE4;
    i = 0;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    src = COLI_HDR->objects;
    while (i < (s32)(*manager)->unk_18) {
        anim = (fn_1_7A6B4_Anim *)src->anim;
        if (anim != 0) {
            t = lbl_1_data_1DFA4.unk_0;
            if (!(src->animFlags & 1)) {
                len = src->unk_10C - src->unk_108;
                t -= (len * fpscr_floor(t / len));
                t += src->unk_108;
            }
            t /= 60.0f;
            if (anim->rot[0].keys != 0) {
                dst->unk_26 = dst->unk_20;
                dst->unk_20 = 182.04445f * fn_1_9E14C(anim->rot[0].count, anim->rot[0].keys, t);
            }
            if (anim->rot[1].keys != 0) {
                dst->unk_28 = dst->unk_22;
                dst->unk_22 = 182.04445f * fn_1_9E14C(anim->rot[1].count, anim->rot[1].keys, t);
            }
            if (anim->rot[2].keys != 0) {
                dst->unk_2A = dst->unk_24;
                dst->unk_24 = 182.04445f * fn_1_9E14C(anim->rot[2].count, anim->rot[2].keys, t);
            }
            if (anim->pos[0].keys != 0) {
                dst->unk_14 = dst->unk_8 - src->ox;
                dst->unk_8 = fn_1_9E14C(anim->pos[0].count, anim->pos[0].keys, t);
            }
            if (anim->pos[1].keys != 0) {
                dst->unk_18 = dst->unk_C - src->oy;
                dst->unk_C = fn_1_9E14C(anim->pos[1].count, anim->pos[1].keys, t);
            }
            if (anim->pos[2].keys != 0) {
                dst->unk_1C = dst->unk_10 - src->oz;
                dst->unk_10 = fn_1_9E14C(anim->pos[2].count, anim->pos[2].keys, t);
            }
            lbl_8006D7DC(&dst->unk_8);
            mathutil_mtxA_rotate_z(dst->unk_24);
            mathutil_mtxA_rotate_y(dst->unk_22);
            mathutil_mtxA_rotate_x(dst->unk_20 - src->rx);
            mathutil_mtxA_rotate_y(-src->ry);
            mathutil_mtxA_rotate_z(-src->rz);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x2c);
            lbl_8006D7DC(&dst->unk_14);
            mathutil_mtxA_rotate_z(dst->unk_2A);
            mathutil_mtxA_rotate_y(dst->unk_28);
            mathutil_mtxA_rotate_x(dst->unk_26 - src->rx);
            mathutil_mtxA_rotate_y(-src->ry);
            mathutil_mtxA_rotate_z(-src->rz);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x5c);
        }
        i++;
        dst++;
        src++;
    }
}
/* fzgx:end fn_1_7A6B4 */

/* fzgx:begin fn_1_7A9B8 */
void fn_1_7A9B8(void) {
    fn_1_7A9B8_ScreenEffectEntry *entry;
    ColiObject *effect;
    s32 i;

    i = 0;
    entry = (fn_1_7A9B8_ScreenEffectEntry *)lbl_1_bss_3BE4;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    effect = COLI_HDR->objects;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        if (effect->extra != 0) {
            lbl_8006DBAC(&entry->reset_data);
            lbl_8006E1B0(effect->extra, &entry->load_data);
        }
        i++;
        entry++;
        effect++;
    }
}
/* fzgx:end fn_1_7A9B8 */
