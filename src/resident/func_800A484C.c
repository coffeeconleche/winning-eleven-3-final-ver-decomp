#include "common.h"

/* Native byte/halfword access views; record layouts remain partial. The two
 * selected identifiers occupy the real adjacent local bytes. All counters and
 * quota values are initialized and bounded; word arithmetic is representable.
 * Empty identities and scalar bindings preserve measured allocation/order. */

extern s32 func_80067F78(u32, u32);
extern u8 D_800E7000;
extern u8 D_800FF748[];
extern u8 D_801002A5;
extern u8 D_801002B1;
extern u8 D_8010C1D8[];
extern s16 D_8010C212;
extern u8 D_8010C32F[];

void func_800A484C(void)
{
    u8 chosen[2];
    register u32 initialTimer __asm__("$2") = 180;
    u8 *records = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *cursor;
    u8 *fields;
    s32 mode = *(u8 *)0x1F80029A;
    register u8 *control __asm__("$4") = D_8010C1D8;
    s32 quota;
    s32 count;
    s32 category;
    s32 side;
    s32 best;
    u32 id;
    s32 kind;
    s32 score;
    s32 special;
    register s32 rank __asm__("$19");
    s32 enough;

    D_8010C212 = initialTimer;
    D_800E7000 = 0;
    switch (mode) {
    case 4:
        cursor = records + 2000;
        if (func_80067F78(*(u8 *)0x1F8002AD, D_801002A5))
            cursor = records + 13000;
        goto firstSelected;
    case 2:
        side = records[*(u8 *)0x1F8002AE * 1000 + 0x399];
        cursor = records + 2000;
        if (side != 0 || D_801002B1 != 0) {
            if (side != 1 || D_801002B1 != side)
                cursor = records + 13000;
            if (cursor[0x399] == 0) goto firstSide;
            goto otherSide;
        }
firstSide:
        if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) < 3009) {
otherSide:
            if (cursor[0x399] != 1 || *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) >= -3008) {
                *(s16 *)(control + 0x3A) = 0;
                return;
            }
        }
        break;
    default:
        return;
    }
firstSelected:
    category = *(u8 *)((u32)scratch + cursor[0x398] + 0x2FF);
    if (category == 1) goto quotaFour;
    quota = 3;
    if (category < 2) goto resetCount;
    if (category == 2) goto quotaFive;
    __asm__ __volatile__("" : "=r"(category) : "0"(category));
    count = 0;
    goto clearLoop;
quotaFour:
    quota = 4;
    goto resetCount;
quotaFive:
    quota = 5;
resetCount:
    count = 0;
clearLoop:
    do {
        cursor[0x3E3] = 0;
        count++;
        cursor += 1000;
    } while ((count & 255U) < 10);

    mode = scratch[0x29A] & 255;
    switch (mode) {
    case 4:
        cursor = records + 2000;
        if (func_80067F78(scratch[0x2AD], records[0xB5D]))
            cursor = records + 13000;
        best = 0;
        goto secondSelected;
    case 2:
        { u32 index = (scratch[0x2AE] & 255) * 1000;

          side = *(u8 *)((u32)records + index + 0x399); }
        cursor = records + 2000;
        if ((side != 0 || (best = 0, records[0xB69] != 0)) &&
            (side != 1 || (best = 0, records[0xB69] != side))) {
            cursor = records + 13000;
            best = 0;
        }
        break;
    default:
        return;
    }
secondSelected:
    count = 0;
    special = 25;
    fields = cursor + 0x398;
    chosen[0] = 0;
    chosen[1] = 0;
    do {
        if (*cursor) {
            id = fields[-11];
            if ((id & 255) != scratch[0x2AD] && (id & 255) != scratch[0x2AE]) {
                kind = fields[-7];
                if (kind >= 17) {
                    if (kind >= 24) {
                        if (kind == special) chosen[0] = id;
                    } else {
                        u32 selector = fields[-6];
                        u32 group = fields[0];
                        u32 index = selector * 12;
                        { u32 offset = group * 264;
                          index += offset; }

                        score = D_8010C32F[index] & 15;
                        if (best < score) {
                            best = score;
                            chosen[1] = id;
                        }
                    }
                }
            }
        }
        count++;
        fields += 1000;
        cursor += 1000;
    } while ((count & 255U) < 10);
    category = *(u8 *)((u32)scratch + cursor[0x398] + 0x2FF);
    if (category != 1) {
        if (category < 2) {
            count = 0;
            if (category == 0) {
                chosen[0] = 0;
                goto clearSecond;
            }
            goto processChosen;
        } else goto resetChosen;
    }
clearSecond:
    chosen[1] = 0;
resetChosen:
    count = 0;
processChosen:
    {
    u8 *choices = chosen;
    do {
        u32 choice = choices[count & 255];
        if (choice) {
            u32 quotient = choice / 24;
            u32 remainder;

            remainder = (choice - quotient * 24) & 255;
            {
            u32 offset = remainder * 1000;

            cursor = records + offset;
            cursor[0x3E3] = 253;
            cursor[0x3E4] = count;
            quota--;
            D_800E7000++;
            }
        }
        count++;
    } while ((count & 255U) < 2);
    }
    rank = 2;
    if ((scratch[0x29A] & 255) == 2) return;
    cursor = records + 22000;
    count = 0;

    records += 22996;
    do {
        if (*cursor && records[-87] != (scratch[0x2AD] & 255) && records[-87] != scratch[0x2AE]) {
            if (!func_80067F78(scratch[0x2AD] & 255, records[-87])) {
                quota--;
                records[-1] = 253;
                records[0] = rank;
                rank++;
                D_800E7000++;
            }
            enough = quota & 255;
            if (!enough || (rank & 255U) >= 7) return;
        }
        count++;
        records -= 1000;
        cursor -= 1000;
    } while ((count & 255U) < 22);
}
