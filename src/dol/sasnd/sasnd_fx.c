#include "sasnd/sasnd.h"
#include "dolphin/ax.h"
#include "fzgx_endian.h"
#include "sasnd/axfx_exp.h"

extern u32 fn_800090A4(u32);
extern u32 lbl_801A6410;
extern u32 fn_80024DF0(void *);
extern u32 fn_80024378(void *);
extern s32 fn_800253F0(void *);
extern s32 fn_80025C70(void *);
extern u32 fn_80024D84(void *);
extern void fn_80024E3C(void *, void *);
extern u32 fn_80024308(void *);
extern void fn_800243C4(void *, void *);
extern s32 fn_800251F0(void *);
extern void fn_80025504(void *, void *);
extern void fn_80025C28(void *);
extern void fn_80025854(void *, void *);

#if VERSION == VERSION_PAL
/* PAL: the effect records are no longer checked against the free heap (no `available`, no callback), the
 * record index is checked against the table's count, and aux A also takes a fifth effect (type 4, the expanded
 * reverb), only while the output mode byte (+0x463) is 3. */
void fn_8006331C(u8 arg0, u8 arg1) {
    u32 i;
    u32 found = 255;
    u32 *cursor;
    u32 *table;
    u32 *record;
    u32 offset;
    u8 *resource;
#ifndef __MWERKS__
    offset = 0; /* no effect on aux A: the aux B parameters follow the record word */
#endif
    if (arg0 != 255 || (arg0 == 255 && arg1 == 127)) {
        if (arg1 != 255) {
            if (arg1 != 127) {
                for (i = 0; i < 16; i++) {
                    if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF && arg0 == lbl_801A6C80->chan[i].unk_E) {
                        found = i;
                        break;
                    }
                }
                if (found == 255) {
                    return;
                }
                if (lbl_801A6C80->unk_472 == arg0 && lbl_801A6C80->unk_473 == arg1) {
                    return;
                }
                resource = (u8 *)&lbl_801A6C80->chan[found];
                resource = (u8 *)((SndChan *)resource)->bank;
                table = (u32 *)(resource + FZGX_BE32_LOAD(resource + SND_BANK_OFS(0x30)));
                cursor = table;
                if (FZGX_BE32_LOAD(table) < arg1) {
                    return;
                }
                for (i = 0; i <= arg1; i++) {
                    cursor++;
                }
                record = (u32 *)((u8 *)table + FZGX_BE32_LOAD(cursor));
                switch (lbl_801A6C80->unk_470) {
                case 0:
                    fn_80024DF0(&lbl_801939B4);
                    break;
                case 1:
                    fn_80024378(&lbl_80193680);
                    break;
                case 2:
                    fn_800253F0(&lbl_80193404);
                    break;
                case 3:
                    fn_80025C70(&lbl_80193308);
                    break;
                case 4:
                    fn_80027918(&lbl_801964A8);
                    break;
                }
                AXRegisterAuxACallback(0, 0);
                switch (lbl_801A6C80->unk_471) {
                case 0:
                    fn_80024DF0(&lbl_80193860);
                    break;
                case 1:
                    fn_80024378(&lbl_801934A0);
                    break;
                case 2:
                    fn_800253F0(&lbl_80193368);
                    break;
                case 3:
                    fn_80025C70(&lbl_801932A8);
                    break;
                }
                AXRegisterAuxBCallback(0, 0);
                lbl_801A6C80->unk_470 = FZGX_BE32_LOAD(record + 0) >> 24;
                lbl_801A6C80->unk_471 = FZGX_BE32_LOAD(record + 0) >> 16;
                lbl_801A6C80->unk_472 = arg0;
                lbl_801A6C80->unk_473 = arg1;
                switch (lbl_801A6C80->unk_470) {
                case 0:
                    lbl_801939B4.unk_13C = 0;
                    lbl_801939B4.unk_148 = FZGX_BE32_LOAD(record + 1) / 1000.0f;
                    lbl_801939B4.unk_150 = FZGX_BE32_LOAD(record + 2) / 1000.0f;
                    lbl_801939B4.unk_14C = FZGX_BE32_LOAD(record + 3) / 1000.0f;
                    lbl_801939B4.unk_140 = FZGX_BE32_LOAD(record + 4) / 1000.0f;
                    lbl_801939B4.unk_144 = FZGX_BE32_LOAD(record + 5) / 1000.0f;
                    fn_80024D84(&lbl_801939B4);
                    AXRegisterAuxACallback((AXAuxCallback)fn_80024E3C, &lbl_801939B4);
                    offset = 20;
                    break;
                case 1:
                    lbl_80193680.unk_1C4 = 0;
                    lbl_80193680.unk_1D0 = FZGX_BE32_LOAD(record + 1) / 1000.0f;
                    lbl_80193680.unk_1D8 = FZGX_BE32_LOAD(record + 2) / 1000.0f;
                    lbl_80193680.unk_1D4 = FZGX_BE32_LOAD(record + 3) / 1000.0f;
                    lbl_80193680.unk_1C8 = FZGX_BE32_LOAD(record + 4) / 1000.0f;
                    lbl_80193680.unk_1CC = FZGX_BE32_LOAD(record + 5) / 1000.0f;
                    lbl_80193680.unk_1DC = FZGX_BE32_LOAD(record + 6) / 1000.0f;
                    fn_80024308(&lbl_80193680);
                    AXRegisterAuxACallback((AXAuxCallback)fn_800243C4, &lbl_80193680);
                    offset = 24;
                    break;
                case 2:
                    lbl_80193404.unk_90 = FZGX_BE32_LOAD(record + 1);
                    lbl_80193404.unk_94 = FZGX_BE32_LOAD(record + 2);
                    lbl_80193404.unk_98 = FZGX_BE32_LOAD(record + 3);
                    fn_800251F0(&lbl_80193404);
                    AXRegisterAuxACallback((AXAuxCallback)fn_80025504, &lbl_80193404);
                    offset = 12;
                    break;
                case 3:
                    lbl_80193308.unk_3C = FZGX_BE32_LOAD(record + 1);
                    lbl_80193308.unk_40 = FZGX_BE32_LOAD(record + 2);
                    lbl_80193308.unk_44 = FZGX_BE32_LOAD(record + 3);
                    lbl_80193308.unk_48 = FZGX_BE32_LOAD(record + 4);
                    lbl_80193308.unk_4C = FZGX_BE32_LOAD(record + 5);
                    lbl_80193308.unk_50 = FZGX_BE32_LOAD(record + 6);
                    lbl_80193308.unk_54 = FZGX_BE32_LOAD(record + 7);
                    lbl_80193308.unk_58 = FZGX_BE32_LOAD(record + 8);
                    lbl_80193308.unk_5C = FZGX_BE32_LOAD(record + 9);
                    fn_80025C28(&lbl_80193308);
                    AXRegisterAuxACallback((AXAuxCallback)fn_80025854, &lbl_80193308);
                    offset = 36;
                    break;
                case 4:
                    if (lbl_801A6C80->unk_463 == 3) {
                        lbl_801964A8.active = 0;
                        lbl_801964A8.time = FZGX_BE32_LOAD(record + 1) / 1000.0f;
                        lbl_801964A8.predelay = FZGX_BE32_LOAD(record + 2) / 1000.0f;
                        lbl_801964A8.damping = FZGX_BE32_LOAD(record + 3) / 1000.0f;
                        lbl_801964A8.coloration = FZGX_BE32_LOAD(record + 4) / 1000.0f;
                        lbl_801964A8.mix = FZGX_BE32_LOAD(record + 5) / 1000.0f;
                        fn_800278AC(&lbl_801964A8);
                        AXRegisterAuxACallback((AXAuxCallback)fn_80027964, &lbl_801964A8);
                    } else {
                        lbl_801A6C80->unk_470 = 255;
                        lbl_801A6C80->unk_471 = 255;
                        lbl_801A6C80->unk_472 = 255;
                        lbl_801A6C80->unk_473 = 255;
                    }
                    offset = 20;
                    break;
                }
                switch (lbl_801A6C80->unk_471) {
                case 0: {
                    u32 *src = (u32 *)((u8 *)record + offset);
                    lbl_80193860.unk_13C = 0;
                    lbl_80193860.unk_148 = FZGX_BE32_LOAD(src + 1) / 1000.0f;
                    lbl_80193860.unk_150 = FZGX_BE32_LOAD(src + 2) / 1000.0f;
                    lbl_80193860.unk_14C = FZGX_BE32_LOAD(src + 3) / 1000.0f;
                    lbl_80193860.unk_140 = FZGX_BE32_LOAD(src + 4) / 1000.0f;
                    lbl_80193860.unk_144 = FZGX_BE32_LOAD(src + 5) / 1000.0f;
                    fn_80024D84(&lbl_80193860);
                    AXRegisterAuxBCallback((AXAuxCallback)fn_80024E3C, &lbl_80193860);
                    break;
                }
                case 1: {
                    u32 *src = (u32 *)((u8 *)record + offset);
                    lbl_801934A0.unk_1C4 = 0;
                    lbl_801934A0.unk_1D0 = FZGX_BE32_LOAD(src + 1) / 1000.0f;
                    lbl_801934A0.unk_1D8 = FZGX_BE32_LOAD(src + 2) / 1000.0f;
                    lbl_801934A0.unk_1D4 = FZGX_BE32_LOAD(src + 3) / 1000.0f;
                    lbl_801934A0.unk_1C8 = FZGX_BE32_LOAD(src + 4) / 1000.0f;
                    lbl_801934A0.unk_1CC = FZGX_BE32_LOAD(src + 5) / 1000.0f;
                    lbl_801934A0.unk_1DC = FZGX_BE32_LOAD(src + 6) / 1000.0f;
                    fn_80024308(&lbl_801934A0);
                    AXRegisterAuxBCallback((AXAuxCallback)fn_800243C4, &lbl_801934A0);
                    break;
                }
                case 2: {
                    u32 *src = (u32 *)((u8 *)record + offset);
                    lbl_80193368.unk_90 = FZGX_BE32_LOAD(src + 1);
                    lbl_80193368.unk_94 = FZGX_BE32_LOAD(src + 2);
                    lbl_80193368.unk_98 = FZGX_BE32_LOAD(src + 3);
                    fn_800251F0(&lbl_80193368);
                    AXRegisterAuxBCallback((AXAuxCallback)fn_80025504, &lbl_80193368);
                    break;
                }
                case 3: {
                    u32 *src = (u32 *)((u8 *)record + offset);
                    lbl_801932A8.unk_3C = FZGX_BE32_LOAD(src + 1);
                    lbl_801932A8.unk_40 = FZGX_BE32_LOAD(src + 2);
                    lbl_801932A8.unk_44 = FZGX_BE32_LOAD(src + 3);
                    lbl_801932A8.unk_48 = FZGX_BE32_LOAD(src + 4);
                    lbl_801932A8.unk_4C = FZGX_BE32_LOAD(src + 5);
                    lbl_801932A8.unk_50 = FZGX_BE32_LOAD(src + 6);
                    lbl_801932A8.unk_54 = FZGX_BE32_LOAD(src + 7);
                    lbl_801932A8.unk_58 = FZGX_BE32_LOAD(src + 8);
                    lbl_801932A8.unk_5C = FZGX_BE32_LOAD(src + 9);
                    fn_80025C28(&lbl_801932A8);
                    AXRegisterAuxBCallback((AXAuxCallback)fn_80025854, &lbl_801932A8);
                    break;
                }
                }
            } else {
                switch (lbl_801A6C80->unk_470) {
                case 0:
                    fn_80024DF0(&lbl_801939B4);
                    break;
                case 1:
                    fn_80024378(&lbl_80193680);
                    break;
                case 2:
                    fn_800253F0(&lbl_80193404);
                    break;
                case 3:
                    fn_80025C70(&lbl_80193308);
                    break;
                case 4:
                    fn_80027918(&lbl_801964A8);
                    break;
                }
                AXRegisterAuxACallback(0, 0);
                switch (lbl_801A6C80->unk_471) {
                case 0:
                    fn_80024DF0(&lbl_80193860);
                    break;
                case 1:
                    fn_80024378(&lbl_801934A0);
                    break;
                case 2:
                    fn_800253F0(&lbl_80193368);
                    break;
                case 3:
                    fn_80025C70(&lbl_801932A8);
                    break;
                }
                AXRegisterAuxBCallback(0, 0);
                lbl_801A6C80->unk_470 = 255;
                lbl_801A6C80->unk_471 = 255;
                lbl_801A6C80->unk_472 = 255;
                lbl_801A6C80->unk_473 = 255;
            }
        }
    }
}
#else
void fn_8006331C(u8 arg0, u8 arg1) {
u32 i;
u32 found = 255;
u32 *cursor;
u32 *table;
u32 *record;
u32 offset;
s32 available;
s32 required;
u8 *resource;
#ifndef __MWERKS__
offset = 0; /* no effect on aux A: the aux B parameters follow the record word */
#endif
if (arg0 != 255 || (arg0 == 255 && arg1 == 127)) {
if (arg1 != 255) {
if (arg1 != 127) {
for (i = 0; i < 16; i++) {
if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF &&
arg0 == lbl_801A6C80->chan[i].unk_E) {
found = i;
break;
}
}
if (found == 255) return;
if (lbl_801A6C80->unk_472 == arg0 && lbl_801A6C80->unk_473 == arg1) return;
resource = (u8 *)&lbl_801A6C80->chan[found];
resource = (u8 *)((SndChan *)resource)->bank;
table = (u32 *)(resource + FZGX_BE32_LOAD(resource + SND_BANK_OFS(0x30)));
cursor = table;
for (i = 0; i <= (u32)arg1; i++) cursor++;
record = (u32 *)((u8 *)table + FZGX_BE32_LOAD(cursor));
switch (lbl_801A6C80->unk_470) { case 0: fn_80024DF0(&lbl_801939B4); break; case 1: fn_80024378(&lbl_80193680); break; case 2: fn_800253F0(&lbl_80193404); break; case 3: fn_80025C70(&lbl_80193308); break; } AXRegisterAuxACallback(0, 0) ;
switch (lbl_801A6C80->unk_471) { case 0: fn_80024DF0(&lbl_80193860); break; case 1: fn_80024378(&lbl_801934A0); break; case 2: fn_800253F0(&lbl_80193368); break; case 3: fn_80025C70(&lbl_801932A8); break; } AXRegisterAuxBCallback(0, 0) ;
lbl_801A6C80->unk_470 = FZGX_BE32_LOAD(record + 0) >> 24;
lbl_801A6C80->unk_471 = FZGX_BE32_LOAD(record + 0) >> 16;
lbl_801A6C80->unk_472 = arg0;
lbl_801A6C80->unk_473 = arg1;
if (lbl_801A6C80->unk_5B20 == -1) available = fn_800090A4(lbl_801A6410);
else available = fn_800090A4(lbl_801A6C80->unk_5B20 );
switch (lbl_801A6C80->unk_470 ) {
case 0:
lbl_801939B4.unk_13C = 0; lbl_801939B4.unk_148 = FZGX_BE32_LOAD(record + 1) / 1000.0f; lbl_801939B4.unk_150 = FZGX_BE32_LOAD(record + 2) / 1000.0f; lbl_801939B4.unk_14C = FZGX_BE32_LOAD(record + 3) / 1000.0f; lbl_801939B4.unk_140 = FZGX_BE32_LOAD(record + 4) / 1000.0f; lbl_801939B4.unk_144 = FZGX_BE32_LOAD(record + 5) / 1000.0f ;
required = FZGX_BE32_LOAD(record + 2) * 384 + 52536;
if (required <= available) {
fn_80024D84(&lbl_801939B4);
AXRegisterAuxACallback((AXAuxCallback)fn_80024E3C, &lbl_801939B4);
} else { lbl_801A6C80->unk_470 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-1, required - available) ; }
offset = 20;
break;
case 1:
lbl_80193680.unk_1C4 = 0; lbl_80193680.unk_1D0 = FZGX_BE32_LOAD(record + 1) / 1000.0f; lbl_80193680.unk_1D8 = FZGX_BE32_LOAD(record + 2) / 1000.0f; lbl_80193680.unk_1D4 = FZGX_BE32_LOAD(record + 3) / 1000.0f; lbl_80193680.unk_1C8 = FZGX_BE32_LOAD(record + 4) / 1000.0f; lbl_80193680.unk_1CC = FZGX_BE32_LOAD(record + 5) / 1000.0f; lbl_80193680.unk_1DC = FZGX_BE32_LOAD(record + 6) / 1000.0f ;
required = FZGX_BE32_LOAD(record + 2) * 384 + 81328;
if (required <= available) {
fn_80024308(&lbl_80193680);
AXRegisterAuxACallback((AXAuxCallback)fn_800243C4, &lbl_80193680);
} else { lbl_801A6C80->unk_470 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-1, required - available) ; }
offset = 24;
break;
case 2:
lbl_80193404.unk_90 = FZGX_BE32_LOAD(record + 1); lbl_80193404.unk_94 = FZGX_BE32_LOAD(record + 2); lbl_80193404.unk_98 = FZGX_BE32_LOAD(record + 3) ;
required = 5760;
if (available >= 5760) {
fn_800251F0(&lbl_80193404);
AXRegisterAuxACallback((AXAuxCallback)fn_80025504, &lbl_80193404);
} else { lbl_801A6C80->unk_470 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-1, required - available) ; }
offset = 12;
break;
case 3:
lbl_80193308.unk_3C = FZGX_BE32_LOAD(record + 1); lbl_80193308.unk_40 = FZGX_BE32_LOAD(record + 2); lbl_80193308.unk_44 = FZGX_BE32_LOAD(record + 3); lbl_80193308.unk_48 = FZGX_BE32_LOAD(record + 4); lbl_80193308.unk_4C = FZGX_BE32_LOAD(record + 5); lbl_80193308.unk_50 = FZGX_BE32_LOAD(record + 6); lbl_80193308.unk_54 = FZGX_BE32_LOAD(record + 7); lbl_80193308.unk_58 = FZGX_BE32_LOAD(record + 8); lbl_80193308.unk_5C = FZGX_BE32_LOAD(record + 9) ;
required = ((FZGX_BE32_LOAD(record + 1) * 32 - 1) / 160 + (FZGX_BE32_LOAD(record + 2) * 32 - 1) / 160 + (FZGX_BE32_LOAD(record + 3) * 32 - 1) / 160) * 640 ;
if (required <= available) {
fn_80025C28(&lbl_80193308);
AXRegisterAuxACallback((AXAuxCallback)fn_80025854, &lbl_80193308);
} else { lbl_801A6C80->unk_470 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-1, required - available) ; }
offset = 36;
break;
}
if (lbl_801A6C80->unk_5B20 == -1) available = fn_800090A4(lbl_801A6410);
else available = fn_800090A4(lbl_801A6C80->unk_5B20 );
switch (lbl_801A6C80->unk_471 ) {
case 0: {
u32 *src = (u32 *)((u8 *)record + offset);
lbl_80193860.unk_13C = 0; lbl_80193860.unk_148 = FZGX_BE32_LOAD(src + 1) / 1000.0f; lbl_80193860.unk_150 = FZGX_BE32_LOAD(src + 2) / 1000.0f; lbl_80193860.unk_14C = FZGX_BE32_LOAD(src + 3) / 1000.0f; lbl_80193860.unk_140 = FZGX_BE32_LOAD(src + 4) / 1000.0f; lbl_80193860.unk_144 = FZGX_BE32_LOAD(src + 5) / 1000.0f ;
required = FZGX_BE32_LOAD(src + 2) * 384 + 52536;
if (required <= available) {
fn_80024D84(&lbl_80193860);
AXRegisterAuxBCallback((AXAuxCallback)fn_80024E3C, &lbl_80193860);
} else { lbl_801A6C80->unk_471 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-2, required - available) ; }
break;
}
case 1: {
u32 *src = (u32 *)((u8 *)record + offset);
lbl_801934A0.unk_1C4 = 0; lbl_801934A0.unk_1D0 = FZGX_BE32_LOAD(src + 1) / 1000.0f; lbl_801934A0.unk_1D8 = FZGX_BE32_LOAD(src + 2) / 1000.0f; lbl_801934A0.unk_1D4 = FZGX_BE32_LOAD(src + 3) / 1000.0f; lbl_801934A0.unk_1C8 = FZGX_BE32_LOAD(src + 4) / 1000.0f; lbl_801934A0.unk_1CC = FZGX_BE32_LOAD(src + 5) / 1000.0f; lbl_801934A0.unk_1DC = FZGX_BE32_LOAD(src + 6) / 1000.0f ;
required = FZGX_BE32_LOAD(src + 2) * 384 + 81328;
if (required <= available) {
fn_80024308(&lbl_801934A0);
AXRegisterAuxBCallback((AXAuxCallback)fn_800243C4, &lbl_801934A0);
} else { lbl_801A6C80->unk_471 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-2, required - available) ; }
break;
}
case 2: {
u32 *src = (u32 *)((u8 *)record + offset);
lbl_80193368.unk_90 = FZGX_BE32_LOAD(src + 1); lbl_80193368.unk_94 = FZGX_BE32_LOAD(src + 2); lbl_80193368.unk_98 = FZGX_BE32_LOAD(src + 3) ;
required = 5760;
if (available >= 5760) {
fn_800251F0(&lbl_80193368);
AXRegisterAuxBCallback((AXAuxCallback)fn_80025504, &lbl_80193368);
} else { lbl_801A6C80->unk_471 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-2, required - available) ; }
break;
}
case 3: {
u32 *src = (u32 *)((u8 *)record + offset);
lbl_801932A8.unk_3C = FZGX_BE32_LOAD(src + 1); lbl_801932A8.unk_40 = FZGX_BE32_LOAD(src + 2); lbl_801932A8.unk_44 = FZGX_BE32_LOAD(src + 3); lbl_801932A8.unk_48 = FZGX_BE32_LOAD(src + 4); lbl_801932A8.unk_4C = FZGX_BE32_LOAD(src + 5); lbl_801932A8.unk_50 = FZGX_BE32_LOAD(src + 6); lbl_801932A8.unk_54 = FZGX_BE32_LOAD(src + 7); lbl_801932A8.unk_58 = FZGX_BE32_LOAD(src + 8); lbl_801932A8.unk_5C = FZGX_BE32_LOAD(src + 9) ;
required = ((FZGX_BE32_LOAD(src + 1) * 32 - 1) / 160 + (FZGX_BE32_LOAD(src + 2) * 32 - 1) / 160 + (FZGX_BE32_LOAD(src + 3) * 32 - 1) / 160) * 640 ;
if (required <= available) {
fn_80025C28(&lbl_801932A8);
AXRegisterAuxBCallback((AXAuxCallback)fn_80025854, &lbl_801932A8);
} else { lbl_801A6C80->unk_471 = 255; if (lbl_801A6C80->callback != NULL) lbl_801A6C80->callback(-2, required - available) ; }
break;
}
}
} else {
switch (lbl_801A6C80->unk_470) { case 0: fn_80024DF0(&lbl_801939B4); break; case 1: fn_80024378(&lbl_80193680); break; case 2: fn_800253F0(&lbl_80193404); break; case 3: fn_80025C70(&lbl_80193308); break; } AXRegisterAuxACallback(0, 0) ;
switch (lbl_801A6C80->unk_471) { case 0: fn_80024DF0(&lbl_80193860); break; case 1: fn_80024378(&lbl_801934A0); break; case 2: fn_800253F0(&lbl_80193368); break; case 3: fn_80025C70(&lbl_801932A8); break; } AXRegisterAuxBCallback(0, 0) ;
lbl_801A6C80->unk_470 = 255;
lbl_801A6C80->unk_471 = 255;
lbl_801A6C80->unk_472 = 255;
lbl_801A6C80->unk_473 = 255;
}
}
}
}
#endif
