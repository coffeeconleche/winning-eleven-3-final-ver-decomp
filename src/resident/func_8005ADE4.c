/* Native byte views; no historical structure layout is assumed.
 * The three real volatile hard-register counters account for the leaf frame.
 * The measured -mhard-float profile changes invariant cost, not emitted ISA.
 */
#include "common.h"
extern u8 D_800FF748[], D_800E6C70[];
extern u8 D_800C81F4[], D_800C8118[], D_800C844C[], D_800C8458[];
void func_8005ADE4(void)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register volatile u32 i __asm__("$11");
    register volatile u32 j __asm__("$6");
    register volatile u32 k __asm__("$5");
    __asm__("" : "=r"(scratch) : "0"(scratch));
    i = 0;
    {
        u8 *formation = D_800E6C70;
        u8 *table = D_800C81F4;
        do {
            register u32 team __asm__("$9");
            register u32 step __asm__("$2");
            register u32 offset __asm__("$12");
            j = 0;
            team = i & 255;
            step = team * 15;
            __asm__("" : "=r"(step) : "0"(step));
            offset = step * 2;
            do {
                u8 *teamBase;
                u32 rowIndex;
                u32 row;
                u8 *destination;
                u8 *selector;
                k = 0;
                teamBase = (u8 *)(offset + (u32)formation);
                rowIndex = j & 255;
                step = rowIndex * 5;

                row = step * 2;
                destination = (u8 *)(row + (u32)teamBase);
                selector = scratch + team;
                do {
                    register u32 col __asm__("$4") = k & 255;
                    u32 byte;
                    k++;
                    byte = *(u8 *)(row + (selector[0x2FD] * 30 + (u32)table) + col);

                    col = (u32)destination + col;
                    *(u8 *)col = byte;
                } while ((k & 255) < 10U);
                j++;
            } while ((j & 255) < 3U);
            i++;
        } while ((i & 255) < 2U);
    }
    i = 0;
    {
        u8 *record = base + 1000;
        u8 *table;
        u32 mapOffset;
        u8 *mode;
        for (; (i & 255) < 22U; i++, record += 1000) {
            register u32 quotient __asm__("$2") = (i & 255U) / 11U;
            register u32 turn __asm__("$3") = scratch[0x2E0];
            register u32 opponent __asm__("$8");
            u32 modeByte;
            table = D_800C8118;
            mapOffset = 0xABE3;
            mode = record + 913;
            opponent = turn ^ quotient;
            modeByte = mode[-4];
            __asm__("");
            if (modeByte != ({ u32 value = 1; __asm__ __volatile__("" : "=r"(value) : "0"(value)); value; }) && modeByte != ({ u32 value = 12; __asm__ __volatile__("" : "=r"(value) : "0"(value)); value; }) && record[0] != 0) {
                register u32 other __asm__("$3") = (opponent & 255U);
                u8 *selector;
                register u8 *roles __asm__("$5");
                register u32 mapBase __asm__("$2");
                j = 0;
                selector = scratch + other;
                mapBase = other * 26 + (u32)base;
                roles = (u8 *)(mapBase + mapOffset);
                for (; (j & 255) < 11U; j++) {
                    u32 entry = selector[0x2FD] * 11 + (u32)table;
                    u32 index;
                    index = j & 255U;
                    if (mode[0] == *(u8 *)(entry + index)) {
                        register u8 *cell __asm__("$2") = roles + mode[0];
                        __asm__("" : : "r"(cell));
                        *cell = j;
                        break;
                    }
                }
            }
        }
    }
    i = 0;
    {
        register u32 stateOffset __asm__("$24") = 0xABDC;
        u8 *formation = D_800E6C70;
        u8 *table = D_800C844C;
        u32 role22 = 22;
        u32 one = 1;
        register u32 mapOffset __asm__("$15") = 0xABE3;
        u32 role23 = 23;
        for (; (i & 255) < 2U; i++) {
            u8 *record;
            register u32 group __asm__("$8");
            record = base + 0x32C8;
            if ((u8)i == 0) record = base + 0x7D0;
            group = record[0x398];
            switch (*(u8 *)(((u32)group | (u32)scratch) + 0x2FD)) {
            case 0: case 1: case 2: case 3: case 11: case 12: case 13: case 16: case 17:
            {
                u32 side = (u8)group;

                j = 0;
                if ((u32)(*(u8 *)((u32)base + side + stateOffset) - 1) < 2U) {
                    register u32 step __asm__("$2");
                    register u32 offset __asm__("$10");
                    step = side * 15;
                    __asm__("" : "=r"(step) : "0"(step));
                    offset = step * 2;
                    k = 0;
                    do {
                        register u8 *teamBase __asm__("$2") = (u8 *)(offset + (u32)formation);
                        u32 rowIndex;
                        u32 four;
                        register u32 row __asm__("$3");
                        u8 *destination;
                        u8 *from;

                        rowIndex = j & 255;
                        four = rowIndex * 4;

                        row = (four + rowIndex) * 2;
                        destination = (u8 *)(row + (u32)teamBase);
                        from = (u8 *)(four + (u32)table);
                        do {
                            u32 col = k & 255;
                            u32 byte;
                            k++;
                            byte = from[col];

                            destination[col] = byte;
                        } while ((k & 255) < 4U);
                        j++; k = 0;
                    } while ((j & 255) < 3U);
                    {
                        register u32 side __asm__("$3");
                        u32 address;
                        u8 *state;
                        u8 *roles;
                        u8 *role;
                        j = 0;
                        side = (u8)group;

                        address = (u32)base + side;

                        state = (u8 *)(address + stateOffset);
                        address = side * 26 + (u32)base;

                        roles = (u8 *)(address + mapOffset);
                        role = record + 0x391;

                        for (; (j & 255) < 10U; j++, role += 1000) {
                            if (*role == role22) {
                                register u32 value __asm__("$2") = *state;

                                if (value == one) value = 24;
                                else value = 25;
                                *role = value;
                                value = *(volatile u8 *)role;
                                __asm__("" : "=r"(value) : "0"(value));
                                value = (u32)roles + value;
                                *(u8 *)value = one;
                            }
                            {
                            u32 code = *role;
                            __asm__("");
                            if (code == ({ u32 value = 21; __asm__ __volatile__("" : "=r"(value) : "0"(value)); value; })) {
                                *role = role23;
                                { u32 value = 2; __asm__ __volatile__("" : "=r"(value) : "0"(value)); roles[23] = value; }
                            }
                            }
                        }
                    }
                } else {
                    register u32 address __asm__("$2") = side * 26;
                    u8 *groupBase;
                    u8 *roles;
                    u8 *role;

                    groupBase = (u8 *)(address + (u32)base);
                    roles = groupBase + mapOffset;
                    role = record + 0x391;

                    for (; (j & 255) < 10U; j++, role += 1000) {
                        if ((u32)(*role - 24) < 2U) {
                            *role = role22;
                            roles[22] = one;
                        }
                        if (*role == role23) {
                            { register u32 value __asm__("$2") = 21;  *role = value; }
                            { register u32 value __asm__("$2") = 2;  groupBase[0xABF8] = value; }
                        }
                    }
                }
                break;
            }
            case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 14: case 15: case 18: case 19:
            {
                u32 side = (u8)group;

                j = 0;
                if ((u32)(*(u8 *)((u32)base + side + stateOffset) - 1) < 2U) {
                    register u32 step __asm__("$2");
                    register u32 offset __asm__("$10");
                    step = side * 15;
                    __asm__("" : "=r"(step) : "0"(step));
                    offset = step * 2;
                    k = 0;
                    do {
                        register u8 *teamBase __asm__("$4") = (u8 *)(offset + (u32)formation);
                        u32 rowIndex;
                        register u32 row __asm__("$2");
                        u8 *destination;
                        register u8 *from __asm__("$4");

                        rowIndex = j & 255;
                        row = rowIndex * 5;

                        row *= 2;
                        destination = (u8 *)(row + (u32)teamBase);
                        from = D_800C8458;

                        row = rowIndex * 3;

                        from = (u8 *)(row + (u32)from);
                        do {
                            u32 col = k & 255;
                            u32 byte;
                            k++;
                            byte = from[col];

                            destination[col] = byte;
                        } while ((k & 255) < 3U);
                        j++; k = 0;
                    } while ((j & 255) < 3U);
                    {
                        u32 side;
                        u32 address;
                        u8 *state;
                        u8 *roles;
                        u8 *role;
                        register u32 role24 __asm__("$8");
                        u32 role25;
                        j = 0;
                        side = (u8)group;

                        address = (u32)base + side;

                        state = (u8 *)(address + stateOffset);
                        role24 = 24;
                        role25 = 25;
                        address = side * 26 + (u32)base;

                        roles = (u8 *)(address + mapOffset);
                        role = record + 0x391;
                        __asm__("" : "=r"(state), "=r"(roles) : "0"(state), "1"(roles));
                        for (; (j & 255) < 10U; j++, role += 1000) {
                            if (*role == role23) {
                                if (*state == one) *role = role24;
                                else *role = role25;
                                roles[*role] = one;
                            }
                        }
                    }
                } else {
                    u32 toRole = 23;
                    register u32 address __asm__("$2") = side * 26 + (u32)base;
                    u8 *roles;
                    register u8 *role __asm__("$3");

                    roles = (u8 *)(address + mapOffset);
                    role = record + 0x391;
                    __asm__("" : "=r"(role) : "0"(role));
                    for (; (j & 255) < 10U; j++, role += 1000) {
                        if ((u32)(*role - 24) < 2U) {
                            *role = toRole;
                            roles[23] = one;
                        }
                    }
                }
                break;
            }
            }
        }
    }
}
