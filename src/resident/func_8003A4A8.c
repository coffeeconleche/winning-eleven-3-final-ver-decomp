#include "common.h"

/* Partial native access views; complete record/table layouts are unknown.
 * Word arithmetic wraps before native narrowing. Initialized scalar bindings
 * and empty identities retain measured allocation and ordering, not storage
 * or instructions. No historical declaration or MMIO claim is implied. */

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

s32 func_8003A4A8(u8 *objectInput)
{
    u8 *object = objectInput;
    u8 *scratch = (u8 *)0x1F800000;
    register s32 initial __asm__("$23");
    register s32 adjusted __asm__("$21");
    register u32 mode __asm__("$22");
    u32 heading;
    u32 divisor;
    u32 steps;
    s32 difference;
    u8 *predicted;
    u8 *distancePrediction;
    register u32 squareX __asm__("$6");
    u32 speed;
    s32 limit;
    register u32 angularDistance __asm__("$3");
    u32 current;
    register u32 byteHeading __asm__("$16");
    u32 result;
    s32 rotation;
    register s32 verticalQuotient __asm__("$2");
    register u32 tableIndex __asm__("$4");
    register s32 baseLimit __asm__("$5");
    if (func_80052A68(object, 8, 0x64000)) goto fail;
    initial = func_8003D4E8(object, 9);
    {
        register u32 modeValue __asm__("$2") = ((func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
            *(s16 *)(scratch + 0x46), *(s16 *)(scratch + 0x76)) -
            (object[0x399] << 7)) & 255) < 129;
        __asm__("" : : "r"(modeValue));
        mode = modeValue;
    }
    if (!(mode & 255)) {
        steps = 6;
        adjusted = initial - 64;
    } else {
        steps = 6;
        adjusted = initial + 64;
    }
    func_8005C2AC(object, 46, 0, (u8)adjusted, mode);
    {
        u32 firstOffset = steps * 2;
        predicted = scratch + firstOffset;
    }
    heading = func_8005B36C((s16)*(u16 *)(scratch + 0xF0),
        (s16)*(u16 *)(scratch + 0xF4), *(s16 *)(predicted + 0x3A),
        *(s16 *)(predicted + 0x6A));
    if (((heading - func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
        *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6))) & 255) >= 129) {
        difference = func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
            *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6)) - heading;
    } else {
        difference = heading - func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
            *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6));
    }
    if ((difference & 255) >= 96) goto fail;
    divisor = steps & 255;
    {
        u32 predictionOffset = divisor * 2;
        distancePrediction = scratch + predictionOffset;
    }
    {
        u32 rawX = *(u16 *)(scratch + 0xF0);
        register u32 deltaX __asm__("$2") = (u32)(s32)(s16)rawX + *(u32 *)(object + 8) - (u32)*(s16 *)(distancePrediction + 0x3A);
        squareX = deltaX * deltaX;
    }
    {
        u32 rawZ = *(u16 *)(scratch + 0xF4);
        register u32 objectZ __asm__("$3") = *(u32 *)(object + 0x10);
        s32 predictedZ = *(s16 *)(distancePrediction + 0x6A);
        u32 deltaZ;
        register u32 squareZ __asm__("$3");
        deltaZ = (u32)(s32)(s16)rawZ + objectZ - (u32)predictedZ;
        squareZ = deltaZ * deltaZ;
        {
            u32 root = func_800B1128(squareX + squareZ);
            register u32 kind __asm__("$3") = object[0x392];
            register u32 group __asm__("$5") = object[0x398];
            speed = root / divisor;
            __asm__("" : "=r"(kind), "=r"(group) : "0"(kind), "1"(group), "r"(speed));
            tableIndex = kind * 12;
            {
                register u32 groupOffset __asm__("$3") = group * 264;
                tableIndex += groupOffset;
            }
        }
    }
    {
        register s32 packed __asm__("$3") = D_8010C32F[tableIndex] & 15;
        baseLimit = packed + 40;
    }
    current = object[0x3A4];
    {
        register u32 angularRaw __asm__("$2") = current - adjusted;
        angularDistance = angularRaw & 255;
    }
    {
        s32 budget;
        if (angularDistance >= 129) {
            budget = 192;
            angularDistance = (adjusted - current) & 255;
        } else budget = 192;
        {
            register s32 product __asm__("$2") = baseLimit * (budget - (s32)angularDistance);
            limit = product >> 7;
            if (product < 0) limit = (product + 127) >> 7;
        }
    }
    byteHeading = heading & 255;
    if (limit < (s32)speed) speed = limit;
    *(u16 *)(object + 0x3CA) = func_8001E694(byteHeading, speed);
    *(u16 *)(object + 0x3CE) = func_8001E5A4(byteHeading, speed);
    divisor = steps & 255;
    {
        u32 rawFirst = *(u16 *)(scratch + 0x5E);
        u32 rawSecond = *(u16 *)(scratch + 0xF2);
        s32 vertical;
        vertical = (s16)rawFirst - (s16)rawSecond;
        verticalQuotient = vertical / (s32)divisor;
    }
    {
        u32 tableIndex2;
        u32 tableSelector;
        s16 *clampArgument;
        s32 lowerNibble;
        u32 upperBound;
        tableSelector = object[0x392];
        clampArgument = (s16 *)(object + 0x3CC);
        tableIndex2 = tableSelector * 12;
        tableSelector = object[0x398];
        *(u16 *)(object + 0x3CC) = verticalQuotient;
        {
            register u32 offset2 __asm__("$2") = tableSelector << 5;
            offset2 += tableSelector;
            offset2 <<= 3;
            tableIndex2 += offset2;
        }
        upperBound = 18;
        lowerNibble = D_8010C32F[tableIndex2] & 15;
        __asm__("" : "=r"(lowerNibble) : "0"(lowerNibble));
        lowerNibble >>= 1;
        {
            s32 lowerBase = -8;
            func_8005C454(clampArgument, upperBound,
                lowerBase - lowerNibble);
        }
    }
    *(u16 *)(scratch + 0xF0) += *(s16 *)(object + 0x3CA) * divisor;
    *(u16 *)(scratch + 0xF2) += *(s16 *)(object + 0x3CC) * divisor;
    {
        u32 finalPosition = *(u16 *)(scratch + 0xF4) +
            *(s16 *)(object + 0x3CE) * divisor;
        *(u16 *)(scratch + 0xF4) = finalPosition;
        if (!(func_8003CEE4(object, 8, 1, 1, 0x9000) & 255)) goto fail;
    }
    func_8005BA30(object, 46, 0);
    result = func_8005B7CC(adjusted & 255, object[0x3AA], 12);
    rotation = 448 - (result & 255);
    object[0x3AA] = result;
    *(u16 *)(object + 0x26) = (rotation % 256) * 16;
    object[0x3B2] = initial;
    object[0x3AB] = adjusted;
    object[0x3D1] = 0;
    object[0x3AC] = mode;
    return 1;
fail:
    return 0;
}
