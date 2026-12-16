#include "common.h"

extern void func_8004BAA4(u16);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u16 scratchF8 __asm__("0x1F8000F8");
extern u16 scratchFA __asm__("0x1F8000FA");
extern u16 scratchFC __asm__("0x1F8000FC");
extern u8 scratchB0 __asm__("0x1F8000B0");
extern u8 scratchB1 __asm__("0x1F8000B1");
extern u8 scratchB2 __asm__("0x1F8000B2");
extern u8 scratchB3 __asm__("0x1F8000B3");
extern u32 scratchB4 __asm__("0x1F8000B4");
extern s32 scratchB8 __asm__("0x1F8000B8");
extern u8 scratchBC __asm__("0x1F8000BC");

/* Opaque native 4BAA4 may trap/nonreturn at its real ground DIVU when the
 * then-current vertical word is -1. This caller adds no guard, result or
 * asserted input exclusion; it preserves each actual call and its chronology.
 * Coordinate/speed squares use defined unsigned low-word wrapping. */
u32 func_800484F8(s32 inputX, s32 inputZ, u32 inputAmount, u32 mode)
{
    s32 x;
    s32 z;
    u16 *scratch = (u16 *)0x1F800000;
    u32 amount = inputAmount;
    /* Bind only initialized native load/arithmetic epochs; see analysis.md. */
    register u8 *record __asm__("$3");
    s32 i;
    s32 first;
    u32 testedMode;
    register s32 currentX __asm__("$3");
    register s32 currentZ __asm__("$4");
    s32 absoluteX;
    s32 absoluteZ;
    register s32 dx __asm__("$2");
    register s32 dz __asm__("$2");
    s32 radius;
    register u32 distance __asm__("$6");
    u32 limit;
    u32 squareX;
    u32 squareZ;
    register u32 radiusSquare __asm__("$2");
    register u16 rawX __asm__("$2");
    register u16 rawZ __asm__("$2");
    register u16 rawFloor __asm__("$2");
    s32 height;
    s32 floor;

    if ((amount & 65535) < 48) {
        amount = 48;
    }
    record = *(u8 **)((u8 *)scratch + 0x2F4);
    scratchF8 = *(u16 *)(record + 2);
    scratchFA = *(u16 *)(record + 4);
    scratchFC = *(u16 *)(record + 6);
    scratchB1 = record[0x3A4];
    scratchB2 = *(u16 *)(record + 0x3C8);
    i = 1;
    scratchB3 = *(u16 *)(record + 0x3CA);
    first = 0;
    scratchB4 = *(u32 *)(record + 0x3A0);
    x = (s16)inputX;
    scratchB8 = *(s32 *)(record + 0xC);
    z = (s16)inputZ;
    scratchB0 = record[0x396];
    testedMode = mode & 255;
    scratchBC = *(u16 *)(record + 0x3BC);
    *(s16 *)(record + 0x3BE) = 0;
    do {
        func_8004BAA4((i + *(u32 *)((u8 *)scratch + 0x290)) & 65535);
        rawX = scratch[0xF8 / 2];
        currentX = (s16)rawX;
        absoluteX = currentX;
        if (currentX < 0) absoluteX = -absoluteX;
        if (absoluteX < 0x3320) {
            rawZ = scratch[0xFC / 2];
            currentZ = (s16)rawZ;
            absoluteZ = currentZ;
            if (currentZ < 0) absoluteZ = -absoluteZ;
            if (absoluteZ < 0x2120) goto inside;
        }
        if (first == 0) first = i;
        record = *(u8 **)((u8 *)scratch + 0x2F4);
        if (*(s16 *)(record + 0x3BE) == 0) *(s16 *)(record + 0x3BE) = scratch[0xFA / 2];
        goto done;
inside:
        dx = x - currentX;
        squareX = (u32)dx * (u32)dx;
        radius = (amount & 65535) * i;
        dz = z - currentZ;
        squareZ = (u32)dz * (u32)dz;
        radiusSquare = (u32)radius * (u32)radius;
        height = (s16)scratch[0xFA / 2];
        distance = squareX + squareZ;
        limit = radiusSquare + 0x6400;
        rawFloor = scratch[0xF2 / 2];
        floor = (s16)rawFloor;
        if (floor >= height) goto next;
        if (testedMode == 3 && height < floor + 128 &&
            *(s32 *)((u8 *)scratch + 0xB8) < -0x1700) goto next;
        if (first == 0) first = i;
        if (limit < distance) goto next;
        /* Retain the compared distance through this successful range edge. */
        __asm__("" : : "r"(distance));
        record = *(u8 **)((u8 *)scratch + 0x2F4);
        if (*(s16 *)(record + 0x3BE) == 0) *(s16 *)(record + 0x3BE) = scratch[0xFA / 2];
        if (testedMode == 0) return first & 255;
        if (((mode - 3) & 255) < 2) goto done;
        if (((u8 *)scratch)[0x2A9] == 0 && *(u32 *)((u8 *)scratch + 0xB4) <= 0x3000) goto done;
        if (testedMode == 1) {
            if ((s16)scratch[0xFA / 2] < -255) goto done;
            if ((((u8 *)scratch)[0xB1] - func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2]) & 255) >= 129U) {
                if ((s32)((func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2]) - ((u8 *)scratch)[0xB1]) & 255) < 65) goto done;
            } else {
                if ((s32)((((u8 *)scratch)[0xB1] - func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2])) & 255) < 65) goto done;
            }
        }
        if (testedMode == 2) {
            if ((((u8 *)scratch)[0xB1] - func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2]) & 255) >= 129U) {
                if ((s32)((func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2]) - ((u8 *)scratch)[0xB1]) & 255) < 61) goto done;
            } else {
                if ((s32)((((u8 *)scratch)[0xB1] - func_8005B36C(x, z,
                    (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2])) & 255) < 61) goto done;
            }
            absoluteX = (s16)scratch[0xF8 / 2];
            if (absoluteX < 0) absoluteX = -absoluteX;
            if (absoluteX >= 0x3020 || *(u32 *)((u8 *)scratch + 0xB4) <= 0x6000) goto done;
        }
next:
        i++;
    } while (i < 64);
done:
    if ((mode & 255) != 0) first = i;
    return first & 255;
}
