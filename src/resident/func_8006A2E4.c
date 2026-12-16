#include "common.h"

extern u8 D_800FF748[], D_8010C1D8[];
extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);
extern void func_800A1484(u8 *, u8 *, u8 *, u32);

#define B(o) record[o]
#define U(o) scratch[(o)/2]
#define S(o) (*(s16 *)((u8 *)scratch + (o)))
#define SB(o) (((u8 *)((u32)scratch + (u32)(o)))[0])
#define TARGET(side) (*(s32 *)((u32)scratch + 0x314U + (u32)(side)*4U))
#define CURRENT (*(u8 **)((u8 *)scratch + 0x2F4))
#define BALL(o) (*(s16 *)(CURRENT + (o)))
#define SPECIAL ((u32)(B(0x391) - 11) < 2)

/* Flat guest views require valid mapped/aligned records and scratch accesses at
 * the actual raw byte indices; no two-side bound is assumed. Persistent F8/FC
 * and the current-record pointer are initialized by the native caller protocol.
 * Coordinate magnitudes/products fit s32; target subtraction keeps the low word.
 */
void func_8006A2E4(u8 *record)
{
    s16 direction = -1;
    u16 *scratch = (u16 *)0x1F800000;
    u8 *fields = D_8010C1D8;
    u8 *bank;
    s32 weight;
    s32 status;
    u8 *other;
    s32 currentZ;
    s32 position;
    u32 side;

    side = B(0x399);
    bank = D_800FF748;
    if (side == 0) direction = 1;
    if (SB(9)) {
        switch (SB(0x2FF + B(0x398))) {
        case 0:
            if (SPECIAL) U(0xF8) = func_8005A7E4(S(0xF8), TARGET(B(0x399)), 35);
            else U(0xF8) = func_8005A7E4(S(0xF8), TARGET(B(0x399)), 20);
            U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 2);
            break;
        case 1:
            if (SPECIAL) U(0xF8) = func_8005A7E4(S(0xF8), TARGET(B(0x399)), 25);
            else U(0xF8) = func_8005A7E4(S(0xF8), TARGET(B(0x399)), 10);
            U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 1);
            break;
        case 2:
            if (SPECIAL) U(0xF8) = func_8005A7E4(S(0xF8), TARGET(B(0x399)), 15);
            break;
        }
        switch (SB(0x30B)) {
        case 0:
            U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 1);
            if (!SPECIAL) break;
            status = SB(0x2FD + B(0x398));
            switch (status) {
            case 10: case 14: case 15: break;
            default: weight = 1; goto blendX;
            }
            break;
        case 1:
            if (SPECIAL) {
                status = SB(0x2FD + B(0x398));
                switch (status) {
                case 10: case 14: case 15:
                    U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 1);
                    break;
                default:
                    U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 2);
                    break;
                }
                weight = 3;
                goto blendX;
            }
            weight = 1;
            goto blendZ;
        case 2:
            if (SPECIAL) {
                status = SB(0x2FD + B(0x398));
                switch (status) {
                case 10: case 14: case 15:
                    U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 2);
                    break;
                default:
                    {
                        s32 numerator =
                            func_8005A7E4((s16)U(0xFC), BALL(6), 25);
                        U(0xFC) = (numerator * 5) / 6;
                    }
                    break;
                }
                weight = 4;
                goto blendX;
            }
            weight = 2;
blendZ:
            U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), weight);
            break;
        case 3:
            if (SPECIAL) {
                status = SB(0x2FD + B(0x398));
                switch (status) {
                case 10: case 14: case 15:
                    U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 2);
                    break;
                default: {
                    s32 magnitude;
                    currentZ = BALL(6);
                    magnitude = __builtin_abs(currentZ);
                    if (magnitude < 0x12F4) U(0xFC) = func_8005A76C((s16)U(0xFC), currentZ, 3);
                    else U(0xFC) = func_8005A7E4((s16)U(0xFC), currentZ, 25);
                    U(0xFC) = (S(0xFC) * 2) / 3;
                    break;
                }
                }
                weight = 5;
blendX:
                U(0xF8) = func_8005A76C((s16)U(0xF8), TARGET(B(0x399)), weight);
            } else {
                s32 magnitude;
                currentZ = BALL(6);
                magnitude = __builtin_abs(currentZ);
                if (magnitude < 0x12F4)
                    U(0xFC) = func_8005A76C((s16)U(0xFC), currentZ, 3);
                else
                    U(0xFC) = func_8005A76C((s16)U(0xFC), currentZ, 2);
                func_800A1484(record, (u8 *)scratch + 0xF8, (u8 *)scratch + 0xFC,
                             (u32)((3 - SB(0x2FF + B(0x398))) * 512));
            }
            break;
        case 4: case 5:
            if (SB(0x328) >= 2)
                U(0xFC) = func_8005A76C((s16)U(0xFC), 0, 3);
            else
                U(0xFC) = func_8005A76C((s16)U(0xFC), 0, 2);
            if (SPECIAL) {
                U(0xF8) = func_8005A76C((s16)U(0xF8), TARGET(B(0x399)), 5);
                func_800A1484(record, (u8 *)scratch + 0xF8, (u8 *)scratch + 0xFC, 0xC00);
            } else {
                func_800A1484(record, (u8 *)scratch + 0xF8, (u8 *)scratch + 0xFC,
                             (u32)((3 - SB(0x2FF + B(0x398))) * 1024));
            }
            break;
        }
    }
    {
        register s32 value __asm__("$2");
        status = SB(0x2FD + B(0x398));
        if (status == 0 || status == 4) {
            side = B(0x399);
            {
                u32 byteOffset = side * 2U;
                other = bank + (u8)((*(u8 *)((u32)scratch + byteOffset + 0x31EU)) % 24U) * 1000;
            }
            if (other[0x391] >= 14) {
                value = *(s16 *)(other + 6);
                value -= *(s16 *)(record + 6);
                value = __builtin_abs(value);
                if (value < 0x600) {
                    s32 clampValue;
                    clampValue = TARGET(side);
                    U(0xF8) = clampValue;
                    __asm__("" : "=r"(clampValue) : "0"(clampValue));
                    position = (s16)clampValue;
                    clampValue = __builtin_abs(position);
                    if (clampValue >= 0x28F6) {
                        if (position < 0) S(0xF8) = -0x28F5;
                        else S(0xF8) = 0x28F5;
                    }
                }
            }
        }
        if (SPECIAL) {
            if ((B(0x399) == 0 && BALL(2) < -0xBC0) ||
                (B(0x399) == 1 && BALL(2) > 0xBC0)) {
                value = BALL(6);
                value = __builtin_abs(value);
                if (value < 0x12F4) {
                    side = B(0x399);
                    {
                        u32 byteOffset = side * 2U;
                        other = bank + (u8)((*(u8 *)((u32)scratch + byteOffset + 0x31EU)) % 24U) * 1000;
                    }
                    if (other[0x391] >= 14) {
                        value = *(s16 *)(other + 6);
                        value -= *(s16 *)(record + 6);
                        value = __builtin_abs(value);
                        if (value < 0x600) {
                            value = TARGET(side);
                            value -= (u32)(direction * 128);
                            U(0xF8) = value;
                            __asm__("" : "=r"(value) : "0"(value));
                            position = (s16)value;
                            value = __builtin_abs(position);
                            if (value >= 0x28F6) {
                                if (position < 0) S(0xF8) = -0x28F5;
                                else S(0xF8) = 0x28F5;
                            }
                        }
                    }
                }
            }
        }
        if (((u8 *)((u32)fields + B(0x398)))[0xD] == 4) {
            if ((B(0x399) == 0 && BALL(2) > 0) ||
                (B(0x399) == 1 && BALL(2) < 0))
                U(0xF8) = func_8005A76C((s16)U(0xF8), TARGET(B(0x399)), 5);
        }
        if (*(u16 *)(fields + 0x3A)) {
            U(0xF8) = func_8005A76C((s16)U(0xF8), TARGET(B(0x399)), 7);
            U(0xFC) = func_8005A76C((s16)U(0xFC), BALL(6), 3);
        }
    }
}
