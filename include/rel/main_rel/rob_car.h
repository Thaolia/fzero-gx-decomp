#ifndef REL_MAIN_REL_ROB_CAR_H
#define REL_MAIN_REL_ROB_CAR_H

/* The Rob/character object (retail size 0x4E0) as every file that reaches into it sees it: the
 * one definition behind rob.c's Fn8E7D0Car, car.c's per-function copies and accessory.c's owner
 * views (rob.c, accessory.c and accessory_b.c include this; car.c passes it by pointer only).
 * It holds pointers before +0x148, so on LP64 its members move: views name the member they
 * reach through ROB_OFFSET instead of a PowerPC constant. */
#include "types.h"
#include "fzgx_layout.h"
#include "game/vec3.h"
#include "rel/main_rel/rob_object.h"
#include "rel/main_rel/motasglist.h"

/* the address of member m of a T that sits at p: the object's members by retail offset */
#ifdef __MWERKS__
#define ROB_OFFSET(T, m) ((uptr)&((T *)0)->m)
#else
#define ROB_OFFSET(T, m) __builtin_offsetof(T, m)
#endif
#define ROB_AT(p, T, m) ((u8 *)(p) + ROB_OFFSET(T, m))
#define ROB_CAR(p, m) ROB_AT(p, Fn8E7D0Car, m)

/* fn_1_95238 */
typedef struct fn_1_95238_lbl_801A6D00 {
    u32 unk_0;
} fn_1_95238_lbl_801A6D00;

/* fn_1_8F62C */
typedef struct Fn8F62CResult {
    u16 unk_0;
    u16 unk_2;
    f32 unk_4;
    u16 unk_8;
    u16 unk_A;
} Fn8F62CResult;

/* fn_1_8E7D0 */
typedef struct Fn8E7D0Part {
    u16 unk_0;
    u8 pad_2[0x2];
    u16 *unk_4;
    MotaSkel *unk_8;
    fn_1_95238_lbl_801A6D00 *unk_C;
    Fn8F62CResult unk_10;
    s32 unk_1C;
} Fn8E7D0Part;

/* the lip-sync track player at 0x488 (fn_1_97288, fn_1_97F80, fn_1_98104) */
typedef struct RobTrack {
    u32 kind : 3;
    u32 volume : 29;
} RobTrack;

typedef struct RobLip {
    s8 unk_0;
    s8 start;
    s8 kind;
    s8 prevKind;
    s32 count;
    s32 length;
    f32 blend;
    f32 volume;
    f32 prevVolume;
    s32 index;
    s32 handle;
    void *resource;
    s32 trackCount;
    RobTrack *track;
    char *name;
} RobLip;

/* fn_1_92554 */
typedef struct {
    u16 unk_0;
    u16 unk_2;
    char *unk_4;
    u8 *unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    Vec3 unk_18;
} Part92554;

/* fn_1_8E7D0 */
typedef struct Fn8E7D0Car {
    s32 unk_0;
    s32 unk_4[5];
    u32 unk_18;
    MotaList *unk_1C;
    void *unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38[20];
    u32 unk_88;
    s32 unk_8C;
    s32 unk_90;
    u32 unk_94;
    u8 unk_98;
    u8 pad_99[0x3];
    u32 unk_9C;
    s16 unk_A0;
    s16 unk_A2;
    s16 unk_A4;
    u8 pad_A6[0x2];
    Vec3 unk_A8;
    f32 unk_B4;
    f32 unk_B8;
    Part92554 *unk_BC[5];
    s32 unk_D0[5];
    void *unk_E4[5];
    void *unk_F8[5][4];
    Fn8E7D0Part unk_148[6];
    Fn8E7D0Part unk_208[20];
    RobLip unk_488;
    u32 unk_4B8;
    u32 unk_4BC[4];
    u8 pad_4CC[8];
    Vec3 unk_4D4;
} Fn8E7D0Car;


/* retail's layout of the object (typedef-array checks: rob.c does not take layout_check.h) */
#if FZGX_RETAIL_LAYOUT
typedef char rob_object_size_check[(sizeof(Fn8E7D0Car) == 0x4E0) ? 1 : -1];
typedef char rob_lip_size_check[(sizeof(RobLip) == 0x30) ? 1 : -1];
typedef char rob_lip_offset_check[((uptr)&((Fn8E7D0Car *)0)->unk_488 == 0x488) ? 1 : -1];
typedef char rob_lip_name_check[((uptr)&((RobLip *)0)->name == 0x2C) ? 1 : -1];
typedef char rob_blink_check[((uptr)&((Fn8E7D0Car *)0)->unk_4B8 == 0x4B8) ? 1 : -1];
typedef char rob_vec_check[((uptr)&((Fn8E7D0Car *)0)->unk_4D4 == 0x4D4) ? 1 : -1];
typedef char rob_node_slot_check[((uptr)&((MotaList *)0)->unk_34 == 0x34) ? 1 : -1];
typedef char rob_node_motion_check[((uptr)&((MotaList *)0)->unk_12 == 0x12) ? 1 : -1];
typedef char rob_part_size_check[(sizeof(Fn8E7D0Part) == 0x20) ? 1 : -1];
typedef char rob_part_array_check[((uptr)&((Fn8E7D0Car *)0)->unk_208 == 0x208) ? 1 : -1];
typedef char rob_e7d0car_unk_20_check[((uptr)&((Fn8E7D0Car *)0)->unk_20 == 0x20) ? 1 : -1];
typedef char rob_e7d0car_unk_38_check[((uptr)&((Fn8E7D0Car *)0)->unk_38 == 0x38) ? 1 : -1];
typedef char rob_e7d0car_unk_88_check[((uptr)&((Fn8E7D0Car *)0)->unk_88 == 0x88) ? 1 : -1];
typedef char rob_e7d0car_unk_BC_check[((uptr)&((Fn8E7D0Car *)0)->unk_BC == 0xBC) ? 1 : -1];
typedef char rob_e7d0car_unk_D0_check[((uptr)&((Fn8E7D0Car *)0)->unk_D0 == 0xD0) ? 1 : -1];
typedef char rob_e7d0car_unk_E4_check[((uptr)&((Fn8E7D0Car *)0)->unk_E4 == 0xE4) ? 1 : -1];
typedef char rob_e7d0car_unk_F8_check[((uptr)&((Fn8E7D0Car *)0)->unk_F8 == 0xF8) ? 1 : -1];
typedef char rob_e7d0car_unk_148_check[((uptr)&((Fn8E7D0Car *)0)->unk_148 == 0x148) ? 1 : -1];
typedef char rob_e7d0car_unk_4BC_check[((uptr)&((Fn8E7D0Car *)0)->unk_4BC == 0x4BC) ? 1 : -1];
typedef char rob_e7d0part_unk_8_check[((uptr)&((Fn8E7D0Part *)0)->unk_8 == 0x8) ? 1 : -1];
typedef char rob_e7d0part_unk_C_check[((uptr)&((Fn8E7D0Part *)0)->unk_C == 0xC) ? 1 : -1];
typedef char rob_e7d0part_unk_1C_check[((uptr)&((Fn8E7D0Part *)0)->unk_1C == 0x1C) ? 1 : -1];
typedef char rob_node_link_check[((uptr)&((MotaList *)0)->unk_1C == 0x1C) ? 1 : -1];
typedef char rob_node_skel_check[((uptr)&((MotaList *)0)->unk_08 == 0x8) ? 1 : -1];
typedef char rob_node_base_check[((uptr)&((MotaList *)0)->unk_14 == 0x14) ? 1 : -1];
typedef char rob_node_count_check[((uptr)&((MotaList *)0)->unk_26 == 0x26) ? 1 : -1];
typedef char rob_node_check[((uptr)&((MotaList *)0)->unk_4C == 0x4C) ? 1 : -1];
#endif

/* Owner views (accessory.c, accessory_b.c) place their members by these: the retail offsets as
 * the shared type has them (the byte count before member m, between member a's end and b). */
#define ROB_CAR_SKEL unk_148[0].unk_8
#define ROB_CAR_AT(m) ROB_OFFSET(Fn8E7D0Car, m)
#define ROB_CAR_GAP(a, b) (ROB_CAR_AT(b) - ROB_CAR_AT(a) - sizeof(((Fn8E7D0Car *)0)->a))
#define ROB_CAR_SPAN(a, b) (ROB_CAR_AT(b) - ROB_CAR_AT(a))

#if FZGX_RETAIL_LAYOUT
typedef char rob_e7d0car_unk_8C_check[(ROB_CAR_AT(unk_8C) == 0x8C) ? 1 : -1];
typedef char rob_e7d0car_unk_90_check[(ROB_CAR_AT(unk_90) == 0x90) ? 1 : -1];
typedef char rob_e7d0car_unk_A0_check[(ROB_CAR_AT(unk_A0) == 0xA0) ? 1 : -1];
typedef char rob_e7d0car_unk_B8_check[(ROB_CAR_AT(unk_B8) == 0xB8) ? 1 : -1];
typedef char rob_e7d0car_skel_check[(ROB_CAR_AT(ROB_CAR_SKEL) == 0x150) ? 1 : -1];
#endif

#endif
