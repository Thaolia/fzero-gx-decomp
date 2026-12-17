/* PAL (GFZP01) regional fragments of rel/main_rel/background.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "gcmf_be.h"
#include "rel/main_rel/coli_course.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/burner_devices.h"
#include "fpscr.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/background.h"
#include "mathutil_lc.h"
#include "game/main_rel/car_types.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#endif
#include "fzgx_layout.h"
#include "rel/main_rel/motasglist.h"
#include "fzgx_endian.h"
#include "rel/main_rel/skl_bones.h"
#include "rel/main_rel/bg_san_work.h"
#include "rel/main_rel/bg_san_b_work.h"
#include "rel/main_rel/bg_san_c_work.h"
#include "rel/main_rel/bg_san_d_work.h"
#include "rel/main_rel/bg_cas_d_work.h"
#include "rel/main_rel/sel_static_disp_work.h"
#include "rel/main_rel/scene_state.h"
#include "rel/main_rel/stage_object.h"






typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9C724_Vec;

typedef struct {
    u8 unk_0;
    s8 unk_1;
} Obj9C;

/* a ColiModelFrame: its `object` (the loaded model) is at +8 on the console, past the widened name pointer here */
typedef struct fn_1_9AF80_Sub {
#if FZGX_RETAIL_LAYOUT
    u8 pad_0[0x8];
    u32 unk_8;
#else
    u8 pad_0[0x10];
    void *unk_8;
#endif
} fn_1_9AF80_Sub;

typedef struct fn_1_9AF80_Model {
    u8 pad_0[0x8];
    fn_1_9AF80_Sub *sub;
    u32 *flags;
} fn_1_9AF80_Model;

typedef struct fn_1_9AF80_Vec {
    f32 x, y, z;
} fn_1_9AF80_Vec;

typedef struct fn_1_9AF80_Track {
    s32 cursor[4];
    u32 count;
    void *keys;
} fn_1_9AF80_Track;

typedef struct fn_1_9AF80_Anim {
    f32 start;                      /* 0x00 */
    f32 end;                        /* 0x04 */
    s32 frame[4];                   /* 0x08 */
    u32 mask;                       /* 0x18 */
    fn_1_9AF80_Track scale[3];      /* 0x1C */
    fn_1_9AF80_Track rot[3];        /* 0x64 */
    fn_1_9AF80_Track pos[3];        /* 0xAC */
    fn_1_9AF80_Track visible;       /* 0xF4 */
    fn_1_9AF80_Track alpha;         /* 0x10C */
} fn_1_9AF80_Anim;

typedef struct fn_1_9AF80_Dest {
    void *unk_0[4];
    fn_1_9AF80_Vec pos;
    s16 rot[3];
    fn_1_9AF80_Vec scale;
} fn_1_9AF80_Dest;

/* a skeleton (frame is at 0x4C on the console; its pointers move it where they widen) */
typedef MotaSkel fn_1_9AF80_Owner;

typedef struct fn_1_9AF80_Entry {
    s32 lo;
    s32 hi;
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 hold;
    s32 frame[4];
} fn_1_9AF80_Entry;

typedef struct fn_1_9AF80_List {
    u32 unk_0;
    fn_1_9AF80_Owner *owner;
    s32 count;
    fn_1_9AF80_Entry *entries;
} fn_1_9AF80_List;

typedef struct fn_1_9AF80_Obj {
    u32 flags;                      /* 0x00 */
    u32 unk_4;
    fn_1_9AF80_Model *model;        /* 0x08 */
    fn_1_9AF80_Vec pos;             /* 0x0C */
    s16 rot[3];                     /* 0x18 */
    u16 mode;                       /* 0x1E */
    fn_1_9AF80_Vec scale;           /* 0x20 */
    f32 alpha;                      /* 0x2C */
    fn_1_9AF80_Anim *anim;          /* 0x30 */
    fn_1_9AF80_Dest *dest;          /* 0x34 */
    fn_1_9AF80_List *list;          /* 0x38 */
    void *unk_3C;
} fn_1_9AF80_Obj;

/* fn_1_9BBE4 walks these records by byte offset; the offsets follow the record's own layout */
enum fn_1_9AF80_ObjLayout {
    BO_MASK = (sptr)&((fn_1_9AF80_Obj *)0)->unk_4,
    BO_MODEL = (sptr)&((fn_1_9AF80_Obj *)0)->model,
    BO_POS = (sptr)&((fn_1_9AF80_Obj *)0)->pos,
    BO_ROT = (sptr)&((fn_1_9AF80_Obj *)0)->rot,
    BO_SCALE = (sptr)&((fn_1_9AF80_Obj *)0)->scale,
    BO_ALPHA = (sptr)&((fn_1_9AF80_Obj *)0)->alpha,
    BO_DEST = (sptr)&((fn_1_9AF80_Obj *)0)->dest,
    BO_LIST = (sptr)&((fn_1_9AF80_Obj *)0)->list,
    BO_MTX = (sptr)&((fn_1_9AF80_Obj *)0)->unk_3C,
    BO_SIZE = sizeof(fn_1_9AF80_Obj)
};

typedef struct {
    f32 x, y, z;
} fn_1_98E18_Vec;

typedef u32 (*FilterCallback)(u32, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

/* the course's group record (ColiGroup) at index 25/42 and a copy of its first element's third word */
typedef struct { u32 a; void *b; void *c; } BurnerResourceData;

typedef ColiGroup BurnerSavedResource;

#ifndef __MWERKS__
#include "rel/main_rel/data/lbl_1_data_2CB8C.h"
#include "rel/main_rel/data/lbl_1_data_2CBDC.h"
extern Data_lbl_1_data_2CBDC lbl_1_data_2CF08;  /* PAL's second burner: the USA lbl_1_data_2CBDC record under PAL's name */
typedef union { BurnerResourceData v; } BurnerResourceView;
typedef union { BurnerSavedResource v; } BurnerSavedView;
_Static_assert(sizeof(BurnerResourceData) <= sizeof(ColiElem)
    && __builtin_offsetof(BurnerResourceData, b) == __builtin_offsetof(ColiElem, unk_4)
    && __builtin_offsetof(BurnerResourceData, c) == __builtin_offsetof(ColiElem, unk_8), "burner element view");
#endif

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_D7724_Vec3Bits;

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} fn_1_9C724_Car;

typedef CarProgress fn_1_9C724_Progress;

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_555D0_Object;

extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_46DC4(const char *path);
#ifdef __MWERKS__
extern u8 fn_1_101348__fzgx_offset_0[];
extern u8 fn_1_1013A0__fzgx_offset_0[];
extern u8 fn_1_1013C0__fzgx_offset_0[];
extern u8 fn_1_1013C4__fzgx_offset_0[];
extern u8 fn_1_101400__fzgx_offset_0[];
extern u8 fn_1_101404__fzgx_offset_0[];
extern u8 fn_1_101424__fzgx_offset_0[];
extern u8 fn_1_101428__fzgx_offset_0[];
extern u8 fn_1_101448__fzgx_offset_0[];
extern u8 fn_1_10144C__fzgx_offset_0[];
extern u8 fn_1_101454__fzgx_offset_0[];
extern u8 fn_1_150500__fzgx_offset_0[];
extern u8 fn_1_150518__fzgx_offset_0[];
extern u8 fn_1_150570__fzgx_offset_0[];
extern u8 fn_1_150574__fzgx_offset_0[];
extern u8 fn_1_1505B4__fzgx_offset_0[];
extern u8 fn_1_150608__fzgx_offset_0[];
extern u8 fn_1_150650__fzgx_offset_0[];
extern u8 fn_1_151764__fzgx_offset_0[];
extern u8 fn_1_15176C__fzgx_offset_0[];
extern u8 fn_1_153988__fzgx_offset_0[];
extern u8 fn_1_15398C__fzgx_offset_0[];
extern u8 fn_1_1539D0__fzgx_offset_0[];
extern u8 fn_1_153A28__fzgx_offset_0[];
extern u8 fn_1_153AAC__fzgx_offset_0[];
extern u8 fn_1_153AB0__fzgx_offset_0[];
extern u8 fn_1_153AF4__fzgx_offset_0[];
extern u8 fn_1_1543E8__fzgx_offset_0[];
extern u8 fn_1_154410__fzgx_offset_0[];
extern u8 fn_1_1586A8__fzgx_offset_0[];
extern u8 fn_1_1586AC__fzgx_offset_0[];
extern u8 fn_1_158980__fzgx_offset_0[];
extern u8 fn_1_158984__fzgx_offset_0[];
extern u8 fn_1_15903C__fzgx_offset_0[];
extern u8 fn_1_159040__fzgx_offset_0[];
extern u8 fn_1_159060__fzgx_offset_0[];
extern u8 fn_1_159064__fzgx_offset_0[];
extern u8 fn_1_15906C__fzgx_offset_0[];
extern u8 fn_1_15B428__fzgx_offset_0[];
extern u8 fn_1_15B42C__fzgx_offset_0[];
extern u8 fn_1_15B4F8__fzgx_offset_0[];
extern u8 fn_1_15B4FC__fzgx_offset_0[];
extern u8 fn_1_15B51C__fzgx_offset_0[];
extern u8 fn_1_15B520__fzgx_offset_0[];
extern u8 fn_1_15B540__fzgx_offset_0[];
extern u8 fn_1_15B698__fzgx_offset_0[];
extern u8 fn_1_15B70C__fzgx_offset_0[];
extern u8 fn_1_D3C00__fzgx_offset_0[];
extern u8 fn_1_D3C04__fzgx_offset_0[];
extern u8 fn_1_D3C58__fzgx_offset_0[];
extern u8 fn_1_D3CF4__fzgx_offset_0[];
extern u8 fn_1_D3DDC__fzgx_offset_0[];
extern u8 fn_1_D3E08__fzgx_offset_0[];
extern u8 fn_1_D3E8C__fzgx_offset_0[];
extern u8 fn_1_D5C68__fzgx_offset_0[];
extern u8 fn_1_D5C70__fzgx_offset_0[];
extern u8 fn_1_D720C__fzgx_offset_0[];
extern u8 fn_1_D7274__fzgx_offset_0[];
extern u8 fn_1_D744C__fzgx_offset_0[];
extern u8 fn_1_D74C4__fzgx_offset_0[];
extern u8 fn_1_D75CC__fzgx_offset_0[];
extern u8 fn_1_D7688__fzgx_offset_0[];
extern u8 fn_1_D76EC__fzgx_offset_0[];
extern u8 fn_1_D8F4C__fzgx_offset_0[];
extern u8 fn_1_D8FC4__fzgx_offset_0[];
extern u8 fn_1_DA7B8__fzgx_offset_0[];
extern u8 fn_1_DA7E4__fzgx_offset_0[];
extern u8 fn_1_DA9F0__fzgx_offset_0[];
extern u8 fn_1_DAA34__fzgx_offset_0[];
extern u8 fn_1_DAA58__fzgx_offset_0[];
extern u8 fn_1_DAAC4__fzgx_offset_0[];
extern u8 fn_1_DAAF8__fzgx_offset_0[];
extern u8 fn_1_DAB5C__fzgx_offset_0[];
extern u8 fn_1_DABB4__fzgx_offset_0[];
extern u8 fn_1_DAD68__fzgx_offset_0[];
extern u8 fn_1_DAD6C__fzgx_offset_0[];
extern u8 fn_1_DADA8__fzgx_offset_0[];
extern u8 fn_1_DAE24__fzgx_offset_0[];
extern u8 fn_1_DAEF8__fzgx_offset_0[];
extern u8 fn_1_DAEFC__fzgx_offset_0[];
extern u8 fn_1_DAF90__fzgx_offset_0[];
extern u8 fn_1_DC1B8__fzgx_offset_0[];
extern u8 fn_1_DC1C0__fzgx_offset_0[];
extern u8 fn_1_DC204__fzgx_offset_0[];
extern u8 fn_1_DC208__fzgx_offset_0[];
extern u8 fn_1_DC264__fzgx_offset_0[];
extern u8 fn_1_DC268__fzgx_offset_0[];
extern u8 fn_1_DC2F8__fzgx_offset_0[];
extern u8 fn_1_DC33C__fzgx_offset_0[];
extern u8 fn_1_DC3A0__fzgx_offset_0[];
extern u8 fn_1_DCB9C__fzgx_offset_0[];
extern u8 fn_1_DCBF4__fzgx_offset_0[];
extern u8 fn_1_F5AAC__fzgx_offset_0[];
extern u8 fn_1_F5AB0__fzgx_offset_0[];
extern u8 fn_1_F5AEC__fzgx_offset_0[];
extern u8 fn_1_F5AF0__fzgx_offset_0[];
extern u8 fn_1_F5B38__fzgx_offset_0[];
extern u8 fn_1_F5B3C__fzgx_offset_0[];
extern u8 fn_1_F5B84__fzgx_offset_0[];
extern u8 fn_1_F70C0__fzgx_offset_0[];
extern u8 fn_1_F70C8__fzgx_offset_0[];
extern u8 fn_1_FA6C0__fzgx_offset_0[];
extern u8 fn_1_FA75C__fzgx_offset_0[];
extern u8 fn_1_FA82C__fzgx_offset_0[];
extern u8 fn_1_FA830__fzgx_offset_0[];
extern u8 fn_1_FA854__fzgx_offset_0[];
extern u8 fn_1_FA878__fzgx_offset_0[];
extern u8 fn_1_FA898__fzgx_offset_0[];
extern u8 fn_1_FB770__fzgx_offset_0[];
extern u8 fn_1_FB798__fzgx_offset_0[];
extern u8 fn_1_FE5E0__fzgx_offset_0[];
extern u8 fn_1_FE5E4__fzgx_offset_0[];
extern u8 fn_1_FE640__fzgx_offset_0[];
extern u8 fn_1_FE644__fzgx_offset_0[];
extern u8 fn_1_FE780__fzgx_offset_0[];
extern u8 fn_1_FE784__fzgx_offset_0[];
extern u8 fn_1_FE7D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E968__fzgx_offset_0[];
extern u8 lbl_1_data_1E974__fzgx_offset_0[];
extern u8 lbl_1_data_1E980__fzgx_offset_0[];
extern u8 lbl_1_data_1E98C__fzgx_offset_0[];
extern u8 lbl_1_data_1E998__fzgx_offset_0[];
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[];
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[];
extern u8 lbl_1_data_1EA04__fzgx_offset_0[];
extern u8 lbl_1_data_1EA10__fzgx_offset_0[];
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA34__fzgx_offset_0[];
extern u8 lbl_1_data_1EA40__fzgx_offset_0[];
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA58__fzgx_offset_0[];
extern u8 lbl_1_data_1EA64__fzgx_offset_0[];
extern u8 lbl_1_data_1ED48__fzgx_offset_0[];
extern u8 lbl_1_data_1ED54__fzgx_offset_0[];
extern u8 lbl_1_data_1ED60__fzgx_offset_0[];
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[];
extern u8 lbl_1_data_1ED78__fzgx_offset_0[];
extern u8 lbl_1_data_1ED84__fzgx_offset_0[];
extern u8 lbl_1_data_1ED90__fzgx_offset_0[];
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[];
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[];
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[];
extern u8 lbl_1_data_1EE08__fzgx_offset_0[];
extern u8 lbl_1_data_1EE14__fzgx_offset_0[];
extern u8 lbl_1_data_1EE20__fzgx_offset_0[];
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[];
extern u8 lbl_1_data_1EE38__fzgx_offset_0[];
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A10C__fzgx_offset_0[];
extern u8 lbl_1_data_2A13C__fzgx_offset_0[];
extern u8 lbl_1_data_2A144__fzgx_offset_0[];
extern u8 lbl_1_data_2A14C__fzgx_offset_0[];
extern u8 lbl_1_data_2A15C__fzgx_offset_0[];
extern u8 lbl_1_data_2A16C__fzgx_offset_0[];
extern u8 lbl_1_data_2A17C__fzgx_offset_0[];
extern u8 lbl_1_data_2A18C__fzgx_offset_0[];
extern u8 lbl_1_data_2A19C__fzgx_offset_0[];
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A200__fzgx_offset_0[];
extern u8 lbl_1_data_2A210__fzgx_offset_0[];
extern u8 lbl_1_data_2A21C__fzgx_offset_0[];
extern u8 lbl_1_data_2A228__fzgx_offset_0[];
extern u8 lbl_1_data_2A234__fzgx_offset_0[];
extern u8 lbl_1_data_2A240__fzgx_offset_0[];
extern u8 lbl_1_data_2A250__fzgx_offset_0[];
extern u8 lbl_1_data_2A260__fzgx_offset_0[];
extern u8 lbl_1_data_2A270__fzgx_offset_0[];
extern u8 lbl_1_data_2A280__fzgx_offset_0[];
extern u8 lbl_1_data_2A290__fzgx_offset_0[];
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A30C__fzgx_offset_0[];
extern u8 lbl_1_data_2A314__fzgx_offset_0[];
extern u8 lbl_1_data_2A31C__fzgx_offset_0[];
extern u8 lbl_1_data_2A32C__fzgx_offset_0[];
extern u8 lbl_1_data_2A33C__fzgx_offset_0[];
extern u8 lbl_1_data_2A34C__fzgx_offset_0[];
extern u8 lbl_1_data_2A35C__fzgx_offset_0[];
extern u8 lbl_1_data_2A37C__fzgx_offset_0[];
extern u8 lbl_1_data_2A384__fzgx_offset_0[];
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A40C__fzgx_offset_0[];
extern u8 lbl_1_data_2A41C__fzgx_offset_0[];
extern u8 lbl_1_data_2A444__fzgx_offset_0[];
extern u8 lbl_1_data_2A46C__fzgx_offset_0[];
extern u8 lbl_1_data_2A474__fzgx_offset_0[];
extern u8 lbl_1_data_2A47C__fzgx_offset_0[];
extern u8 lbl_1_data_2A484__fzgx_offset_0[];
extern u8 lbl_1_data_2A494__fzgx_offset_0[];
extern u8 lbl_1_data_2A49C__fzgx_offset_0[];
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[];
extern u8 lbl_1_data_2A508__fzgx_offset_0[];
extern u8 lbl_1_data_2A518__fzgx_offset_0[];
extern u8 lbl_1_data_2A528__fzgx_offset_0[];
extern u8 lbl_1_data_2A530__fzgx_offset_0[];
extern u8 lbl_1_data_2A538__fzgx_offset_0[];
extern u8 lbl_1_data_2A544__fzgx_offset_0[];
extern u8 lbl_1_data_2A55C__fzgx_offset_0[];
extern u8 lbl_1_data_2A570__fzgx_offset_0[];
extern u8 lbl_1_data_2A580__fzgx_offset_0[];
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A608__fzgx_offset_0[];
extern u8 lbl_1_data_2A618__fzgx_offset_0[];
extern u8 lbl_1_data_2A624__fzgx_offset_0[];
extern u8 lbl_1_data_2A62C__fzgx_offset_0[];
extern u8 lbl_1_data_2A664__fzgx_offset_0[];
extern u8 lbl_1_data_2A66C__fzgx_offset_0[];
extern u8 lbl_1_data_2A674__fzgx_offset_0[];
extern u8 lbl_1_data_2A684__fzgx_offset_0[];
extern u8 lbl_1_data_2A690__fzgx_offset_0[];
extern u8 lbl_1_data_2A69C__fzgx_offset_0[];
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[];
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A700__fzgx_offset_0[];
extern u8 lbl_1_data_2A70C__fzgx_offset_0[];
extern u8 lbl_1_data_2A718__fzgx_offset_0[];
extern u8 lbl_1_data_2A724__fzgx_offset_0[];
extern u8 lbl_1_data_2A730__fzgx_offset_0[];
extern u8 lbl_1_data_2A740__fzgx_offset_0[];
extern u8 lbl_1_data_2A74C__fzgx_offset_0[];
extern u8 lbl_1_data_2A758__fzgx_offset_0[];
extern u8 lbl_1_data_2A764__fzgx_offset_0[];
extern u8 lbl_1_data_2A774__fzgx_offset_0[];
extern u8 lbl_1_data_2A980__fzgx_offset_0[];
extern u8 lbl_1_data_2A988__fzgx_offset_0[];
extern u8 lbl_1_data_2A994__fzgx_offset_0[];
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[];
extern u8 lbl_1_data_2AA04__fzgx_offset_0[];
extern u8 lbl_1_data_2AA14__fzgx_offset_0[];
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[];
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[];
extern u8 lbl_1_data_2AABC__fzgx_offset_0[];
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[];
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[];
extern u8 lbl_1_data_2AB08__fzgx_offset_0[];
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB40__fzgx_offset_0[];
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[];
extern u8 lbl_1_data_2AECC__fzgx_offset_0[];
extern u8 lbl_1_data_2AED4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[];
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[];
extern u8 lbl_1_data_2AF04__fzgx_offset_0[];
extern u8 lbl_1_data_2AF10__fzgx_offset_0[];
extern u8 lbl_1_data_2AF18__fzgx_offset_0[];
extern u8 lbl_1_data_2AF20__fzgx_offset_0[];
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF34__fzgx_offset_0[];
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF44__fzgx_offset_0[];
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF54__fzgx_offset_0[];
extern u8 lbl_1_data_2AF60__fzgx_offset_0[];
extern u8 lbl_1_data_2AF68__fzgx_offset_0[];
extern u8 lbl_1_data_2B15C__fzgx_offset_0[];
extern u8 lbl_1_data_2B160__fzgx_offset_0[];
extern u8 lbl_1_data_2B16C__fzgx_offset_0[];
extern u8 lbl_1_data_2B178__fzgx_offset_0[];
extern u8 lbl_1_data_2B184__fzgx_offset_0[];
extern u8 lbl_1_data_2B190__fzgx_offset_0[];
extern u8 lbl_1_data_2B19C__fzgx_offset_0[];
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B208__fzgx_offset_0[];
extern u8 lbl_1_data_2B218__fzgx_offset_0[];
extern u8 lbl_1_data_2B220__fzgx_offset_0[];
extern u8 lbl_1_data_2B230__fzgx_offset_0[];
extern u8 lbl_1_data_2B240__fzgx_offset_0[];
extern u8 lbl_1_data_2B248__fzgx_offset_0[];
extern u8 lbl_1_data_2B258__fzgx_offset_0[];
extern u8 lbl_1_data_2B268__fzgx_offset_0[];
extern u8 lbl_1_data_2B274__fzgx_offset_0[];
extern u8 lbl_1_data_2B284__fzgx_offset_0[];
extern u8 lbl_1_data_2B294__fzgx_offset_0[];
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B474__fzgx_offset_0[];
extern u8 lbl_1_data_2B47C__fzgx_offset_0[];
extern u8 lbl_1_data_2B48C__fzgx_offset_0[];
extern u8 lbl_1_data_2B49C__fzgx_offset_0[];
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B50C__fzgx_offset_0[];
extern u8 lbl_1_data_2B520__fzgx_offset_0[];
extern u8 lbl_1_data_2B530__fzgx_offset_0[];
extern u8 lbl_1_data_2B540__fzgx_offset_0[];
extern u8 lbl_1_data_2B550__fzgx_offset_0[];
extern u8 lbl_1_data_2B560__fzgx_offset_0[];
extern u8 lbl_1_data_2B574__fzgx_offset_0[];
extern u8 lbl_1_data_2B584__fzgx_offset_0[];
extern u8 lbl_1_data_2B594__fzgx_offset_0[];
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B604__fzgx_offset_0[];
extern u8 lbl_1_data_2B614__fzgx_offset_0[];
extern u8 lbl_1_data_2B624__fzgx_offset_0[];
extern u8 lbl_1_data_2B634__fzgx_offset_0[];
extern u8 lbl_1_data_2B644__fzgx_offset_0[];
extern u8 lbl_1_data_2B654__fzgx_offset_0[];
extern u8 lbl_1_data_2B664__fzgx_offset_0[];
extern u8 lbl_1_data_2B678__fzgx_offset_0[];
extern u8 lbl_1_data_2B68C__fzgx_offset_0[];
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[];
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2B708__fzgx_offset_0[];
extern u8 lbl_1_data_2B718__fzgx_offset_0[];
extern u8 lbl_1_data_2B728__fzgx_offset_0[];
extern u8 lbl_1_data_2B738__fzgx_offset_0[];
extern u8 lbl_1_data_2B748__fzgx_offset_0[];
extern u8 lbl_1_data_2B758__fzgx_offset_0[];
extern u8 lbl_1_data_2B768__fzgx_offset_0[];
extern u8 lbl_1_data_2B77C__fzgx_offset_0[];
extern u8 lbl_1_data_2B790__fzgx_offset_0[];
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B808__fzgx_offset_0[];
extern u8 lbl_1_data_2B81C__fzgx_offset_0[];
extern u8 lbl_1_data_2B830__fzgx_offset_0[];
extern u8 lbl_1_data_2B840__fzgx_offset_0[];
extern u8 lbl_1_data_2B850__fzgx_offset_0[];
extern u8 lbl_1_data_2B860__fzgx_offset_0[];
extern u8 lbl_1_data_2B870__fzgx_offset_0[];
extern u8 lbl_1_data_2B884__fzgx_offset_0[];
extern u8 lbl_1_data_2B894__fzgx_offset_0[];
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B900__fzgx_offset_0[];
extern u8 lbl_1_data_2B914__fzgx_offset_0[];
extern u8 lbl_1_data_2B928__fzgx_offset_0[];
extern u8 lbl_1_data_2B93C__fzgx_offset_0[];
extern u8 lbl_1_data_2B948__fzgx_offset_0[];
extern u8 lbl_1_data_2B954__fzgx_offset_0[];
extern u8 lbl_1_data_2B960__fzgx_offset_0[];
extern u8 lbl_1_data_2B96C__fzgx_offset_0[];
extern u8 lbl_1_data_2B97C__fzgx_offset_0[];
extern u8 lbl_1_data_2B990__fzgx_offset_0[];
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[];
extern u8 lbl_1_data_2BA04__fzgx_offset_0[];
extern u8 lbl_1_data_2BA18__fzgx_offset_0[];
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA40__fzgx_offset_0[];
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA58__fzgx_offset_0[];
extern u8 lbl_1_data_2BA64__fzgx_offset_0[];
extern u8 lbl_1_data_2BA70__fzgx_offset_0[];
extern u8 lbl_1_data_2BA80__fzgx_offset_0[];
extern u8 lbl_1_data_2BA94__fzgx_offset_0[];
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[];
extern u8 lbl_1_data_2BABC__fzgx_offset_0[];
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[];
extern u8 lbl_1_data_2BB10__fzgx_offset_0[];
extern u8 lbl_1_data_2BB24__fzgx_offset_0[];
extern u8 lbl_1_data_2BB38__fzgx_offset_0[];
extern u8 lbl_1_data_2BB48__fzgx_offset_0[];
extern u8 lbl_1_data_2BB58__fzgx_offset_0[];
extern u8 lbl_1_data_2BB68__fzgx_offset_0[];
extern u8 lbl_1_data_2BB78__fzgx_offset_0[];
extern u8 lbl_1_data_2BB88__fzgx_offset_0[];
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[];
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[];
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[];
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[];
extern u8 lbl_1_data_2BC00__fzgx_offset_0[];
extern u8 lbl_1_data_2BC14__fzgx_offset_0[];
extern u8 lbl_1_data_2BC28__fzgx_offset_0[];
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[];
extern u8 lbl_1_data_2BC50__fzgx_offset_0[];
extern u8 lbl_1_data_2BC64__fzgx_offset_0[];
extern u8 lbl_1_data_2BC78__fzgx_offset_0[];
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[];
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[];
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[];
extern u8 lbl_1_data_2BD00__fzgx_offset_0[];
extern u8 lbl_1_data_2BD10__fzgx_offset_0[];
extern u8 lbl_1_data_2BD20__fzgx_offset_0[];
extern u8 lbl_1_data_2BD30__fzgx_offset_0[];
extern u8 lbl_1_data_2BD40__fzgx_offset_0[];
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[];
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[];
extern u8 lbl_1_data_2C804__fzgx_offset_0[];
extern u8 lbl_1_data_2C80C__fzgx_offset_0[];
extern u8 lbl_1_data_2C818__fzgx_offset_0[];
extern u8 lbl_1_data_2C824__fzgx_offset_0[];
extern u8 lbl_1_data_2C86C__fzgx_offset_0[];
extern u8 lbl_1_data_2C870__fzgx_offset_0[];
extern u8 lbl_1_data_2C890__fzgx_offset_0[];
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[];
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[];
#else
extern u8 fn_1_101348__fzgx_offset_0[] __asm__("fn_1_101348");
extern u8 fn_1_1013A0__fzgx_offset_0[] __asm__("fn_1_1013A0");
extern u8 fn_1_1013C0__fzgx_offset_0[] __asm__("fn_1_1013C0");
extern u8 fn_1_1013C4__fzgx_offset_0[] __asm__("fn_1_1013C4");
extern u8 fn_1_101400__fzgx_offset_0[] __asm__("fn_1_101400");
extern u8 fn_1_101404__fzgx_offset_0[] __asm__("fn_1_101404");
extern u8 fn_1_101424__fzgx_offset_0[] __asm__("fn_1_101424");
extern u8 fn_1_101428__fzgx_offset_0[] __asm__("fn_1_101428");
extern u8 fn_1_101448__fzgx_offset_0[] __asm__("fn_1_101448");
extern u8 fn_1_10144C__fzgx_offset_0[] __asm__("fn_1_10144C");
extern u8 fn_1_101454__fzgx_offset_0[] __asm__("fn_1_101454");
extern u8 fn_1_150500__fzgx_offset_0[] __asm__("fn_1_150500");
extern u8 fn_1_150518__fzgx_offset_0[] __asm__("fn_1_150518");
extern u8 fn_1_150570__fzgx_offset_0[] __asm__("fn_1_150570");
extern u8 fn_1_150574__fzgx_offset_0[] __asm__("fn_1_150574");
extern u8 fn_1_1505B4__fzgx_offset_0[] __asm__("fn_1_1505B4");
extern u8 fn_1_150608__fzgx_offset_0[] __asm__("fn_1_150608");
extern u8 fn_1_150650__fzgx_offset_0[] __asm__("fn_1_150650");
extern u8 fn_1_151764__fzgx_offset_0[] __asm__("fn_1_151764");
extern u8 fn_1_15176C__fzgx_offset_0[] __asm__("fn_1_15176C");
extern u8 fn_1_153988__fzgx_offset_0[] __asm__("fn_1_153988");
extern u8 fn_1_15398C__fzgx_offset_0[] __asm__("fn_1_15398C");
extern u8 fn_1_1539D0__fzgx_offset_0[] __asm__("fn_1_1539D0");
extern u8 fn_1_153A28__fzgx_offset_0[] __asm__("fn_1_153A28");
extern u8 fn_1_153AAC__fzgx_offset_0[] __asm__("fn_1_153AAC");
extern u8 fn_1_153AB0__fzgx_offset_0[] __asm__("fn_1_153AB0");
extern u8 fn_1_153AF4__fzgx_offset_0[] __asm__("fn_1_153AF4");
extern u8 fn_1_1543E8__fzgx_offset_0[] __asm__("fn_1_1543E8");
extern u8 fn_1_154410__fzgx_offset_0[] __asm__("fn_1_154410");
extern u8 fn_1_1586A8__fzgx_offset_0[] __asm__("fn_1_1586A8");
extern u8 fn_1_1586AC__fzgx_offset_0[] __asm__("fn_1_1586AC");
extern u8 fn_1_158980__fzgx_offset_0[] __asm__("fn_1_158980");
extern u8 fn_1_158984__fzgx_offset_0[] __asm__("fn_1_158984");
extern u8 fn_1_15903C__fzgx_offset_0[] __asm__("fn_1_15903C");
extern u8 fn_1_159040__fzgx_offset_0[] __asm__("fn_1_159040");
extern u8 fn_1_159060__fzgx_offset_0[] __asm__("fn_1_159060");
extern u8 fn_1_159064__fzgx_offset_0[] __asm__("fn_1_159064");
extern u8 fn_1_15906C__fzgx_offset_0[] __asm__("fn_1_15906C");
extern u8 fn_1_15B428__fzgx_offset_0[] __asm__("fn_1_15B428");
extern u8 fn_1_15B42C__fzgx_offset_0[] __asm__("fn_1_15B42C");
extern u8 fn_1_15B4F8__fzgx_offset_0[] __asm__("fn_1_15B4F8");
extern u8 fn_1_15B4FC__fzgx_offset_0[] __asm__("fn_1_15B4FC");
extern u8 fn_1_15B51C__fzgx_offset_0[] __asm__("fn_1_15B51C");
extern u8 fn_1_15B520__fzgx_offset_0[] __asm__("fn_1_15B520");
extern u8 fn_1_15B540__fzgx_offset_0[] __asm__("fn_1_15B540");
extern u8 fn_1_15B698__fzgx_offset_0[] __asm__("fn_1_15B698");
extern u8 fn_1_15B70C__fzgx_offset_0[] __asm__("fn_1_15B70C");
extern u8 fn_1_D3C00__fzgx_offset_0[] __asm__("fn_1_D3C00");
extern u8 fn_1_D3C04__fzgx_offset_0[] __asm__("fn_1_D3C04");
extern u8 fn_1_D3C58__fzgx_offset_0[] __asm__("fn_1_D3C58");
extern u8 fn_1_D3CF4__fzgx_offset_0[] __asm__("fn_1_D3CF4");
extern u8 fn_1_D3DDC__fzgx_offset_0[] __asm__("fn_1_D3DDC");
extern u8 fn_1_D3E08__fzgx_offset_0[] __asm__("fn_1_D3E08");
extern u8 fn_1_D3E8C__fzgx_offset_0[] __asm__("fn_1_D3E8C");
extern u8 fn_1_D5C68__fzgx_offset_0[] __asm__("fn_1_D5C68");
extern u8 fn_1_D5C70__fzgx_offset_0[] __asm__("fn_1_D5C70");
extern u8 fn_1_D720C__fzgx_offset_0[] __asm__("fn_1_D720C");
extern u8 fn_1_D7274__fzgx_offset_0[] __asm__("fn_1_D7274");
extern u8 fn_1_D744C__fzgx_offset_0[] __asm__("fn_1_D744C");
extern u8 fn_1_D74C4__fzgx_offset_0[] __asm__("fn_1_D74C4");
extern u8 fn_1_D75CC__fzgx_offset_0[] __asm__("fn_1_D75CC");
extern u8 fn_1_D7688__fzgx_offset_0[] __asm__("fn_1_D7688");
extern u8 fn_1_D76EC__fzgx_offset_0[] __asm__("fn_1_D76EC");
extern u8 fn_1_D8F4C__fzgx_offset_0[] __asm__("fn_1_D8F4C");
extern u8 fn_1_D8FC4__fzgx_offset_0[] __asm__("fn_1_D8FC4");
extern u8 fn_1_DA7B8__fzgx_offset_0[] __asm__("fn_1_DA7B8");
extern u8 fn_1_DA7E4__fzgx_offset_0[] __asm__("fn_1_DA7E4");
extern u8 fn_1_DA9F0__fzgx_offset_0[] __asm__("fn_1_DA9F0");
extern u8 fn_1_DAA34__fzgx_offset_0[] __asm__("fn_1_DAA34");
extern u8 fn_1_DAA58__fzgx_offset_0[] __asm__("fn_1_DAA58");
extern u8 fn_1_DAAC4__fzgx_offset_0[] __asm__("fn_1_DAAC4");
extern u8 fn_1_DAAF8__fzgx_offset_0[] __asm__("fn_1_DAAF8");
extern u8 fn_1_DAB5C__fzgx_offset_0[] __asm__("fn_1_DAB5C");
extern u8 fn_1_DABB4__fzgx_offset_0[] __asm__("fn_1_DABB4");
extern u8 fn_1_DAD68__fzgx_offset_0[] __asm__("fn_1_DAD68");
extern u8 fn_1_DAD6C__fzgx_offset_0[] __asm__("fn_1_DAD6C");
extern u8 fn_1_DADA8__fzgx_offset_0[] __asm__("fn_1_DADA8");
extern u8 fn_1_DAE24__fzgx_offset_0[] __asm__("fn_1_DAE24");
extern u8 fn_1_DAEF8__fzgx_offset_0[] __asm__("fn_1_DAEF8");
extern u8 fn_1_DAEFC__fzgx_offset_0[] __asm__("fn_1_DAEFC");
extern u8 fn_1_DAF90__fzgx_offset_0[] __asm__("fn_1_DAF90");
extern u8 fn_1_DC1B8__fzgx_offset_0[] __asm__("fn_1_DC1B8");
extern u8 fn_1_DC1C0__fzgx_offset_0[] __asm__("fn_1_DC1C0");
extern u8 fn_1_DC204__fzgx_offset_0[] __asm__("fn_1_DC204");
extern u8 fn_1_DC208__fzgx_offset_0[] __asm__("fn_1_DC208");
extern u8 fn_1_DC264__fzgx_offset_0[] __asm__("fn_1_DC264");
extern u8 fn_1_DC268__fzgx_offset_0[] __asm__("fn_1_DC268");
extern u8 fn_1_DC2F8__fzgx_offset_0[] __asm__("fn_1_DC2F8");
extern u8 fn_1_DC33C__fzgx_offset_0[] __asm__("fn_1_DC33C");
extern u8 fn_1_DC3A0__fzgx_offset_0[] __asm__("fn_1_DC3A0");
extern u8 fn_1_DCB9C__fzgx_offset_0[] __asm__("fn_1_DCB9C");
extern u8 fn_1_DCBF4__fzgx_offset_0[] __asm__("fn_1_DCBF4");
extern u8 fn_1_F5AAC__fzgx_offset_0[] __asm__("fn_1_F5AAC");
extern u8 fn_1_F5AB0__fzgx_offset_0[] __asm__("fn_1_F5AB0");
extern u8 fn_1_F5AEC__fzgx_offset_0[] __asm__("fn_1_F5AEC");
extern u8 fn_1_F5AF0__fzgx_offset_0[] __asm__("fn_1_F5AF0");
extern u8 fn_1_F5B38__fzgx_offset_0[] __asm__("fn_1_F5B38");
extern u8 fn_1_F5B3C__fzgx_offset_0[] __asm__("fn_1_F5B3C");
extern u8 fn_1_F5B84__fzgx_offset_0[] __asm__("fn_1_F5B84");
extern u8 fn_1_F70C0__fzgx_offset_0[] __asm__("fn_1_F70C0");
extern u8 fn_1_F70C8__fzgx_offset_0[] __asm__("fn_1_F70C8");
extern u8 fn_1_FA6C0__fzgx_offset_0[] __asm__("fn_1_FA6C0");
extern u8 fn_1_FA75C__fzgx_offset_0[] __asm__("fn_1_FA75C");
extern u8 fn_1_FA82C__fzgx_offset_0[] __asm__("fn_1_FA82C");
extern u8 fn_1_FA830__fzgx_offset_0[] __asm__("fn_1_FA830");
extern u8 fn_1_FA854__fzgx_offset_0[] __asm__("fn_1_FA854");
extern u8 fn_1_FA878__fzgx_offset_0[] __asm__("fn_1_FA878");
extern u8 fn_1_FA898__fzgx_offset_0[] __asm__("fn_1_FA898");
extern u8 fn_1_FB770__fzgx_offset_0[] __asm__("fn_1_FB770");
extern u8 fn_1_FB798__fzgx_offset_0[] __asm__("fn_1_FB798");
extern u8 fn_1_FE5E0__fzgx_offset_0[] __asm__("fn_1_FE5E0");
extern u8 fn_1_FE5E4__fzgx_offset_0[] __asm__("fn_1_FE5E4");
extern u8 fn_1_FE640__fzgx_offset_0[] __asm__("fn_1_FE640");
extern u8 fn_1_FE644__fzgx_offset_0[] __asm__("fn_1_FE644");
extern u8 fn_1_FE780__fzgx_offset_0[] __asm__("fn_1_FE780");
extern u8 fn_1_FE784__fzgx_offset_0[] __asm__("fn_1_FE784");
extern u8 fn_1_FE7D4__fzgx_offset_0[] __asm__("fn_1_FE7D4");
extern u8 lbl_1_data_1E968__fzgx_offset_0[] __asm__("lbl_1_data_1E968");
extern u8 lbl_1_data_1E974__fzgx_offset_0[] __asm__("lbl_1_data_1E974");
extern u8 lbl_1_data_1E980__fzgx_offset_0[] __asm__("lbl_1_data_1E980");
extern u8 lbl_1_data_1E98C__fzgx_offset_0[] __asm__("lbl_1_data_1E98C");
extern u8 lbl_1_data_1E998__fzgx_offset_0[] __asm__("lbl_1_data_1E998");
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[] __asm__("lbl_1_data_1E9A4");
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[] __asm__("lbl_1_data_1E9B0");
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[] __asm__("lbl_1_data_1E9BC");
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[] __asm__("lbl_1_data_1E9C8");
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[] __asm__("lbl_1_data_1E9D4");
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[] __asm__("lbl_1_data_1E9E0");
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[] __asm__("lbl_1_data_1E9EC");
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[] __asm__("lbl_1_data_1E9F8");
extern u8 lbl_1_data_1EA04__fzgx_offset_0[] __asm__("lbl_1_data_1EA04");
extern u8 lbl_1_data_1EA10__fzgx_offset_0[] __asm__("lbl_1_data_1EA10");
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[] __asm__("lbl_1_data_1EA1C");
extern u8 lbl_1_data_1EA34__fzgx_offset_0[] __asm__("lbl_1_data_1EA34");
extern u8 lbl_1_data_1EA40__fzgx_offset_0[] __asm__("lbl_1_data_1EA40");
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[] __asm__("lbl_1_data_1EA4C");
extern u8 lbl_1_data_1EA58__fzgx_offset_0[] __asm__("lbl_1_data_1EA58");
extern u8 lbl_1_data_1EA64__fzgx_offset_0[] __asm__("lbl_1_data_1EA64");
extern u8 lbl_1_data_1ED48__fzgx_offset_0[] __asm__("lbl_1_data_1ED48");
extern u8 lbl_1_data_1ED54__fzgx_offset_0[] __asm__("lbl_1_data_1ED54");
extern u8 lbl_1_data_1ED60__fzgx_offset_0[] __asm__("lbl_1_data_1ED60");
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[] __asm__("lbl_1_data_1ED6C");
extern u8 lbl_1_data_1ED78__fzgx_offset_0[] __asm__("lbl_1_data_1ED78");
extern u8 lbl_1_data_1ED84__fzgx_offset_0[] __asm__("lbl_1_data_1ED84");
extern u8 lbl_1_data_1ED90__fzgx_offset_0[] __asm__("lbl_1_data_1ED90");
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[] __asm__("lbl_1_data_1ED9C");
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[] __asm__("lbl_1_data_1EDA8");
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[] __asm__("lbl_1_data_1EDB4");
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[] __asm__("lbl_1_data_1EDC0");
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[] __asm__("lbl_1_data_1EDCC");
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[] __asm__("lbl_1_data_1EDD8");
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[] __asm__("lbl_1_data_1EDE4");
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[] __asm__("lbl_1_data_1EDF0");
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[] __asm__("lbl_1_data_1EDFC");
extern u8 lbl_1_data_1EE08__fzgx_offset_0[] __asm__("lbl_1_data_1EE08");
extern u8 lbl_1_data_1EE14__fzgx_offset_0[] __asm__("lbl_1_data_1EE14");
extern u8 lbl_1_data_1EE20__fzgx_offset_0[] __asm__("lbl_1_data_1EE20");
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[] __asm__("lbl_1_data_1EE2C");
extern u8 lbl_1_data_1EE38__fzgx_offset_0[] __asm__("lbl_1_data_1EE38");
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[] __asm__("lbl_1_data_2A0C0");
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[] __asm__("lbl_1_data_2A0D0");
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[] __asm__("lbl_1_data_2A0E0");
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[] __asm__("lbl_1_data_2A0EC");
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[] __asm__("lbl_1_data_2A0F8");
extern u8 lbl_1_data_2A10C__fzgx_offset_0[] __asm__("lbl_1_data_2A10C");
extern u8 lbl_1_data_2A13C__fzgx_offset_0[] __asm__("lbl_1_data_2A13C");
extern u8 lbl_1_data_2A144__fzgx_offset_0[] __asm__("lbl_1_data_2A144");
extern u8 lbl_1_data_2A14C__fzgx_offset_0[] __asm__("lbl_1_data_2A14C");
extern u8 lbl_1_data_2A15C__fzgx_offset_0[] __asm__("lbl_1_data_2A15C");
extern u8 lbl_1_data_2A16C__fzgx_offset_0[] __asm__("lbl_1_data_2A16C");
extern u8 lbl_1_data_2A17C__fzgx_offset_0[] __asm__("lbl_1_data_2A17C");
extern u8 lbl_1_data_2A18C__fzgx_offset_0[] __asm__("lbl_1_data_2A18C");
extern u8 lbl_1_data_2A19C__fzgx_offset_0[] __asm__("lbl_1_data_2A19C");
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[] __asm__("lbl_1_data_2A1AC");
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[] __asm__("lbl_1_data_2A1FC");
extern u8 lbl_1_data_2A200__fzgx_offset_0[] __asm__("lbl_1_data_2A200");
extern u8 lbl_1_data_2A210__fzgx_offset_0[] __asm__("lbl_1_data_2A210");
extern u8 lbl_1_data_2A21C__fzgx_offset_0[] __asm__("lbl_1_data_2A21C");
extern u8 lbl_1_data_2A228__fzgx_offset_0[] __asm__("lbl_1_data_2A228");
extern u8 lbl_1_data_2A234__fzgx_offset_0[] __asm__("lbl_1_data_2A234");
extern u8 lbl_1_data_2A240__fzgx_offset_0[] __asm__("lbl_1_data_2A240");
extern u8 lbl_1_data_2A250__fzgx_offset_0[] __asm__("lbl_1_data_2A250");
extern u8 lbl_1_data_2A260__fzgx_offset_0[] __asm__("lbl_1_data_2A260");
extern u8 lbl_1_data_2A270__fzgx_offset_0[] __asm__("lbl_1_data_2A270");
extern u8 lbl_1_data_2A280__fzgx_offset_0[] __asm__("lbl_1_data_2A280");
extern u8 lbl_1_data_2A290__fzgx_offset_0[] __asm__("lbl_1_data_2A290");
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[] __asm__("lbl_1_data_2A2A0");
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[] __asm__("lbl_1_data_2A2AC");
extern u8 lbl_1_data_2A30C__fzgx_offset_0[] __asm__("lbl_1_data_2A30C");
extern u8 lbl_1_data_2A314__fzgx_offset_0[] __asm__("lbl_1_data_2A314");
extern u8 lbl_1_data_2A31C__fzgx_offset_0[] __asm__("lbl_1_data_2A31C");
extern u8 lbl_1_data_2A32C__fzgx_offset_0[] __asm__("lbl_1_data_2A32C");
extern u8 lbl_1_data_2A33C__fzgx_offset_0[] __asm__("lbl_1_data_2A33C");
extern u8 lbl_1_data_2A34C__fzgx_offset_0[] __asm__("lbl_1_data_2A34C");
extern u8 lbl_1_data_2A35C__fzgx_offset_0[] __asm__("lbl_1_data_2A35C");
extern u8 lbl_1_data_2A37C__fzgx_offset_0[] __asm__("lbl_1_data_2A37C");
extern u8 lbl_1_data_2A384__fzgx_offset_0[] __asm__("lbl_1_data_2A384");
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[] __asm__("lbl_1_data_2A3B4");
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[] __asm__("lbl_1_data_2A3C4");
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[] __asm__("lbl_1_data_2A3CC");
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[] __asm__("lbl_1_data_2A3DC");
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[] __asm__("lbl_1_data_2A3EC");
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[] __asm__("lbl_1_data_2A3FC");
extern u8 lbl_1_data_2A40C__fzgx_offset_0[] __asm__("lbl_1_data_2A40C");
extern u8 lbl_1_data_2A41C__fzgx_offset_0[] __asm__("lbl_1_data_2A41C");
extern u8 lbl_1_data_2A444__fzgx_offset_0[] __asm__("lbl_1_data_2A444");
extern u8 lbl_1_data_2A46C__fzgx_offset_0[] __asm__("lbl_1_data_2A46C");
extern u8 lbl_1_data_2A474__fzgx_offset_0[] __asm__("lbl_1_data_2A474");
extern u8 lbl_1_data_2A47C__fzgx_offset_0[] __asm__("lbl_1_data_2A47C");
extern u8 lbl_1_data_2A484__fzgx_offset_0[] __asm__("lbl_1_data_2A484");
extern u8 lbl_1_data_2A494__fzgx_offset_0[] __asm__("lbl_1_data_2A494");
extern u8 lbl_1_data_2A49C__fzgx_offset_0[] __asm__("lbl_1_data_2A49C");
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[] __asm__("lbl_1_data_2A4B4");
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[] __asm__("lbl_1_data_2A4C0");
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[] __asm__("lbl_1_data_2A4D4");
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[] __asm__("lbl_1_data_2A4E8");
extern u8 lbl_1_data_2A508__fzgx_offset_0[] __asm__("lbl_1_data_2A508");
extern u8 lbl_1_data_2A518__fzgx_offset_0[] __asm__("lbl_1_data_2A518");
extern u8 lbl_1_data_2A528__fzgx_offset_0[] __asm__("lbl_1_data_2A528");
extern u8 lbl_1_data_2A530__fzgx_offset_0[] __asm__("lbl_1_data_2A530");
extern u8 lbl_1_data_2A538__fzgx_offset_0[] __asm__("lbl_1_data_2A538");
extern u8 lbl_1_data_2A544__fzgx_offset_0[] __asm__("lbl_1_data_2A544");
extern u8 lbl_1_data_2A55C__fzgx_offset_0[] __asm__("lbl_1_data_2A55C");
extern u8 lbl_1_data_2A570__fzgx_offset_0[] __asm__("lbl_1_data_2A570");
extern u8 lbl_1_data_2A580__fzgx_offset_0[] __asm__("lbl_1_data_2A580");
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[] __asm__("lbl_1_data_2A5D0");
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[] __asm__("lbl_1_data_2A5DC");
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[] __asm__("lbl_1_data_2A5EC");
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[] __asm__("lbl_1_data_2A5F8");
extern u8 lbl_1_data_2A608__fzgx_offset_0[] __asm__("lbl_1_data_2A608");
extern u8 lbl_1_data_2A618__fzgx_offset_0[] __asm__("lbl_1_data_2A618");
extern u8 lbl_1_data_2A624__fzgx_offset_0[] __asm__("lbl_1_data_2A624");
extern u8 lbl_1_data_2A62C__fzgx_offset_0[] __asm__("lbl_1_data_2A62C");
extern u8 lbl_1_data_2A664__fzgx_offset_0[] __asm__("lbl_1_data_2A664");
extern u8 lbl_1_data_2A66C__fzgx_offset_0[] __asm__("lbl_1_data_2A66C");
extern u8 lbl_1_data_2A674__fzgx_offset_0[] __asm__("lbl_1_data_2A674");
extern u8 lbl_1_data_2A684__fzgx_offset_0[] __asm__("lbl_1_data_2A684");
extern u8 lbl_1_data_2A690__fzgx_offset_0[] __asm__("lbl_1_data_2A690");
extern u8 lbl_1_data_2A69C__fzgx_offset_0[] __asm__("lbl_1_data_2A69C");
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[] __asm__("lbl_1_data_2A6A8");
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[] __asm__("lbl_1_data_2A6B4");
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[] __asm__("lbl_1_data_2A6C0");
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[] __asm__("lbl_1_data_2A6F0");
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[] __asm__("lbl_1_data_2A6F8");
extern u8 lbl_1_data_2A700__fzgx_offset_0[] __asm__("lbl_1_data_2A700");
extern u8 lbl_1_data_2A70C__fzgx_offset_0[] __asm__("lbl_1_data_2A70C");
extern u8 lbl_1_data_2A718__fzgx_offset_0[] __asm__("lbl_1_data_2A718");
extern u8 lbl_1_data_2A724__fzgx_offset_0[] __asm__("lbl_1_data_2A724");
extern u8 lbl_1_data_2A730__fzgx_offset_0[] __asm__("lbl_1_data_2A730");
extern u8 lbl_1_data_2A740__fzgx_offset_0[] __asm__("lbl_1_data_2A740");
extern u8 lbl_1_data_2A74C__fzgx_offset_0[] __asm__("lbl_1_data_2A74C");
extern u8 lbl_1_data_2A758__fzgx_offset_0[] __asm__("lbl_1_data_2A758");
extern u8 lbl_1_data_2A764__fzgx_offset_0[] __asm__("lbl_1_data_2A764");
extern u8 lbl_1_data_2A774__fzgx_offset_0[] __asm__("lbl_1_data_2A774");
extern u8 lbl_1_data_2A980__fzgx_offset_0[] __asm__("lbl_1_data_2A980");
extern u8 lbl_1_data_2A988__fzgx_offset_0[] __asm__("lbl_1_data_2A988");
extern u8 lbl_1_data_2A994__fzgx_offset_0[] __asm__("lbl_1_data_2A994");
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[] __asm__("lbl_1_data_2A9A0");
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[] __asm__("lbl_1_data_2A9AC");
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[] __asm__("lbl_1_data_2A9B8");
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[] __asm__("lbl_1_data_2A9C4");
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[] __asm__("lbl_1_data_2A9D0");
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[] __asm__("lbl_1_data_2A9DC");
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[] __asm__("lbl_1_data_2A9EC");
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[] __asm__("lbl_1_data_2A9F8");
extern u8 lbl_1_data_2AA04__fzgx_offset_0[] __asm__("lbl_1_data_2AA04");
extern u8 lbl_1_data_2AA14__fzgx_offset_0[] __asm__("lbl_1_data_2AA14");
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[] __asm__("lbl_1_data_2AA7C");
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[] __asm__("lbl_1_data_2AA8C");
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[] __asm__("lbl_1_data_2AA9C");
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[] __asm__("lbl_1_data_2AAAC");
extern u8 lbl_1_data_2AABC__fzgx_offset_0[] __asm__("lbl_1_data_2AABC");
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[] __asm__("lbl_1_data_2AAD0");
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[] __asm__("lbl_1_data_2AAE4");
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[] __asm__("lbl_1_data_2AAF8");
extern u8 lbl_1_data_2AB08__fzgx_offset_0[] __asm__("lbl_1_data_2AB08");
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[] __asm__("lbl_1_data_2AB1C");
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[] __asm__("lbl_1_data_2AB2C");
extern u8 lbl_1_data_2AB40__fzgx_offset_0[] __asm__("lbl_1_data_2AB40");
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[] __asm__("lbl_1_data_2AEC4");
extern u8 lbl_1_data_2AECC__fzgx_offset_0[] __asm__("lbl_1_data_2AECC");
extern u8 lbl_1_data_2AED4__fzgx_offset_0[] __asm__("lbl_1_data_2AED4");
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[] __asm__("lbl_1_data_2AEE0");
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[] __asm__("lbl_1_data_2AEE8");
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[] __asm__("lbl_1_data_2AEF4");
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[] __asm__("lbl_1_data_2AEFC");
extern u8 lbl_1_data_2AF04__fzgx_offset_0[] __asm__("lbl_1_data_2AF04");
extern u8 lbl_1_data_2AF10__fzgx_offset_0[] __asm__("lbl_1_data_2AF10");
extern u8 lbl_1_data_2AF18__fzgx_offset_0[] __asm__("lbl_1_data_2AF18");
extern u8 lbl_1_data_2AF20__fzgx_offset_0[] __asm__("lbl_1_data_2AF20");
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[] __asm__("lbl_1_data_2AF2C");
extern u8 lbl_1_data_2AF34__fzgx_offset_0[] __asm__("lbl_1_data_2AF34");
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[] __asm__("lbl_1_data_2AF3C");
extern u8 lbl_1_data_2AF44__fzgx_offset_0[] __asm__("lbl_1_data_2AF44");
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[] __asm__("lbl_1_data_2AF4C");
extern u8 lbl_1_data_2AF54__fzgx_offset_0[] __asm__("lbl_1_data_2AF54");
extern u8 lbl_1_data_2AF60__fzgx_offset_0[] __asm__("lbl_1_data_2AF60");
extern u8 lbl_1_data_2AF68__fzgx_offset_0[] __asm__("lbl_1_data_2AF68");
extern u8 lbl_1_data_2B15C__fzgx_offset_0[] __asm__("lbl_1_data_2B15C");
extern u8 lbl_1_data_2B160__fzgx_offset_0[] __asm__("lbl_1_data_2B160");
extern u8 lbl_1_data_2B16C__fzgx_offset_0[] __asm__("lbl_1_data_2B16C");
extern u8 lbl_1_data_2B178__fzgx_offset_0[] __asm__("lbl_1_data_2B178");
extern u8 lbl_1_data_2B184__fzgx_offset_0[] __asm__("lbl_1_data_2B184");
extern u8 lbl_1_data_2B190__fzgx_offset_0[] __asm__("lbl_1_data_2B190");
extern u8 lbl_1_data_2B19C__fzgx_offset_0[] __asm__("lbl_1_data_2B19C");
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[] __asm__("lbl_1_data_2B1A8");
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[] __asm__("lbl_1_data_2B1B8");
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[] __asm__("lbl_1_data_2B1C4");
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[] __asm__("lbl_1_data_2B1D0");
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[] __asm__("lbl_1_data_2B1E0");
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[] __asm__("lbl_1_data_2B1F0");
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[] __asm__("lbl_1_data_2B1FC");
extern u8 lbl_1_data_2B208__fzgx_offset_0[] __asm__("lbl_1_data_2B208");
extern u8 lbl_1_data_2B218__fzgx_offset_0[] __asm__("lbl_1_data_2B218");
extern u8 lbl_1_data_2B220__fzgx_offset_0[] __asm__("lbl_1_data_2B220");
extern u8 lbl_1_data_2B230__fzgx_offset_0[] __asm__("lbl_1_data_2B230");
extern u8 lbl_1_data_2B240__fzgx_offset_0[] __asm__("lbl_1_data_2B240");
extern u8 lbl_1_data_2B248__fzgx_offset_0[] __asm__("lbl_1_data_2B248");
extern u8 lbl_1_data_2B258__fzgx_offset_0[] __asm__("lbl_1_data_2B258");
extern u8 lbl_1_data_2B268__fzgx_offset_0[] __asm__("lbl_1_data_2B268");
extern u8 lbl_1_data_2B274__fzgx_offset_0[] __asm__("lbl_1_data_2B274");
extern u8 lbl_1_data_2B284__fzgx_offset_0[] __asm__("lbl_1_data_2B284");
extern u8 lbl_1_data_2B294__fzgx_offset_0[] __asm__("lbl_1_data_2B294");
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[] __asm__("lbl_1_data_2B2A4");
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[] __asm__("lbl_1_data_2B2AC");
extern u8 lbl_1_data_2B474__fzgx_offset_0[] __asm__("lbl_1_data_2B474");
extern u8 lbl_1_data_2B47C__fzgx_offset_0[] __asm__("lbl_1_data_2B47C");
extern u8 lbl_1_data_2B48C__fzgx_offset_0[] __asm__("lbl_1_data_2B48C");
extern u8 lbl_1_data_2B49C__fzgx_offset_0[] __asm__("lbl_1_data_2B49C");
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[] __asm__("lbl_1_data_2B4AC");
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[] __asm__("lbl_1_data_2B4BC");
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[] __asm__("lbl_1_data_2B4CC");
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[] __asm__("lbl_1_data_2B4DC");
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[] __asm__("lbl_1_data_2B4EC");
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[] __asm__("lbl_1_data_2B4FC");
extern u8 lbl_1_data_2B50C__fzgx_offset_0[] __asm__("lbl_1_data_2B50C");
extern u8 lbl_1_data_2B520__fzgx_offset_0[] __asm__("lbl_1_data_2B520");
extern u8 lbl_1_data_2B530__fzgx_offset_0[] __asm__("lbl_1_data_2B530");
extern u8 lbl_1_data_2B540__fzgx_offset_0[] __asm__("lbl_1_data_2B540");
extern u8 lbl_1_data_2B550__fzgx_offset_0[] __asm__("lbl_1_data_2B550");
extern u8 lbl_1_data_2B560__fzgx_offset_0[] __asm__("lbl_1_data_2B560");
extern u8 lbl_1_data_2B574__fzgx_offset_0[] __asm__("lbl_1_data_2B574");
extern u8 lbl_1_data_2B584__fzgx_offset_0[] __asm__("lbl_1_data_2B584");
extern u8 lbl_1_data_2B594__fzgx_offset_0[] __asm__("lbl_1_data_2B594");
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[] __asm__("lbl_1_data_2B5A4");
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[] __asm__("lbl_1_data_2B5B4");
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[] __asm__("lbl_1_data_2B5C4");
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[] __asm__("lbl_1_data_2B5D4");
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[] __asm__("lbl_1_data_2B5E4");
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[] __asm__("lbl_1_data_2B5F4");
extern u8 lbl_1_data_2B604__fzgx_offset_0[] __asm__("lbl_1_data_2B604");
extern u8 lbl_1_data_2B614__fzgx_offset_0[] __asm__("lbl_1_data_2B614");
extern u8 lbl_1_data_2B624__fzgx_offset_0[] __asm__("lbl_1_data_2B624");
extern u8 lbl_1_data_2B634__fzgx_offset_0[] __asm__("lbl_1_data_2B634");
extern u8 lbl_1_data_2B644__fzgx_offset_0[] __asm__("lbl_1_data_2B644");
extern u8 lbl_1_data_2B654__fzgx_offset_0[] __asm__("lbl_1_data_2B654");
extern u8 lbl_1_data_2B664__fzgx_offset_0[] __asm__("lbl_1_data_2B664");
extern u8 lbl_1_data_2B678__fzgx_offset_0[] __asm__("lbl_1_data_2B678");
extern u8 lbl_1_data_2B68C__fzgx_offset_0[] __asm__("lbl_1_data_2B68C");
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[] __asm__("lbl_1_data_2B6A0");
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[] __asm__("lbl_1_data_2B6B4");
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[] __asm__("lbl_1_data_2B6C8");
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[] __asm__("lbl_1_data_2B6D8");
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[] __asm__("lbl_1_data_2B6E8");
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[] __asm__("lbl_1_data_2B6F8");
extern u8 lbl_1_data_2B708__fzgx_offset_0[] __asm__("lbl_1_data_2B708");
extern u8 lbl_1_data_2B718__fzgx_offset_0[] __asm__("lbl_1_data_2B718");
extern u8 lbl_1_data_2B728__fzgx_offset_0[] __asm__("lbl_1_data_2B728");
extern u8 lbl_1_data_2B738__fzgx_offset_0[] __asm__("lbl_1_data_2B738");
extern u8 lbl_1_data_2B748__fzgx_offset_0[] __asm__("lbl_1_data_2B748");
extern u8 lbl_1_data_2B758__fzgx_offset_0[] __asm__("lbl_1_data_2B758");
extern u8 lbl_1_data_2B768__fzgx_offset_0[] __asm__("lbl_1_data_2B768");
extern u8 lbl_1_data_2B77C__fzgx_offset_0[] __asm__("lbl_1_data_2B77C");
extern u8 lbl_1_data_2B790__fzgx_offset_0[] __asm__("lbl_1_data_2B790");
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[] __asm__("lbl_1_data_2B7A4");
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[] __asm__("lbl_1_data_2B7B8");
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[] __asm__("lbl_1_data_2B7CC");
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[] __asm__("lbl_1_data_2B7E0");
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[] __asm__("lbl_1_data_2B7F4");
extern u8 lbl_1_data_2B808__fzgx_offset_0[] __asm__("lbl_1_data_2B808");
extern u8 lbl_1_data_2B81C__fzgx_offset_0[] __asm__("lbl_1_data_2B81C");
extern u8 lbl_1_data_2B830__fzgx_offset_0[] __asm__("lbl_1_data_2B830");
extern u8 lbl_1_data_2B840__fzgx_offset_0[] __asm__("lbl_1_data_2B840");
extern u8 lbl_1_data_2B850__fzgx_offset_0[] __asm__("lbl_1_data_2B850");
extern u8 lbl_1_data_2B860__fzgx_offset_0[] __asm__("lbl_1_data_2B860");
extern u8 lbl_1_data_2B870__fzgx_offset_0[] __asm__("lbl_1_data_2B870");
extern u8 lbl_1_data_2B884__fzgx_offset_0[] __asm__("lbl_1_data_2B884");
extern u8 lbl_1_data_2B894__fzgx_offset_0[] __asm__("lbl_1_data_2B894");
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[] __asm__("lbl_1_data_2B8A4");
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[] __asm__("lbl_1_data_2B8B4");
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[] __asm__("lbl_1_data_2B8C4");
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[] __asm__("lbl_1_data_2B8D8");
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[] __asm__("lbl_1_data_2B8EC");
extern u8 lbl_1_data_2B900__fzgx_offset_0[] __asm__("lbl_1_data_2B900");
extern u8 lbl_1_data_2B914__fzgx_offset_0[] __asm__("lbl_1_data_2B914");
extern u8 lbl_1_data_2B928__fzgx_offset_0[] __asm__("lbl_1_data_2B928");
extern u8 lbl_1_data_2B93C__fzgx_offset_0[] __asm__("lbl_1_data_2B93C");
extern u8 lbl_1_data_2B948__fzgx_offset_0[] __asm__("lbl_1_data_2B948");
extern u8 lbl_1_data_2B954__fzgx_offset_0[] __asm__("lbl_1_data_2B954");
extern u8 lbl_1_data_2B960__fzgx_offset_0[] __asm__("lbl_1_data_2B960");
extern u8 lbl_1_data_2B96C__fzgx_offset_0[] __asm__("lbl_1_data_2B96C");
extern u8 lbl_1_data_2B97C__fzgx_offset_0[] __asm__("lbl_1_data_2B97C");
extern u8 lbl_1_data_2B990__fzgx_offset_0[] __asm__("lbl_1_data_2B990");
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[] __asm__("lbl_1_data_2B9A4");
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[] __asm__("lbl_1_data_2B9B8");
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[] __asm__("lbl_1_data_2B9CC");
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[] __asm__("lbl_1_data_2B9DC");
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[] __asm__("lbl_1_data_2B9F0");
extern u8 lbl_1_data_2BA04__fzgx_offset_0[] __asm__("lbl_1_data_2BA04");
extern u8 lbl_1_data_2BA18__fzgx_offset_0[] __asm__("lbl_1_data_2BA18");
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[] __asm__("lbl_1_data_2BA2C");
extern u8 lbl_1_data_2BA40__fzgx_offset_0[] __asm__("lbl_1_data_2BA40");
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[] __asm__("lbl_1_data_2BA4C");
extern u8 lbl_1_data_2BA58__fzgx_offset_0[] __asm__("lbl_1_data_2BA58");
extern u8 lbl_1_data_2BA64__fzgx_offset_0[] __asm__("lbl_1_data_2BA64");
extern u8 lbl_1_data_2BA70__fzgx_offset_0[] __asm__("lbl_1_data_2BA70");
extern u8 lbl_1_data_2BA80__fzgx_offset_0[] __asm__("lbl_1_data_2BA80");
extern u8 lbl_1_data_2BA94__fzgx_offset_0[] __asm__("lbl_1_data_2BA94");
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[] __asm__("lbl_1_data_2BAA8");
extern u8 lbl_1_data_2BABC__fzgx_offset_0[] __asm__("lbl_1_data_2BABC");
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[] __asm__("lbl_1_data_2BAD0");
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[] __asm__("lbl_1_data_2BAE8");
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[] __asm__("lbl_1_data_2BAFC");
extern u8 lbl_1_data_2BB10__fzgx_offset_0[] __asm__("lbl_1_data_2BB10");
extern u8 lbl_1_data_2BB24__fzgx_offset_0[] __asm__("lbl_1_data_2BB24");
extern u8 lbl_1_data_2BB38__fzgx_offset_0[] __asm__("lbl_1_data_2BB38");
extern u8 lbl_1_data_2BB48__fzgx_offset_0[] __asm__("lbl_1_data_2BB48");
extern u8 lbl_1_data_2BB58__fzgx_offset_0[] __asm__("lbl_1_data_2BB58");
extern u8 lbl_1_data_2BB68__fzgx_offset_0[] __asm__("lbl_1_data_2BB68");
extern u8 lbl_1_data_2BB78__fzgx_offset_0[] __asm__("lbl_1_data_2BB78");
extern u8 lbl_1_data_2BB88__fzgx_offset_0[] __asm__("lbl_1_data_2BB88");
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[] __asm__("lbl_1_data_2BB9C");
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[] __asm__("lbl_1_data_2BBB0");
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[] __asm__("lbl_1_data_2BBC4");
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[] __asm__("lbl_1_data_2BBD8");
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[] __asm__("lbl_1_data_2BBEC");
extern u8 lbl_1_data_2BC00__fzgx_offset_0[] __asm__("lbl_1_data_2BC00");
extern u8 lbl_1_data_2BC14__fzgx_offset_0[] __asm__("lbl_1_data_2BC14");
extern u8 lbl_1_data_2BC28__fzgx_offset_0[] __asm__("lbl_1_data_2BC28");
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[] __asm__("lbl_1_data_2BC3C");
extern u8 lbl_1_data_2BC50__fzgx_offset_0[] __asm__("lbl_1_data_2BC50");
extern u8 lbl_1_data_2BC64__fzgx_offset_0[] __asm__("lbl_1_data_2BC64");
extern u8 lbl_1_data_2BC78__fzgx_offset_0[] __asm__("lbl_1_data_2BC78");
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[] __asm__("lbl_1_data_2BC8C");
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[] __asm__("lbl_1_data_2BCA0");
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[] __asm__("lbl_1_data_2BCB4");
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[] __asm__("lbl_1_data_2BCC4");
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[] __asm__("lbl_1_data_2BCD0");
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[] __asm__("lbl_1_data_2BCDC");
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[] __asm__("lbl_1_data_2BCE8");
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[] __asm__("lbl_1_data_2BCF4");
extern u8 lbl_1_data_2BD00__fzgx_offset_0[] __asm__("lbl_1_data_2BD00");
extern u8 lbl_1_data_2BD10__fzgx_offset_0[] __asm__("lbl_1_data_2BD10");
extern u8 lbl_1_data_2BD20__fzgx_offset_0[] __asm__("lbl_1_data_2BD20");
extern u8 lbl_1_data_2BD30__fzgx_offset_0[] __asm__("lbl_1_data_2BD30");
extern u8 lbl_1_data_2BD40__fzgx_offset_0[] __asm__("lbl_1_data_2BD40");
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[] __asm__("lbl_1_data_2C7BC");
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[] __asm__("lbl_1_data_2C7C0");
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[] __asm__("lbl_1_data_2C7E4");
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[] __asm__("lbl_1_data_2C7E8");
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[] __asm__("lbl_1_data_2C7F0");
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[] __asm__("lbl_1_data_2C7F8");
extern u8 lbl_1_data_2C804__fzgx_offset_0[] __asm__("lbl_1_data_2C804");
extern u8 lbl_1_data_2C80C__fzgx_offset_0[] __asm__("lbl_1_data_2C80C");
extern u8 lbl_1_data_2C818__fzgx_offset_0[] __asm__("lbl_1_data_2C818");
extern u8 lbl_1_data_2C824__fzgx_offset_0[] __asm__("lbl_1_data_2C824");
extern u8 lbl_1_data_2C86C__fzgx_offset_0[] __asm__("lbl_1_data_2C86C");
extern u8 lbl_1_data_2C870__fzgx_offset_0[] __asm__("lbl_1_data_2C870");
extern u8 lbl_1_data_2C890__fzgx_offset_0[] __asm__("lbl_1_data_2C890");
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[] __asm__("lbl_1_data_2C8B0");
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[] __asm__("lbl_1_data_2C8D0");
#endif
extern u32 lbl_801A6410;
extern u32 lbl_1_bss_6EA50;
extern u32 lbl_1_bss_6EA54;
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void *fn_1_4630(int heap, u32 size, const char *file, int line);
extern void *fn_1_45D0(int heap, u32 size, const char *file, int line);
extern void fn_1_103054(void);
extern void fn_1_10302C(void);
extern void fn_1_9D2EC(void);
extern u8 fn_1_7B074(void);
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *archive);
extern u32 fn_80077BD4(void *models);
extern void fn_1_9CF78(void *arg0, FilterCallback arg1);
extern void fn_1_9D994(s32 mode);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
#ifdef __MWERKS__
extern u8 lbl_1_data_2CB8C__fzgx_offset_0[];
extern u8 lbl_1_data_2CF08__fzgx_offset_0[];
#endif
extern BurnerSavedResource lbl_1_bss_6EA58;
extern BurnerSavedResource lbl_1_bss_6EA68;
extern uptr lbl_1_bss_38460[7];
#include "rel/main_rel/ord_tbl_work.h"
extern OrdTblWork *lbl_801A66CC;
extern f32 lbl_8006DAEC(void);
extern s16 fn_1_7B054(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_20A5C(void *, void *);
extern void *fn_1_79E54(void *, u32 *outId, f32 *outF, s32 advance, f32 scale);
extern void *fn_1_7A240(void *, u32 *outId, f32 *outF, void *arg3, f32 scale);
extern void fn_800720B0(s32 arg0);
extern void lbl_8006D1BC(s16, f32 *, f32 *);
extern u32 lbl_8006D9E8(f32, f32, f32);
extern void mathutil_mtxA_rotate_z(s16);
extern void GXInvalidateTexAll(void);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset);
extern void fn_1_9CCE8(s32);
extern void fn_1_9CD6C(void *, f32);
extern void fn_1_D7724(Sig_fn_1_D7724_Vec3Bits *dst, s16 index);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void lbl_8006DCA4(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E0A4(const void *translation);
extern void lbl_8006E13C(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_1_D7758(Vec *pos, f32 scale);
extern void fn_1_D76F0(const f32 *src, s16 index);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void lbl_8006DB30(void);
extern void fn_80072558(void);
extern void fn_1_5638C(uptr value);
extern void fn_1_5631C(const u32 *);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void fn_1_553C4(void *value, s32 index);
extern void fn_1_55210(void *value);
extern void fn_1_9D3E8(void *, void *, void *);
extern void fn_1_55678(void *value);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_80077E7C(void *);
extern u32 lbl_1_rodata_4210;
typedef struct _GXColor {
    u8 r, g, b, a;
} GXColor;
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(void);
extern s32 lbl_8006D24C(f32, f32);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260(void);
extern s16 fn_1_3F0C8(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern s32 fn_8006FDEC(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_9D360(Burner *burner, MotaSkel *table, u8 *indices);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern int fn_1_41488(void *table, const char *value);
extern void fn_1_4270C(void *arg0, void *arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern uptr lbl_801A6D00;
extern uptr lbl_1_bss_6EA78;
extern uptr lbl_1_bss_6EA7C;
extern const f32 lbl_1_rodata_41FC;
extern s8 fn_1_86624(void);
extern u8 * fn_1_14F04(void);
extern f32 lbl_1_rodata_4244[7];
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern void fn_1_85C58(s32 index, f32 arg1);
extern void fn_80006E10(const char *path);
extern void fn_1_4247C(void *, void *, void *);
extern void fn_1_426E4(void *, void *);
extern s32 fn_1_9D93C(s32, u32 *);
extern f32 fn_1_9E14C(s32 count, BackgroundCurveKey *keys, f32 t);
extern s32 fn_1_3FC48(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_555D0(Sig_fn_1_555D0_Object *);
extern void lbl_8006E0B4(f32, f32, f32);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern Vec lbl_1_bss_6EA10[4];
extern u32 lbl_1_bss_6EA40[4];
extern Obj9C lbl_1_bss_9C;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_9D9E4(void);
extern void fn_1_9DB04(void);
extern void fn_1_102FD0(void);
extern void fn_1_9AD20(void);
extern u32 fn_1_58C4(void);
extern void fn_1_103030(void);
extern void fn_1_9AD54(void);
extern void fn_1_103058(void);
extern void fn_1_9AD88(void);
extern void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *arg0, s32 arg1);
extern void fn_1_42E74(void *object);
extern f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);
extern u32 fn_1_5910(void);
extern s16 camera_get_mode(void);
extern u32 fn_1_8C5DC(u32 index);
extern s32 fn_1_7000(void);
extern void *fn_1_86254(int index);
extern uptr fn_1_8627C(s32 index);
extern u32 fn_1_864E8(int index);
extern u32 camera_forward_status(void);
extern u8 fn_1_12850(void);
extern u32 fn_1_1FC98(void *pos, u32 mask);
extern u32 camera_is_mode_0x0b(void);
extern const u8 lbl_1_rodata_41F0[];

typedef struct NameHolder {
    u8 pad[4];
    char *name;
} NameHolder;

typedef struct NameLink {
    u8 pad[8];
    NameHolder *holder;
} NameLink;

typedef struct NameEntry {
    u8 pad[8];
    NameLink *link;
    u8 pad2[sizeof(ColiSub54) - 8 - sizeof(void *)];
} NameEntry;

typedef struct NameRule {
    s32 type;
    char *str;
} NameRule;

/* in the file header, not in the fn_1_9A5CC block: the fn_1_9A770 fragment unit (fn_1_9A7BC) takes the offsets of its members */
typedef struct {
    u8 pad_0[0x4];
    uptr unk_4;
    u32 unk_8;
    f32 unk_C;
    u32 unk_10;
    uptr unk_14;
    u32 unk_18;
    f32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    uptr unk_28;
    u8 pad_2C[0x264];
} fn_1_9A5CC_Data2C8D0;

extern void fn_1_9D0EC(NameEntry *arg0, s32 arg1, NameRule *arg2, s32 (*arg3)(s32, NameEntry *));
extern void fn_80077F8C(Burner *);
extern uptr fn_80077A18(void);
extern s32 fn_1_465D0(char *path, s32 arg1);

/* fzgx:begin fn_1_9A1E8 */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);



typedef struct {
    u8 a, b, c, d;
} BurnerParam;

typedef struct {
    u32 w[4];
} BurnerColor;

typedef struct {
    s16 unk_0;
    BurnerParam unk_2;
    u8 unk_6[4];
    u8 pad_A[0x2];
    u32 unk_C[4];
    f32 unk_1C[4];
    uptr unk_2C;
    u8 pad_30[0x4];
    uptr unk_34;
    uptr unk_38;
    uptr unk_3C;
    u32 unk_40;
    u32 unk_44;
    u8 pad_48[LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_70) - LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_48)];  /* unk_68 is a uptr (the saved order table) */
    u8 unk_70;
    u8 pad_71[0x7];
    uptr unk_78;
    uptr unk_7C;
    uptr unk_80;
    s32 unk_84;
    u32 unk_88;
    BurnerColor unk_8C;
    f32 unk_9C;
    u16 unk_A0;
    u8 pad_A2[0x2];
} fn_1_9A1E8_BurnerState;


typedef struct {
    u8 pad_0[sizeof(uptr)];
    void (*init)(void);
    uptr unk_8[7];
} Data2ABAC;

typedef struct {
    u8 pad_0[0x30];
} Data2C8D0;



#ifdef __MWERKS__
u32 fn_1_9A1E8__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2A0D0[0x2A7E0 - 0x2A0D0] = {1};
#ifdef __MWERKS__
fn_1_9A1E8_BurnerState fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0 = {1};
#else
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0 (*(fn_1_9A1E8_BurnerState *)&lbl_1_data_2A7E0)
#endif
#ifdef __MWERKS__
BurnerParam fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884[21] = {1};
#else
/* lbl_1_data_2A884 is the tail of lbl_1_data_2A7E0 (retail +0xA4), which is pad_A2 + 2 in the widened layout */
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884 (*(BurnerParam (*)[21])(lbl_1_data_2A7E0.pad_A2 + 2))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2A8D8[0x2ABAC - 0x2A8D8] = {1};
#ifdef __MWERKS__
Data2ABAC fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC[22] = {1};
#else
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC (*(Data2ABAC (*)[22])(lbl_1_data_2ABAC__fzgx_owner + 0x0))
#endif
u8 fn_1_9A1E8__fzgx_pool_gap_2AEC4[0x2C8D0 - 0x6F4 - 0x2AEC4] = {1};
#ifdef __MWERKS__
Data2C8D0 fn_1_9A1E8__fzgx_obj_lbl_1_data_2C8D0 = {1};
#endif
#ifdef __MWERKS__
BurnerColor fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900 = {1};
BurnerColor fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910[37] = {1};
#else
/* at_30 .. at_28C of lbl_1_data_2C8D0 are one run of u32 in both layouts (the pointer members all precede at_30) */
#include "rel/main_rel/data/lbl_1_data_2C8D0.h"
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900 (*(BurnerColor *)&lbl_1_data_2C8D0.at_30)
#define fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910 ((BurnerColor *)&lbl_1_data_2C8D0.at_40)
#endif

static inline s32 rand(void)
{
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline void srand(u32 seed)
{
    lbl_801A63C0 = seed ^ 0xCAE87FB5;
}

static inline Vec vec_zero(void)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    return v;
}

void fn_1_9A1E8(void)
{
    s16 index = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0;
    uptr s3c = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_3C;
    u32 seed = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40;
    uptr s78 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_78;
    uptr s7c = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_7C;
    uptr s80 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_80;
    u8 s70 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_70;
    u32 next;
    s16 course;
    BurnerColor *color;
    s32 i;
    u32 viewports;
    s32 mode;

    fn_80008BEC(&fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0, 0, sizeof(fn_1_9A1E8_BurnerState));
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 = index;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_3C = s3c;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40 = seed;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_78 = s78;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_7C = s7c;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_80 = s80;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_70 = s70;
    for (i = 0; i < 4; i++) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 0;
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] = 0;
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_1C[i] = 0.0f;
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_2 = fn_1_9A1E8__fzgx_obj_lbl_1_data_2A884[fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0 ? fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 : 0];
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6EA10[i] = vec_zero();
        lbl_1_bss_6EA40[i] = 0;
    }
    next = rand();
    srand(seed);
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_44 = rand();
    fn_1_9D9E4();
    fn_1_102FD0();
    if (fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2ABAC[fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_0].init();
    } else {
        fn_1_9AD20();
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_40 = lbl_801A66A0 + rand();
    srand(next);
    course = fn_1_7B054();
    if (fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_88 = viewports;
    color = &fn_1_9A1E8__fzgx_obj_lbl_1_data_2C900;
    if ((u32)course < 37) {
        color = &fn_1_9A1E8__fzgx_obj_lbl_1_data_2C910[course];
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_8C = *color;
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_9C = 0.0f;
    mode = lbl_1_bss_960;
    if (mode == 9 && lbl_1_bss_84.unk_14 != 0) {
        fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_9C = *(f32 *)lbl_1_bss_84.unk_14;
        lbl_1_bss_84.unk_14 = 0;
    }
    fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0xF00;
    if (mode == 9) {
        switch (lbl_1_bss_9C.unk_1) {
        case 0:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x100;
            break;
        case 1:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x200;
            break;
        case 2:
            fn_1_9A1E8__fzgx_obj_lbl_1_data_2A7E0.unk_A0 = 0x400;
            break;
        }
    }
}
/* fzgx:end fn_1_9A1E8 */

/* fzgx:begin fn_1_9A5CC */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);


#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_9A5CC_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6885000.0f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

/* local view of lbl_1_data_2A7E0 with the fields this function touches (globals.h's type lacks 0x6-0x2B) */
typedef struct {
    s16 unk_0;
    u8 pad_2[0x4];
    u8 unk_6[4];
    u8 pad_A[0x2];
    u32 unk_C[4];
    f32 unk_1C[4];
    uptr unk_2C;
    u8 pad_30[0x4];
    uptr unk_34;
    uptr unk_38;
    uptr unk_3C;
    u8 pad_40[0x4];
    u32 unk_44;
    u8 pad_48[LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_78) - LAYOUT_OFFSETOF(Obj_1_data_2A7E0, unk_48)];  /* unk_68 is a uptr */
    uptr unk_78;
    uptr unk_7C;
    uptr unk_80;
    s32 unk_84;
    u32 unk_88;
    u8 pad_8C[0x8];
    f32 unk_94;
    f32 unk_98;
    u8 pad_9C[0x5C];
} fn_1_9A5CC_Data2A7E0;

/* one of the 0x24-byte entries of lbl_1_data_2ABAC (0x318 bytes, 22 entries) */
typedef struct {
    u8 pad_0[3 * sizeof(uptr)];
    void (*unk_C)(void);
    uptr unk_10[5];
} fn_1_9A5CC_Data2ABAC;



/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base (lbl_1_data_2A0C0); the fzgx_pool_gap_ objects span the retail objects in between */
#ifdef __MWERKS__
u32 fn_1_9A5CC__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2A0D0[0x2A7E0 - 0x2A0D0] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2A7E0 fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0 = {1};
#else
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0 (*(fn_1_9A5CC_Data2A7E0 *)&lbl_1_data_2A7E0)
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2A8D8[0x2ABAC - 0x2A8D8] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2ABAC fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC[22] = {1};
#else
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC (*(fn_1_9A5CC_Data2ABAC (*)[22])(lbl_1_data_2ABAC__fzgx_owner + 0x0))
#endif
u8 fn_1_9A5CC__fzgx_pool_gap_2AEC4[0x2C8D0 - 0x6F4 - 0x2AEC4] = {1};
#ifdef __MWERKS__
fn_1_9A5CC_Data2C8D0 fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0 = {1};
#else
FZGX_OWNER(lbl_1_data_2C8D0);
#define fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0 (*(fn_1_9A5CC_Data2C8D0 *)(lbl_1_data_2C8D0__fzgx_owner + 0x0))
#endif

/* The BackGroundCalc task (priority 23). Stores the viewport count, advances four frame counters (each by its
 * step byte; counter 1 holds while fn_1_3F0C8 returns 0x27) that wrap at 6885000 and are mirrored as floats,
 * then runs entry [0x2A7E0]'s update from lbl_1_data_2ABAC while that index is positive and fn_1_9D230 is 0
 * (fewer than three viewports), and fn_1_9AD54 otherwise. */
void fn_1_9A5CC(void) {
    u32 viewports;
    s32 i;

    if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_88 = viewports;
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0.unk_C = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_98;
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2C8D0.unk_1C = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_94;
    for (i = 0; i < 4; i++) {
        /* retail stores single bytes at 0x2A7E6 + i (stb), though symbols.txt types lbl_1_data_2A7E0 as 4-byte data */
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 0;
        switch (i) {
        case 1:
            if ((s16)fn_1_3F0C8() != 0x27) {
                fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 1;
            }
            break;
        default:
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i] = 1;
            break;
        }
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] += fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[i];
        if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] >= 6885000) {
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i] = 0;
        }
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_1C[i] = fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[i];
    }
    fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_44++;
    if (lbl_1_bss_960 == 10) {
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_6[1] = 0;
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_C[1] = 6885000;
        fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_1C[1] = 6885000.0f;
    }
    fn_1_103030();
    if (fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_9D260();
        if (fn_1_9D230() == 0) {
            fn_1_9A5CC__fzgx_obj_lbl_1_data_2ABAC[fn_1_9A5CC__fzgx_obj_lbl_1_data_2A7E0.unk_0].unk_C();
            return;
        }
    }
    fn_1_9AD54();
}
/* fzgx:end fn_1_9A5CC */

/* fzgx:begin fn_1_9A770 */
extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);


typedef void (*fn_1_9A770_callback)(void);

// Invokes the registered burner callback when one is installed.
void fn_1_9A770(void) {
    fn_1_9A770_callback callback = (fn_1_9A770_callback)lbl_1_data_2A7E0.unk_38;

    if (callback != 0) {
        callback();
    }
}
/* fzgx:end fn_1_9A770 */

/* fzgx:begin fn_1_9A7A8 */
void fn_1_9A7A8(u32 *value) {
    *(u32 *)((u8 *)&lbl_1_data_2A7E0 + 2) = *value;
}
/* fzgx:end fn_1_9A7A8 */

/* fzgx:begin fn_1_9A7BC */
/* The stage state lbl_1_data_2A7E0 under its widened layout: the same fields, the pads reach them. */
#if FZGX_RETAIL_LAYOUT
#define FN9A7BC_PAD_02 0x82
#else
#define FN9A7BC_PAD_02 (__builtin_offsetof(Obj_1_data_2A7E0, unk_84) - 2)
#endif
typedef struct {
    s16 idx;
    u8 pad_02[FN9A7BC_PAD_02];
    s32 unk_84;
    s32 unk_88;
    u8 pad_8C[8];
    f32 unk_94;
    f32 unk_98;
} Fn9A7BCA;

#if FZGX_RETAIL_LAYOUT
#define FN9A7BC_B_PAD 0xc
#define FN9A7BC_B_PAD2 0xc
#else
#define FN9A7BC_B_PAD __builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_C)
#define FN9A7BC_B_PAD2 (__builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_1C) - __builtin_offsetof(fn_1_9A5CC_Data2C8D0, unk_C) - sizeof(f32))
#endif
#ifndef __MWERKS__
/* only the word view `.w` of the retail pool unions is read */
typedef union {
    u32 w[1];
} Fn9A770PoolWords;
#endif
typedef struct {
    u8 pad[FN9A7BC_B_PAD];
    f32 unk_c;
    u8 pad2[FN9A7BC_B_PAD2];
    f32 unk_1c;
} Fn9A7BCB;

typedef struct {
    u8 pad[5 * sizeof(void *)];
    void (*fn)(void);
    u8 pad2[3 * sizeof(void *)];
} Fn9A7BCC;



#pragma opt_common_subs off
static inline s32 Fn9A7BC_flag(Fn9A7BCA *a) {
    return a->unk_84;
}


static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
static u32 fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0[62] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x8080, 0x80000000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
#else
/* a copy would not see the stage state the other units write */
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0 ((u32 *)&lbl_1_data_2A7E0)
#endif
static union { struct { void *p_0[42]; u32 w_A8[41]; void *p_14C[21]; u32 w_1A0[55]; void *p_27C[21]; u32 w_2D0[1]; } r; u32 w[181]; } fn_1_9A770__fzgx_pool_data_lbl_1_data_2A8D8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {lbl_1_data_1E968__fzgx_offset_0, lbl_1_data_1E974__fzgx_offset_0, lbl_1_data_1E980__fzgx_offset_0, lbl_1_data_1E98C__fzgx_offset_0, lbl_1_data_1E998__fzgx_offset_0, lbl_1_data_1E9A4__fzgx_offset_0, lbl_1_data_1E9B0__fzgx_offset_0, lbl_1_data_1E9BC__fzgx_offset_0,
    lbl_1_data_1E9C8__fzgx_offset_0, lbl_1_data_1E9D4__fzgx_offset_0, lbl_1_data_1E9E0__fzgx_offset_0, lbl_1_data_1E9EC__fzgx_offset_0, lbl_1_data_1E9F8__fzgx_offset_0, lbl_1_data_1EA04__fzgx_offset_0, lbl_1_data_1EA10__fzgx_offset_0, lbl_1_data_1EA1C__fzgx_offset_0,
    lbl_1_data_1EA34__fzgx_offset_0, lbl_1_data_1EA40__fzgx_offset_0, lbl_1_data_1EA4C__fzgx_offset_0, lbl_1_data_1EA58__fzgx_offset_0, lbl_1_data_1EA64__fzgx_offset_0, lbl_1_data_1ED48__fzgx_offset_0, lbl_1_data_1ED54__fzgx_offset_0, lbl_1_data_1ED60__fzgx_offset_0,
    lbl_1_data_1ED6C__fzgx_offset_0, lbl_1_data_1ED78__fzgx_offset_0, lbl_1_data_1ED84__fzgx_offset_0, lbl_1_data_1ED90__fzgx_offset_0, lbl_1_data_1ED9C__fzgx_offset_0, lbl_1_data_1EDA8__fzgx_offset_0, lbl_1_data_1EDB4__fzgx_offset_0, lbl_1_data_1EDC0__fzgx_offset_0,
    lbl_1_data_1EDCC__fzgx_offset_0, lbl_1_data_1EDD8__fzgx_offset_0, lbl_1_data_1EDE4__fzgx_offset_0, lbl_1_data_1EDF0__fzgx_offset_0, lbl_1_data_1EDFC__fzgx_offset_0, lbl_1_data_1EE08__fzgx_offset_0, lbl_1_data_1EE14__fzgx_offset_0, lbl_1_data_1EE20__fzgx_offset_0,
    lbl_1_data_1EE2C__fzgx_offset_0, lbl_1_data_1EE38__fzgx_offset_0}, {0x4E554C4C, 0x0, 0x4D555445, 0x20434954, 0x59000000, 0x504F5254,
    0x20544F57, 0x4E000000, 0x42494720, 0x424C5545, 0x0, 0x4C494748, 0x544E494E, 0x47000000,
    0x53414E44, 0x204F4345, 0x414E0000, 0x47524545, 0x4E20504C, 0x414E5400, 0x46495245, 0x20464945,
    0x4C440000, 0x43415349, 0x4E4F2050, 0x414C4143, 0x45000000, 0x4F555445, 0x52205350, 0x41434500,
    0x4145524F, 0x504F4C49, 0x53000000, 0x434F534D, 0x4F205445, 0x524D494E, 0x414C0000, 0x5048414E,
    0x544F4D20, 0x524F4144, 0x0}, {lbl_1_data_2A980__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A994__fzgx_offset_0, lbl_1_data_2A9A0__fzgx_offset_0,
    lbl_1_data_2A9A0__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9AC__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9B8__fzgx_offset_0, lbl_1_data_2A9C4__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0, lbl_1_data_2A9D0__fzgx_offset_0,
    lbl_1_data_2A9DC__fzgx_offset_0, lbl_1_data_2A9EC__fzgx_offset_0, lbl_1_data_2A9F8__fzgx_offset_0, lbl_1_data_2AA04__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0, lbl_1_data_2AA14__fzgx_offset_0, lbl_1_data_2A988__fzgx_offset_0},
    {0x0, 0x837E8385, 0x815B8367, 0x20835683, 0x65834200, 0x837C815B, 0x83672083, 0x5E834583, /* fzgx-allow: A1 retail data bytes */
    0x93000000, 0x83728362, 0x834F2083, 0x75838B81, 0x5B000000, 0x83898343, 0x8367836A, 0x8393834F,
    0x0, 0x83548393, 0x83682083, 0x49815B83, 0x56838383, 0x93000000, 0x834F838A, 0x815B8393, /* fzgx-allow: A1 retail data bytes */
    0x20837683, 0x89839383, 0x67000000, 0x83748340, 0x83438341, 0x20837483, 0x42815B83, 0x8B836800,
    0x834A8357, 0x836D2083, 0x70838C83, 0x58000000, 0x83418345, 0x835E815B, 0x20835883, 0x79815B83,
    0x58000000, 0x83478341, 0x838D837C, 0x838A8358, 0x0, 0x83528358, 0x83822083, 0x5E815B83,
    0x7E836983, 0x8B000000, 0x83748340, 0x83938367, 0x83802083, 0x8D815B83, 0x68000000}, {lbl_1_data_2A980__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA8C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AA9C__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AAAC__fzgx_offset_0, lbl_1_data_2AABC__fzgx_offset_0,
    lbl_1_data_2AABC__fzgx_offset_0, lbl_1_data_2AAD0__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAE4__fzgx_offset_0, lbl_1_data_2AAF8__fzgx_offset_0, lbl_1_data_2AB08__fzgx_offset_0, lbl_1_data_2AB1C__fzgx_offset_0, lbl_1_data_2AB2C__fzgx_offset_0,
    lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0, lbl_1_data_2AB40__fzgx_offset_0, lbl_1_data_2AA7C__fzgx_offset_0}, {0x0}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[9]; void *p_24[180]; u32 w_2F4[9]; } r; u32 w[198]; } fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0}, {fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0, fn_1_DAEFC__fzgx_offset_0,
    fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DAD68__fzgx_offset_0, fn_1_DAD6C__fzgx_offset_0, fn_1_DADA8__fzgx_offset_0, fn_1_DAE24__fzgx_offset_0, fn_1_DAEF8__fzgx_offset_0,
    fn_1_DAEFC__fzgx_offset_0, fn_1_DAF90__fzgx_offset_0, fn_1_DC1B8__fzgx_offset_0, fn_1_DC1C0__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0, fn_1_DAA34__fzgx_offset_0,
    fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_DA7B8__fzgx_offset_0, fn_1_DA7E4__fzgx_offset_0, fn_1_DA9F0__fzgx_offset_0,
    fn_1_DAA34__fzgx_offset_0, fn_1_DAA58__fzgx_offset_0, fn_1_DAAC4__fzgx_offset_0, fn_1_DAAF8__fzgx_offset_0, fn_1_DAB5C__fzgx_offset_0, fn_1_DABB4__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0, fn_1_D3C04__fzgx_offset_0,
    fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0, fn_1_D3C00__fzgx_offset_0,
    fn_1_D3C04__fzgx_offset_0, fn_1_D3C58__fzgx_offset_0, fn_1_D3CF4__fzgx_offset_0, fn_1_D3DDC__fzgx_offset_0, fn_1_D3E08__fzgx_offset_0, fn_1_D3E8C__fzgx_offset_0, fn_1_D5C68__fzgx_offset_0, fn_1_D5C70__fzgx_offset_0,
    fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0, fn_1_D8F4C__fzgx_offset_0,
    fn_1_D8FC4__fzgx_offset_0, fn_1_D720C__fzgx_offset_0, fn_1_D7274__fzgx_offset_0, fn_1_D744C__fzgx_offset_0, fn_1_D74C4__fzgx_offset_0, fn_1_D75CC__fzgx_offset_0, fn_1_D7688__fzgx_offset_0, fn_1_D76EC__fzgx_offset_0,
    fn_1_D8F4C__fzgx_offset_0, fn_1_D8FC4__fzgx_offset_0, fn_1_DC204__fzgx_offset_0, fn_1_DC208__fzgx_offset_0, fn_1_DC264__fzgx_offset_0, fn_1_DC268__fzgx_offset_0, fn_1_DC2F8__fzgx_offset_0, fn_1_DC33C__fzgx_offset_0,
    fn_1_DC3A0__fzgx_offset_0, fn_1_DCB9C__fzgx_offset_0, fn_1_DCBF4__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0, fn_1_F5B38__fzgx_offset_0,
    fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_F5AAC__fzgx_offset_0, fn_1_F5AB0__fzgx_offset_0, fn_1_F5AEC__fzgx_offset_0, fn_1_F5AF0__fzgx_offset_0,
    fn_1_F5B38__fzgx_offset_0, fn_1_F5B3C__fzgx_offset_0, fn_1_F5B84__fzgx_offset_0, fn_1_F70C0__fzgx_offset_0, fn_1_F70C8__fzgx_offset_0, fn_1_FA6C0__fzgx_offset_0, fn_1_FA75C__fzgx_offset_0, fn_1_FA82C__fzgx_offset_0,
    fn_1_FA830__fzgx_offset_0, fn_1_FA854__fzgx_offset_0, fn_1_FA878__fzgx_offset_0, fn_1_FA898__fzgx_offset_0, fn_1_FB770__fzgx_offset_0, fn_1_FB798__fzgx_offset_0, fn_1_FE5E0__fzgx_offset_0, fn_1_FE5E4__fzgx_offset_0,
    fn_1_FE640__fzgx_offset_0, fn_1_FE644__fzgx_offset_0, fn_1_FE780__fzgx_offset_0, fn_1_FE784__fzgx_offset_0, fn_1_FE7D4__fzgx_offset_0, fn_1_101348__fzgx_offset_0, fn_1_1013A0__fzgx_offset_0, fn_1_153988__fzgx_offset_0,
    fn_1_15398C__fzgx_offset_0, fn_1_1539D0__fzgx_offset_0, fn_1_153A28__fzgx_offset_0, fn_1_153AAC__fzgx_offset_0, fn_1_153AB0__fzgx_offset_0, fn_1_153AF4__fzgx_offset_0, fn_1_1543E8__fzgx_offset_0, fn_1_154410__fzgx_offset_0,
    fn_1_150500__fzgx_offset_0, fn_1_150518__fzgx_offset_0, fn_1_150570__fzgx_offset_0, fn_1_1505B4__fzgx_offset_0, fn_1_150574__fzgx_offset_0, fn_1_150608__fzgx_offset_0, fn_1_150650__fzgx_offset_0, fn_1_151764__fzgx_offset_0,
    fn_1_15176C__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0, fn_1_101448__fzgx_offset_0,
    fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1013C0__fzgx_offset_0, fn_1_1013C4__fzgx_offset_0, fn_1_101400__fzgx_offset_0, fn_1_101404__fzgx_offset_0, fn_1_101424__fzgx_offset_0, fn_1_101428__fzgx_offset_0,
    fn_1_101448__fzgx_offset_0, fn_1_10144C__fzgx_offset_0, fn_1_101454__fzgx_offset_0, fn_1_1586A8__fzgx_offset_0, fn_1_1586AC__fzgx_offset_0, fn_1_158980__fzgx_offset_0, fn_1_158984__fzgx_offset_0, fn_1_15903C__fzgx_offset_0,
    fn_1_159040__fzgx_offset_0, fn_1_159060__fzgx_offset_0, fn_1_159064__fzgx_offset_0, fn_1_15906C__fzgx_offset_0, fn_1_15B428__fzgx_offset_0, fn_1_15B42C__fzgx_offset_0, fn_1_15B4F8__fzgx_offset_0, fn_1_15B4FC__fzgx_offset_0,
    fn_1_15B51C__fzgx_offset_0, fn_1_15B520__fzgx_offset_0, fn_1_15B540__fzgx_offset_0, fn_1_15B698__fzgx_offset_0, fn_1_15B70C__fzgx_offset_0}, {0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0}
}};
#else
/* fn_1_9A7BC reads the hook table through the copy: nine 8-byte slots per stage, the one table the other burner units use */
FZGX_OWNER(lbl_1_data_2ABAC);
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC (*(Fn9A770PoolWords *)lbl_1_data_2ABAC__fzgx_owner)
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[45]; void *p_B4[20]; u32 w_104[24]; void *p_164[20]; u32 w_1B4[2]; void *p_1BC[20];
        u32 w_20C[122]; void *p_3F4[111]; u32 w_5B0[123]; void *p_E90[666]; u32 w_18F8[29]; void *p_196C[1];
        u32 w_1970[1]; void *p_1974[2]; u32 w_197C[1]; void *p_1980[2]; u32 w_1988[1]; void *p_198C[2];
        u32 w_1994[1]; void *p_1998[2]; u32 w_19A0[1]; void *p_19A4[1]; u32 w_19A8[2]; void *p_19B0[1];
        u32 w_19B4[4]; void *p_19C4[1]; u32 w_19C8[2]; void *p_19D0[1]; u32 w_19D4[4]; void *p_19E4[1];
        u32 w_19E8[2]; void *p_19F0[1]; u32 w_19F4[4]; void *p_1A04[1]; u32 w_1A08[1];
    } r;
    u32 w[1222];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2AEC4 = {{
    {0x62675F6D, 0x75740000, 0x62675F70, 0x6F720000, 0x62675F70, 0x6F725F73, 0x0, 0x62675F62,
    0x69670000, 0x62675F62, 0x69675F73, 0x0, 0x62675F6C, 0x69670000, 0x62675F73, 0x616E0000,
    0x62675F73, 0x616E5F73, 0x0, 0x62675F66, 0x6F720000, 0x62675F66, 0x69720000, 0x62675F66,
    0x69725F73, 0x0, 0x62675F63, 0x61730000, 0x62675F6D, 0x65740000, 0x62675F74, 0x6F770000,
    0x62675F65, 0x6C650000, 0x62675F63, 0x6F6D0000, 0x62675F63, 0x6F6D5F73, 0x0, 0x62675F72,
    0x61690000, 0x62675F77, 0x696E5F67, 0x78000000, 0x0}, {lbl_1_data_2AEC4__fzgx_offset_0, lbl_1_data_2AECC__fzgx_offset_0, lbl_1_data_2AED4__fzgx_offset_0,
    lbl_1_data_2AEE0__fzgx_offset_0, lbl_1_data_2AEE8__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEF4__fzgx_offset_0, lbl_1_data_2AEFC__fzgx_offset_0, lbl_1_data_2AF04__fzgx_offset_0, lbl_1_data_2AF10__fzgx_offset_0, lbl_1_data_2AF18__fzgx_offset_0,
    lbl_1_data_2AF20__fzgx_offset_0, lbl_1_data_2AF2C__fzgx_offset_0, lbl_1_data_2AF34__fzgx_offset_0, lbl_1_data_2AF3C__fzgx_offset_0, lbl_1_data_2AF44__fzgx_offset_0, lbl_1_data_2AF4C__fzgx_offset_0, lbl_1_data_2AF54__fzgx_offset_0, lbl_1_data_2AF60__fzgx_offset_0,
    lbl_1_data_2AF68__fzgx_offset_0}, {0x0, 0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0,
    0xFD80, 0xFD80, 0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174,
    0x1B1E8, 0x1704, 0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0,
    0x0}, {lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A3B4__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A10C__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0, lbl_1_data_2A200__fzgx_offset_0,
    lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A41C__fzgx_offset_0, lbl_1_data_2A35C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A46C__fzgx_offset_0, lbl_1_data_2A484__fzgx_offset_0, lbl_1_data_2A4E8__fzgx_offset_0, lbl_1_data_2A5DC__fzgx_offset_0,
    lbl_1_data_2A528__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A30C__fzgx_offset_0, lbl_1_data_2A664__fzgx_offset_0, lbl_1_data_2A6C0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A3CC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A1AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A2AC__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0, lbl_1_data_2A444__fzgx_offset_0,
    lbl_1_data_2A384__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A474__fzgx_offset_0, lbl_1_data_2A49C__fzgx_offset_0, lbl_1_data_2A518__fzgx_offset_0, lbl_1_data_2A62C__fzgx_offset_0, lbl_1_data_2A580__fzgx_offset_0, lbl_1_data_2A31C__fzgx_offset_0,
    lbl_1_data_2A31C__fzgx_offset_0, lbl_1_data_2A674__fzgx_offset_0, lbl_1_data_2A774__fzgx_offset_0}, {0x0, 0x8010101, 0x10F0202, 0x6060A0A, 0x602040B,
    0xD0B0B0E, 0xE0F1006, 0x10080804, 0x130D080F, 0xE02060A, 0x1112090D, 0x5070301, 0xC130000,
    0x141400, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x10202, 0x3030404, 0x5050607, 0x708090A, 0xB0C0C0D, 0x1000000, 0x2D2D2D00, 0x54776973,
    0x7420526F, 0x61640000, 0x53657269, 0x616C2047, 0x61707300, 0x4D756C74, 0x69706C65, 0x78000000,
    0x4165726F, 0x20446976, 0x65000000, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x48616C66, 0x20506970,
    0x65000000, 0x496E7465, 0x72736563, 0x74696F6E, 0x0, 0x4D6F6269, 0x75732052, 0x696E6700,
    0x4C6F6E67, 0x20506970, 0x65000000, 0x44726966, 0x74204869, 0x67687761, 0x79000000, 0x43796C69,
    0x6E646572, 0x204B6E6F, 0x74000000, 0x53706C69, 0x74204F76, 0x616C0000, 0x556E6475, 0x6C617469,
    0x6F6E0000, 0x44726167, 0x6F6E2053, 0x6C6F7065, 0x0, 0x54726964, 0x656E7400, 0x4C617465,
    0x72616C20, 0x53686966, 0x74000000, 0x53757266, 0x61636520, 0x536C6964, 0x65000000, 0x4F726465,
    0x616C0000, 0x536C696D, 0x2D6C696E, 0x6520536C, 0x69747300, 0x446F7562, 0x6C652042, 0x72616E63,
    0x68657300, 0x53637265, 0x77204472, 0x69766500, 0x4D657465, 0x6F722053, 0x74726561, 0x6D000000,
    0x43796C69, 0x6E646572, 0x20576176, 0x65000000, 0x5468756E, 0x64657220, 0x526F6164, 0x0,
    0x53706972, 0x616C0000, 0x536F6E69, 0x63204F76, 0x616C0000}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B1A8__fzgx_offset_0,
    lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B230__fzgx_offset_0,
    lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2B294__fzgx_offset_0,
    lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0}, {0x96A292E8, 0x0, 0x47455220, 0x54776973,
    0x7420526F, 0x61640000, 0x46524520, 0x54776973, 0x7420526F, 0x61640000, 0x53504120, 0x54776973,
    0x7420526F, 0x61640000, 0x49544120, 0x54776973, 0x7420526F, 0x61640000, 0x83638343, 0x83588367,
    0x838D815B, 0x83680000, 0x47455220, 0x53657269, 0x616C2047, 0x61707300, 0x46524520, 0x53657269,
    0x616C2047, 0x61707300, 0x53504120, 0x53657269, 0x616C2047, 0x61707300, 0x49544120, 0x53657269,
    0x616C2047, 0x61707300, 0x8356838A, 0x8341838B, 0x834D8383, 0x83628376, 0x0, 0x47455220,
    0x4D756C74, 0x69706C65, 0x78000000, 0x46524520, 0x4D756C74, 0x69706C65, 0x78000000, 0x53504120,
    0x4D756C74, 0x69706C65, 0x78000000, 0x49544120, 0x4D756C74, 0x69706C65, 0x78000000, 0x837D838B,
    0x83608376, 0x838C8362, 0x834E8358, 0x0, 0x47455220, 0x4165726F, 0x20446976, 0x65000000,
    0x46524520, 0x4165726F, 0x20446976, 0x65000000, 0x53504120, 0x4165726F, 0x20446976, 0x65000000,
    0x49544120, 0x4165726F, 0x20446976, 0x65000000, 0x83478341, 0x838D835F, 0x83438375, 0x0,
    0x47455220, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x46524520, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x53504120, 0x4C6F6F70, 0x2043726F, 0x73730000, 0x49544120, 0x4C6F6F70, 0x2043726F, 0x73730000,
    0x838B815B, 0x8376834E, 0x838D8358, 0x0, 0x47455220, 0x48616C66, 0x20506970, 0x65000000,
    0x46524520, 0x48616C66, 0x20506970, 0x65000000, 0x53504120, 0x48616C66, 0x20506970, 0x65000000,
    0x49544120, 0x48616C66, 0x20506970, 0x65000000, 0x836E815B, 0x83748370, 0x83438376}, {lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B160__fzgx_offset_0, lbl_1_data_2B47C__fzgx_offset_0, lbl_1_data_2B48C__fzgx_offset_0, lbl_1_data_2B49C__fzgx_offset_0, lbl_1_data_2B4AC__fzgx_offset_0, lbl_1_data_2B4BC__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B16C__fzgx_offset_0, lbl_1_data_2B4CC__fzgx_offset_0,
    lbl_1_data_2B4DC__fzgx_offset_0, lbl_1_data_2B4EC__fzgx_offset_0, lbl_1_data_2B4FC__fzgx_offset_0, lbl_1_data_2B50C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B178__fzgx_offset_0, lbl_1_data_2B520__fzgx_offset_0, lbl_1_data_2B530__fzgx_offset_0, lbl_1_data_2B540__fzgx_offset_0, lbl_1_data_2B550__fzgx_offset_0, lbl_1_data_2B560__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B184__fzgx_offset_0, lbl_1_data_2B574__fzgx_offset_0,
    lbl_1_data_2B584__fzgx_offset_0, lbl_1_data_2B594__fzgx_offset_0, lbl_1_data_2B5A4__fzgx_offset_0, lbl_1_data_2B5B4__fzgx_offset_0, lbl_1_data_2B190__fzgx_offset_0, lbl_1_data_2B5C4__fzgx_offset_0, lbl_1_data_2B5D4__fzgx_offset_0, lbl_1_data_2B5E4__fzgx_offset_0,
    lbl_1_data_2B5F4__fzgx_offset_0, lbl_1_data_2B604__fzgx_offset_0, lbl_1_data_2B19C__fzgx_offset_0, lbl_1_data_2B614__fzgx_offset_0, lbl_1_data_2B624__fzgx_offset_0, lbl_1_data_2B634__fzgx_offset_0, lbl_1_data_2B644__fzgx_offset_0, lbl_1_data_2B654__fzgx_offset_0,
    lbl_1_data_2B1A8__fzgx_offset_0, lbl_1_data_2B664__fzgx_offset_0, lbl_1_data_2B678__fzgx_offset_0, lbl_1_data_2B68C__fzgx_offset_0, lbl_1_data_2B6A0__fzgx_offset_0, lbl_1_data_2B6B4__fzgx_offset_0, lbl_1_data_2B1B8__fzgx_offset_0, lbl_1_data_2B6C8__fzgx_offset_0,
    lbl_1_data_2B6D8__fzgx_offset_0, lbl_1_data_2B6E8__fzgx_offset_0, lbl_1_data_2B6F8__fzgx_offset_0, lbl_1_data_2B708__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B1C4__fzgx_offset_0, lbl_1_data_2B718__fzgx_offset_0, lbl_1_data_2B728__fzgx_offset_0, lbl_1_data_2B738__fzgx_offset_0, lbl_1_data_2B748__fzgx_offset_0, lbl_1_data_2B758__fzgx_offset_0,
    lbl_1_data_2B1D0__fzgx_offset_0, lbl_1_data_2B768__fzgx_offset_0, lbl_1_data_2B77C__fzgx_offset_0, lbl_1_data_2B790__fzgx_offset_0, lbl_1_data_2B7A4__fzgx_offset_0, lbl_1_data_2B7B8__fzgx_offset_0, lbl_1_data_2B1E0__fzgx_offset_0, lbl_1_data_2B7CC__fzgx_offset_0,
    lbl_1_data_2B7E0__fzgx_offset_0, lbl_1_data_2B7F4__fzgx_offset_0, lbl_1_data_2B808__fzgx_offset_0, lbl_1_data_2B81C__fzgx_offset_0, lbl_1_data_2B1F0__fzgx_offset_0, lbl_1_data_2B830__fzgx_offset_0, lbl_1_data_2B840__fzgx_offset_0, lbl_1_data_2B850__fzgx_offset_0,
    lbl_1_data_2B860__fzgx_offset_0, lbl_1_data_2B870__fzgx_offset_0, lbl_1_data_2B1FC__fzgx_offset_0, lbl_1_data_2B884__fzgx_offset_0, lbl_1_data_2B894__fzgx_offset_0, lbl_1_data_2B8A4__fzgx_offset_0, lbl_1_data_2B8B4__fzgx_offset_0, lbl_1_data_2B8C4__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B208__fzgx_offset_0, lbl_1_data_2B8D8__fzgx_offset_0, lbl_1_data_2B8EC__fzgx_offset_0, lbl_1_data_2B900__fzgx_offset_0, lbl_1_data_2B914__fzgx_offset_0, lbl_1_data_2B928__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B218__fzgx_offset_0, lbl_1_data_2B93C__fzgx_offset_0, lbl_1_data_2B948__fzgx_offset_0, lbl_1_data_2B954__fzgx_offset_0,
    lbl_1_data_2B960__fzgx_offset_0, lbl_1_data_2B96C__fzgx_offset_0, lbl_1_data_2B220__fzgx_offset_0, lbl_1_data_2B97C__fzgx_offset_0, lbl_1_data_2B990__fzgx_offset_0, lbl_1_data_2B9A4__fzgx_offset_0, lbl_1_data_2B9B8__fzgx_offset_0, lbl_1_data_2B9CC__fzgx_offset_0,
    lbl_1_data_2B230__fzgx_offset_0, lbl_1_data_2B9DC__fzgx_offset_0, lbl_1_data_2B9F0__fzgx_offset_0, lbl_1_data_2BA04__fzgx_offset_0, lbl_1_data_2BA18__fzgx_offset_0, lbl_1_data_2BA2C__fzgx_offset_0, lbl_1_data_2B240__fzgx_offset_0, lbl_1_data_2BA40__fzgx_offset_0,
    lbl_1_data_2BA4C__fzgx_offset_0, lbl_1_data_2BA58__fzgx_offset_0, lbl_1_data_2BA64__fzgx_offset_0, lbl_1_data_2BA70__fzgx_offset_0, lbl_1_data_2B248__fzgx_offset_0, lbl_1_data_2BA80__fzgx_offset_0, lbl_1_data_2BA94__fzgx_offset_0, lbl_1_data_2BAA8__fzgx_offset_0,
    lbl_1_data_2BABC__fzgx_offset_0, lbl_1_data_2BAD0__fzgx_offset_0, lbl_1_data_2B258__fzgx_offset_0, lbl_1_data_2BAE8__fzgx_offset_0, lbl_1_data_2BAFC__fzgx_offset_0, lbl_1_data_2BB10__fzgx_offset_0, lbl_1_data_2BB24__fzgx_offset_0, lbl_1_data_2BB38__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B268__fzgx_offset_0, lbl_1_data_2BB48__fzgx_offset_0,
    lbl_1_data_2BB58__fzgx_offset_0, lbl_1_data_2BB68__fzgx_offset_0, lbl_1_data_2BB78__fzgx_offset_0, lbl_1_data_2BB88__fzgx_offset_0, lbl_1_data_2B274__fzgx_offset_0, lbl_1_data_2BB9C__fzgx_offset_0, lbl_1_data_2BBB0__fzgx_offset_0, lbl_1_data_2BBC4__fzgx_offset_0,
    lbl_1_data_2BBD8__fzgx_offset_0, lbl_1_data_2BBEC__fzgx_offset_0, lbl_1_data_2B284__fzgx_offset_0, lbl_1_data_2BC00__fzgx_offset_0, lbl_1_data_2BC14__fzgx_offset_0, lbl_1_data_2BC28__fzgx_offset_0, lbl_1_data_2BC3C__fzgx_offset_0, lbl_1_data_2BC50__fzgx_offset_0,
    lbl_1_data_2B294__fzgx_offset_0, lbl_1_data_2BC64__fzgx_offset_0, lbl_1_data_2BC78__fzgx_offset_0, lbl_1_data_2BC8C__fzgx_offset_0, lbl_1_data_2BCA0__fzgx_offset_0, lbl_1_data_2BCB4__fzgx_offset_0, lbl_1_data_2B2A4__fzgx_offset_0, lbl_1_data_2BCC4__fzgx_offset_0,
    lbl_1_data_2BCD0__fzgx_offset_0, lbl_1_data_2BCDC__fzgx_offset_0, lbl_1_data_2BCE8__fzgx_offset_0, lbl_1_data_2BCF4__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0,
    lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0, lbl_1_data_2B2AC__fzgx_offset_0, lbl_1_data_2BD00__fzgx_offset_0, lbl_1_data_2BD10__fzgx_offset_0, lbl_1_data_2BD20__fzgx_offset_0, lbl_1_data_2BD30__fzgx_offset_0, lbl_1_data_2BD40__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0,
    lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B15C__fzgx_offset_0, lbl_1_data_2B474__fzgx_offset_0}, {0x1020304, 0x10203,
    0x4050607, 0x8090A0B, 0xC0D0E0F, 0x10111213, 0x14151617, 0x18191A1B, 0x1C1D1E1F, 0x20212223,
    0x10200, 0x10203, 0x4050600, 0x10203, 0x4050607, 0x42494746, 0x49534830, 0x31000000,
    0x574F524D, 0x0, 0x4B494E47, 0x5F434F42, 0x52410000, 0x53414E44, 0x5F464953, 0x48000000,
    0x53414E44, 0x5F424952, 0x44000000}, {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9},
    {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0}, {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0},
    {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x44610000, 0x102,
    0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000, 0x102,
    0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000, 0x102,
    0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0}
}};
#ifdef __MWERKS__
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[1]; void *p_4[1]; u32 w_8[3]; void *p_14[1]; u32 w_18[4]; void *p_28[1];
        u32 w_2C[153];
    } r;
    u32 w[164];
} fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0 = {{
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000,
    0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43FA0000, 0x447A0000,
    0x1, 0x1, 0x43480000, 0x43C80000, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43FA0000, 0x442F0000,
    0x1, 0x1, 0x43C80000, 0x44480000, 0x0, 0x1, 0x44BB8000, 0x451C4000,
    0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x42C80000, 0x43480000, 0x1, 0x1, 0x42C80000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43FA0000,
    0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x451C4000, 0x453B8000,
    0x1, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x1, 0x447A0000, 0x44FA0000}
}};
#else
/* fn_1_9A7BC writes this object through the copy; it is the one fn_1_9A5CC and the others use */
FZGX_OWNER(lbl_1_data_2C8D0);
#define fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0 (*(Fn9A770PoolWords *)lbl_1_data_2C8D0__fzgx_owner)
#endif
#pragma section code_type ".fzgxpool"
static void fn_1_9A7BC_fzgx_data_layout_lbl_1_data_2A0C0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A0C0.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A8D8.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2AEC4.w;
    s = *(u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0.w;
}
#pragma section code_type ".text"

void fn_1_9A7BC(void) {
    Fn9A7BCB *b;
    Fn9A7BCA *a = (Fn9A7BCA *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0));
    Fn9A7BCC *c;
    f32 y, x;
    s32 v;
    if (Fn9A7BC_flag(a) != 0) {
        v = 4;
    } else {
        v = ((s32)fn_1_58C4());
    }
    b = (Fn9A7BCB *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2C8D0.w));
    {
        Fn9A7BCA *src = (Fn9A7BCA *)((uptr)((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0));
        x = src->unk_98;
        y = src->unk_94;
        src->unk_88 = v;
        b->unk_c = x;
        b->unk_1c = y;
    }
    fn_1_103058();
    if (((Fn9A7BCA *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0)))->idx > 0 && (fn_1_9D260(), fn_1_9D230() == 0)) {
        c = (Fn9A7BCC *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2ABAC.w));
        c += ((Fn9A7BCA *)(((u8 *)fn_1_9A770__fzgx_pool_data_lbl_1_data_2A7E0)))->idx;
        c->fn();
    } else {
        fn_1_9AD88();
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_9A7BC */

/* fzgx:begin fn_1_9BBE4 */
typedef struct fn_1_11544_LiveCamVec fn_1_11544_LiveCamVec;

/* burner.c's .data block, defined in retail order so that every object is
   addressed off the section base the way the retail TU addresses it. */
#if FZGX_RETAIL_LAYOUT
typedef struct {
    u8 pad_0[0x2];
    u8 color[0x1A];
    f32 unk_1C;
    u8 pad_20[0xC];
    uptr lights[3];
    u8 pad_38[0xC];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    s32 unk_58;
    u8 pad_5C[0x8];
    s32 unk_64;
    u8 pad_68[0x20];
    u32 unk_88;
    u32 unk_8C;
    s32 unk_90;
    u8 pad_94[0x195C - 0x94];  /* PAL: lbl_1_data_2A7E0 .. lbl_1_data_2C824 is 0x6F4 bytes shorter than in USA (0x2050) */
} BurnerState;
#else
/* the head of lbl_1_data_2A7E0 at its host offsets (lights = unk_2C/unk_30/unk_34, material hooks) */
typedef struct {
    u8 pad_0[0x2];
    u8 color[0x1A];
    f32 unk_1C;
    u8 pad_20[__builtin_offsetof(Obj_1_data_2A7E0, unk_2C) - 0x20];
    uptr lights[3];
    u8 pad_38[__builtin_offsetof(Obj_1_data_2A7E0, unk_44) - __builtin_offsetof(Obj_1_data_2A7E0, unk_34) - sizeof(uptr)];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    s32 unk_58;
    u8 pad_5C[0x8];
    s32 unk_64;
    u8 pad_68[__builtin_offsetof(Obj_1_data_2A7E0, unk_88) - __builtin_offsetof(Obj_1_data_2A7E0, unk_64) - sizeof(s32)];
    u32 unk_88;
    u32 unk_8C;
    s32 unk_90;
} BurnerState;
#endif
typedef struct { uptr unk_0; u32 unk_4; uptr unk_8; } BurnerTypeEntry;

static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[20]; void *p_50[1]; u32 w_54[1]; void *p_58[1]; u32 w_5C[1]; void *p_60[1];
        u32 w_64[1]; void *p_68[1]; u32 w_6C[1]; void *p_70[1]; u32 w_74[31]; void *p_F0[1];
        u32 w_F4[1]; void *p_F8[1]; u32 w_FC[1]; void *p_100[1]; u32 w_104[1]; void *p_108[1];
        u32 w_10C[1]; void *p_110[1]; u32 w_114[1]; void *p_118[1]; u32 w_11C[1]; void *p_120[1];
        u32 w_124[1]; void *p_128[1]; u32 w_12C[1]; void *p_130[1]; u32 w_134[4]; void *p_144[1];
        u32 w_148[42]; void *p_1F0[1]; u32 w_1F4[1]; void *p_1F8[1]; u32 w_1FC[1]; void *p_200[1];
        u32 w_204[1]; void *p_208[1]; u32 w_20C[1]; void *p_210[1]; u32 w_214[1]; void *p_218[1];
        u32 w_21C[1]; void *p_220[1]; u32 w_224[1]; void *p_228[1]; u32 w_22C[1]; void *p_230[1];
        u32 w_234[1]; void *p_238[1]; u32 w_23C[1]; void *p_240[1]; u32 w_244[7]; void *p_260[1];
        u32 w_264[15]; void *p_2A0[1]; u32 w_2A4[1]; void *p_2A8[1]; u32 w_2AC[1]; void *p_2B0[1];
        u32 w_2B4[5]; void *p_2C8[1]; u32 w_2CC[1]; void *p_2D0[1]; u32 w_2D4[1]; void *p_2D8[1];
        u32 w_2DC[1]; void *p_2E0[1]; u32 w_2E4[1]; void *p_2E8[1]; u32 w_2EC[3]; void *p_2F8[1];
        u32 w_2FC[5]; void *p_310[1]; u32 w_314[19]; void *p_360[1]; u32 w_364[1]; void *p_368[1];
        u32 w_36C[1]; void *p_370[1]; u32 w_374[1]; void *p_378[1]; u32 w_37C[3]; void *p_388[1];
        u32 w_38C[1]; void *p_390[1]; u32 w_394[1]; void *p_398[1]; u32 w_39C[1]; void *p_3A0[1];
        u32 w_3A4[9]; void *p_3C8[1]; u32 w_3CC[5]; void *p_3E0[1]; u32 w_3E4[1]; void *p_3E8[1];
        u32 w_3EC[16]; void *p_42C[1]; u32 w_430[1]; void *p_434[1]; u32 w_438[1]; void *p_43C[1];
        u32 w_440[7]; void *p_45C[1]; u32 w_460[25]; void *p_4C4[1]; u32 w_4C8[1]; void *p_4CC[1];
        u32 w_4D0[1]; void *p_4D4[1]; u32 w_4D8[1]; void *p_4DC[1]; u32 w_4E0[1]; void *p_4E4[1];
        u32 w_4E8[1]; void *p_4EC[1]; u32 w_4F0[1]; void *p_4F4[1]; u32 w_4F8[1]; void *p_4FC[1];
        u32 w_500[1]; void *p_504[1]; u32 w_508[6]; void *p_520[1]; u32 w_524[19]; void *p_570[1];
        u32 w_574[1]; void *p_578[1]; u32 w_57C[1]; void *p_580[1]; u32 w_584[1]; void *p_588[1];
        u32 w_58C[1]; void *p_590[1]; u32 w_594[1]; void *p_598[1]; u32 w_59C[7]; void *p_5B8[1];
        u32 w_5BC[18]; void *p_604[1]; u32 w_608[1]; void *p_60C[1]; u32 w_610[1]; void *p_614[1];
        u32 w_618[1]; void *p_61C[1]; u32 w_620[1]; void *p_624[1]; u32 w_628[36]; void *p_6B8[1];
        u32 w_6BC[1]; void *p_6C0[1]; u32 w_6C4[1]; void *p_6C8[1]; u32 w_6CC[1]; void *p_6D0[1];
        u32 w_6D4[1]; void *p_6D8[1]; u32 w_6DC[1]; void *p_6E0[1]; u32 w_6E4[1]; void *p_6E8[1];
        u32 w_6EC[1]; void *p_6F0[1]; u32 w_6F4[1]; void *p_6F8[1]; u32 w_6FC[1]; void *p_700[1];
        u32 w_704[1]; void *p_708[1]; u32 w_70C[5];
    } r;
    u32 w[456]; u8 v[0x720];
} fzgx_pool_init_fzgx_obj_lbl_1_data_2A0C0 = {{
    {0x4F43455F, 0x4C494748, 0x544D4150, 0x5F410000, 0x4F43455F, 0x57415645, 0x5F504154, 0x5F420000,
    0x4F43455F, 0x4E414D49, 0x5F000000, 0x4F434E5F, 0x504F4F4C, 0x0, 0x42494742, 0x4C55455F,
    0x52454E5A, 0x5F465245, 0x41303100, 0x1}, {lbl_1_data_2A0C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A0D0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A0E0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0F8__fzgx_offset_0}, {0x3, 0x0, 0x5F6C746D,
    0x70000000, 0x5F6C746D, 0x70320000, 0x4F43455F, 0x43415343, 0x4144455F, 0x0, 0x4F43455F,
    0x4332375F, 0x43415343, 0x41444500, 0x43554245, 0x5F474154, 0x455F415F, 0x4C4F4400, 0x43554245,
    0x5F425F41, 0x5F4C4F44, 0x0, 0x43554245, 0x5F445F41, 0x5F4C4F44, 0x0, 0x42494742,
    0x4C55455F, 0x53554E30, 0x31000000, 0x2}, {lbl_1_data_2A13C__fzgx_offset_0}, {0x2}, {lbl_1_data_2A144__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A14C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A15C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A0EC__fzgx_offset_0}, {0x0}, {lbl_1_data_2A16C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A17C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A18C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A19C__fzgx_offset_0}, {0x3, 0x0, 0x5F5F5F00,
    0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3, 0x0, 0x5041544C, 0x414D505F, 0x41000000, 0x5041544C,
    0x414D505F, 0x42000000, 0x5041544C, 0x414D505F, 0x43000000, 0x5041544C, 0x414D505F, 0x44000000,
    0x424E535F, 0x534B595F, 0x4B554D4F, 0x5F000000, 0x4C49475F, 0x47524F55, 0x4E445F41, 0x0,
    0x4330385F, 0x5241494E, 0x524F4144, 0x0, 0x4330395F, 0x5241494E, 0x524F4144, 0x0,
    0x4332335F, 0x5241494E, 0x524F4144, 0x0, 0x4333345F, 0x5241494E, 0x524F4144, 0x0,
    0x52455041, 0x4952504F, 0x494E5400, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x0}, {lbl_1_data_2A240__fzgx_offset_0}, {0x0}, {lbl_1_data_2A250__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A260__fzgx_offset_0}, {0x0}, {lbl_1_data_2A270__fzgx_offset_0}, {0x0}, {lbl_1_data_2A280__fzgx_offset_0}, {0x0}, {lbl_1_data_2A290__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A2A0__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x464C4147, 0x0, 0x0},
    {lbl_1_data_2A314__fzgx_offset_0}, {0x3, 0x0, 0x464F525F, 0x4546465F, 0x48413031, 0x0, 0x464F525F,
    0x52454E5A, 0x5F465245, 0x41000000, 0x464F525F, 0x4546465F, 0x47524E4C, 0x49470000, 0x1},
    {lbl_1_data_2A32C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A33C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A34C__fzgx_offset_0}, {0x3, 0x0, 0x464F525F,
    0x53554E00, 0x0}, {lbl_1_data_2A37C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x1}, {lbl_1_data_2A1FC__fzgx_offset_0}, {0x3,
    0x0, 0x535F5348, 0x49500000, 0x0}, {lbl_1_data_2A3C4__fzgx_offset_0}, {0x3, 0x0, 0x53414E5F,
    0x57415645, 0x5F504154, 0x5F4D0000, 0x53414E5F, 0x57415645, 0x5F504154, 0x5F530000, 0x474F524F,
    0x46524147, 0x5F767478, 0x0, 0x474F524F, 0x46524147, 0x325F7674, 0x78000000, 0x1},
    {lbl_1_data_2A3DC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3EC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A3FC__fzgx_offset_0}, {0x1}, {lbl_1_data_2A40C__fzgx_offset_0}, {0x3,
    0x0, 0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A234__fzgx_offset_0}, {0x3, 0x0, 0x3, 0x0, 0x3, 0x0, 0x44494345,
    0x0, 0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x434F494E, 0x0, 0x0},
    {lbl_1_data_2A494__fzgx_offset_0}, {0x0}, {lbl_1_data_2A47C__fzgx_offset_0}, {0x3, 0x0, 0x4D45545F, 0x434F4D45, 0x54303200,
    0x4546465F, 0x524F434B, 0x46495245, 0x5F415F52, 0x32533100, 0x4546465F, 0x524F434B, 0x46495245,
    0x5F425F52, 0x32533100, 0x1}, {lbl_1_data_2A4B4__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4C0__fzgx_offset_0}, {0x1}, {lbl_1_data_2A4D4__fzgx_offset_0},
    {0x3, 0x0, 0x4D45545F, 0x42494753, 0x54415230, 0x31000000, 0x0}, {lbl_1_data_2A508__fzgx_offset_0},
    {0x3, 0x0, 0x3, 0x0, 0x454C565F, 0x544F5000, 0x454C565F, 0x434F4C4F,
    0x4E590000, 0x454C565F, 0x544F5745, 0x52424153, 0x4530315F, 0x415F4C4F, 0x44000000, 0x454C565F,
    0x43415247, 0x4F30315F, 0x415F4C4F, 0x44000000, 0x454C565F, 0x424F5830, 0x315F415F, 0x4C4F4400,
    0x0}, {lbl_1_data_2A210__fzgx_offset_0}, {0x0}, {lbl_1_data_2A21C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A228__fzgx_offset_0}, {0x0}, {lbl_1_data_2A234__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A530__fzgx_offset_0}, {0x0}, {lbl_1_data_2A538__fzgx_offset_0}, {0x0}, {lbl_1_data_2A544__fzgx_offset_0}, {0x0}, {lbl_1_data_2A55C__fzgx_offset_0},
    {0x0}, {lbl_1_data_2A570__fzgx_offset_0}, {0x3, 0x0, 0x57494E44, 0x4F573031, 0x0, 0x0},
    {lbl_1_data_2A5D0__fzgx_offset_0}, {0x3, 0x0, 0x53454152, 0x43483031, 0x0, 0x53454152, 0x43485F41,
    0x524D3031, 0x0, 0x53454152, 0x43485F41, 0x524D3032, 0x0, 0x5343414D, 0x504F494E,
    0x54303100, 0x464C4153, 0x48303100, 0x0}, {lbl_1_data_2A5D0__fzgx_offset_0}, {0x0}, {lbl_1_data_2A5EC__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A5F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A608__fzgx_offset_0}, {0x0}, {lbl_1_data_2A618__fzgx_offset_0}, {0x0}, {lbl_1_data_2A624__fzgx_offset_0}, {0x3,
    0x0, 0x3, 0x0, 0x43554245, 0x0, 0x0}, {lbl_1_data_2A66C__fzgx_offset_0}, {0x3,
    0x0, 0x4654565F, 0x4C4F474F, 0x0, 0x4654565F, 0x52494E47, 0x0, 0x4654565F,
    0x52494E47, 0x5F460000, 0x4654565F, 0x45415254, 0x48000000, 0x4654565F, 0x52494E47, 0x5F540000,
    0x0}, {lbl_1_data_2A684__fzgx_offset_0}, {0x1}, {lbl_1_data_2A690__fzgx_offset_0}, {0x1}, {lbl_1_data_2A69C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A6A8__fzgx_offset_0},
    {0x1}, {lbl_1_data_2A6B4__fzgx_offset_0}, {0x3, 0x0, 0x43415244, 0x49535000, 0x47414C44, 0x49535000,
    0x57494E4E, 0x45523031, 0x0, 0x57494E4E, 0x45523032, 0x0, 0x57494E4E, 0x45523033,
    0x0, 0x57494E4E, 0x45523034, 0x0, 0x48594F55, 0x53594F55, 0x53504F54, 0x0,
    0x48594F55, 0x53594F55, 0x0, 0x4D55545F, 0x47524F55, 0x4E440000, 0x4D55545F, 0x53544152,
    0x53000000, 0x4D55545F, 0x43495459, 0x5F4C4947, 0x48545300, 0x0}, {lbl_1_data_2A6F0__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A6F8__fzgx_offset_0}, {0x0}, {lbl_1_data_2A700__fzgx_offset_0}, {0x0}, {lbl_1_data_2A70C__fzgx_offset_0}, {0x0}, {lbl_1_data_2A718__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A724__fzgx_offset_0}, {0x0}, {lbl_1_data_2A730__fzgx_offset_0}, {0x0}, {lbl_1_data_2A740__fzgx_offset_0}, {0x0}, {lbl_1_data_2A74C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2A758__fzgx_offset_0}, {0x0}, {lbl_1_data_2A764__fzgx_offset_0}, {0x3, 0x0, 0x0, 0x0, 0x0}
}};
#ifdef __MWERKS__
/* PAL: layout scaffold of lbl_1_data_2A7E0 up to the tail of lbl_1_data_2C824, 0x6F4 bytes shorter than the USA span; only the size and the section it
   lands in matter, the retail bytes of this span are PAL's own and are not reproduced */
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    u32 w[0x195C / 4];
    BurnerState v;
} fzgx_pool_init_fzgx_obj_burner_state = {{
    FZGX_BE32_WORD(0x8080), FZGX_BE32_WORD(0x80000000)
}};
#else
/* retail lbl_1_data_2A7E0 itself: fn_1_9BBE4 reads the stores the stage code makes to it */
#define fzgx_pool_init_fzgx_obj_burner_state (*(union { BurnerState v; } *)&lbl_1_data_2A7E0)
#endif
#if FZGX_RETAIL_LAYOUT
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        void *p_0[1]; u32 w_4[1]; void *p_8[2]; u32 w_10[1]; void *p_14[2]; u32 w_1C[1];
        void *p_20[2]; u32 w_28[1]; void *p_2C[2]; u32 w_34[1]; void *p_38[1]; u32 w_3C[2];
        void *p_44[1];
    } r;
    u32 w[18]; BurnerTypeEntry v[6];
} fzgx_pool_init_fzgx_obj_burner_types = {{
    {lbl_1_data_2C7F8__fzgx_offset_0}, {0x3}, {lbl_1_data_2C7BC__fzgx_offset_0, lbl_1_data_2C804__fzgx_offset_0}, {0x9}, {lbl_1_data_2C7C0__fzgx_offset_0, lbl_1_data_2C80C__fzgx_offset_0}, {0x0},
    {lbl_1_data_2C7E4__fzgx_offset_0, lbl_1_data_2C818__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7E8__fzgx_offset_0, lbl_1_data_2C824__fzgx_offset_0}, {0x1}, {lbl_1_data_2C7F0__fzgx_offset_0}, {0x0,
    0x0}, {lbl_1_data_2C86C__fzgx_offset_0}
}};
#else
/* the five {name, count, index list} entries are the tail of lbl_1_data_2C824 (fn_1_9D420 walks them the same
   way); a pointer-widened copy of the retail words made every entry read a pointer half as its count */
#include "rel/main_rel/data/lbl_1_data_2C824.h"
_Static_assert(sizeof(Data_lbl_1_data_2C824) == 0x10 + 5 * sizeof(BurnerTypeEntry), "lbl_1_data_2C824 entries");
#define fzgx_pool_init_fzgx_obj_burner_types (*(union { BurnerTypeEntry v[5]; } *)&lbl_1_data_2C824.at_C)
#endif
static union { u8 v[0x8]; u32 w[2]; } fzgx_pool_init_fzgx_obj_burner_pad_27B8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x00, 0x00, 0x00, 0x01, 0x44, 0x61
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[2]; } r; u32 w[8]; u8 v[0x20]; } fzgx_pool_init_fzgx_obj_burner_fx_27C0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x102, 0x1}, {lbl_1_data_2C870__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43C80000}
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[2]; } r; u32 w[8]; u8 v[0x20]; } fzgx_pool_init_fzgx_obj_burner_fx_27E0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x102, 0x1}, {lbl_1_data_2C890__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x43480000}
}};
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[2]; void *p_14[1]; u32 w_18[3]; void *p_24[1];
        u32 w_28[2];
    } r;
    u32 w[12]; u8 v[0x30];
} fzgx_pool_init_fzgx_obj_burner_fx_2800 = {{
    {0x102, 0x1}, {lbl_1_data_2C8B0__fzgx_offset_0}, {0x0, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x1, 0x447A0000,
    0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43FA0000}
}};
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[164]; } r; u32 w[167]; u8 v[0x29C]; } fzgx_pool_init_fzgx_obj_burner_fx_2830 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x3, 0x2}, {lbl_1_data_2C8D0__fzgx_offset_0}, {0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43FA0000, 0x447A0000,
    0x1, 0x1, 0x43480000, 0x43C80000, 0x1, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43FA0000, 0x442F0000,
    0x1, 0x1, 0x43C80000, 0x44480000, 0x0, 0x1, 0x44BB8000, 0x451C4000,
    0x0, 0x1, 0x447A0000, 0x44BB8000, 0x0, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x42C80000, 0x43480000,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x43480000, 0x43C80000,
    0x0, 0x1, 0x43FA0000, 0x447A0000, 0x1, 0x1, 0x447A0000, 0x44BB8000,
    0x0, 0x1, 0x42C80000, 0x43480000, 0x1, 0x1, 0x42C80000, 0x43960000,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x43480000, 0x43FA0000,
    0x1, 0x1, 0x43FA0000, 0x447A0000, 0x0, 0x1, 0x451C4000, 0x453B8000,
    0x1, 0x1, 0x43960000, 0x44160000, 0x1, 0x1, 0x43480000, 0x43960000,
    0x0, 0x1, 0x447A0000, 0x44FA0000, FZGX_BE32_WORD(0x6261636B), FZGX_BE32_WORD(0x67726F75), FZGX_BE32_WORD(0x6E642E63), 0x0,
    FZGX_BE32_WORD(0x25732573), FZGX_BE32_WORD(0x2E74706C), FZGX_BE32_WORD(0x2E6C7A00), FZGX_BE32_WORD(0x62672F00), FZGX_BE32_WORD(0x25732573), FZGX_BE32_WORD(0x2E676D61), FZGX_BE32_WORD(0x2E6C7A00)}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[1]; void *p_4[1]; u32 w_8[1]; } r; u32 w[3]; BurnerResourceData v; } fzgx_pool_init_fzgx_obj_burner_res_a = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0}
}};
#else
/* element 0 of the owner's course elements: the host pointer width gives it its own stride */
#define fzgx_pool_init_fzgx_obj_burner_res_a (*(BurnerResourceView *)&lbl_1_data_2CB8C.elems[0])
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[3]; void *p_18[1]; u32 w_1C[3]; void *p_28[1];
        u32 w_2C[2];
    } r;
    u32 w[13]; u8 v[0x34];
} fzgx_pool_init_fzgx_obj_burner_pad_2AD8 = {{
    {0x43700000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x43960000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0,
    0x443B8000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x447A0000}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[1]; } r; u32 w[4]; BurnerSavedResource v; } fzgx_pool_init_fzgx_obj_burner_saved_a = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x41, 0x4}, {lbl_1_data_2CB8C__fzgx_offset_0}, {0x0}
}};
#else
#define fzgx_pool_init_fzgx_obj_burner_saved_a (*(BurnerSavedView *)&lbl_1_data_2CB8C.group)
#endif
#ifdef __MWERKS__
static union { struct { u32 w_0[1]; void *p_4[1]; u32 w_8[1]; } r; u32 w[3]; BurnerResourceData v; } fzgx_pool_init_fzgx_obj_burner_res_b = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0}
}};
#else
/* element 0 of the owner's course elements: the host pointer width gives it its own stride */
#define fzgx_pool_init_fzgx_obj_burner_res_b (*(BurnerResourceView *)&lbl_1_data_2CF08.elems[0])
#endif
static union {  /* fzgx-allow: A1 retail data bytes and bindings */
    struct {
        u32 w_0[2]; void *p_8[1]; u32 w_C[3]; void *p_18[1]; u32 w_1C[3]; void *p_28[1];
        u32 w_2C[2];
    } r;
    u32 w[13]; u8 v[0x34];
} fzgx_pool_init_fzgx_obj_burner_pad_2B28 = {{
    {0x43160000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x437A0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0,
    0x43FA0000, 0x0}, {lbl_1_data_2C86C__fzgx_offset_0}, {0x0, 0x442F0000}
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[2]; void *p_8[1]; u32 w_C[1]; } r; u32 w[4]; BurnerSavedResource v; } fzgx_pool_init_fzgx_obj_burner_saved_b = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x41, 0x4}, {lbl_1_data_2CF08__fzgx_offset_0}, {0x0}
}};
#else
#define fzgx_pool_init_fzgx_obj_burner_saved_b (*(BurnerSavedView *)&lbl_1_data_2CF08.group)
#endif

#define BURNER_GROUP_A 25
#define BURNER_GROUP_B 42

extern s32 fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, s32, sptr, sptr, void *);

static const union { u32 w[3]; const u32 v[3]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const u32 fn_1_9BBE4__fzgx_pool_rodata_lbl_1_rodata_4200[12] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4AD21D10, 0x0, 0x43300000, 0x0, 0xFF, 0x0, 0x43300000, 0x80000000,  /* fzgx-allow: A1 retail data bytes */
    0x42700000, 0x0, 0x3FE00000, 0x0
};
static const union { u32 w[3]; const u32 v[3]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FF00000, 0x0, 0x43360B61
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F800000
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3ECCCCCD
}};
static const union { u32 w[1]; const u32 v[1]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3C888889
}};
static const union { u32 w[4]; const u32 v[4]; } fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xC7AFC800, 0x42C80000, 0xC3C88000, 0xBDCCCCCD
}};
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_data_2A0C0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: data section reaches three references first */
    s = fzgx_pool_init_fzgx_obj_lbl_1_data_2A0C0.v[0];
    s = *(u8 *)&fzgx_pool_init_fzgx_obj_burner_state.v;
    s = *(u8 *)fzgx_pool_init_fzgx_obj_burner_types.v;
}
static void fzgx_data_layout_lbl_1_rodata_41F0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC.v;
    s = *(u8 *)fn_1_9BBE4__fzgx_pool_rodata_lbl_1_rodata_4200;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C.v;
    s = *(u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60.v;
}
#pragma section code_type ".text"

#define K_ONE (*(f32 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_4244.v)
#define K_ZERO (*(f32 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41FC.v)
#define STATE (*state)
#define BURNER_MAX(a, b) ((a) > (b) ? (a) : (b))

void fn_1_9BBE4(void *arg0, uptr arg1, u32 arg2, Fn183D28Vec3 *arg3) {
    s32 v0;
    u32 v16;
    BurnerState *state;
    u32 v15;
    s32 texture_active;
    s16 v14;
    s32 light_active;
    uptr previous;
    s32 v33;
    uptr v31;
    uptr v32;
    s32 v18;
#define v19 arg1
    void *v10;
    u32 v12;
#define v13 arg0
    u32 v17;
    f32 v20;
    uptr v21;
    u32 v26; uptr v27; u32 v29;
    void *v30;
#define v28 v31
#define v34 arg1
    uptr v35; uptr v36;
    void *v37;
    uptr *light_table;
    u8 *color;
    Vec3f loc_48;
    Sig_fn_1_D7724_Vec3Bits loc_3C;
    u32 loc_30[3];
    f32 loc_2C;
    u32 loc_28;
    f32 loc_24;
    f32 loc_20;
    u32 loc_1C;
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    s32 loc_54;
    uptr *light;

#ifndef __MWERKS__
    /* the only COLI_HDR uses are under `arg3 == 0` (the bg_tow draws pass a matrix and never reach them) */
    if (arg3 == 0 && COLI_HDR == NULL) {
        return;
    }
    /* phys.c passes COLI_HDR->sub54, which is NULL for a course without placed objects */
    if (arg0 == NULL) {
        return;
    }
#endif
    previous = 0;
    texture_active = 0;
    v14 = 0;
    v0 = 0;
    if (fzgx_pool_init_fzgx_obj_burner_state.v.unk_90 != 0 && FN_1_9D230_ARG(*(u32 *)arg0) != 0) {
        v0 = 1;
    }
    loc_54 = 0;
    fn_1_566EC(1, 255);
    fn_800720B0(0);
    if (arg3 == 0) {
        GXInvalidateTexAll();
        if (fn_1_7B054() == 17 && fn_1_6F84() != 0
#ifndef __MWERKS__
            && COLI_HDR != NULL
#endif
            ) {
            /* the pointer is re-read after the first struct store (it may alias) */
            loc_54 = 1;
            fzgx_pool_init_fzgx_obj_burner_res_a.v.c = COLI_HDR->groups[BURNER_GROUP_A].elems->unk_8;
            fzgx_pool_init_fzgx_obj_burner_res_b.v.c = COLI_HDR->groups[BURNER_GROUP_B].elems->unk_8;
            lbl_1_bss_6EA58 = COLI_HDR->groups[BURNER_GROUP_A];
            lbl_1_bss_6EA68 = COLI_HDR->groups[BURNER_GROUP_B];
            COLI_HDR->groups[BURNER_GROUP_A] = fzgx_pool_init_fzgx_obj_burner_saved_a.v;
            COLI_HDR->groups[BURNER_GROUP_B] = fzgx_pool_init_fzgx_obj_burner_saved_b.v;
        }
    }
    v10 = (u8 *)arg0 + arg1 * BO_SIZE;
    state = &fzgx_pool_init_fzgx_obj_burner_state.v;
    light_table = state->lights;
    color = state->color;
    v12 = (u32)(arg1 << 12);
    v13 = v10;
    v15 = (u32)arg1;
    v16 = v12;
    while ((s32)v15 <= (s32)arg2) {
        if ((*(u32 *)v13 & 0x40000) != 0 || *(uptr *)((u8 *)v13 + BO_LIST) != 0)
            fn_1_9AF80((fn_1_9AF80_Obj *)v13, 1, 0);
        v17 = *(u32 *)v13;
        if ((v17 & 0x800000) == 0) goto next; /* Keep the verified branch to next. */
        if ((*(u32 *)((u8 *)v13 + BO_MASK) & STATE.unk_50) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0xE0) != 0 && (v17 & STATE.unk_48) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0x80000000) != 0) goto next; /* Keep the verified branch to next. */
        if (arg3 != 0) {
            lbl_8006DFE8(arg3);
            v20 = K_ONE;
        } else {
            if ((v17 & 0x100000) != 0) {
                lbl_8006D1BC((v16 + (STATE.unk_44 << 8)), &loc_24, &loc_20);
                lbl_8006D9E8(loc_24, K_ZERO, loc_20);
            } else {
                lbl_8006DCA4();
            }
            v21 = *(uptr *)((u8 *)v13 + BO_MTX);
            if (v21 != 0) {
                lbl_8006DFC4((void *)v21);
            } else {
                lbl_8006E0A4((u8 *)v13 + BO_POS);
                mathutil_mtxA_rotate_z(*(s16 *)((u8 *)v13 + BO_ROT + 4));
                mathutil_mtxA_rotate_y(*(s16 *)((u8 *)v13 + BO_ROT + 2));
                mathutil_mtxA_rotate_x(*(s16 *)((u8 *)v13 + BO_ROT));
                lbl_8006E13C((u8 *)v13 + BO_SCALE);
            }
            /* the field reads stay expression temporaries (CSE'd by the
               compiler) so the conditional result is copied into v20 */
#define SCALE_X (*(f32 *)((u8 *)v13 + BO_SCALE))
#define SCALE_Y (*(f32 *)((u8 *)v13 + BO_SCALE + 4))
#define SCALE_Z (*(f32 *)((u8 *)v13 + BO_SCALE + 8))
            v20 = BURNER_MAX(BURNER_MAX(SCALE_X, SCALE_Y), SCALE_Z);
            v26 = *(u32 *)v13;
            if ((v26 & 0x300) != 0) fn_1_9CCE8((v26 >> 8) & 3);
        }
        v27 = *(uptr *)((u8 *)v13 + BO_MODEL);
        if ((*(u32 *)v27 & 0x100) != 0) {
            v29 = STATE.unk_88;
            if (v29 == 1) v30 = fzgx_pool_init_fzgx_obj_burner_fx_27C0.v;
            else {
                v30 = fzgx_pool_init_fzgx_obj_burner_fx_2800.v;
                if (v29 == 2) v30 = fzgx_pool_init_fzgx_obj_burner_fx_27E0.v;
            }
            v28 = (uptr)fn_1_7A240((void *)v27, &loc_28, &loc_2C, v30, v20);
        } else if (STATE.unk_88 >= 3) {
            if (v0 != 0 && (*(u32 *)v13 & 0x200000) == 0 && (*(u32 *)v27 & 0x40) == 0) {
                v28 = (uptr)fn_1_7A240((void *)v27, &loc_28, &loc_2C, fzgx_pool_init_fzgx_obj_burner_fx_2830.v, v20);
            } else if ((*(u32 *)v27 & 0x41) != 0) {
                v28 = (uptr)fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
            } else {
                v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
                loc_2C = K_ONE;
            }
        } else if ((*(u32 *)v27 & 0x41) != 0) {
            v28 = (uptr)fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
        } else {
            v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
            loc_2C = K_ONE;
        }
        v31 = v28;
        if ((*(u32 *)v13 & 0x40000000) != 0)
            v31 = FZGX_MMU_ADDR(*(u32 *)(*(uptr *)(lbl_1_bss_38460[2] + 8) + 0x100));
        if (v31 == 0) goto next; /* Keep the verified branch to next. */
        loc_2C = (f32)(loc_2C * (BURNER_POOL_F64(fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_40.v) - *(f32 *)((u8 *)v13 + BO_ALPHA)));
        if ((*(u32 *)v13 & 0x400) != 0)
            fn_1_9CD6C(GCMF_CENTER(v31), GCMF_RADIUS(v31) * v20);
        v32 = *(uptr *)((u8 *)v13 + BO_DEST);
        v33 = FZGX_BE32_LOAD((u8 *)v31 + 4) & 0xC;
        if (v33 != 0) {
            v35 = *(uptr *)((u8 *)v13 + BO_LIST);
#ifndef __MWERKS__
            /* a model whose flags want a bone list on a record that has none: retail reads low memory. The later reads of the slot
               (v36, the entries[] lookups) name the member again, so each path is tested as it is read */
            if (v35 == 0) goto next; /* host-only skip to next, like the retail owner test below */
            if (*(uptr *)((u8 *)v13 + BO_LIST) == 0) goto next; /* host-only skip to next */
            if (((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner == 0) goto next; /* host-only skip to next */
            if (((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries == 0) goto next; /* host-only skip to next */
#endif
            if (((fn_1_9AF80_List *)v35)->owner == 0) goto next; /* Keep the verified branch to next. */
#ifndef __MWERKS__
            if (((fn_1_9AF80_List *)v35)->owner->entries == 0) goto next; /* host-only skip to next */
#endif
            lbl_8006DAEC();
            v36 = *(uptr *)((u8 *)v13 + BO_LIST);
            if (*(s32 *)v36 == 1) {
                if (v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4(((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries[29].mtx);
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    v37 = &loc_48;
                    fn_8006E250((Vec3f *)v37, (Vec3f *)v37);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758((Vec *)&loc_48, K_ONE);
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            } else if (*(s32 *)v36 == 3) {
                if (v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4(((fn_1_9AF80_List *)*(uptr *)((u8 *)v13 + BO_LIST))->owner->entries[5].mtx);
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    fn_8006E250(&loc_48, &loc_48);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758((Vec *)&loc_48, (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_58.v))));
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            }
            v35 = *(uptr *)((u8 *)v13 + BO_LIST);
            /* the scratch pointer walks from the model table to the entry; the
               in-place advance keeps the member offset out of the index product */
            v37 = ((fn_1_9AF80_List *)v35)->owner->entries;
            v37 = (MotaBone *)v37 + fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_4;
            lbl_8006DFC4(((MotaBone *)v37)->mtx);
            v34 = fn_1_54F5C(GCMF_CENTER(v31), GCMF_RADIUS(v31), v20);
            lbl_8006DB30();
        } else {
            v34 = fn_1_54F5C(GCMF_CENTER(v31), GCMF_RADIUS(v31), v20);
        }
        if ((s32)v34 == 0) goto next; /* Keep the verified branch to next. */
        fn_80072558();
        light_active = 0;
        if ((*(u32 *)v13 & 0xE000000) != 0) {
            for (v18 = 0, light = light_table; v18 < 3; v18++, light++) {
                if (*light != 0 && ((__rlwnm(*(u32 *)v13, (32 - (v18 + 25)) & 31, 31, 31))) != 0) {
                    fn_1_5638C(*light);
                    light_active = 1;
                }
            }
        }
        { const u32 *c;
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            c = (const u32 *)color;
        } else {
            loc_14 = (*(u32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_4C.v)));
            c = &loc_14;
        }
        fn_1_5631C(c);
        }
        if (v32 != 0 && (*(u32 *)v13 & 0x1E000) != 0) {
            f32 factor = (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_5C.v)));
            for (v19 = v32, v18 = 0; v18 < 4; v18++, v19 += sizeof(uptr)) {
                uptr p = *(uptr *)v19;
                if (p != 0) {
                    f32 t = factor * STATE.unk_1C;
                    fn_1_5616C(v18, *(f32 *)p * t, *(f32 *)(p + 4) * t);
                }
            }
            texture_active = 1;
        } else if (texture_active != 0) {
            texture_active = 0;
            fn_1_56018(0);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 0);
        fn_1_55FC4(v20);
        fn_1_55FF0(loc_2C);
        v17 = *(u32 *)v13;
        if ((v17 & 0x400000) != 0) {
            fn_1_56000(1, 3, 0);
            if (v33 == 0) fn_1_556B8((void *)v31);
            fn_1_56000(1, 3, 1);
            fn_1_55FC4(v20);
            fn_1_55FF0(loc_2C);
            if (STATE.unk_64 != 0)
                fn_1_553C4((void *)v31, STATE.unk_58);
            else {
                lbl_801A66CC->depthOffset = K_ZERO;
                fn_1_55210((void *)v31);
            }
            previous = 0;
        } else if ((v17 & 0x80010) != 0) {
            fn_1_566EC(1, 128);
            if (STATE.unk_64 != 0)
                lbl_801A66CC->depthOffset = (*(f32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_60.v)));
            if (v33 != 0) {
                v35 = *(uptr *)((u8 *)v13 + BO_LIST);
                fn_1_9D3E8((void *)v31, ((fn_1_9AF80_List *)v35)->owner, (void *)fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_8);
            } else fn_1_55210((void *)v31);
            fn_1_566EC(1, 255);
            previous = 0;
        } else {
            if (STATE.unk_64 != 0)
                lbl_801A66CC->depthOffset = K_ZERO;
            if (FZGX_BE16_LOAD((u8 *)v31 + 0x1C) == 0 && (loc_28 & 0x18) != 0 && K_ONE == loc_2C) {
                if (previous != v31) fn_80077E0C((void *)v31);
                if ((loc_28 & 0x10) != 0) fn_80076134();
                fn_1_55678((void *)v31);
                previous = v31;
            } else if (v33 != 0) {
                v35 = *(uptr *)((u8 *)v13 + BO_LIST);
                fn_1_9D3E8((void *)v31, ((fn_1_9AF80_List *)v35)->owner, (void *)fzgx_pool_init_fzgx_obj_burner_types.v[*(u32 *)v35].unk_8);
                previous = 0;
            } else if ((*(u32 *)v13 & 0x200000) != 0) {
                fn_1_556B8((void *)v31);
                previous = 0;
            } else if ((**(u32 **)((u8 *)v13 + BO_MODEL) & 0x20) != 0) {
                fn_80077E7C((void *)v31);
                previous = 0;
            } else {
                fn_1_55210((void *)v31);
                previous = 0;
            }
        }
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            loc_10 = (*(u32 *)(((u8 *)fzgx_pool_init_fzgx_pool_rodata_lbl_1_rodata_41F0_50.v)));
            fn_1_5631C(&loc_10);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 1);
        if (light_active != 0) fn_1_5638C(0);
next:
        v16 += 0x1000;
        v15++;
        v13 = (u8 *)v13 + BO_SIZE;
    }
    if (texture_active != 0) fn_1_56018(0);
    if (STATE.unk_64 != 0)
        lbl_801A66CC->depthOffset = K_ZERO;
    fn_1_566EC(0, 0);
    if (loc_54 != 0
#ifndef __MWERKS__
        && COLI_HDR != NULL
#endif
        ) {
        COLI_HDR->groups[BURNER_GROUP_A] = lbl_1_bss_6EA58;
        COLI_HDR->groups[BURNER_GROUP_B] = lbl_1_bss_6EA68;
    }
}
#undef K_ONE
#undef K_ZERO
#undef STATE
#undef BURNER_MAX
#undef v19
#undef v13
#undef v28
#undef v34
#undef SCALE_X
#undef SCALE_Y
#undef SCALE_Z
/* fzgx:end fn_1_9BBE4 */

/* fzgx:begin fn_1_9D420 */
typedef struct {
    char *unk_0;
    u32 unk_4;
    void *unk_8;
} fn_1_9D420_Entry;

typedef struct {
    u8 pad_0[0x24];
    void *unk_24;
} fn_1_9D420_Skeleton;


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base (lbl_1_data_2A0C0); the fzgx_pool_gap_ objects span the retail objects in between, and the
 * last gap ends where retail's string literals for this function start (0x2CC38) */
#ifdef __MWERKS__
u32 fn_1_9D420__fzgx_obj_lbl_1_data_2A0C0[4] = {1};
#else
FZGX_OWNER(lbl_1_data_2A0C0);
#define fn_1_9D420__fzgx_obj_lbl_1_data_2A0C0 (*(u32 (*)[4])(lbl_1_data_2A0C0__fzgx_owner + 0x0))
#endif
u8 fn_1_9D420__fzgx_pool_gap_2A0D0[0x2C824 - 0x6F4 - 0x2A0D0] = {1};
#ifdef __MWERKS__
u8 fn_1_9D420__fzgx_obj_lbl_1_data_2C824[0xC] = {1};
fn_1_9D420_Entry fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C[5] = {{NULL, 1}};
#else
/* the owner's at_C..at_44 members are the five entries; on LP64 they start at 0x10 and are 24 bytes each */
#include "rel/main_rel/data/lbl_1_data_2C824.h"
#define fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C ((fn_1_9D420_Entry *)&lbl_1_data_2C824.at_C)
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(Data_lbl_1_data_2C824) == 0x10 + 5 * sizeof(fn_1_9D420_Entry), "lbl_1_data_2C824 entries");
#endif
#endif
u8 fn_1_9D420__fzgx_pool_gap_2C86C[0x2CB60 - 0x2C86C] = {1};
#ifdef __MWERKS__
char fn_1_9D420__fzgx_obj_lbl_1_data_2CB60[0x2C] = "background.c";
#else
FZGX_OWNER(lbl_1_data_2CB60);
#define fn_1_9D420__fzgx_obj_lbl_1_data_2CB60 (*(char (*)[44])(lbl_1_data_2CB60__fzgx_owner + 0x0))
#endif
u8 fn_1_9D420__fzgx_pool_gap_2CB8C[0x2CC38 - 0x2CB8C] = {1};

/* looks up the entry named "M<n>" (n from byte 8 of the animator's +0xC record) in its skeleton's +0x24 table
 * and passes its index to fn_1_4270C, index 0 when there is no such entry */
static inline void fn_1_9D420_motion(ColiSub54C *anim) {
    fn_1_9D420_Skeleton *skel;
    char key[3];
    u32 index;
    u8 c;

    c = ((u8 *)anim->unk_C)[8];
    skel = anim->unk_4;
    key[0] = 'M';
    key[1] = c + '0';
    key[2] = 0;
    index = fn_1_41488(skel->unk_24, key);
    if (index == 0xFFFFFFFF) {
        index = 0;
    }
    fn_1_4270C(skel, NULL, index & 0xFFFF);
}

void fn_1_9D420(ColiSub54 *obj, s32 count) {
    s32 skl_size;
    s32 mta_size;
    LoadFile info;
    char path[0x80];
    s32 i;
    s32 j;
    char *name;
    u32 diff;
    u32 nlen;
    u32 mlen;
    char *model;
    void **skl;
    void **mta;

    fn_80006E10("motion");
    lbl_1_bss_6EA78 = (uptr)fn_1_4630(lbl_801A6410, 5 * sizeof(void *), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8D3);
    lbl_1_bss_6EA7C = (uptr)fn_1_4630(lbl_801A6410, 5 * sizeof(void *), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8D4);
    for (i = 0; i < count; i++, obj++) {
        if ((obj->flags & 0x1000) && obj->unk_38 != NULL) {
            for (j = 0; j < 5; j++) {
                name = fn_1_9D420__lbl_1_data_2C824__fzgx_offset_C[j].unk_0;
#ifndef __MWERKS__
                /* a record whose model entry or frame names the host builder could not read (stcoli.c coli_build_model_entry /
                 * coli_build_frames return NULL for an offset outside the file) */
                if (obj->unk_8 == NULL || obj->unk_8->frames == NULL || obj->unk_8->frames->name == NULL) {
                    break;
                }
#endif
                model = obj->unk_8->frames->name;
                nlen = (u32)strlen(name);
                mlen = (u32)strlen(model);
                diff = mlen - nlen;
                if (((diff == 5 && fn_8006FC5C(&model[mlen - 5], "_SKL0", (s32)strlen("_SKL0")) != 0) ||
                     (diff == 4 && fn_8006FC5C(&model[mlen - 4], "_SKL", (s32)strlen("_SKL")) != 0)) &&
                    fn_8006FC5C(name, model, nlen) != 0) {
                    skl = (void **)lbl_1_bss_6EA7C;
                    if (skl[j] == NULL) {
                        sprintf(path, "%s.skl", name);
                        if (fn_1_45730(path, &info) != 0) {
                            skl_size = fn_1_45B2C(&info);
                            skl_size = (skl_size + 0x1F) & ~0x1F;
                            skl[j] = fn_1_45D0(lbl_801A6410, skl_size, fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8F5);
                            fn_1_458A0(&info, skl[j], skl_size, 0);
                            fn_1_45850(&info);
#if !FZGX_RETAIL_LAYOUT
                            fzgx_mota_note_block(skl[j], (u32)skl_size); /* bounds the bone count and fn_1_4247C's parse */
#endif
                        }
                    }
                    if (skl[j] != NULL) {
                        obj->unk_38->unk_0 = j;
                        obj->unk_38->unk_4 =
                            fn_1_45D0(lbl_801A6410, SKL_BONE_COUNT(skl[j]) * sizeof(MotaBone) + sizeof(MotaSkel), fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x8FC);
                        fn_1_4247C(obj->unk_38->unk_4, (u8 *)obj->unk_38->unk_4 + sizeof(MotaSkel), skl[j]);
                    }
                    mta = (void **)lbl_1_bss_6EA78;
                    if (mta[j] == NULL) {
                        sprintf(path, "%s_test.mta", name);
                        if (fn_1_45730(path, &info) != 0) {
                            mta_size = fn_1_45B2C(&info);
                            mta_size = (mta_size + 0x1F) & ~0x1F;
                            mta[j] = fn_1_45D0(lbl_801A6410, mta_size, fn_1_9D420__fzgx_obj_lbl_1_data_2CB60, 0x907);
                            fn_1_458A0(&info, mta[j], mta_size, 0);
                            fn_1_45850(&info);
#if !FZGX_RETAIL_LAYOUT
                            fzgx_mota_note_block(mta[j], (u32)mta_size); /* bounds fn_1_41328's host conversion */
#endif
                        }
                    }
                    if (mta[j] != NULL) {
                        fn_1_426E4(obj->unk_38->unk_4, mta[j]);
                        fn_1_9D420_motion(obj->unk_38);
                    }
                    break;
                }
            }
        }
    }
    fn_80006E10("..");
}
/* fzgx:end fn_1_9D420 */
