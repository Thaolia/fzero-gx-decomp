/* PAL (GFZP01) sub-range fragment of dol/sasnd/sasnd_ctrl.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void fn_8006413C(u16 event) {
    u8 i;

    for (i = 0; i < 0x10; i++) {
        if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF) {
            fn_80063F38(event, i);
        }
    }
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
static inline u8 *SndSkipOffsets(u8 *base, u32 n) {
    u32 j;
    u8 *q = base;

    for (j = 0; j <= n; j++) {
        q += 2;
    }
    return base + FZGX_BE16_LOAD(q);
}

void fn_800643F4(u16 cmd);

__declspec(section ".fzgxpool")
void fn_800647B8(u16 event) {
    u32 mask;

    mask = ((lbl_801A6C80->command >> 4) & 1) ? 0 : 15;
    fn_80064A30(event, mask);
}

__declspec(section ".fzgxpool")
s32 fn_800647F0(u32 *object) {
    u8 i;

    i = 0;
    while (i < 0x40) {
        if (lbl_801A6C80->voice[i].unk_24 == object[5] && lbl_801A6C80->voice[i].state != 0xFF) {
            if (lbl_801A6C80->voice[i].state == 3) {
                fn_80060BDC(i);
            } else {
                AXARTRemoveSound(lbl_801A6C80->voice[i].env);
            }
            lbl_801A6C80->voice[i].obj = 0;
            lbl_801A6C80->voice[i].state = 0xFF;
            lbl_801A6C80->voice[i].time = 0;
            lbl_801A6C80->voice[i].active = 0;
            if (lbl_801A6C80->voice[i].link0 != 0xFF || lbl_801A6C80->voice[i].link1 != 0xFF) {
                if (lbl_801A6C80->voice[i].link0 == i) {
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link1].link0 = 0xFF;
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link1].link1 = 0xFF;
                } else if (lbl_801A6C80->voice[i].link1 == i) {
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link0].link0 = 0xFF;
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link0].link1 = 0xFF;
                }
            }
            lbl_801A6C80->voice[i].link0 = 0xFF;
            lbl_801A6C80->voice[i].link1 = 0xFF;
            break;
        }
        i++;
    }
    return 0;
}

__declspec(section ".fzgxpool")
s32 fn_8006496C(u32 priority) {
    s32 result_index;
    u8 i;
    void *result;

    result_index = -1;
    result = fn_80020B3C(priority & 0xFF, (void (*)(void *))fn_800647F0, lbl_801A6C80->unk_44C);
    if (result != 0) {
        for (i = 0; i < 0x40; i++) {
            if (lbl_801A6C80->voice[i].state == 0xFF) {
                result_index = i;
                lbl_801A6C80->voice[i].obj = result;
                lbl_801A6C80->voice[i].unk_24 = lbl_801A6C80->unk_44C;
                break;
            }
        }
    }
    lbl_801A6C80->unk_44C++;
    if (result != 0 && result_index == -1) {
        fn_80020ABC(result);
    }
    return result_index;
}

void fn_80064A30(u16 event, u32 mask) {
    u32 i;

    for (i = 0; i < 0x40; i++) {
        if (lbl_801A6C80->voice[i].state == 0xFF) {
            continue;
        }
        if (lbl_801A6C80->voice[i].state == 3) {
            continue;
        }
        if (lbl_801A6C80->voice[i].state == 4) {
            continue;
        }
#ifndef __MWERKS__
        /* Host: the voice is not fully started or was re-initialised on another thread. */
        if (lbl_801A6C80->voice[i].hdr == NULL || lbl_801A6C80->voice[i].note == NULL) {
            continue;
        }
#endif
        if ((lbl_801A6C80->command & mask) != (lbl_801A6C80->voice[i].time & mask)) {
            continue;
        }
        switch (event) {
        case 0x8000:
            if (lbl_801A6C80->voice[i].active != 1) {
                break;
            }
            if ((lbl_801A6C80->voice[i].flags & 8) == 8) {
                break;
            }
            if (lbl_801A6C80->voice[i].flags & 1) {
                lbl_801A6C80->voice[i].flags |= 2;
            } else {
                fn_8005FBDC(i);
            }
            break;
        case 0xA001:
        case 0xA004:
        case 0xA005:
        case 0xA010:
        case 0xA011:
        case 0xA034:
        case 0xA040:
            fn_8005C9D8(i);
            break;
        case 0xA002:
            if (lbl_801A6C80->voice[i].state == 1) {
                fn_8005FCD8(i);
            }
            break;
        case 0xA007:
            fn_8005C478(i);
            break;
        case 0xA01C:
            if (lbl_801A6C80->voice[i].state == 1) {
                fn_8005C9D8(i);
            }
            break;
        case 0xB001:
            fn_8005C298(i, 1);
            break;
        case 0xB002:
            fn_8005C298(i, 2);
            break;
        case 0xB007:
            fn_8005C9D8(i);
            break;
        case 0xB00A:
            if (lbl_801A6C80->voice[i].note->pan & 0x80) {
                fn_8005C7C0(i);
            }
            break;
#if VERSION == VERSION_PAL
        case 0xB00B:
            if (lbl_801A6C80->voice[i].note->unk_7 & 0x80) {
                fn_8005E128(i);
            }
            break;
#endif
        case 0xB00D:
            if (lbl_801A6C80->voice[i].note->unk_15 != 0) {
                fn_8005C5C8(i);
            }
            break;
        case 0xB040:
            lbl_801A6C80->voice[i].flags &= 0xFE;
            if (lbl_801A6C80->slot[lbl_801A6C80->voice[i].slot].unk_12 != 0) {
                lbl_801A6C80->voice[i].flags |= 1;
            } else if (lbl_801A6C80->voice[i].flags & 2) {
                fn_8005FBDC(i);
            }
            break;
        case 0xB078:
            if ((lbl_801A6C80->voice[i].time & 0xF000000) != (lbl_801A6C80->command & 0xF000000)) {
                break;
            }
            fn_8005FCD8(i);
            break;
        case 0xE000:
            fn_8005C478(i);
            break;
        }
    }
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void fn_80064D4C(u8 channel, u8 kind) {
    u8 i;
    u8 j;
    u8 idx;
    u8 flag;

    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            idx = lbl_801A6C80->voiceMap[channel][i][j];
            if (idx == 0xFF) {
                continue;
            }
            flag = 0;
            if (lbl_801A6C80->slot[idx].unk_1 & 1) {
                if (kind == 0) {
                    flag = 1;
                }
            } else if (kind == 1) {
                flag = 1;
            }
            if (flag) {
                lbl_801A6C80->slot[idx].unk_0 = 0;
                lbl_801A6C80->slot[idx].unk_1 = 0;
                lbl_801A6C80->slot[idx].split = 0;
                lbl_801A6C80->slot[idx].seq = 0;
                lbl_801A6C80->slot[idx].unk_2 = 0;
                lbl_801A6C80->slot[idx].unk_11 = 0x40;
                lbl_801A6C80->slot[idx].unk_12 = 0;
                lbl_801A6C80->slot[idx].unk_13 = 0;
                lbl_801A6C80->slot[idx].unk_14 = 0;
                lbl_801A6C80->slot[idx].unk_15 = 0;
                lbl_801A6C80->voiceMap[channel][i][j] = 0xFF;
            }
        }
    }
}

__declspec(section ".fzgxpool")
static inline u8 *SndOffset(sptr offset, u8 *base) {
    u8 *result;

    result = (u8 *)offset;
    result = base + (sptr)result;
    return result;
}

__declspec(section ".fzgxpool")
void fn_80064E84(u8 channel, u8 index) {
    u8 *a;
    u32 i;
    u16 v;

    a = (u8 *)lbl_801A6C80->chan[channel].bank;
    if (lbl_801A6C80->slot[index].unk_1 & 2) {
        if (FZGX_BE32_LOAD(a + SND_BANK_OFS(0x28)) != 0) {
            lbl_801A6C80->slot[index].seq = a + FZGX_BE32_LOAD(a + SND_BANK_OFS(0x28));
        } else {
            lbl_801A6C80->slot[index].seq = 0;
        }
        return;
    }
    a += FZGX_BE32_LOAD(a + SND_BANK_OFS(0x1C));
    {
        u8 *b;

        b = a;
        for (i = 0; i <= lbl_801A6C80->slot[index].unk_3[1]; i++) {
            b += 2;
        }
        a = SndOffset(FZGX_BE16_LOAD(b), a);
        b = a;
        for (i = 0; i <= lbl_801A6C80->slot[index].unk_3[2]; i++) {
            b += 2;
        }
        v = FZGX_BE16_LOAD(b);
    }
    if (v != 0) {
        lbl_801A6C80->slot[index].seq = (u8 *)(v + (uptr)a);
    } else {
        lbl_801A6C80->slot[index].seq = 0;
    }
}

void fn_80064FDC(u8 arg0, u8 *arg1);

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void fn_80065390(void) {
    u8 idx;
    u8 *bank;
    u8 *data;
    u8 *ptr;

    idx = lbl_801A6C80->command & 0xF;
    bank = (u8 *)lbl_801A6C80->chan[idx].bank;
#ifndef __MWERKS__
    /* Retail has no test here (fn_80065528 has one): a 0xA037 event reaches a channel whose bank was
     * unloaded (fn_80065D70 clears the channel's slots but not the running seq[] entries of that channel,
     * and queued commands outlive the unload) and reads the low addresses, which the console tolerates. */
    if (bank == NULL) {
        return;
    }
#endif
    data = bank + FZGX_BE32_LOAD(bank + SND_BANK_OFS(0x18));
    if (FZGX_BE16_LOAD(bank + SND_BANK_OFS(0x3E)) != 0) {
        SndStopHeldVoices(idx);
        lbl_801A6C80->mix[idx].unk_4 = (uptr)(data + FZGX_BE16_LOAD(bank + SND_BANK_OFS(0x3E)));
        ptr = (u8 *)lbl_801A6C80->mix[idx].unk_4;
        if (ptr[1] != 0x80) {
            lbl_801A6C80->mix[idx].unk_B = ptr[1];
        }
        fn_80064FDC(idx, ptr);
    } else {
        lbl_801A6C80->mix[idx].unk_4 = 0;
    }
}

__declspec(section ".fzgxpool")
static inline u8 SndSlotFree(u8 index) {
    u8 result;

    result = 0;
    if (!(lbl_801A6C80->slot[index].unk_1 & 1)) {
        result = 1;
    }
    return result;
}

__declspec(section ".fzgxpool")
static inline void SndSlotReset(u8 index) {
    lbl_801A6C80->slot[index].unk_2 = 0;
    lbl_801A6C80->slot[index].unk_11 = 0x40;
    lbl_801A6C80->slot[index].unk_12 = 0;
    lbl_801A6C80->slot[index].unk_13 = 0;
    lbl_801A6C80->slot[index].unk_14 = 0;
    lbl_801A6C80->slot[index].unk_15 = 0;
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void fn_80065528(u32 force) {
    u8 i;
    u8 j;
    u32 slot;
    SndState *state;
    u8 *bank;
    u32 selected;
    u32 packed;
    u8 *command;
    u8 index;

    state = lbl_801A6C80;
    packed = state->command;
    slot = packed & 15;
    selected = (packed >> 8) & 255;
    bank = (u8 *)state->chan[slot].bank;
    if (bank && (selected != state->mix[slot].unk_8 || force)) {
        u8 *data;
        u8 n;
        u16 *table;

        table = (u16 *)(bank + SND_BANK_OFS(0x3C));
        data = bank + FZGX_BE32_LOAD(bank + SND_BANK_OFS(0x18));
        if (selected > ((FZGX_BE16_LOAD(table) >> 8) - 1)) {
            return;
        }
        n = 0;
        while (n <= selected + 1) {
            table++;
            n++;
        }
        if (!FZGX_BE16_LOAD(table)) {
            return;
        }
        command = (u8 *)(state->mix[slot].unk_0 = (uptr)(data + FZGX_BE16_LOAD(table)));
        lbl_801A6C80->mix[slot].unk_8 = selected;
        if (command[1] != 0x80) {
            lbl_801A6C80->mix[slot].unk_A = command[1];
        }
        SndClearFreeSlots(slot);
        fn_80064FDC(slot, command);
        fn_8006331C(command[3], command[4]);
    } else if (bank) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 4; j++) {
                index = lbl_801A6C80->voiceMap[slot][i][j];
                if (index != 0xFF) {
                    u8 active = 0;

                    if (!(lbl_801A6C80->slot[index].unk_1 & 1)) {
                        active = 1;
                    }
                    if (active) {
                        SndSlotReset(index);
                    }
                }
            }
        }
    }
}

__declspec(section ".fzgxpool")
void fn_800657F4(u8 channel) {
    u8 *bank = (u8 *)lbl_801A6C80->chan[channel].bank;
    u8 *data = bank + FZGX_BE32_LOAD(bank + SND_BANK_OFS(0x18));
    u16 entry;

    lbl_801A6C80->mix[channel].unk_8 = 0xFF;
    lbl_801A6C80->mix[channel].unk_9 = 0x7F;
    entry = FZGX_BE16_LOAD(bank + SND_BANK_OFS(0x3E));
    if (entry != 0) {
        u8 *list;

        lbl_801A6C80->mix[channel].unk_4 = (uptr)(data + entry);
        list = (u8 *)lbl_801A6C80->mix[channel].unk_4;
        if (list[1] != 0x80) {
            lbl_801A6C80->mix[channel].unk_B = list[1];
        }
        fn_80064FDC(channel, list);
    } else {
        lbl_801A6C80->mix[channel].unk_4 = 0;
    }
}

__declspec(section ".fzgxpool")
void fn_80065890(s32 value) {
    lbl_801A6C80->unk_5B20 = value;
}

__declspec(section ".fzgxpool")
void fn_8006589C(void (*callback)(s32, u32)) {
    lbl_801A6C80->callback = callback;
}

__declspec(section ".fzgxpool")
void fn_800658A8(void (*callback)(u32, u32)) {
    lbl_801A6C80->unk_5B18 = callback;
}
