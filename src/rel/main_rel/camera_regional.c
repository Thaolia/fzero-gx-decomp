/* Previously matched Japan/PAL units of camera.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "fzgx_run.h"

extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(u32, u32, u32);
extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(u8 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern void fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value);

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern void fn_1_8A0C(s16 index);

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;
#ifndef __MWERKS__
extern CameraState* camera_get_state_object(void);
#endif

/* fzgx:begin fn_1_6DD0 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(u32, u32, u32);
extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(u8 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern void fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value);

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern void fn_1_8A0C(s16 index);

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;


extern void lbl_8006DD14(void *, void *);
extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 *lbl_801A6D00;
extern void *lbl_801A66CC;

typedef struct {
    u32 unk_0;
    u8 unk_4;
} F6DD0Entry;

typedef struct {
    u32 unk_0;
    u8 pad[8];
    u32 unk_C;
} F6DD0Other;

typedef struct {
    Obj_1_bss_F68_Target *state;
    u8 *entries;
    F6DD0Other *other;
} F6DD0Bss;

/* volatile: retail preserves the flag-byte read and write even with a zero mask. */
static inline void F6DD0SetFlag(volatile F6DD0Entry *e, u8 flag) {
    e->unk_4 = e->unk_4 | flag;
}

void fn_1_6DD0(u8 index) {
    F6DD0Bss *bss = (F6DD0Bss *)&lbl_1_bss_F68;
    s8 mode;

    lbl_8006DD14((u8 *)lbl_801A6D00 + 0x30, lbl_801A66CC);
    if (FZGX_RUN(bss->state, lbl_1_bss_F68) == 0) {
        OSPanic(lbl_1_data_3318, 0x564, (u8 *)&lbl_1_data_35B0);
    }
    if ((FZGX_RUN(bss->state, lbl_1_bss_F68)->unk_0 & ((u32)1 << 31)) != 0) {
        *(u32 *)camera_get_state_object() |= ((u32)1 << 31);
    }
    mode = FZGX_RUN(bss->state, lbl_1_bss_F68)->unk_48;
    switch (mode) {
    case 9:
    case 10:
        FZGX_RUN(bss->other, live_camera)->unk_C |= ((u32)1 << 31);
        break;
    default: {
        /* volatile: retail preserves this byte read/modify/write for a zero mask. */
        F6DD0SetFlag((F6DD0Entry *)(FZGX_RUN(bss->entries, game_camera_entries) + index * 0x1FC), 0);
        break;
    }
    }
}
#endif
/* fzgx:end fn_1_6DD0 */

/* fzgx:begin fn_1_6EC0 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
u32 fn_1_6EC0(u8 index) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        return 0;
    }

    return game_camera_entries[index].unk_A8 == 0;
}
#endif
/* fzgx:end fn_1_6EC0 */

/* fzgx:begin camera_is_mode_0x0b */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
// Return whether the camera state is active and has the expected mode.
u32 camera_is_mode_0x0b(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }
    return (s8)state->unk_48 == 0x0B;
}
#endif
/* fzgx:end camera_is_mode_0x0b */

/* fzgx:begin fn_1_6F84 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
s32 fn_1_6F84(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        if (live_camera->unk_2 == 4) {
            return 1;
        }
        return 0;
    }

    return 0;
}
#endif
/* fzgx:end fn_1_6F84 */

/* fzgx:begin fn_1_7000 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
s32 fn_1_7000(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        if (live_camera->unk_2 == 5) {
            return 1;
        }
        return 0;
    }

    return 0;
}
#endif
/* fzgx:end fn_1_7000 */

/* fzgx:begin fn_1_707C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
typedef struct {
    u8 pad_0[2];
    s16 unk_2;
    u8 pad_4[0x1F8];
} fn_1_707C_Entry;

typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
} fn_1_707C_Flag;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
Obj_1_bss_F68_Target *fzgx_obj_lbl_1_bss_F68;
u8 *fzgx_obj_game_camera_entries;
u8 *fzgx_obj_live_camera;
#else
#define fzgx_obj_lbl_1_bss_F68 lbl_1_bss_F68
#define fzgx_obj_game_camera_entries game_camera_entries
#define fzgx_obj_live_camera live_camera
#endif

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_F68;
    s = *(u8 *)&fzgx_obj_game_camera_entries;
    s = *(u8 *)&fzgx_obj_live_camera;
}
#pragma section code_type ".text"

static inline fn_1_707C_Flag * fn_1_707C_read_pointer(void) { return (fn_1_707C_Flag *)fzgx_obj_live_camera; }
s32 fn_1_707C(u8 arg0) {
    u32 i;
    s32 value;
    fn_1_707C_Entry *cur;
    u32 count;
    u32 id;
    fn_1_707C_Entry *entries;
    fn_1_707C_Flag *flags;
    Obj_1_bss_F68_Target *obj;
    fn_1_707C_Entry * fzgx_live;

    if ((obj = (Obj_1_bss_F68_Target *)fzgx_obj_lbl_1_bss_F68) == 0) {
        return 0;
    }

    fzgx_live = (fn_1_707C_Entry *)fzgx_obj_game_camera_entries;
    entries = fzgx_live;
    i = 0;
    id = arg0;
    count = obj->unk_49;
    flags = fn_1_707C_read_pointer();
    cur = entries;

    {
    u32 fzgx_loop_i_1063;
for (fzgx_loop_i_1063 = 0; fzgx_loop_i_1063 < count; fzgx_loop_i_1063++) {
        if ((fzgx_loop_i_1063 == 0 && ((s8)obj->unk_48 == 9 || (s8)obj->unk_48 == 10)) ||
            (fzgx_loop_i_1063 == 3 && (s8)obj->unk_48 == 6)) {
            value = flags->unk_6;
        } else if (fzgx_loop_i_1063 == 1 && (s8)obj->unk_48 == 10) {
            value = entries->unk_2;
        } else {
            value = cur->unk_2;
        }
        if (value == id) {
            return 1;
        }
        cur = (fn_1_707C_Entry *)((u8 *)cur + 0x1FC);
    }
    i = fzgx_loop_i_1063;
}
    return 0;
}
#endif
/* fzgx:end fn_1_707C */

/* fzgx:begin camera_set_entry_field_0xa8 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void camera_set_entry_field_0xa8(u8 index, s16 value) {
    // Store the selected camera entry's parameter.
    game_camera_entries[index].unk_A8 = value;
}
#endif
/* fzgx:end camera_set_entry_field_0xa8 */

/* fzgx:begin fn_1_715C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_715C(u8 index, s16 value) {
    // Toggle the camera effect associated with this entry before storing its state.
    if (game_camera_entries[index].unk_A8 == 0 && index < 4) {
        if (value == 0) {
            if (lbl_1_bss_F78 == 0) {
                fn_1_A2DF4(index, 0xa5000000, 8);
                lbl_1_bss_F78 = 1;
            }
        } else if (game_camera_entries[index].unk_A4 == 0 &&
                   lbl_1_bss_F78 != 0) {
            fn_1_A2DF4(index, 0xa5000000,
                       (&lbl_1_bss_6F1E4.unk_8)[index * 10]);
            lbl_1_bss_F78 = 0;
        }
    }

    game_camera_entries[index].unk_A4 = value;
}
#endif
/* fzgx:end fn_1_715C */

/* fzgx:begin camera_get_entry_field_0xa8 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
s16 camera_get_entry_field_0xa8(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].unk_A8;
}
#endif
/* fzgx:end camera_get_entry_field_0xa8 */

/* fzgx:begin camera_get_entry_field_0xa4 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
s16 camera_get_entry_field_0xa4(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].unk_A4;
}
#endif
/* fzgx:end camera_get_entry_field_0xa4 */

/* fzgx:begin fn_1_8708 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "layout_check.h"

typedef struct {
    u8 pad_0[LAYOUT_OFFSETOF(Obj_1_bss_F68_Target, unk_58)];
    f32 values[2][2];
} fn_1_8708_View;
#include "psvec.h"
#include "dolphin/os/OSFastCast.h"

struct fn_1_6400_lbl_801A6410 {
    u32 unk_0;
};

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;
extern void *lbl_8006DD14(void *, void *);
extern CameraState* camera_get_state_object(void);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(s32 arg0, u32 arg1, s32 arg2);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(s32 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern f32 fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value, f32 arg1);
extern u32 *lbl_801A6D00;
extern void *lbl_801A66CC;
extern const f32 lbl_1_rodata_194;

s32 fn_1_8708(s32 mode, f32 *value0, f32 *value1) {
    Obj_1_bss_F68_Target **pp;
    Obj_1_bss_F68_Target *obj;

    pp = &lbl_1_bss_F68;
    if (*pp == 0) {
        return -1;
    }
    obj = *pp;
    if ((obj->unk_0 & 0x80000000) != 0) {
        *value0 = lbl_1_rodata_194;
        *value1 = lbl_1_rodata_194;
        return 1;
    }
    *value0 = ((f32 (*)[2])((fn_1_8708_View *)obj)->values)[mode][0];
    *value1 = ((f32 (*)[2])((fn_1_8708_View *)*pp)->values)[mode][1];
    return 1;
}
#endif
/* fzgx:end fn_1_8708 */

/* fzgx:begin live_camera_set_shake noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(u32, u32, u32);
extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(u8 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern void fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value);

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern void fn_1_8A0C(s16 index);

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;

// Marks the camera state active, accumulates a position delta, and tracks the highest value.
void live_camera_set_shake(s32 value, const f32 *delta) {
    LiveCamera *state;

    if (live_camera == 0) {
        OSPanic(lbl_1_data_3318, 0x89a, lbl_1_data_360C);
    }

    state = live_camera;
    state->unk_AC = 1;
    state->unk_CC += delta[0];
    state->unk_D0 += delta[1];
    state->unk_D4 += delta[2];

    if (value < 0 || (s32)state->unk_B0 < 0) {
        state->unk_B0 = -1;
    } else if ((s32)state->unk_B0 < value) {
        state->unk_B0 = value;
    }
}
#endif
/* fzgx:end live_camera_set_shake */

/* fzgx:begin fn_1_8840 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

extern const f32 lbl_1_rodata_188;
extern void OSPanic(u8 *file, int line, u8 *message, ...);

void fn_1_8840(void) {
    LiveCamera *state;
    f32 value;

    if (live_camera == 0) {
        OSPanic(lbl_1_data_3318, 0x8b6, lbl_1_data_3630);
    }

    state = live_camera;
    value = lbl_1_rodata_188;
    state->unk_AC = 0;
    state->unk_B0 = 0;
    state->unk_C0 = value;
    state->unk_C4 = value;
    state->unk_C8 = value;
    state->unk_CC = value;
    state->unk_D0 = value;
    state->unk_D4 = value;
    state->unk_E4 = value;
    state->unk_E8 = value;
    state->unk_EC = value;
    state->unk_E4 = value;
    state->unk_E8 = value;
    state->unk_EC = value;
}
#endif
/* fzgx:end fn_1_8840 */

/* fzgx:begin game_camera_set_shake noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(u32, u32, u32);
extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(u8 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern void fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value);

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern void fn_1_8A0C(s16 index);

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;

extern GameCameraEntry *game_camera_entries;  // array of 0x1FC-byte records

// Updates the selected camera state with a movement delta and tracks its highest value.
void game_camera_set_shake(s16 index, s16 mode, s32 value, const f32 *delta) {
    GameCameraEntry *camera;

    if (index < 0) {
        return;
    }

    if (game_camera_entries + index == 0) {
        OSPanic(lbl_1_data_3318, 0x8d1, lbl_1_data_3654);
    }

    camera = game_camera_entries + index;
    if (mode != camera->unk_2) {
        fn_1_8A0C(index);
        return;
    }

    camera->unk_10C = 1;
    camera->unk_12C += delta[0];
    camera->unk_130 += delta[1];
    camera->unk_134 += delta[2];
    camera->unk_150 += delta[2];
    camera->unk_154 += delta[1];
    camera->unk_158 += delta[0];

    if (value < 0 || (s32)camera->unk_110 < 0) {
        camera->unk_110 = -1;
    } else if ((s32)camera->unk_110 < value) {
        camera->unk_110 = value;
    }
}
#endif
/* fzgx:end game_camera_set_shake */

/* fzgx:begin fn_1_8A0C noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern const f32 lbl_1_rodata_188;

void fn_1_8A0C(s16 index) {
    GameCameraEntry *entry;
    f32 value;

    if (index >= 0) {
        if (game_camera_entries + index == 0) {
            OSPanic(lbl_1_data_3318, 0x8f8, lbl_1_data_3654);
        }
        entry = game_camera_entries + index;
        value = lbl_1_rodata_188;
        entry->unk_10C = 0;
        entry->unk_110 = 0;
        entry->unk_120 = value;
        entry->unk_124 = value;
        entry->unk_128 = value;
        entry->unk_12C = value;
        entry->unk_130 = value;
        entry->unk_134 = value;
        entry->unk_144 = value;
        entry->unk_148 = value;
        entry->unk_14C = value;
        entry->unk_144 = value;
        entry->unk_148 = value;
        entry->unk_14C = value;
    }
}
#endif
/* fzgx:end fn_1_8A0C */

/* fzgx:begin camera_init noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "psvec.h"
#include "dolphin/os/OSFastCast.h"

struct fn_1_6400_lbl_801A6410 {
    u32 unk_0;
};

extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;
extern void *lbl_8006DD14(void *, void *);
extern CameraState* camera_get_state_object(void);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 lbl_1_bss_F78;
extern void fn_1_A2DF4(s32 arg0, u32 arg1, s32 arg2);
extern f32 lbl_1_rodata_188;
extern s32 fn_1_8708(s32 mode, f32 *value0, f32 *value1);
extern void fn_1_8A0C(s16 index);
extern f32 fn_1_A6FE8(void);
extern void fn_1_8D08(GameCameraEntry *value, f32 arg1);
extern u32 *lbl_801A6D00;
extern void *lbl_801A66CC;
extern const f32 lbl_1_rodata_194;

// Initialize camera state before passing the shared camera object onward.
void camera_init(void) {
    fn_1_8D08(game_camera_entries, fn_1_A6FE8());
}
#endif
/* fzgx:end camera_init */

/* fzgx:begin live_camera_get noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
// Return the shared camera object used by the camera system.
LiveCamera *live_camera_get(void) {
    return live_camera;
}
#endif
/* fzgx:end live_camera_get */

/* fzgx:begin game_camera_get noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
// Return the current camera target object.
GameCameraEntry *game_camera_get(void) {
    return game_camera_entries;
}
#endif
/* fzgx:end game_camera_get */
