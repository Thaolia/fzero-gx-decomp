/* Previously matched Japan/PAL units of _prolog_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "dolphin/hw_regs.h"
#include "layout_check.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/task_pool.h"



typedef struct fn_1_426C_Node {
    void *field_0;
    void *field_4;
    void *next;
    void *prev;
    u32 id;
    u32 unk_14;
    void (*callback)(void *, u32);
    u32 unk_1C;
    void *data;
} fn_1_426C_Node;

typedef struct fn_1_426C_Manager {
    void *field_0;
    fn_1_426C_Node *nodes;
} fn_1_426C_Manager;

struct fn_1_3C98_lbl_1_bss_DA5 {
    u8 unk_0;
};

struct fn_1_44B4_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    uptr unk_10;
};

struct fn_1_4438_lbl_1_bss_DC4 {
    u32 unk_0;
};

struct fn_1_3CF0_lbl_1_data_2B80 {
    u8 pad_0[0x18];
    void *unk_18;
    char message[0x28];
    u8 unk_44[0xAC];
};

typedef struct fn_1_4374_Node fn_1_4374_Node;

struct fn_1_4374_Node {
    void *field_0;
    void *field_4;
    fn_1_4374_Node *next;
    fn_1_4374_Node *prev;
};

struct fn_1_4404_lbl_1_bss_DC0 {
    u32 unk_0;
};

extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern u16 lbl_1_bss_990[4];
extern u8 lbl_1_bss_D78;
extern u8 lbl_1_bss_DA6;
extern u32 lbl_1_bss_DB0[2];
extern uptr lbl_1_bss_DA8;
extern void fn_1_43A4(void);
extern u32 lbl_1_data_2C70;
extern int fn_80008E84(int heap);
extern uptr lbl_1_bss_DAC;
#ifdef __MWERKS__
extern u16 lbl_1_bss_96A;
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_96C;
#endif
extern u8 lbl_1_data_2B78[4];
#include "dolphin/os/OSTime.h"
extern u32 lbl_1_bss_D7C[10];
extern u8 lbl_1_bss_DA4;
extern struct fn_1_3C98_lbl_1_bss_DA5 lbl_1_bss_DA5;
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps);
extern struct fn_1_44B4_lbl_1_bss_DB8 lbl_1_bss_DB8;
#ifdef __MWERKS__
extern struct fn_1_4438_lbl_1_bss_DC4 lbl_1_bss_DC4;
#else
/* Outside MWCC lbl_1_bss_DB8 owns DB8..DCB: fn_1_44B4 and fn_1_451C reach DC0, DC4 and DC8 through it. */
#define lbl_1_bss_DC4 (*(struct fn_1_4438_lbl_1_bss_DC4 *)&lbl_1_bss_DB8.unk_C)
#endif
extern u8 lbl_1_bss_AA0[336];
extern u8 lbl_1_rodata_108[88];
extern void fn_1_3BDC(u32 arg0);
extern u32 fn_1_3C18(s32);
extern u8 fn_1_3BB0(u32);
extern struct fn_1_3CF0_lbl_1_data_2B80 lbl_1_data_2B80;
extern void OSReport(const char *msg, ...);
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);
#ifdef __MWERKS__
extern struct fn_1_4404_lbl_1_bss_DC0 lbl_1_bss_DC0;
#else
#define lbl_1_bss_DC0 (*(struct fn_1_4404_lbl_1_bss_DC0 *)&lbl_1_bss_DB8.unk_8)
#endif
extern int fn_80008F60(void *start, void *end);

/* fzgx:begin fn_1_3B34 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3B34(void) {
    u32 i;

    fn_80008BEC(lbl_1_bss_AA0, 0, 0x150);
    i = 0;
    do {
        fn_80008BA8(lbl_1_bss_AA0 + i * 0x54, lbl_1_rodata_108, 0x54);
        i++;
    } while (i < 4);
}
#endif
/* fzgx:end fn_1_3B34 */

/* fzgx:begin fn_1_3BB0 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
u8 fn_1_3BB0(u32 arg0) {
    return *((u8 *)&lbl_1_data_2B78 + arg0);
}
#endif
/* fzgx:end fn_1_3BB0 */

/* fzgx:begin fn_1_3BC0 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3BC0(void) {
    lbl_1_bss_990[0] = 0;
    lbl_1_bss_990[1] = 0;
    lbl_1_bss_990[2] = 0;
    lbl_1_bss_990[3] = 0;
}
#endif
/* fzgx:end fn_1_3BC0 */

/* fzgx:begin fn_1_3BDC */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3BDC(u32 arg0) {
    u32 t0;
    t0 = OSGetTick();
    *(u32 *)((u8 *)&lbl_1_bss_D7C + (arg0 << 2)) = t0;
}
#endif
/* fzgx:end fn_1_3BDC */

/* fzgx:begin fn_1_3C18 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
/* Milliseconds elapsed since the tick stored in slot arg0. */
u32 fn_1_3C18(volatile s32 arg0) /* volatile: retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - ((u32 *)(((u8 *)&lbl_1_bss_D7C)))[arg0]) * 8) / (OS_TIMER_CLOCK / 125000);
}
#endif
/* fzgx:end fn_1_3C18 */

/* fzgx:begin fn_1_3C78 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3C78(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    lbl_1_bss_DA4 = 0;
}
#endif
/* fzgx:end fn_1_3C78 */

/* fzgx:begin fn_1_3C98 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3C98(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    if (lbl_1_bss_DA5.unk_0 != 0) { return; }
    lbl_1_bss_DA5.unk_0 = 1;
}
#endif
/* fzgx:end fn_1_3C98 */

/* fzgx:begin fn_1_3CC4 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_3CC4(void) {
    if (lbl_1_bss_D78 == 0) {
        return;
    }
    if (lbl_1_bss_DA6 == 0) {
        lbl_1_bss_DA6 = 1;
    }
}
#endif
/* fzgx:end fn_1_3CC4 */

/* fzgx:begin fn_1_3CF0 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
/* 0x24-byte work node: 32 fixed nodes follow the manager, then `count` extra nodes */




#pragma opt_propagation off
static inline void fn_1_3CF0_init_fixed(struct fn_1_3CF0_Mgr *mgr, struct fn_1_3CF0_Node *nodes, struct fn_1_3CF0_lbl_1_data_2B80 *data, u32 j) {
    struct fn_1_3CF0_Node *fixed_e;
    for (fixed_e = nodes; j < 32; j++, fixed_e++) {
        mgr->slots[0] = fixed_e;
        mgr = (struct fn_1_3CF0_Mgr *)((u8 *)mgr + sizeof(mgr->slots[0]));
        fixed_e->func = fn_1_4370;
        fixed_e->unk_18 = 0;
        fixed_e->next = NULL;
        fixed_e->prev = NULL;
        fixed_e->id = j;
        fixed_e->unk_14 = 0;
        fixed_e->data = data->unk_18;
    }
}
void fn_1_3CF0(struct fn_1_3CF0_Mgr *buf, u32 count) {
    struct fn_1_3CF0_lbl_1_data_2B80 *data = &lbl_1_data_2B80;
    struct fn_1_3CF0_Node *fixed_e;
    struct fn_1_3CF0_Node *e;
    struct fn_1_3CF0_Mgr *mgr;
    u32 j;
    struct fn_1_3CF0_Node *prev;
    struct fn_1_3CF0_Node *nodes;
    u32 i;

    if (count == 0) {
        OSReport(data->message);
    }
    (*((struct fn_1_3CF0_Mgr * *)&lbl_1_bss_DAC)) = buf;
    mgr = buf;
    buf->unk_8 = 0;
    nodes = buf->nodes;
    if (count == 0) {
        buf->free_list = NULL;
    } else {
        buf->free_list = &nodes[32];
    }
    buf++;
    mgr->fixed = nodes;
    mgr->count = count;
    mgr->unk_10 = 0;
    mgr->unk_14 = 0;

    /* extra nodes: a doubly linked free list */
    prev = NULL;
    for (i = 32, e = &nodes[32]; i < count + 32; i++, e++) {
        e->func = NULL;
        e->unk_18 = 0;
        e->unk_4 = 0;
        e->id = i;
        e->prev = prev;
        e->next = e + 1;
        e->unk_14 = 0;
        e->data = data->unk_44;
        prev = e;
    }
    nodes[count + 31].next = NULL;

    /* fixed nodes */
    fn_1_3CF0_init_fixed(mgr, nodes, data, 0);
}
#endif
/* fzgx:end fn_1_3CF0 */

/* fzgx:begin fn_1_3F8C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
typedef struct Fn1_3F8C_Entry Fn1_3F8C_Entry;

struct Fn1_3F8C_Entry {
    void *func;
    void *arg;
    Fn1_3F8C_Entry *next;
    Fn1_3F8C_Entry *prev;
    s32 result;
    u32 stamp;
    void *reserved18;
    u32 reserved1c;
    char *name;
};

typedef struct Fn1_3F8C_Table {
    Fn1_3F8C_Entry *head;
    Fn1_3F8C_Entry *fixed;
    Fn1_3F8C_Entry *current;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    Fn1_3F8C_Entry *slots[32];
} Fn1_3F8C_Table;

// Retrieves an entry from the free list and links it into the indexed list.
s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority) {
    Fn1_3F8C_Table *table = (Fn1_3F8C_Table *)lbl_1_bss_DAC;
    Fn1_3F8C_Entry *entry = table->head;
    u8 *slot;
    Fn1_3F8C_Entry *link;

    if (entry == 0) {
        return -1;
    }

    table->head = entry->next;
    slot = (u8 *)table + priority * sizeof(Fn1_3F8C_Entry *);
    link = *(Fn1_3F8C_Entry **)(slot + LAYOUT_OFFSETOF(Fn1_3F8C_Table, slots));
    entry->next = link->next;
    entry->prev = *(Fn1_3F8C_Entry **)(slot + LAYOUT_OFFSETOF(Fn1_3F8C_Table, slots));
    entry->arg = arg;
    entry->func = func;
    entry->reserved18 = 0;
    entry->reserved1c = 0;
    entry->name = name;
    entry->stamp = lbl_1_bss_DB0[0];

    if (entry->next != 0) {
        entry->next->prev = entry;
    }

    link = *(Fn1_3F8C_Entry **)(slot + LAYOUT_OFFSETOF(Fn1_3F8C_Table, slots));
    link->next = entry;
    return entry->result;
}
#endif
/* fzgx:end fn_1_3F8C */

/* fzgx:begin fn_1_4010 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
// Store a value in the indexed entry of the active table.
void *fn_1_4010(s32 arg0, void *arg1) {
    uptr *table = (uptr *)lbl_1_bss_DAC;
    u8 *entry = (u8 *)table[1] + arg0 * sizeof(struct fn_1_3CF0_Node);

    *(void **)(entry + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, unk_18)) = arg1;
    return entry;
}
#endif
/* fzgx:end fn_1_4010 */

/* fzgx:begin fn_1_4030 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
struct fn_1_4030_lbl_1_bss_DA8 {
    uptr unk_0;
};

void *fn_1_4030(void *arg0) {
    uptr v0;
    uptr v1;
    uptr v2;
    v0 = *(uptr *)((*(struct fn_1_4030_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_8));
    v1 = *(uptr *)(v0);
    v2 = (uptr)arg0;
    if (v1 == 0) {
    v2 = 0;
    return (void *)v2;
    }
    *(uptr *)((u8 *)v0 + 0) = v2;
    v2 = v1;
    return (void *)v2;
}
#endif
/* fzgx:end fn_1_4030 */

/* fzgx:begin fn_1_4060 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
uptr fn_1_4060(void) {
    u32 *base;
    uptr *slot;

    base = (u32 *)lbl_1_bss_DA8;
    slot = *(uptr **)((u8 *)base + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_8));
    *slot = 0;
    return (uptr)slot;
}
#endif
/* fzgx:end fn_1_4060 */

/* fzgx:begin fn_1_407C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
struct fn_1_407C_lbl_1_bss_DAC {
    uptr unk_0;
};
struct fn_1_407C_lbl_1_bss_DA8 {
    uptr unk_0;
};


void fn_1_407C(void) {
    uptr var_r31;
    uptr temp_r30;
    s32 temp_r29;
    u8 temp_r28;
    s32 var_r27;
    void *var_r24;
    s32 (*temp_r23)(void *);

    var_r27 = 0;
    temp_r30 = (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0;
    var_r31 = temp_r30;
    temp_r29 = *(s32 *)((temp_r30) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_10));
    temp_r28 = (*(s32 *)((temp_r30) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_14)));
    do {
        if (!(temp_r29 & (1 << var_r27))) {
            var_r24 = (*(void **)((u8 *)((*(void **)((var_r31) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, slots)))) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, next)));
            while (var_r24 != NULL) {
                temp_r23 = (s32 (*)(void *))(*(s32 (**)(void *))(var_r24));
                (*(void **)((temp_r30) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_8))) = var_r24;
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = temp_r30;
                if (((temp_r28 == 0) || ((u8) (temp_r28 & (*(s32 *)((u8 *)(var_r24) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, unk_14)))) != 0)) && (temp_r23 != NULL)) {
                    fn_1_3BDC(5U);
                    temp_r23(*(void **)((u8 *)(var_r24) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, unk_4)));
                    (*(s32 *)((u8 *)(var_r24) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, unk_1C))) = ((*(s32 *)((u8 *)(var_r24) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, unk_1C))) + fn_1_3C18(5));
                }
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = temp_r30;
                if ((*(void **)((temp_r30) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_8))) == var_r24) {
                    var_r24 = (*(void **)((u8 *)(var_r24) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Node, next)));
                    if (temp_r23 == NULL) {
                        fn_1_43A4();
                    }
                } else {
                    var_r24 = NULL;
                }
                            }
        }
        var_r27 += 1;
        var_r31 += sizeof(void *);
    } while (var_r27 < 0x20);
    (*(void **)((temp_r30) + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, unk_8))) = NULL;
    (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
    (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = 0;
}
#endif
/* fzgx:end fn_1_407C */

/* fzgx:begin fn_1_41A8 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
typedef struct fn_1_41A8_Node fn_1_41A8_Node;
struct fn_1_41A8_Node {
    void *field_0;
    void *field_4;
    fn_1_41A8_Node *next;
    void *field_c;
    u32 field_10;
    u32 field_14;
    void (*callback)(void *, u32);
};

typedef struct List List;
struct List {
    void *field_0;
    void *field_4;
    fn_1_41A8_Node *head;
};

typedef struct fn_1_41A8_Manager fn_1_41A8_Manager;
struct fn_1_41A8_Manager {
    void *field_0;
    void *field_4;
    fn_1_41A8_Node *head;
};

void fn_1_41A8(void) {
    fn_1_41A8_Manager *entry;
    fn_1_41A8_Manager *manager;
    uptr *dac;
    uptr *da8;
    int i;
    fn_1_41A8_Node *node;
    void (*callback)(void *, u32);

    dac = &lbl_1_bss_DAC;
    manager = (fn_1_41A8_Manager *)*dac;
    if (manager != 0) {
        da8 = &lbl_1_bss_DA8;
        entry = manager;
        i = 0;
        while (i < 32) {
            node = (*(List **)((u8 *)entry + LAYOUT_OFFSETOF(struct fn_1_3CF0_Mgr, slots)))->head;
            while (node != 0) {
                callback = node->callback;
                manager->head = node;
                *dac = (uptr)manager;
                *da8 = (uptr)manager;
                if (callback != 0) {
                    callback(node->field_4, 1);
                }
                *dac = (uptr)manager;
                *da8 = (uptr)manager;
                node = node->next;
                fn_1_43A4();
            }
            i++;
            entry = (fn_1_41A8_Manager *)((u8 *)entry + sizeof(void *));
        }
        manager->head = 0;
        lbl_1_bss_DAC = (uptr)manager;
        lbl_1_bss_DA8 = 0;
    }
}
#endif
/* fzgx:end fn_1_41A8 */

/* fzgx:begin fn_1_426C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#pragma opt_propagation off
void fn_1_426C(u32 arg0) {
    fn_1_426C_Manager *mgr = (*((fn_1_426C_Manager * *)&lbl_1_bss_DAC));
    fn_1_426C_Node *node = &mgr->nodes[arg0];
    void (*callback)(void *, u32);

    if (arg0 < 32 || node->field_0 == 0) {
        return;
    }

    callback = node->callback;
    if (callback != NULL) {
        fn_1_426C_Manager *saved = (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8));
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8)) = mgr;
        callback(node->field_4, 1);
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DAC)) = mgr;
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8)) = saved;
    }
    fn_1_4374( (fn_1_4374_Node **)(fn_1_426C_Manager *)(mgr), (fn_1_4374_Node *)(fn_1_426C_Node *)(node));
}
#pragma opt_propagation reset
#endif
/* fzgx:end fn_1_426C */

/* fzgx:begin fn_1_4404 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
u32 fn_1_4404(void) {
    u32 t0;
    t0 = ((u32)fn_80008E84(lbl_1_bss_DC0.unk_0));
    lbl_1_data_2C70 = t0;
    return t0;
}
#endif
/* fzgx:end fn_1_4404 */

/* fzgx:begin fn_1_4438 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_4438(void) {
    u32 t0;
    t0 = ((u32)fn_80008E84(lbl_1_bss_DC4.unk_0));
    lbl_1_data_2C70 = t0;
}
#endif
/* fzgx:end fn_1_4438 */

/* fzgx:begin fn_1_446C */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_446C(void) {
    fn_80008E84(lbl_1_data_2C70);
    lbl_1_data_2C70 = (u32)-1;
}
#endif
/* fzgx:end fn_1_446C */

/* fzgx:begin fn_1_44A4 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
struct fn_1_44A4_lbl_1_bss_DC4 {
    u32 unk_0;
};

u32 fn_1_44A4(void) {
    return (*(struct fn_1_44A4_lbl_1_bss_DC4 *)&lbl_1_bss_DC4).unk_0;
}
#endif
/* fzgx:end fn_1_44A4 */

/* fzgx:begin fn_1_44B4 */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
void fn_1_44B4(void) {
    struct fn_1_44B4_lbl_1_bss_DB8 *p_lbl_1_bss_DB8;
    uptr t0; uptr t1, t2; u32 t3;
    p_lbl_1_bss_DB8 = (struct fn_1_44B4_lbl_1_bss_DB8 *)&lbl_1_bss_DB8;
    t0 = ((uptr)OSGetArenaHi());
    t1 = ((uptr)OSGetArenaLo());
    t2 = ((uptr)fn_80008EC8( (void *)(uptr)(t1), (void *)(uptr)(t0), 8));
    p_lbl_1_bss_DB8->unk_10 = t2;
    t3 = ((u32)fn_80008F60( (void *)(uptr)(t2), (void *)(uptr)(((t2 + 0xE0000) - 2848))));
    p_lbl_1_bss_DB8->unk_C = t3;
    p_lbl_1_bss_DB8->unk_8 = -1;
}
#endif
/* fzgx:end fn_1_44B4 */
