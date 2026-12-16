#include "common.h"

/* Partial measured guest access views, not recovered original structures. */
extern u8 D_8010C32F[];
/* Measured one-byte low-four-bit view, not a recovered historical type. */
struct NibbleByte { unsigned char low:4; };
typedef char NibbleByte_size_must_be_one[(sizeof(struct NibbleByte) == 1) ? 1 : -1];

extern void func_8006EC5C(u8 *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_80094474(s32 *, s32, s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_80094EEC(u8 *, u32);
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_80095090(u8 *);
/* Actual caller compatibility argument; known callee does not consume a0. */
extern void func_80057A94(u8 *);
extern void func_800954E8(u8 *);
extern s32 abs(s32);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);

#define B(o) record[o]
#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))
#define I(o) (*(s32 *)(record + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))
#define SH(o) (*(s16 *)(0x1F800000U + (o)))

void func_80093644(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 dx, dz, angle;
    /* cap's signed displacement is always -8..-1. Its s16 view prevents
     * reassociation; converting the final cap to u32 preserves negative caps. */
    u32 speed, cap, heading;
    /* Actual initialized angle result; the name preserves measured allocation. */
    register u32 turned __asm__("$2");
    u32 distance, divisor;
    u8 *ball;

    switch (B(0x397)) {
    case 0:
        if (SH(0x31C) < 0x11 - (s32)((B(0x3B9) / 10U) & 0xFF)) {
            func_8006EC5C(record);
            return;
        }
        func_8005C2AC(record, 0x77, 9, B(0x3AB), B(0x3AC));
        dx = S(0x3C2) - SH(0xF0);
        dz = S(0x3C6) - SH(0xF4);
        /* Both full signed-halfword deltas and the wrapped word sum matter. */
        distance = (u32)((long long)dx * dx) + (u32)((long long)dz * dz);
        speed = func_800B1128(distance) / 10U;
        cap = B(0x3B4) + (s16)(((s32)((struct NibbleByte *)(D_8010C32F +
            B(0x392) * 12))[B(0x398) * 264].low >> 1) - 8);
        if (cap < speed) speed = cap;
        heading = (B(0x3AB) - 0x80) & 0xFF;
        I(8) = func_8001E694(heading, speed);
        I(12) = (S(0x3C4) - SH(0xF2)) / 5;
        func_80094474(&I(12), 255, -16 -
            ((s32)((struct NibbleByte *)(D_8010C32F + B(0x392) * 12))
                [B(0x398) * 264].low >> 1));
        I(16) = func_8001E5A4(heading, speed);
        func_8005BA30(record, 0x77, 0);
        H(4) = 0;
        H(2) += W(8);
        H(6) += W(16);
        B(0x397)++;
        break;
    case 1:
        func_8005BD1C(record);
        switch (B(0x390)) {
        case 1: case 2: case 3: case 4:
            H(2) += W(8);
            H(6) += W(16);
            turned = func_8005B7CC(B(0x3AB), B(0x3AA), 12);
            angle = 0x1C0 - (u8)turned;
            B(0x3AA) = turned;
            H(0x26) = (angle % 256) * 16;
            break;
        case 5: case 6: case 7: case 8: case 10:
            turned = func_8005B7CC(B(0x3AB), B(0x3AA), 12);
            angle = 0x1C0 - (u8)turned;
            B(0x3AA) = turned;
            H(0x26) = (angle % 256) * 16;
            H(2) += W(8);
            H(4) += W(12);
            H(6) += W(16);
            break;
        case 9:
            H(2) += W(8);
            H(4) += W(12);
            H(6) += W(16);
            if (func_80094EEC(record, 0x50) && B(0x38D) != scratch[0x2AC]) {
                u8 *target_ball;
                divisor = (u32)func_8001E6B8(0x80) + 0x200U;
                target_ball = BALL;
                speed = *(u32 *)(target_ball + 0x3A0) / divisor;
                if (speed < 0x39U) speed = 0x38;
                func_8004B0F0(record, target_ball[0x3A4], speed, (speed >> 4) + 0x10);
                func_80095090(record);
                func_80057A94(record);
            }
            I(12) = I(12) / 2;
            break;
        case 11: case 12: case 13: case 14: case 15: case 16:
        case 17: case 18: case 19: case 20: case 21:
            H(2) += W(8);
            H(4) -= W(12);
            H(6) += W(16);
            break;
        case 22:
            /* Native low-word multiplication precedes signed division. */
            I(8) = (s32)(W(8) * 7U) / 10;
            I(16) = (s32)(W(16) * 7U) / 10;
        default:
            H(4) = 0;
            H(2) += W(8);
            I(8) = (s32)(W(8) * 92U) / 100;
            H(6) += W(16);
            I(16) = (s32)(W(16) * 92U) / 100;
            if (B(0x390) == 0) {
                u8 phase = B(0x3AA);
                if (B(0x3AC) == 0) phase -= 0x40;
                else phase += 0x40;
                B(0x3AA) = phase;
                angle = 0x1C0 - phase;
                H(0x26) = (angle % 256) * 16;
                func_8005BA30(record, 0x63, 0x12);
                B(0x396) = 0x8E;
                B(0x397) = 1;
            }
            break;
        }
        break;
    }
    func_800954E8(record);
    ball = BALL;
    func_8009462C(record, 10, ball[0x3A4], 0,
        abs(*(s32 *)(ball + 12) / 736) * 7 / 10);
}

