#include "common.h"

extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);

s32 func_80038C4C(u8 *record, s32 direction)
{
    u8 *scratch;
    register s32 five __asm__("$19");
    register u8 *current __asm__("$2") = *(u8 **)0x1F8002F4;
    register u32 base __asm__("$4");
    register u32 rawDirection __asm__("$5") = direction;
    register u32 target __asm__("$5");
    s32 distance;
    s16 quotient;
    register u32 angle __asm__("$20");
    register u32 rawAngle __asm__("$2");
    u32 rootDistance;
    register u32 normalized __asm__("$23");
    register u32 heading __asm__("$22") = direction;
    s32 dx, dz;
    register s32 rotation __asm__("$3");
    register s32 rotationValue __asm__("$2");
    register s32 rounded __asm__("$4");
    register s32 quotient256 __asm__("$2");
    register u32 flag __asm__("$2");
    register u32 x0 __asm__("$4");
    register u32 z0 __asm__("$5");
    register u32 x1 __asm__("$6");
    register u32 z1 __asm__("$7");
    register u32 lhs __asm__("$3");
    register u32 rhs __asm__("$4");
    register u32 dxSquared __asm__("$5");
    register u32 zSquared __asm__("$3");
    register u32 len __asm__("$17");
    u32 result;
    register u32 answer __asm__("$2");
    register u8 *tailCurrent __asm__("$3");
    register s32 tailDelta __asm__("$3");
    /* Preserve the legacy save order before the scratchpad base is loaded. */
    __asm__ ("" : "=r"(record) : "0"(record) : "$21");

    base = current[0x3A4];
    __asm__ volatile ("" : "=r"(base) : "0"(base));
    target = rawDirection + 0x80;
    distance = (u8)(base - target);
    scratch = (u8 *)0x1F800000;
    if ((u32)distance > 0x80) {
        quotient = (s32)(s16)(u8)(target - base) / 3;
    } else {
        quotient = (s32)(s16)(u8)distance / 3;
    }
    __asm__ volatile ("" : : "r"(base), "r"(target));
    __asm__ volatile ("" : : "r"(quotient));
    current = *(u8 *volatile *)(scratch + 0x2F4);
    heading = func_8005B7CC((u8)heading, (u8)(current[0x3A4] + 0x80), (u8)quotient);
    {
        register s16 preserved __asm__("$20") = quotient;
        __asm__ volatile ("" : : "r"(preserved));
    }
    normalized = (u8)heading;
    func_8005C2AC(record, 0x1C, 0, normalized, record[0x3AC]);
    x0 = *(u16 *)(scratch + 0xF0);
    z0 = *(u16 *)(scratch + 0xF4);
    x1 = *(u16 *)(scratch + 0x3E);
    z1 = *(u16 *)(scratch + 0x6E);
    __asm__ volatile ("" : "=r"(x0), "=r"(z0), "=r"(x1), "=r"(z1) : "0"(x0), "1"(z0), "2"(x1), "3"(z1));
    rawAngle = func_8005B36C((s16)x0, (s16)z0, (s16)x1, (s16)z1);
    lhs = *(u16 *)(scratch + 0xF0);
    rhs = *(u16 *)(scratch + 0x3E);
    __asm__ volatile ("" : "=r"(lhs), "=r"(rhs) : "0"(lhs), "1"(rhs));
    dx = (s16)lhs - (s16)rhs;
    dxSquared = (u32)dx * (u32)dx;
    lhs = *(u16 *)(scratch + 0xF4);
    rhs = *(u16 *)(scratch + 0x6E);
    __asm__ ("" : "=r"(lhs), "=r"(rhs) : "0"(lhs), "1"(rhs));
    lhs = (s32)(s16)lhs;
    rhs <<= 16;
    __asm__ ("" : "=r"(rhs) : "0"(rhs));
    __asm__ volatile ("" : "=r"(dxSquared) : "0"(dxSquared), "r"(rhs));
    dz = (s32)lhs - ((s32)rhs >> 16);
    zSquared = (u32)dz * (u32)dz;
    angle = rawAngle;
    __asm__ volatile ("" : "=r"(angle) : "0"(angle));
    __asm__ volatile ("" : "=r"(zSquared) : "0"(zSquared));
    rootDistance = func_800B1128(dxSquared + zSquared);
    five = 5;
    __asm__ volatile ("" : "=r"(five) : "0"(five));
    len = rootDistance / (u32)five;
    if (len >= 35) {
        len = 34;
    }
    *(u16 *)(record + 0x3CA) = func_8001E694((u8)angle, len);
    *(u16 *)(record + 0x3CE) = func_8001E5A4((u8)angle, len);
    *(u16 *)(scratch + 0xF0) += *(s16 *)(record + 0x3CA) * five;
    {
        s32 product = *(s16 *)(record + 0x3CE) * five;
        register u32 old __asm__("$2") = *(u16 *)(scratch + 0xF4);
        register u32 limit2 __asm__("$3") = 0x14400;
        *(u16 *)(scratch + 0xF4) = old + product;
        if ((u8)func_8003CEE4(record, 4, 1, 0, limit2) == 0) {
            goto fail;
        }
    }
    func_8005BA30(record, 0x1C, 0);
    result = func_8005B7CC(normalized, record[0x3AA], 16);
    rotation = 0x1C0 - (u8)result;
    rounded = rotation;
    __asm__ volatile ("" : "=r"(rotation), "=r"(rounded) : "0"(rotation), "1"(rounded));
    record[0x3AA] = result;
    if (rotation < 0) {
        rounded = rotation + 255;
    }
    quotient256 = rounded >> 8;
    __asm__ volatile ("" : "=r"(quotient256) : "0"(quotient256));
    rotationValue = (rotation - quotient256 * 256) * 16;
    __asm__ volatile ("" : "=r"(rotationValue) : "0"(rotationValue));
    *(u16 *)(record + 0x26) = rotationValue;
    flag = 3;
    __asm__ volatile ("" : "=r"(flag) : "0"(flag));
    record[0x3D1] = flag;
    answer = 1;
    __asm__ volatile ("" : "=r"(answer) : "0"(answer));
    record[0x3AB] = heading;
    record[0x3A4] = angle;
    tailCurrent = *(u8 *volatile *)(scratch + 0x2F4);
    x0 = *(u16 *)(record + 2);
    x1 = *(u16 *)(record + 0x3CA);
    z0 = *(u16 *)(record + 6);
    z1 = *(u16 *)(record + 0x3CE);
    __asm__ volatile ("" : "=r"(tailCurrent), "=r"(x0), "=r"(x1), "=r"(z0), "=r"(z1) : "0"(tailCurrent), "1"(x0), "2"(x1), "3"(z0), "4"(z1));
    x0 += x1;
    tailDelta = tailCurrent[0x3A4];
    z0 += z1;
    *(u16 *)(record + 2) = x0;
    *(u16 *)(record + 6) = z0;
    tailDelta = heading - tailDelta;
    __asm__ volatile ("" : "=r"(tailDelta) : "0"(tailDelta));
    tailDelta -= 128;
    __asm__ volatile ("" : "=r"(tailDelta) : "0"(tailDelta));
    record[0x3AC] = (u8)tailDelta > 0x80;
    return answer;
fail:
    return 0;
}
