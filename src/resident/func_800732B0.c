#include "common.h"

extern u8 D_800FF748[];
extern u8 D_800CA484[];
extern u8 D_800C8118[];
extern u8 D_800E78BE[];
extern u8 D_800E7660[];
extern u8 D_8010A5D8[];
extern u8 D_800EF7E3[];

/* Scratchpad bytes select the record group and report a completed swap. */
void func_800732B0(void) {
    register u8 *base = D_800FF748;
    register u8 *scratch = (u8 *)0x1F800000;
    register u32 group;
    register u32 selected;
    register u32 selected8;
    register u32 other;
    register s32 i __asm__("$6");

    register u8 *q;

    u8 value;
    u8 saved;

    if (scratch[0x2E2] == 1) return;
    {
        u32 bit = scratch[0x2DF] & 1;
        if (!bit && scratch[0x2AD] < 12) return;
        if (bit == 1 && scratch[0x2AD] >= 12) return;
    }
    switch (scratch[0x2FE]) {
    case 0: case 3: case 11: case 13: group = 0; break;
    case 1: group = 1; break;
    case 2: group = 2; break;
    case 12: case 16: case 17: group = 3; break;
    case 4: case 6: case 7: case 14: case 15: group = 4; break;
    case 5: group = 5; break;
    case 8: group = 6; break;
    case 9: case 10: group = 7; break;
    default: return;
    }

    {
        register u32 captured;
        if (!(scratch[0x2DF] & 1)) {
            captured = scratch[0x2AD];
            selected = captured - 12;
        } else {
            captured = scratch[0x2AD];
            selected = captured - 1;
        }
    }
    {
        register u32 masked = (u8)selected;
        if (!masked) return;
        i = 0;
        selected8 = masked;
        __asm__ volatile("" : : "r"(selected8));
    }
    /* Find an eligible entry in the three lists for this group. */
    {
        register s32 k __asm__("$6") = i;
        register u8 *lookup;
        register u8 *dest;
        register u32 rosterOffset __asm__("$8") = 0x8EB2;
        register u32 statusOffset = 0x88BB;
        register u8 player;
        lookup = D_800CA484;
        lookup += group * 30;
        for (; k < 3; k++, lookup += 10) {
            other = *(u8 *)((u32)lookup + selected8 - 1);
            __asm__ volatile("" : "=r"(other) : "0"(other));
            {
                register u32 narrowed __asm__("$2") = (u8)other;
                if (!narrowed) return;
                narrowed = (u32)base + narrowed;
                __asm__ volatile("" : : "r"(narrowed));
                dest = (u8 *)narrowed;
            }
            dest += rosterOffset;
            player = *dest;
            {
                register u8 *status = (u8 *)((u32)player + (u32)base);
                if (*(status + statusOffset) < 2) break;
            }
            {
                register u32 limit __asm__("$2") = 2;
                if (k == limit) return;
            }
        }
        q = base + selected8;
        q += rosterOffset;
        *dest = *q;
        *q = player;
    }

    /* Refresh all eleven rows after the first swap. */
    {
        register s32 n = 0;
        register u8 *view;
        register u32 rosterOffset = 0x8EB2;
        register u8 *table = D_800C8118;
        register s32 column;
        register u32 number __asm__("$7");
        {
            register u32 offset = (((scratch[0x2E0] ^ 1) * 11) % 24) * 1000;
            offset += (u32)base;
            view = (u8 *)offset + 0x779;
        }
        for (; n < 11; n++, view += 1000) {
            column = 0;
            number = view[1];
            for (; column < 11; column++) {
                if (number == *(base + column + rosterOffset)) {
                    register u32 selector __asm__("$2") = scratch[0x2FE];
                    u8 *tablerow;
                    {
                        register u32 addr = (u8)selector * 11;
                        addr += (u32)table;
                        tablerow = (u8 *)addr;
                        view[0] = tablerow[column];
                    }
                }
            }
        }
    }
    /* Find the corresponding entry and report the second swap. */
    {
        register u32 chosen __asm__("$4") = (u8)selected;
        register u8 *selectedPlayer;
        register s32 n;
        register u8 *scan __asm__("$5");
        register u8 *change;
        register u8 *previous __asm__("$9");
        register u32 rosterOffset;
        register u32 address;
        {
            register u32 otherByte = (u8)other;
            if (D_800E78BE[chosen] == D_800E78BE[otherByte]) return;
        }
        address = (u32)base + chosen;
        n = 11;
        change = D_800E7660 + 3;
        rosterOffset = 0x8EB2;
        selectedPlayer = (u8 *)(address + rosterOffset);
        previous = D_8010A5D8 + 3;
        scan = base + 11;
        for (; n < 21; n++, scan++) {
            if (D_800E78BE[chosen] == D_800E78BE[n]) {
                register u8 *candidate __asm__("$4");
                if ((u32)(scratch[0x2E1] - 1) < 2) {
                    register u32 playerIndex;
                    register u32 teamIndex;
                    register u32 playerOffset __asm__("$3");
                    playerIndex = *(volatile u8 *)(scan + rosterOffset);
                    teamIndex = *(volatile u8 *)&scratch[0x2DE];
                    playerOffset = playerIndex * 6;
                    playerOffset += teamIndex * 132;
                    playerOffset = (u32)base + playerOffset;
                    if (*(u8 *)(playerOffset + 0x93A9)) return;
                }
                if (*(scan + 0x88BB) >= 2) return;
                candidate = scan + rosterOffset;
                __asm__ volatile("" : "=r"(candidate) : "0"(candidate));
                {
                    register u32 index = *candidate * 4;
                    if (D_800EF7E3[index] & 0x10) return;
                }
                *change = *selectedPlayer;
                {
                    register u32 prior = *candidate;
                    *(volatile u8 *)&scratch[0x335] = 1;
                    *previous = prior;
                }
                value = *selectedPlayer;
                saved = *candidate;
                *candidate = value;
                *selectedPlayer = saved;
                return;
            }
        }
    }
}
