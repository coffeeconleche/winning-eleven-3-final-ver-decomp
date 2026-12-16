#include "common.h"

extern u8 D_800FF748[];
extern u8 D_8010C32E[];
extern s32 func_8001E6B8(s32);
extern s32 func_8005C7A0(s16);
extern u32 func_8005B61C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern void func_800AB620(s32);
extern u32 func_8002EB3C(u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_80089D00(u8 *, u32, s32, s32);
extern void func_80035320(u8 *, s32, s32);
extern void func_8004B278(void);
extern void func_80056D10(u8 *);

#define B(o) record[o]
#define S(o) (*(s16 *)(record + (o)))
#define H(o) (*(u16 *)(record + (o)))
#define UH(o) (*(u16 *)(scratch + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))

void func_80034ACC(u8 *record)
{
    u8 *bank = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *row;
    s32 sign = -1;
    u32 targetX, targetZ, heading, speed, lift, denominator;
    s32 offset, finalX, finalZ, correction;
    u32 jitter;
    u32 delta, angle;
    u8 *ball;

    if (B(0x399) == 0) sign = 1;
    if (S(0x3C2) != 0) {
        row = bank + (s16)(S(0x3C2) % 24) * 1000;
        if (scratch[0x29A] != 1) {
            targetX = *(u16 *)(row + 2);
        } else {
            s32 displacement;
            if (sign * S(2) > sign * *(s16 *)(row + 2)) {
                displacement = S(2) - *(s16 *)(row + 2);
                if (displacement < 0) displacement = -displacement;
                displacement >>= 1;
                /* Preserve the real half-distance and its saved target copy. */
                __asm__("" : "=r"(targetX) : "0"(displacement));
                if ((s16)displacement >= 0x600) targetX = 0x600;
                else if ((s16)displacement < 0x181) targetX = 0x180;
                displacement = (s16)targetX;
            } else {
                displacement = (u32)func_8001E6B8(256) + 256U;
            }
            targetX = *(u16 *)(row + 2) + (u32)sign * (u32)displacement;
        }
        targetZ = *(u16 *)(row + 6);
    } else {
        targetX = H(0x3C8);
        targetZ = H(0x3CA);
    }
    {
        s32 product = sign * (s16)targetX;
        if (product >= 0x3221) targetX = sign * 0x3220;
        else if (product < 0x27E2) targetX = sign * 0x27E2;
    }
    heading = func_8005B61C((s16)UH(0x36), (s16)UH(0x66),
                          (s16)targetX, (s16)targetZ);
    /* This roster field is a halfword, not a byte-sized nibble view. */
    heading += (u32)func_8005C7A0((s16)(10 -
        (*(u16 *)(D_8010C32E + B(0x392) * 12 + B(0x398) * 264) & 15)));
    if (B(0x39A)) {
        switch (func_8001E6B8(8)) {
        case 0: case 1: case 2: case 3:
            H(0x3C4) = 0;
            break;
        case 4: case 5: case 6:
            H(0x3C4) = 1;
            break;
        case 7:
        default:
            H(0x3C4) = 2;
            break;
        }
    }
    switch (S(0x3C4)) {
    case 0: {
        s32 dx, dz, random;
        dx = *(s16 *)(BALL + 2) - (s16)targetX;
        dz = *(s16 *)(BALL + 6) - (s16)targetZ;
        /* Native products and their sum wrap before the unsigned division. */
        speed = (func_800B1128((u32)dx * (u32)dx + (u32)dz * (u32)dz) * 12U) / 10U;
        if (speed < 0xC00) speed = 0xC00;
        if (speed > 0x3000) speed = 0x3000;
        /* Two signed remainders give [-32, 32]; the divisor is >= 50. */
        random = (s16)func_8005C7A0(16);
        random += 40;
        lift = speed / 72U + random;
        denominator = lift;
        speed = (speed / denominator) >> 1;
        if ((s32)speed < 24) speed = 24;
        func_800AB620(0x507);
        break;
    }
    case 1: {
        s32 dx, dz, random;
        dx = *(s16 *)(BALL + 2) - (s16)targetX;
        dz = *(s16 *)(BALL + 6) - (s16)targetZ;
        speed = (func_800B1128((u32)dx * (u32)dx + (u32)dz * (u32)dz) * 11U) / 10U;
        if (speed < 0xC00) speed = 0xC00;
        if (speed > 0x3000) speed = 0x3000;
        /* Here the remainder difference is [-48, 48], divisor >= 51. */
        random = (s16)func_8005C7A0(24);
        random += 48;
        lift = speed / 60U + random;
        denominator = lift;
        speed = (speed / denominator) >> 1;
        if ((s32)speed < 16) speed = 16;
        func_800AB620(0x507);
        break;
    }
    case 2:
    default: {
        s32 dx, dz;
        dx = *(s16 *)(BALL + 2) - (s16)targetX;
        dz = *(s16 *)(BALL + 6) - (s16)targetZ;
        speed = (func_800B1128((u32)dx * (u32)dx + (u32)dz * (u32)dz) * 17U) / 10U;
        if (speed < 0xC00) speed = 0xC00;
        jitter = func_8001E6B8(0x800);
        lift = (u8)func_8002EB3C(speed, jitter + 0x2800U);
        speed >>= 9;
        if ((s32)speed >= 11) speed = 10;
        func_800AB620(0x508);
        H(0x3C4) = 2;
        break;
    }
    }
    if (H(0x38E) == 20) {
        heading = func_8005B7CC(heading & 255, B(0x3AA), 66);
    }
    if (lift >= 192) lift = 192;
    func_8004B0F0(record, heading & 255, lift, speed);
    *(u16 *)(BALL + 0x3CA) = ((heading - B(0x3AA)) & 255) < 129;
    ball = BALL;
    offset = 12U - (u32)func_8001E6B8(2);
    angle = B(0x3AA);
    delta = (angle - heading) & 255;
    if (delta >= 129) {
        correction = (heading - angle) & 255;
        correction >>= 6;
    } else correction = (s32)delta >> 6;
    correction = offset - correction;
    *(u16 *)(ball + 0x3C8) = correction;
    finalX = (s16)targetX;
    finalZ = (s16)targetZ;
    func_80089D00(record, 0, finalX, finalZ);
    *(u32 *)(scratch + 0x2B0) = 3;
    *(u16 *)(scratch + 0x31C) = (u8)(B(0x399) ^ 1);
    func_80035320(record, finalX, finalZ);
    *(u16 *)(BALL + 2) = UH(0x36);
    *(u16 *)(BALL + 4) = UH(0x4E);
    *(u16 *)(BALL + 6) = UH(0x66);
    BALL[0x3B2] = 2;
    BALL[0x396] = 4;
    if (S(0x3C4) < 2) func_8004B278();
    B(0x3D1) = 3;
    func_80056D10(record);
}
