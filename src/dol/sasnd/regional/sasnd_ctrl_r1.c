/* PAL (GFZP01) sub-range fragment of dol/sasnd/sasnd_ctrl.c: the USA source without the functions PAL compiles differently or that need a device (fn_800643F4, fn_800647B8, fn_800647F0, fn_8006496C, fn_80064A30, fn_80064D4C, fn_80064E84, fn_80064FDC, fn_80065390, fn_80065528, fn_800657F4, fn_80065890, fn_8006589C, fn_800658A8). USA does not build this file. */
#include "sasnd/sasnd.h"
#include "fzgx_endian.h"

extern void *fn_80020B3C(u32, void (*)(void *), u32);
extern void fn_80020ABC(void *);
extern void AXARTRemoveSound(void *);
extern void fn_8005C298(u32, u32);
extern void fn_8005C478(u32);
extern void fn_8005C5C8(u32);
extern void fn_8005C7C0(u32);
extern void fn_8005C9D8(u32);
extern void fn_8005DCEC(u16 *, u32);
extern void fn_8005FBDC(u32);
extern void fn_8005FCD8(u32);
extern void fn_80060BDC(u32);
extern void fn_8006331C(u8, u8);
#if VERSION == VERSION_PAL
extern void fn_8005E128(u32);
#endif

void fn_80064A30(u16 event, u32 mask);
void fn_80064FDC(u8 channel, u8 *list);

s32 fn_80063EF4(u8 index, s8 positive, s8 negative) {
    s32 value;
    s32 factor;

    value = lbl_801A6C80->slot[index].unk_11 - 0x40;
    if (value > 0) {
        value++;
        factor = positive << 8;
    } else if (value < 0) {
        factor = negative << 8;
    }
    return (value * factor) >> 6;
}

static inline void SndSlotEvent(u16 event, u8 k, u8 channel, s8 delta) {
    s8 offset;
    u8 level;
    SndSplit *split;
    s16 sum;

    switch (event) {
    case 1:
    case 0x11:
        if ((s8)lbl_801A6C80->slot[k].unk_1 & 1) {
            break;
        }
        lbl_801A6C80->slot[k].unk_11 = 0x40;
        lbl_801A6C80->slot[k].unk_12 = 0;
        lbl_801A6C80->slot[k].unk_13 = 0;
        lbl_801A6C80->slot[k].unk_14 = 0;
        lbl_801A6C80->slot[k].unk_15 = 0;
        split = lbl_801A6C80->slot[k].split;
        lbl_801A6C80->slot[k].unk_8 = split->unk_B;
        lbl_801A6C80->slot[k].unk_E = split->unk_D;
        lbl_801A6C80->slot[k].unk_F = split->unk_E;
        break;
    case 0xA004:
        offset = 0;
        if ((s8)lbl_801A6C80->slot[k].unk_1 & 2) {
            level = (s8)lbl_801A6C80->mix[channel].unk_B;
            if (lbl_801A6C80->mix[channel].unk_D != 0x40) {
                offset = ((s8)lbl_801A6C80->mix[channel].unk_D - 0x40) * 2;
            }
        } else {
            level = (s8)lbl_801A6C80->mix[channel].unk_A;
            if (lbl_801A6C80->mix[channel].unk_C != 0x40) {
                offset = ((s8)lbl_801A6C80->mix[channel].unk_C - 0x40) * 2;
            }
        }
        sum = (s8)level + offset;
        if (sum < 0) {
            sum = 0;
        } else if (sum > 0x7F) {
            sum = 0x7F;
        }
        lbl_801A6C80->slot[k].unk_10 = sum;
        break;
    case 0xA007:
        if ((s8)lbl_801A6C80->slot[k].unk_1 & 1) {
            break;
        }
        lbl_801A6C80->slot[k].unk_E = lbl_801A6C80->slot[k].unk_D + delta;
        break;
    }
}

void fn_80063F38(u16 event, u8 channel) {
    u8 i;
    u8 j;
    s8 delta;

    delta = ((s8)((lbl_801A6C80->command >> 8) & 0x7F) - 0x40);
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_801A6C80->voiceMap[channel][i][j] == 0xFF) {
                continue;
            }
            SndSlotEvent(event, lbl_801A6C80->voiceMap[channel][i][j], channel, delta);
        }
    }
}

void fn_8006413C(u16 event) {
    u8 i;

    for (i = 0; i < 0x10; i++) {
        if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF) {
            fn_80063F38(event, i);
        }
    }
}

void fn_800641A8(u16 event) {
    u32 command = lbl_801A6C80->command;

    if (command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF) {
                fn_80063F38(event, i);
            }
            i++;
        }
    } else {
        fn_80063F38(event, command & 0xF);
    }
}

void fn_80064230(u16 id, u16 sel) {
    u32 k;

    if (lbl_801A6C80->command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            k = i;

            if (lbl_801A6C80->chan[k].unk_0 != 0xFFFFFFFF) {
                switch (sel) {
                case 0xA004: {
                    u8 v = (lbl_801A6C80->command >> 8) & 0x7F;

                    if (id == 4) {
                        lbl_801A6C80->mix[k].unk_A = v;
                    } else if (id == 0xA005) {
                        lbl_801A6C80->mix[k].unk_C = v;
                    } else if (id == 0xA010) {
                        lbl_801A6C80->mix[k].unk_B = v;
                    } else if (id == 0xA011) {
                        lbl_801A6C80->mix[k].unk_D = v;
                    }
                    break;
                }
                case 0xA034:
                    if (id == 0xA034) {
                        lbl_801A6C80->unk_5A34[k] = lbl_801A6C80->unk_5AB4[k];
                    } else if (id == 0xA040) {
                        lbl_801A6C80->unk_5A54[k] = lbl_801A6C80->unk_5AD4[k];
                    }
                    break;
                }
            }
            i++;
        }
    } else {
        u8 n = lbl_801A6C80->command & 0xF;

        switch (sel) {
        case 0xA004: {
            u8 v = (lbl_801A6C80->command >> 8) & 0x7F;

            if (id == 4) {
                lbl_801A6C80->mix[n].unk_A = v;
            } else if (id == 0xA005) {
                lbl_801A6C80->mix[n].unk_C = v;
            } else if (id == 0xA010) {
                lbl_801A6C80->mix[n].unk_B = v;
            } else if (id == 0xA011) {
                lbl_801A6C80->mix[n].unk_D = v;
            }
            break;
        }
        case 0xA034:
            if (id == 0xA034) {
                lbl_801A6C80->unk_5A34[n] = lbl_801A6C80->unk_5AB4[n];
            } else if (id == 0xA040) {
                lbl_801A6C80->unk_5A54[n] = lbl_801A6C80->unk_5AD4[n];
            }
            break;
        }
    }
}

static inline u8 *SndSkipOffsets(u8 *base, u32 n) {
    u32 j;
    u8 *q = base;

    for (j = 0; j <= n; j++) {
        q += 2;
    }
    return base + FZGX_BE16_LOAD(q);
}

void fn_800643F4(u16 cmd);

void fn_800647B8(u16 event);

s32 fn_800647F0(u32 *object);

s32 fn_8006496C(u32 priority);

void fn_80064A30(u16 event, u32 mask);

static inline void SndSlotClear(SndSlot *slot) {
    slot->unk_0 = 0;
    slot->unk_1 = 0;
    slot->split = 0;
    slot->seq = 0;
    slot->unk_2 = 0;
    slot->unk_11 = 0x40;
    slot->unk_12 = 0;
    slot->unk_13 = 0;
    slot->unk_14 = 0;
    slot->unk_15 = 0;
}

void fn_80064D4C(u8 channel, u8 kind);

static inline u8 *SndOffset(sptr offset, u8 *base) {
    u8 *result;

    result = (u8 *)offset;
    result = base + (sptr)result;
    return result;
}

void fn_80064E84(u8 channel, u8 index);

void fn_80064FDC(u8 arg0, u8 *arg1);

static inline void SndStopHeldVoices(u8 channel) {
    u8 i;
    u8 j;
    u8 k;
    u8 flag;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            k = lbl_801A6C80->voiceMap[(u8)channel][i][j];
            if (k != 0xFF) {
                flag = 0;
                if (lbl_801A6C80->slot[k].unk_1 & 1) {
                    flag = 1;
                }
                if (flag) {
                    lbl_801A6C80->slot[k].unk_0 = 0;
                    lbl_801A6C80->slot[k].unk_1 = 0;
                    lbl_801A6C80->slot[k].split = 0;
                    lbl_801A6C80->slot[k].seq = 0;
                    lbl_801A6C80->slot[k].unk_2 = 0;
                    lbl_801A6C80->slot[k].unk_11 = 0x40;
                    lbl_801A6C80->slot[k].unk_12 = 0;
                    lbl_801A6C80->slot[k].unk_13 = 0;
                    lbl_801A6C80->slot[k].unk_14 = 0;
                    lbl_801A6C80->slot[k].unk_15 = 0;
                    lbl_801A6C80->voiceMap[(u8)channel][i][j] = 0xFF;
                }
            }
        }
    }
}

void fn_80065390(void);

static inline u8 SndSlotFree(u8 index) {
    u8 result;

    result = 0;
    if (!(lbl_801A6C80->slot[index].unk_1 & 1)) {
        result = 1;
    }
    return result;
}

static inline void SndSlotReset(u8 index) {
    lbl_801A6C80->slot[index].unk_2 = 0;
    lbl_801A6C80->slot[index].unk_11 = 0x40;
    lbl_801A6C80->slot[index].unk_12 = 0;
    lbl_801A6C80->slot[index].unk_13 = 0;
    lbl_801A6C80->slot[index].unk_14 = 0;
    lbl_801A6C80->slot[index].unk_15 = 0;
}

static inline void SndClearFreeSlots(u8 channel) {
    u8 i;
    u8 j;
    u8 index;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            index = lbl_801A6C80->voiceMap[channel][i][j];
            if (index != 0xFF && SndSlotFree(index)) {
                lbl_801A6C80->slot[index].unk_0 = 0;
                lbl_801A6C80->slot[index].unk_1 = 0;
                lbl_801A6C80->slot[index].split = 0;
                lbl_801A6C80->slot[index].seq = 0;
                SndSlotReset(index);
                lbl_801A6C80->voiceMap[channel][i][j] = 0xFF;
            }
        }
    }
}

void fn_80065528(u32 force);

void fn_800657F4(u8 channel);

void fn_80065890(s32 value);

void fn_8006589C(void (*callback)(s32, u32));

void fn_800658A8(void (*callback)(u32, u32));
