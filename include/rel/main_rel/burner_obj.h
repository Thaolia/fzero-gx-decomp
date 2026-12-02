#ifndef REL_MAIN_REL_BURNER_OBJ_H
#define REL_MAIN_REL_BURNER_OBJ_H

#include "types.h"
#include "game/vec3.h"
#include "game/main_rel/car_types.h"
#include "layout_check.h"

/* Hand-owned: the engine-flame object of burner.c (0x4AC bytes on PowerPC). fn_1_981C4 allocates a
 * pool of 120 of them; fn_1_983CC fills one on the stack from a machine's burner descriptor and
 * fn_1_98640 copies it into the pool. The type functions (burner.c's lbl_1_data_27DE0 table)
 * receive it as the node. Members are named by their retail offset. */
typedef struct BurnerObj {
    struct BurnerObj *prev;
    struct BurnerObj *next;
    s32 type;          /* index into lbl_1_data_27DE0 */
    Vec3 unk_0C;       /* emitter position, local */
    Vec3 unk_18;       /* emitter direction, local */
    f32 unk_24;        /* size */
    Vec3 unk_28;       /* flame colour (idle) */
    Vec3 unk_34;       /* flame colour (boost) */
    s32 unk_40;        /* state: 0 idle, 1 boost, 2 super boost */
    s32 unk_44;        /* frame counter (fn_1_9885C seeds it with a random bit) */
    CarBody *owner;    /* the machine's body; compared with fn_1_984F0/fn_1_985EC's key */
    Vec3 unk_4C;       /* direction, world */
    Vec3 unk_58;       /* position, world */
    Vec3 unk_64;       /* position delta of the last frame */
    s16 unk_70;        /* sprite angle */
    u8 pad_72[0x2];
    f32 unk_74;        /* length */
    Vec3 unk_78[4][21];/* trail of the last four frames */
    Vec3 unk_468;      /* colour, eased towards unk_28 / unk_34 */
    u8 unk_474[0x30];  /* matrix */
    f32 unk_4A4;
    s32 unk_4A8;       /* boost countdown */
} BurnerObj;

struct BurnerType;

/* a queued draw: the event fn_1_98E18 posts, whose callback is fn_1_98F28 */
typedef struct BurnerEvent {
    void *unk_0;
    void (*callback)(struct BurnerEvent *);
    BurnerObj *entry;
} BurnerEvent;

typedef struct BurnerType {
    void (*init)(BurnerObj *obj);
    void (*remove)(BurnerObj *obj, struct BurnerType *type);
    void (*f8)(BurnerObj *obj, struct BurnerType *type);
    void (*draw)(BurnerObj *obj, struct BurnerType *type);
    void (*f10)(void);
} BurnerType;

CHECK_SIZE(BurnerObj, 0x4AC);
CHECK_OFFSET(BurnerObj, type, 0x8);
CHECK_OFFSET(BurnerObj, unk_0C, 0xC);
CHECK_OFFSET(BurnerObj, unk_24, 0x24);
CHECK_OFFSET(BurnerObj, unk_40, 0x40);
CHECK_OFFSET(BurnerObj, owner, 0x48);
CHECK_OFFSET(BurnerObj, unk_4C, 0x4C);
CHECK_OFFSET(BurnerObj, unk_58, 0x58);
CHECK_OFFSET(BurnerObj, unk_70, 0x70);
CHECK_OFFSET(BurnerObj, unk_74, 0x74);
CHECK_OFFSET(BurnerObj, unk_78, 0x78);
CHECK_OFFSET(BurnerObj, unk_468, 0x468);
CHECK_OFFSET(BurnerObj, unk_474, 0x474);
CHECK_OFFSET(BurnerObj, unk_4A4, 0x4A4);
CHECK_OFFSET(BurnerObj, unk_4A8, 0x4A8);
CHECK_SIZE(BurnerEvent, 0xC);
CHECK_SIZE(BurnerType, 0x14);

#endif
