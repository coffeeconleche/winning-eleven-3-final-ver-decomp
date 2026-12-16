#include "common.h"

/* Partial native actor/scratch access views, not complete original layouts.
 * Helpers return full words; angle helpers mask their results to 0..255.
 * Coordinate differences fit s32; squared distances wrap as u32. The loop's
 * divisor is 3..9, and signed halfword increments times it cannot overflow.
 * The scalar bindings, empty identities and qualified loads preserve measured
 * allocation/access order without adding instructions or frame storage. */

extern s8 D_8010C32F[];
extern u8 func_80052A68(u8 *, u32, u32);
extern s32 func_8003D4E8(u8 *, s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern void func_8005C2AC(u8 *, u32, u32, u32, u32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8005C454(s16 *, s32, s32);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);

s32 func_8003B430(u8 *input)
{
    u8 *actor = input;
    register u8 *scratch __asm__("$19") = (u8 *)0x1F800000;
    s32 iteration = 0;
    s32 prediction;
    s32 initial;
    s32 heading;
    s32 destination;
    register u32 work __asm__("$16");
    u32 finalStep;
    register u32 raw __asm__("$3");
    s32 close;
    u32 byteHeading;
    u8 *point;
    register s32 dx __asm__("$2");
    register s32 dz __asm__("$2");
    register u32 square __asm__("$5");
    s32 base;
    s32 current;
    u32 limit;
    u32 maximum;
    register u32 mode __asm__("$3");
    u32 result;
    s32 rotation;
    __asm__("" : "=r"(scratch) : "0"(scratch));
loop:
    prediction = iteration + 2;
    __asm__("" : : "r"(prediction));
    work = prediction & 255;
    if (func_80052A68(actor, work, 0x90000)) goto next;
    initial = func_8003D4E8(actor, (iteration + 3) & 255);
    {
        u8 *first = (u8 *)(work * 2 + (u32)scratch);

        heading = func_8005B36C(*(s16 *)(actor + 2), *(s16 *)(actor + 6),
            *(s16 *)(first + 0x36), *(s16 *)(first + 0x66));
    }
    current = actor[0x3AA];
    { register s32 difference __asm__("$2") = heading - current;
       raw = difference & 255; }
    if (raw >= 129) {
        s32 reverse = current - heading;

        close = (reverse & 255) < 49;
    }
    else close = (s32)raw < 49;
    if (!close) goto next;
    { register s32 difference __asm__("$2") = initial - heading;
       raw = difference & 255; }
    if (raw >= 129) close = ((heading - initial) & 255) < 29;
    else close = (s32)raw < 29;
    if (!close) goto next;
    func_8005C2AC(actor, 32, 0, heading & 255, actor[0x3AC]);
    {
        u8 *second = (u8 *)((prediction & 255) * 2 + (u32)scratch);

        destination = func_8005B36C((s16)*(volatile u16 *)(scratch + 0xF0),
            (s16)*(volatile u16 *)(scratch + 0xF4), *(s16 *)(second + 0x36),
            *(s16 *)(second + 0x66));
    }
    { register s32 difference __asm__("$2") = destination - heading;
       raw = difference & 255; }
    if (raw >= 129) close = ((heading - destination) & 255) < 33;
    else close = (s32)raw < 33;
    if (!close) goto next;
    work = prediction & 255;
    {
        register u8 *distancePoint __asm__("$4") = (u8 *)(work * 2 + (u32)scratch);

        dx = (s16)*(volatile u16 *)(scratch + 0xF0) - *(s16 *)(distancePoint + 0x36);

        square = (u32)dx * (u32)dx;
        dz = (s16)*(volatile u16 *)(scratch + 0xF4) - *(s16 *)(distancePoint + 0x66);
    }
    { register u32 squareZ __asm__("$3") = (u32)dz * (u32)dz;

      work = func_800B1128(square + squareZ) / (work + 1); }
    if (work < 16) return 0;
    {
        u32 kind = actor[0x392];
        u32 group = actor[0x398];
        u32 oldSpeed = *(u32 *)(actor + 0x3A0);
        u32 index;

        index = kind * 12;

        { u32 offset = group * 264;
          index += offset; }
        { s32 packed = D_8010C32F[index] & 15;
           base = packed + 16; }

    current = actor[0x3A4];
    { s32 difference = current - heading;
       raw = difference & 255; }
    if (raw >= 129) raw = ((heading - current) & 255) * 2;
    else raw *= 2;
    { u32 adjusted = (oldSpeed * (256 - raw)) >> 8;
       limit = base + adjusted; }
    }
    __asm__("" : "=r"(limit) : "0"(limit));
    { u32 rawMaximum = actor[0x3B4];
       maximum = rawMaximum + 16; }
    if (limit >= maximum) limit = maximum;
    byteHeading = destination & 255;
    if (work >= limit) work = limit;
    *(u16 *)(actor + 0x3CA) = func_8001E694(byteHeading, work);
    *(u16 *)(actor + 0x3CE) = func_8001E5A4(byteHeading, work);
    finalStep = prediction & 255;
    { u8 *verticalPoint = (u8 *)(finalStep * 2 + (u32)scratch);
      __asm__("" : "=r"(verticalPoint) : "0"(verticalPoint)); point = verticalPoint; }
    work = finalStep + 1;
    {
        s32 quotient = (*(s16 *)(point + 0x4E) -
            (s16)*(volatile u16 *)(scratch + 0xF2)) / (s32)work;
        register s16 *clamp __asm__("$4") = (s16 *)(actor + 0x3CC);
        u32 group = actor[0x398];
        u32 kind = actor[0x392];
        register s32 lower __asm__("$6");
        u32 index;

        lower = -8;
        *(u16 *)(actor + 0x3CC) = quotient;
        index = kind * 12;

        { u32 offset = group * 264;
          index += offset; }
        { s32 packed = D_8010C32F[index] & 15;
          __asm__("" : "=r"(packed) : "0"(packed));
          func_8005C454(clamp, 20, lower - (packed >> 1)); }
    }
    *(u16 *)(scratch + 0xF0) += *(s16 *)(actor + 0x3CA) * (s32)work;
    *(u16 *)(scratch + 0xF2) += *(s16 *)(actor + 0x3CC) * (s32)work;
    *(u16 *)(scratch + 0xF4) += *(s16 *)(actor + 0x3CE) * (s32)work;
    mode = 0;
    if (iteration == 6) {
        register u32 other __asm__("$2") = *(u32 *)(*(u8 **)(scratch + 0x2F4) + 0x3A0);
        u32 own;

        own = *(u32 *)(actor + 0x3A0);

        mode = own < (other >> 8);
    }

    if (!(func_8003CEE4(actor, finalStep, 1, mode, 0x14400) & 255)) goto next;
    func_8005BA30(actor, 32, 0);
    actor[0x3D1] = 0;
    result = func_8005B7CC(byteHeading, actor[0x3AA], 12);
    rotation = 448 - (result & 255);
    actor[0x3AA] = result;
    *(u16 *)(actor + 0x26) = (rotation % 256) * 16;
    actor[0x3AB] = destination;
    actor[0x3B2] = initial;
    return 1;
next:
    iteration++;
    if (iteration < 7) goto loop;
    return 0;
}
