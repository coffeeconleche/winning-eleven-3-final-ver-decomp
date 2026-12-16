#include "common.h"

/* Native byte/halfword/word access views only. Record and table extents,
 * pointer ownership and the historical API remain provisional. */
extern u8 D_8010C32F[];
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern void func_80094474(s32 *, s32, s32);
extern s32 func_8001E5A4(u32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern u32 func_80094DC4(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_800951C4(u8 *, u32, s32, u32);
extern void func_80095090(u8 *);
extern void func_80057968(u8 *);
extern void func_80094FF4(u8 *);
extern void func_8005778C(void *);
extern s32 func_8009462C(u8 *, u32, u32, u32, s32);
extern s32 func_8005C7A0(u32);
extern void func_800954E8(u8 *);
extern s32 abs(s32);

void func_800930E0(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 speed;
    s32 limit;
    s32 nibble;
    u32 offset;
    u32 heading;
    u32 square;
    s16 last;
    s32 dx;
    s32 dz;
    s32 rotation;
    s32 random;

    switch (record[0x397]) {
    case 0:
        if (record[0x396] == 0x8C) {
            func_8005C2AC(record, 0x61, 9, record[0x3AB], record[0x3AC]);
            func_8005BA30(record, 0x61, 0);
            last = 0x17;
        } else {
            func_8005C2AC(record, 0x72, 9, record[0x3AB], record[0x3AC]);
            func_8005BA30(record, 0x72, 0);
            last = 0x16;
        }
        *(s16 *)(record + 0x3CC) = last;
        dx = *(s16 *)(record + 0x3C2) - (s16)*(u16 *)(scratch + 0xF0);
        /* Preserve low-word products and addition for the full s16 domain. */
        square = (u32)dx * (u32)dx;
        dz = *(s16 *)(record + 0x3C6) - (s16)*(u16 *)(scratch + 0xF4);
        speed = func_800B1128(square + (u32)dz * (u32)dz) / 10U;
        offset = record[0x392] * 12 + record[0x398] * 264;
        nibble = D_8010C32F[offset] & 15;
        limit = (nibble >> 1) + 50;
        if ((u32)limit < speed) speed = limit;
        heading = func_8005B36C((s16)*(u16 *)(scratch + 0xF0),
            (s16)*(u16 *)(scratch + 0xF4), *(s16 *)(record + 0x3C2),
            *(s16 *)(record + 0x3C6)) & 0xFF;
        *(s32 *)(record + 8) = func_8001E694(heading, speed);
        *(s32 *)(record + 0xC) = (*(s16 *)(record + 0x3C4) - (s16)*(u16 *)(scratch + 0xF2)) / 5;
        func_80094474((s32 *)(record + 0xC), 0xFF, (s16)(0xFFFC -
            (D_8010C32F[record[0x398] * 264 + record[0x392] * 12] & 15)));
        *(s32 *)(record + 0x10) = func_8001E5A4(heading, speed);
        *(u16 *)(record + 2) += *(u32 *)(record + 8);
        *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
        record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 0x40);
        rotation = 0x1C0 - record[0x3AA];
        *(s16 *)(record + 0x26) = (rotation % 256) * 16;
        record[0x397]++;
        break;
    case 1:
        func_8005BD1C(record);
        switch (record[0x390]) {
        case 5:
        case 6:
        case 7:
        case 8:
            *(u16 *)(record + 4) += *(u32 *)(record + 0xC);
            /* Fall through to the same horizontal update. */
        case 1:
        case 2:
        case 3:
        case 4:
            record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
            rotation = 0x1C0 - record[0x3AA];
            *(s16 *)(record + 0x26) = (rotation % 256) * 16;
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            break;
        case 9:
            record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
            rotation = 0x1C0 - record[0x3AA];
            *(s16 *)(record + 0x26) = (rotation % 256) * 16;
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 4) += *(u32 *)(record + 0xC);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            if (func_80094EEC(record, 0x100)) {
                *(u16 *)(scratch + 0x31C) += 6;
                if (func_80094DC4(record)) {
                    random = func_8001E6B8(8);
                    func_800951C4(record, ((*(u8 **)(scratch + 0x2F4))[0x3A4] + random) & 0xFF, 14, 0);
                    func_80095090(record);
                    func_80057968(record);
                } else {
                    func_80094FF4(record);
                    func_8005778C(record);
                }
            } else {
                func_8009462C(record, 10, ((*(u8 **)(scratch + 0x2F4))[0x3A4] + 0x80) & 0xFF, 0, 1);
            }
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 4) -= *(u32 *)(record + 0xC);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            break;
        case 15:
            *(u16 *)(record + 4) = 0;
            break;
        }
        break;
    }
    if (record[0x390] == *(s16 *)(record + 0x3CC)) {
        if (record[0x38D] == scratch[0x2A8]) record[0x396] = 0x81;
        else record[0x396] = 0x82;
        record[0x397] = 0;
    }
    /* The native compiler evaluates the nested random call before rereading
     * the associated pointer. Division by 736 makes abs safe for every s32. */
    func_8009462C(record, 10, ((*(u8 **)(scratch + 0x2F4))[0x3A4] + 0x80) & 0xFF, 0,
        (s16)func_8005C7A0(4) - abs(*(s32 *)(*(u8 **)(scratch + 0x2F4) + 0xC) / 736));
    func_800954E8(record);
}
