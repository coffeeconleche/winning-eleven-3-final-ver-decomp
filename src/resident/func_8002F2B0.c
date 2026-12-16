#include "common.h"

extern void func_8004BAA4(u16);
extern u32 func_800B1128(u32);

u32 func_8002F2B0(u8 *actor, u32 direction, u32 limit, u32 maximum,
                  volatile u32 divisor, volatile u32 start, volatile u32 radius, u32 allowance, volatile s32 vertical)
{
    register u32 initialSpeed __asm__("$2") = start;
    u32 radiusInput = radius;
    u32 div = divisor;
    s32 verticalInput = vertical;
    /* The native stack argument is read as a little-endian halfword. */
    u16 allow = *(volatile u16 *)&allowance;
    register u8 *actorInput __asm__("$4") = actor;
    u8 *original = ({
        __asm__("" : "=r"(actorInput) : "0"(actorInput), "r"(allow));
        actorInput;
    });
    /* Capture the real entry s6, whose value the native ABI saves and restores;
       this empty use retains the measured save order and emits no instructions. */
    u32 maxSpeed = ({
        register u32 captured __asm__("$22");
        __asm__("" : "=r"(captured) : "r"(original));
        __asm__("" : : "r"(captured));
        limit;
    });
    register u8 *scratch __asm__("$16") = (u8 *)0x1F800000;
    register u32 speed __asm__("$18") = initialSpeed << 8;
    u32 enter = speed < maxSpeed;
    register u32 square __asm__("$19") = (radiusInput * radiusInput);
    register u32 verticalSpeed __asm__("$20");
    register u32 verticalMul __asm__("$2");
    u8 angle;
    u8 *record;
    u8 *first;
    u8 *second;
    u16 secondValue;
    register u32 steps __asm__("$17");
    s32 dx;
    s32 dz;
    register s32 x __asm__("$6");
    s32 absX;
    u32 quotient;
    register u32 squaredX __asm__("$5");
    u8 *point;
    u32 distance;
    register u32 squareZ __asm__("$3");
    s32 posX, threshold;
    /* The native zero-iteration exit stores the actual incoming s1. */
    __asm__ volatile ("" : "=r"(steps));
    angle = direction;
    if (enter) {
        /* This initialized byte is reloaded for every outer iteration. */
        __asm__("" : : "m"(angle));
        verticalMul = (u32)verticalInput * 736U;
        verticalSpeed = 0U - verticalMul;
        do {
            {
                register u32 capturedDirection __asm__("$8");
                u16 thirdValue;
                first = *(u8 **)(scratch + 0x2F4);
                second = *(u8 * volatile *)(scratch + 0x2F4);
                *(u16 *)(scratch + 0xF8) = *(u16 *)(first + 2);
                secondValue = *(u16 *)(second + 4);
                record = *(u8 **)(scratch + 0x2F4);
                *(u16 *)(scratch + 0xFA) = secondValue;
                thirdValue = *(u16 *)(record + 6);
                capturedDirection = angle;
                scratch[0xB2] = 0;
                *(u32 *)(scratch + 0xB4) = speed;
                *(u32 *)(scratch + 0xB8) = verticalSpeed;
                scratch[0xB1] = capturedDirection;
                __asm__("" : "=r"(thirdValue) : "0"(thirdValue), "m"(scratch[0xB1]));
                *(u16 *)(scratch + 0xFC) = thirdValue;
                scratch[0xB0] = verticalSpeed ? 1 : 2;
            }
            {
                register u32 raw __asm__("$3");
                raw = *(u16 *)(scratch + 0xF8);
                point = *(u8 **)(scratch + 0x2F4);
                __asm__("" : "=r"(raw) : "0"(raw));
                x = (s16)raw;
                dx = *(s16 *)(point + 2) - x;
                squaredX = (u32)dx * (u32)dx;
                raw = *(u16 *)(scratch + 0xFC);
                __asm__("" : "=r"(raw) : "0"(raw));
                dx = *(s16 *)(point + 6) - (s16)raw;
                steps = 0;
                squareZ = (u32)dx * (u32)dx;
                distance = squaredX + squareZ;
            }
            while (distance < square) {
                if (*(u32 *)(scratch + 0xB4) <= 0x200) break;
                absX = x < 0 ? -x : x;
                if (absX >= 0x3301) break;
                func_8004BAA4(0);
                {
                    register u32 raw __asm__("$3");
                    raw = *(u16 *)(scratch + 0xF8);
                    point = *(u8 **)(scratch + 0x2F4);
                    __asm__("" : "=r"(raw) : "0"(raw));
                    x = (s16)raw;
                    dx = *(s16 *)(point + 2) - x;
                    squaredX = (u32)dx * (u32)dx;
                    {
                        u32 rawZ;
                        s32 actorZ;
                        rawZ = *(u16 *)(scratch + 0xFC);
                        actorZ = *(s16 *)(point + 6);
                        actorZ = actorZ - (s16)rawZ;
                        squareZ = (u32)actorZ * (u32)actorZ;
                    }
                    distance = squaredX + squareZ;
                }
                steps++;
            }
            {
                register u32 current __asm__("$2") = *(u32 *)(scratch + 0xB4);
                register u32 max __asm__("$8");
                max = maximum;
                __asm__("" : "=r"(max) : "0"(max));
                if (current >= max) break;
            }
            posX = *(s16 *)(scratch + 0xF8);
            if ((posX < 0 ? -posX : posX) >= 0x3300) break;
            {
                u32 zraw;
                register s32 zactor __asm__("$2");
                register u32 xSquare __asm__("$4");
                register u32 finalSquare __asm__("$3");
                dx = *(s16 *)(original + 2) - posX;
                xSquare = (u32)dx * (u32)dx;
                zraw = *(u16 *)(scratch + 0xFC);
                zactor = *(s16 *)(original + 6);
                dz = zactor - (s16)zraw;
                finalSquare = (u32)dz * (u32)dz;
                distance = func_800B1128(xSquare + finalSquare);
            }
            quotient = distance / div;
            threshold = (s32)((u32)(s32)(s16)allow + quotient);
            if (threshold >= 16 && threshold >= (s32)steps) break;
            speed += 0x400;
        } while (speed < maxSpeed);
    }
    {
        u16 outX = *(u16 *)(scratch + 0xF8);
        u16 outZ = *(u16 *)(scratch + 0xFC);
        u8 *outActor = *(u8 **)(scratch + 0x2F4);
        *(u16 *)(scratch + 0xFE) = outX;
        *(u16 *)(scratch + 0x100) = outZ;
        *(u16 *)(outActor + 0x3CC) = steps;
    }
    return speed >> 8;
}

