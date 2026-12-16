#include "common.h"

extern u8 func_80052A68(u8 *, u32, u32);
extern s32 func_8003D4E8(u8 *, s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8005C454(s16 *, s16, s16);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u8 D_8010C32F[], D_8010C330[];

/* One real record argument and the caller-observed 0/1 status. Byte, halfword
 * and packed-table accesses are partial PS1 views, without recovered gameplay
 * meanings, array extents or host backing. Helpers may mutate these views.
 * Squared differences and their sum retain the original low 32 bits. */
s32 func_8003ACA8(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *selected;
    s32 original;
    /* Measured real-value binding, with final-source omission controls. */
    register u32 heading __asm__("$16");
    s32 difference;
    s32 inRange;
    s32 index;
    s32 divisor;
    u32 speed;
    s32 limit;
    s32 dx, dz;
    u32 squared;
    s32 angle;
    u32 x, y, stepX, stepY;

    if (func_80052A68(record, 5, 0x24000)) goto fail;
    original = func_8003D4E8(record, 6);
    heading = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6),
                           *(s16 *)0x1F800040, *(s16 *)0x1F800070);
    difference = (u8)(original - heading);
    if ((u32)difference > 128U) {
        s32 reverse = (u8)(heading - original);
        inRange = reverse < 32;
    } else {
        inRange = difference < 32;
    }
    if (!inRange) return 0;
    difference = (u8)(heading - record[0x3AA]);
    if ((u32)difference > 128U) {
        s32 reverse = (u8)(record[0x3AA] - heading);
        inRange = reverse < 64;
    } else {
        inRange = difference < 64;
    }
    if (!inRange) goto fail;
    record[0x3AB] = heading;
    {
        u32 row = record[0x392];
        u32 side = record[0x398];
        s32 offset = row * 12;
        u32 word;
        u32 mode;
        u32 lowHeading;
        offset += side * 264;
        word = *(u32 *)((u32)D_8010C330 + (u32)offset);
        mode = (word >> 4) & 1;
        lowHeading = (u8)heading;
        func_8005C2AC(record, 49, 0, lowHeading, mode);
    }
    /* This compiler sequencing aid emits no access, clobber or instruction. */
    __asm__ volatile ("" : "=r"(record) : "0"(record));
    index = 5;
    /* Preserve the real selector as a value used for scratch indexing,
     * component scaling and the later helper call. It is always initialized. */
    __asm__("" : "=r"(index) : "0"(index));
    selected = (u8 *)((u32)(index * 2) + (u32)scratch);
    heading = func_8005B36C((s16)*(u16 *)(scratch + 0xF0),
                           (s16)*(u16 *)(scratch + 0xF4),
                           *(s16 *)(selected + 0x36), *(s16 *)(selected + 0x66));
    dx = (s16)*(u16 *)(scratch + 0xF0) - *(s16 *)(selected + 0x36);
    squared = (u32)dx * (u32)dx;
    dz = (s16)*(u16 *)(scratch + 0xF4) - *(s16 *)(selected + 0x66);
    divisor = index + 1;
    /* The actual divisor is 6. Consume the helper's complete unsigned word;
     * the following table limit bounds the scale before signed helper calls. */
    speed = func_800B1128(squared + (u32)dz * (u32)dz) / (u32)divisor;
    {
        u32 row = record[0x392];
        u32 side = record[0x398];
        s32 offset = row * 12;
        s32 nibble;
        offset += side * 264;
        nibble = *(u8 *)((u32)D_8010C32F + (u32)offset) & 15;
        limit = nibble >> 1;
    }
    if (speed >= (u32)(limit + 52)) speed = limit + 34;
    heading = (u8)heading;
    *(u16 *)(record + 0x3CA) = func_8001E694(heading, speed);
    *(u16 *)(record + 0x3CC) = (*(s16 *)(selected + 0x4E) - (s16)*(u16 *)(scratch + 0xF2)) / divisor;
    func_8005C454((s16 *)(record + 0x3CC), 16, -8);
    *(u16 *)(record + 0x3CE) = func_8001E5A4(heading, speed);
    *(u16 *)(scratch + 0xF0) += *(s16 *)(record + 0x3CA) * divisor;
    *(u16 *)(scratch + 0xF2) += *(s16 *)(record + 0x3CC) * divisor;
    *(u16 *)(scratch + 0xF4) += *(s16 *)(record + 0x3CE) * divisor;
    if ((u32)((s16)*(u16 *)(scratch + 0xF2) - *(s16 *)(selected + 0x4E) + 255) >= 447U) goto fail;
    if (!(u8)func_8003CEE4(record, index, 0, 1, 0x14400)) goto fail;
    func_8005BA30(record, 49, 0);
    {
        u32 result = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
        angle = 448 - (u8)result;
        record[0x3AA] = result;
    }
    *(u16 *)(record + 0x26) = (angle % 256) * 16;
    record[0x3D1] = 0;
    x = *(u16 *)(record + 2);
    stepX = *(u16 *)(record + 0x3CA);
    y = *(u16 *)(record + 4);
    stepY = *(u16 *)(record + 0x3CC);
    *(u16 *)(record + 2) = x + stepX;
    *(u16 *)(record + 4) = y + stepY;
    *(u16 *)(record + 6) += *(u16 *)(record + 0x3CE);
    {
        u32 row = record[0x392];
        u32 side = record[0x398];
        s32 offset = row * 12;
        u32 word;
        offset += side * 264;
        word = *(u32 *)((u32)D_8010C330 + (u32)offset);
        record[0x3B2] = original;
        record[0x3AC] = (word >> 4) & 1;
    }
    return 1;
fail:
    return 0;
}
