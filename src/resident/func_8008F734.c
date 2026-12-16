#include "common.h"

/* Partial native record/scratch/table views only; complete layouts, valid
* table indices and historical APIs remain provisional. Word products and
* coordinate sums wrap before narrowing. Signed conversions/right shifts use
* the matching MIPS compiler. All bound values are initialized and consumed;
* the labeled bindings/qualified reads are measured matching aids, not claims
* about historical source or hardware volatility. No table storage is defined. */

extern void func_8006EC5C(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_80094474(s32 *, s32, s32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern s32 func_8001E6B8(s32);
extern void func_80095E8C(u8 *);
extern void func_800954E8(u8 *);
extern s32 func_80095F40(void);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern u8 D_8010C32F[];
extern u8 D_8010C328[];

void func_8008F734(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;

    switch (record[0x397]) {
    case 0:
        {
            s32 angle, rotation, vertical;
            /* Aid A: actual signed coordinate difference, reused after its square. */
            register s32 delta __asm__("$2");
            u32 speed, limit;
            if (*(s16 *)(scratch + 0x31C) < 19 - (s32)(u8)(record[0x3B9] / 10)) {
                func_8006EC5C(record);
                if (*(s16 *)(scratch + 0x31C) == 1) {
                    record[0x396] = 0x82;
                    record[0x397] = 0;
                }
                return;
            }
            func_8005BA30(record, 0x71, record[0x3B0]);
            *(u32 *)(record + 0x3A0) = 0;
            record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 64);
            /* Aid M: retain the original byte reread after the narrowing store. */
            rotation = 448 - *(volatile u8 *)(record + 0x3AA);
            record[0x3A4] = record[0x3AB];
            *(s16 *)(record + 0x26) = (rotation % 256) * 16;
            func_8005C2AC(record, 0x71, (u8)(record[0x3B0] + 6), record[0x3AB], record[0x3AC]);
            delta = *(s16 *)(record + 0x3C2);
            delta -= *(s16 *)(scratch + 0xF0);
            {
                /* Aid B: first wrapped square supplied to the original helper. */
                register u32 xSquared __asm__("$4") = (u32)delta * (u32)delta;
                delta = *(s16 *)(record + 0x3C6);
                delta -= *(s16 *)(scratch + 0xF4);
                {
                    /* Aid C: second wrapped square supplied to the original helper. */
                    register u32 zSquared __asm__("$3") = (u32)delta * (u32)delta;
                    speed = func_800B1128(xSquared + zSquared) / 7U;
                }
            }
            {
                s32 nibble = D_8010C32F[record[0x398] * 264 + record[0x392] * 12] & 15;
                limit = 38 + (nibble >> 1);
            }
            if (limit < speed) speed = limit;
            angle = func_8005B36C(*(s16 *)(scratch + 0xF0), *(s16 *)(scratch + 0xF4), *(s16 *)(record + 0x3C2), *(s16 *)(record + 0x3C6)) & 255;
            *(s32 *)(record + 8) = func_8001E694(angle, speed);
            *(s32 *)(record + 0x10) = func_8001E5A4(angle, speed);
            if (record[0x3B0] == 0) {
                *(u16 *)(record + 4) = 0;
                *(s32 *)(record + 0xC) = (*(s16 *)(record + 0x3C4) - *(s16 *)(scratch + 0xF2)) / 4;
                {
                    s32 nibble = D_8010C328[record[0x398] * 264 + record[0x392] * 12 + 7] & 15;
                    func_80094474((s32 *)(record + 0xC), 24, -24 - (nibble >> 1));
                }
            } else {
                vertical = *(s32 *)(record + 0xC);
                *(s32 *)(record + 0xC) = 0;
                *(u16 *)(record + 4) = vertical;
            }
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            record[0x397]++;
            break;
        }
    case 1:
        func_8005BD1C(record);
        switch (record[0x390]) {
        case 3: case 4: case 5:
            *(u16 *)(record + 4) += *(u32 *)(record + 0xC);
        case 1: case 2:
            {
                u8 angle;
                s32 rotation;
                angle = (u8)func_8005B7CC(record[0x3AB], record[0x3AA], 12);
                rotation = 448 - angle;
                record[0x3AA] = angle;
                *(s16 *)(record + 0x26) = (rotation % 256) * 16;
                *(u16 *)(record + 2) += *(u32 *)(record + 8);
                *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
                break;
            }
        case 6:
            {
                u32 row;
                /* Aid D: captured x velocity for the later halfword update. */
                register u32 x __asm__("$4") = *(u32 *)(record + 8);
                /* Aid E: captured y velocity for the first halfword update. */
                register u32 y __asm__("$5") = *(u32 *)(record + 0xC);
                u32 py = *(u16 *)(record + 4);
                /* Aid F: actual x-position halfword before the y-position store. */
                register u32 px __asm__("$2") = *(u16 *)(record + 2);
                py += y;
                *(u16 *)(record + 4) = py;
                *(u16 *)(record + 2) = px + x;
                *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
                if (record[0x3B0] == 0 && func_80094EEC(record, 160)) {
                    row = record[0x392] * 12;
                    row += record[0x398] * 264;
                    *(u16 *)(scratch + 0x31C) += func_8001E6B8((*(u32 *)(D_8010C328 + row) >> 28) + 2);
                    func_80095E8C(record);
                }
                *(s32 *)(record + 0xC) >>= 1;
                break;
            }
        case 11:
            {
                /* Aid G: x velocity consumed before reusing its register for z position. */
                register u32 x __asm__("$3") = *(u32 *)(record + 8);
                {
                    /* Capture the actual x-position value before its consumed sum. */
                    u32 px = *(u16 *)(record + 2);
                    /* Capture y velocity before the x/z updates. */
                    u32 y = *(u32 *)(record + 0xC);
                    u32 z = *(u32 *)(record + 0x10);
                    px += x;
                    {
                        /* Aid J: actual z position, updated and stored before reusing v1. */
                        register u32 position __asm__("$3") = *(u16 *)(record + 6);
                        *(u16 *)(record + 2) = px;
                        {
                            u32 py = *(u16 *)(record + 4);
                            position += z;
                            *(u16 *)(record + 6) = position;
                            *(u16 *)(record + 4) = py - y;
                        }
                    }
                }
                if (record[0x3B0] == 5 && func_80094EEC(record, 160)) {
                    *(u16 *)(scratch + 0x31C) += func_8001E6B8((u8)(record[0x3B9] / 10) + 4);
                    func_80095E8C(record);
                }
                break;
            }
        case 7: case 8: case 9:
            {
                u8 angle;
                s32 rotation;
                angle = (u8)func_8005B7CC(record[0x3AB], record[0x3AA], 12);
                rotation = 448 - angle;
                record[0x3AA] = angle;
                *(s16 *)(record + 0x26) = (rotation % 256) * 16;
            }
        case 10: case 12: case 13:
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 4) -= *(u32 *)(record + 0xC);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            break;
        default:
            {
                s32 vertical;
                s32 dampX = (s32)(*(u32 *)(record + 8) * 94U) / 100;
                /* Aid N: retain the separately captured old velocity after the product. */
                u32 x = *(volatile u32 *)(record + 8);
                vertical = *(s32 *)(record + 0x10);
                *(u16 *)(record + 4) = 0;
                *(u16 *)(record + 2) += x;
                *(s32 *)(record + 8) = dampX;
                *(u16 *)(record + 6) += (u32)vertical;
                *(s32 *)(record + 0x10) = (s32)(*(u32 *)(record + 0x10) * 94U) / 100;
                if (record[0x390] == 19) {
                    if (record[0x38D] == scratch[0x2A8]) {
                        record[0x396] = 0x84;
                        record[0x397] = 0;
                    } else {
                        func_8005BA30(record, 0x62, 0x17);
                        record[0x396] = 0x8D;
                        record[0x397] = 1;
                    }
                }
                break;
            }
        }
        break;
    }
    func_800954E8(record);
    {
        /* Aid K: initialized random adjustment used by either direction. */
        register s32 adjustment __asm__("$4");
        s32 value, scale;
        u32 flag;
        /* Aid L: actual direction byte used by either direction. */
        register u32 byte __asm__("$3");
        adjustment = func_8001E6B8(36) + 32;
        flag = record[0x3AC];
        byte = record[0x3AB];
        if (flag) value = byte + adjustment;
        else value = byte - adjustment;
        scale = func_8001E6B8(16) + 8;
        func_8009462C(record, 10, (u8)value, scale, func_80095F40());
    }
}
