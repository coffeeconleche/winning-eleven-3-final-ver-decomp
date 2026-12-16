#include "common.h"

/* Native access views of existing storage. Record/table extents, pointer
 * ownership and the historical APIs remain provisional. The byte at
 * D_8010C328+7 is D_8010C32F; retain the measured repeated-load view. */
extern u8 D_8010C32F[];
extern u8 D_8010C328[];
extern void func_8006EC5C(void *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_80094474(s32 *, s32, s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern void func_80095E8C(u8 *);
extern void func_800954E8(u8 *);
extern s32 func_8001E6B8(s32);
extern s32 func_8009462C(u8 *, u32, u32, u32, s32);
extern s32 abs(s32);

void func_8008FDB8(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 speed;
    u32 heading;
    register u32 square __asm__("$4");
    register u32 zSquared __asm__("$3");
    /* Six measured bindings retain only initialized, consumed values.
     * Their lifetimes do not overlap when they share a hardware register. */
    register s32 delta __asm__("$2");
    s32 limit;
    s32 rotation;
    u32 oldZ;
    u32 oldX;
    u32 flag;
    register u32 angle __asm__("$3");
    register u32 random __asm__("$4");
    register u32 direction __asm__("$19");
    s32 level;
    s32 adjustment;
    u32 count;

    switch (record[0x397]) {
    case 0:
        if (*(s16 *)(scratch + 0x31C) < 19 - (u8)((u32)record[0x3B9] / 10)) {
            func_8006EC5C(record);
            if (*(s16 *)(scratch + 0x31C) == 1) {
                record[0x396] = 0x82;
                record[0x397] = 0;
            }
            return;
        }
        func_8005C2AC(record, 0x6E, 7, record[0x3AB], record[0x3AC]);
        /* Full s16 differences fit; products and sum preserve low32 bits. */
        delta = *(s16 *)(record + 0x3C2);
        delta -= *(s16 *)(scratch + 0xF0);
        square = (u32)delta * (u32)delta;
        delta = *(s16 *)(record + 0x3C6);
        delta -= *(s16 *)(scratch + 0xF4);
        zSquared = (u32)delta * (u32)delta;
        speed = func_800B1128(square + zSquared) / 7U;
        {
            s32 nibble = D_8010C32F[record[0x398] * 264 + record[0x392] * 12] & 15;
            limit = 38 + (nibble >> 1);
        }
        if ((u32)limit < speed) speed = limit;
        heading = func_8005B36C(*(s16 *)(scratch + 0xF0), *(s16 *)(scratch + 0xF4),
            *(s16 *)(record + 0x3C2), *(s16 *)(record + 0x3C6)) & 255;
        *(s32 *)(record + 8) = func_8001E694(heading, speed);
        *(s32 *)(record + 0x10) = func_8001E5A4(heading, speed);
        *(s32 *)(record + 0xC) = (*(s16 *)(record + 0x3C4) - *(s16 *)(scratch + 0xF2)) / 3;
        {
            s32 nibble = D_8010C328[record[0x398] * 264 + record[0x392] * 12 + 7] & 15;
            func_80094474((s32 *)(record + 0xC), 16, -28 - (nibble >> 1));
        }
        func_8005BA30(record, 0x6E, 1);
        *(u16 *)(record + 4) = 0;
        record[0x3D1] = 0;
        *(u32 *)(record + 0x3A0) = 0;
        record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 0x40);
        rotation = 0x1C0 - record[0x3AA];
        *(s16 *)(record + 0x26) = (rotation % 256) * 16;
        *(u16 *)(record + 2) += *(u32 *)(record + 8);
        *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
        record[0x397]++;
        break;
    case 1:
        func_8005BD1C(record);
        switch (record[0x390]) {
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
            *(u16 *)(record + 4) += *(u32 *)(record + 0xC);
            /* Fall through to the horizontal movement and angle update. */
        case 2:
        case 3:
        case 4:
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
            rotation = 0x1C0 - record[0x3AA];
            *(s16 *)(record + 0x26) = (rotation % 256) * 16;
            break;
        case 7:
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 4) += *(u32 *)(record + 0xC);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            if (func_80094EEC(record, 0x50)) func_80095E8C(record);
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 4) -= *(u32 *)(record + 0xC);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            break;
        default:
            /* Capture movement inputs before stores. Damping wraps the word
             * product before signed division, including negative bit patterns. */
            oldX = *(u32 *)(record + 8);
            oldZ = *(u32 *)(record + 0x10);
            *(u16 *)(record + 4) = 0;
            *(u16 *)(record + 2) += oldX;
            *(s32 *)(record + 8) = (s32)(*(u32 *)(record + 8) * 92U) / 100;
            *(u16 *)(record + 6) += oldZ;
            *(s32 *)(record + 0x10) = (s32)(*(u32 *)(record + 0x10) * 92U) / 100;
            if (record[0x390] == 23) {
                if (record[0x38D] == scratch[0x2A8]) {
                    record[0x396] = 0x84;
                    record[0x397] = 0;
                } else {
                    func_8005BA30(record, 0x62, 23);
                    record[0x396] = 0x8D;
                    record[0x397] = 1;
                }
            }
            break;
        }
        break;
    }
    func_800954E8(record);
    /* RNG remainders remain signed inside the helper. Word arithmetic here
     * preserves direction bits; only the actual outgoing angle narrows. */
    random = func_8001E6B8(36) + 32;
    flag = record[0x3AC];
    angle = record[0x3AB];
    if (flag) direction = angle + random;
    else direction = angle - random;
    count = 10;
    if (record[0x390] < 7 && *(u32 *)(scratch + 0x2B0) == 4) count = 12;
    level = func_8001E6B8(16) + 8;
    /* For every s32 word, /736 makes abs safe; zero is a valid RNG bound. */
    adjustment = func_8001E6B8(abs(*(s32 *)(*(u8 **)(scratch + 0x2F4) + 0xC) / 736));
    func_8009462C(record, count, direction & 255, level, -adjustment - func_8001E6B8(4));
}
