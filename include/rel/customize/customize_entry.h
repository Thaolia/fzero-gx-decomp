#ifndef REL_CUSTOMIZE_CUSTOMIZE_ENTRY_H
#define REL_CUSTOMIZE_CUSTOMIZE_ENTRY_H

#include "types.h"

/* Hand-owned: the machine records the customize module keeps: lbl_3_bss_20860 (one per save slot,
 * 4), the heap table behind lbl_3_bss_20854.unk_0 (41, filled by fn_1_80C18) and the single record
 * of lbl_3_bss_7EBA4 / lbl_3_bss_7EDCC.unk_0. They are main_rel's Car objects (0x440 bytes on
 * the console, larger where pointers widen), so outside MWCC they are the shared type and every
 * stride is its sizeof. Under MWCC each function keeps the retail view of the record and the
 * literal 0x440. */
#ifdef __MWERKS__
#define CUSTOMIZE_ENTRY_SIZE 0x440
#define CUSTOMIZE_ENTRY_HANDLE 0x324
#else
#include "game/main_rel/car_types.h"
typedef Car CustomizeEntry;
#define CUSTOMIZE_ENTRY_SIZE ((s32)sizeof(CustomizeEntry))
#define CUSTOMIZE_ENTRY_HANDLE __builtin_offsetof(CustomizeEntry, unk_324)
#endif
#define CUSTOMIZE_ENTRY_COUNT 41

/* The generated headers name the entry through its pointer holders (the targets of lbl_3_bss_7EBA4
 * and of the work area's first member). Include this header before them and they are the real
 * type. MWCC keeps the generated 32-bit views, whose pointer fields are integers and whose halfword
 * at 0x3BA is unk_3BA; Car calls it lod. */
#ifdef __MWERKS__
#define CUSTOMIZE_ENTRY_PTR(x) (x)
#define CUSTOMIZE_ENTRY_LOD(e) ((e)->unk_3BA)
#else
#define FZGX_TYPEDEF_Obj_3_bss_7EBA4_Target
typedef Car Obj_3_bss_7EBA4_Target;
#define FZGX_TYPEDEF_Obj_3_bss_2C7C0_At0
typedef Car Obj_3_bss_2C7C0_At0;
#define CUSTOMIZE_ENTRY_PTR(x) ((void *)(x))
#define CUSTOMIZE_ENTRY_LOD(e) ((e)->lod)
#endif
#define CUSTOMIZE_ENTRY_TABLE_SIZE (CUSTOMIZE_ENTRY_COUNT * CUSTOMIZE_ENTRY_SIZE)
#define CUSTOMIZE_SAVE_ENTRIES 4

#endif  // REL_CUSTOMIZE_CUSTOMIZE_ENTRY_H
