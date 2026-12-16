#include "common.h"

/* Native actor/associated-object coordinate update, 800A5980..800A69D8.
 * The fourth incoming word is retained before its native low-byte projections.
 * Coordinate stores narrow to signed16 with the pinned MIPS implementation;
 * distance products/sums wrap as unsigned32 before their signed comparison.
 * All absolute values use signed words, including abs(-32768) == 32768.
 *
 * The matching branch uses two initialized real register bindings and empty
 * compiler-only epochs. The entry epoch consumes the initialized selected word
 * and sign to preserve native setup order. The memory epoch preserves the fresh
 * associated-object reload while allowing the /3 product to remain scheduled.
 * No instruction body, ambient register input, or extra storage is introduced.
 * WE3_PORTABLE_REFERENCE disables these compiler allocation aids. Native ports
 * must also provide the documented guest-memory views and helper contracts.
 */
#if defined(WE3_PORTABLE_REFERENCE)
#define WE3_BIND(name)
#define WE3_ENTRY_EPOCH(selected, sign) ((void)(selected), (void)(sign))
#define WE3_MEMORY_EPOCH() ((void)0)
#else
#define WE3_BIND(name) __asm__(name)
#define WE3_ENTRY_EPOCH(selected, sign) __asm__("" : : "r"(selected), "r"(sign))
#define WE3_MEMORY_EPOCH() __asm__("" : : : "memory")
#endif

#define M(t, p, o) (*(t *)((u8 *)(p) + (o)))
#define BALL M(u8 *, scratch, 0x2F4)
extern u8 D_800E7000;
extern s32 abs(s32);
extern void func_8005A85C(u8 *, s16 *, s16 *);
extern s16 func_8005A76C(s32, s32, s16);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);

void func_800A5980(u8 *actor, s16 *outX, s16 *outZ, u32 selectedInput)
{
    s16 x, z;
    register u8 *scratch WE3_BIND("s2") = (u8 *)0x1F800000;
    s16 sign = -1;
    u32 selected = selectedInput;
    u16 oldX;
    s32 dx, dz;
    u8 *ball;
    u8 angle;
    register s32 ballZ WE3_BIND("t0");

    WE3_ENTRY_EPOCH(selected, sign);
    if (actor[0x399] == 0) sign = 1;
    oldX = M(u16, BALL, 2);
    func_8005A85C(actor, &x, &z);
    if ((((u8)selected == 0) && (actor[0x399] == 0)) ||
        (((u8)selected == 1) && (actor[0x399] == (u8)selected))) {
        if (actor[0x3E3] == 0) {
            switch (actor[0x391]) {
            case 9: case 10: case 13:
                if (D_800E7000 < 2) {
            case 1: case 2: case 3: case 4:
            case 5: case 6: case 7: case 8:
                    if (((actor[0x399] == 0) && (M(s16, BALL, 2) > 0)) ||
                        ((actor[0x399] == 1) && (M(s16, BALL, 2) < 0))) {
                        s32 magnitude0;
                        magnitude0 = abs((s16)oldX);
                        if (magnitude0 >= 0x1D37) {
                            x += sign * 0x1900;
                            z = z / 2;
                        } else if (magnitude0 >= 0xE9C) {
                            x += sign * 0x1700;
                            z = z * 14 / 20;
                        } else {
                            x += sign * 0x1800;
                            z = z * 18 / 20;
                        }
                        if (actor[0x391] < 6) z = z * 16 / 20;
                    } else {
                        s32 magnitude1;
                        magnitude1 = abs(M(s16, BALL, 2));
                        if (magnitude1 < 0x110A) x += sign * 0x1800;
                        else if (magnitude1 < 0x1990) x += sign * 0x1A00;
                        else x += sign * 0x1B00;
                    }
                    goto blend_z;
                } else goto small_x;
            case 14: case 15: case 16:
                if (D_800E7000 == 0) {
            case 11: case 12:
                    if (D_800E7000 >= 2) {
small_x:
                        x = sign * 0x800;
                        goto sameSideDone;
                    }
                    if (((actor[0x399] == 0) && (M(s16, BALL, 2) > 0)) ||
                        ((actor[0x399] == 1) && (M(s16, BALL, 2) < 0))) {
                        s32 magnitude2;
                        x += sign * 0x1800;
                        magnitude2 = abs((s16)oldX);
                        if (magnitude2 >= 0x1D37) z = z * 12 / 20;
                        else if (magnitude2 >= 0xE9C) z = z * 15 / 20;
                        else z = z * 18 / 20;
                    } else {
                        s32 magnitude3;
                        s32 blendedZ = func_8005A76C(z, M(s16, BALL, 6), 1);
                        s32 currentBallX = M(s16, BALL, 2);
                        z = blendedZ;
                        magnitude3 = abs(currentBallX);
                        if (magnitude3 < 0x110A) x += sign * 0x1400;
                        else if (magnitude3 < 0x1990) x += sign * 0x1000;
                        else x += sign * 0xF00;
                    }
blend_z:
                    if (abs(M(s16, BALL, 6)) >= 0x1081)
                        z = func_8005A76C(z, M(s16, BALL, 6), 1);
                    goto sameSideDone;
                }
                goto zero_x;
            case 19: case 20:
                if (((actor[0x399] == 0) && (M(s16, BALL, 2) > 0)) ||
                    ((actor[0x399] == 1) && (M(s16, BALL, 2) < 0))) {
                    s32 magnitude4;
                    magnitude4 = abs((s16)oldX);
                    if (magnitude4 >= 0x1D37) {
                        x += sign * 0x1600;
                        if ((u32)(actor[0x391] - 19) < 2) {
                            s32 actorSign = 1;
                            if (M(s16, actor, 6) < 0) actorSign = -1;
                            if (actorSign == (M(s16, BALL, 6) < 0 ? -1 : 1))
                                x += sign * 0x800;
                        }
                    } else if (magnitude4 >= 0xE9C) x += sign * 0x1500;
                    else x += sign * 0x1200;
                } else {
                    s32 magnitude5;
                    magnitude5 = abs(M(s16, BALL, 2));
                    if (magnitude5 < 0x110A) x += sign * 0xD00;
                    else if (magnitude5 < 0x1990) x += sign * 0xB00;
                    else x += sign * 0x900;
                }
                break;
            case 17: case 18: case 21: case 22: case 23: case 24:
                if (((actor[0x399] == 0) && (M(s16, BALL, 2) > 0)) ||
                    ((actor[0x399] == 1) && (M(s16, BALL, 2) < 0))) {
                    s32 magnitude6;
                    magnitude6 = abs((s16)oldX);
                    if (magnitude6 >= 0x1D37) {
                        x += sign * 0xC00;
                        if ((u32)(actor[0x391] - 19) < 2) {
                            s32 actorSign = 1;
                            if (M(s16, actor, 6) < 0) actorSign = -1;
                            if (actorSign == (M(s16, BALL, 6) < 0 ? -1 : 1))
                                x += sign * 0x800;
                        }
                    } else if (magnitude6 >= 0xE9C) x += sign * 0xF00;
                    else x += sign * 0xC00;
                } else {
                    s32 magnitude7;
                    magnitude7 = abs(M(s16, BALL, 2));
                    if (magnitude7 < 0x110A) x += sign * 0xB00;
                    else if (magnitude7 < 0x1990) x += sign * 0xA00;
                    else x += sign * 0x900;
                }
                {
                    s32 dx, dz;
                    s32 associatedX;
                    u8 *ball = BALL;
                    associatedX = M(s16, ball, 2);
                    dx = M(s16, actor, 2) - associatedX;
                    dz = M(s16, actor, 6) - M(s16, ball, 6);
                    if ((s32)((u32)dx * dx + (u32)dz * dz) <= 0x53DC21) {
                        s32 newX = (x + associatedX * 2) / 3;
                        s32 oldZ;
                        s32 deltaZ;
                        WE3_MEMORY_EPOCH();
                        oldZ = z;
                        deltaZ = oldZ - M(s16, BALL, 6);
                        x = newX;
                        if (deltaZ < 0) z = oldZ - 0x200;
                        else z = oldZ + 0x200;
                    }
                }
                if (x * sign > 0) goto zero_x;
                break;
            }
            goto sameSideDone;
zero_x:
            x = 0;
        } else {
            x = sign * 0x27E2;
            z = z / 3;
        }
    }
sameSideDone:
    if ((((u8)selected == 0) && (actor[0x399] == 1)) ||
        (((u8)selected == 1) && (actor[0x399] == 0))) {
        switch (actor[0x391]) {
        case 1: case 2: case 3: case 4: case 5:
            x -= sign * 0x800;
            break;
        case 6: case 7: case 8:
            x -= sign * 0xA00;
            break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            if (((actor[0x399] == 0) && (M(s16, BALL, 2) < 0)) ||
                ((actor[0x399] == 1) && (M(s16, BALL, 2) > 0))) {
                s32 magnitude8;
                magnitude8 = abs((s16)oldX);
                if (magnitude8 >= 0x1D37) {
                    x -= sign * 0x1200;
                    z = z / 2;
                } else if (magnitude8 >= 0xE9C) {
                    x -= sign * 0x1000;
                    z = z * 11 / 20;
                } else {
                    x -= sign * 0xE00;
                    z = z * 13 / 20;
                }
            } else {
                s32 magnitude9;
                magnitude9 = abs(M(s16, BALL, 2));
                if (magnitude9 < 0x110A) {
                    x -= sign * 0xD00;
                    z = z * 15 / 20;
                } else if (magnitude9 < 0x1990) x -= sign * 0xC00;
                else x -= sign * 0xB00;
            }
            break;
        case 21: case 22: case 23: case 24: case 25:
            if (((actor[0x399] == 0) && (M(s16, BALL, 2) < -0xBC0)) ||
                ((actor[0x399] == 1) && (M(s16, BALL, 2) >= 0xBC1))) {
                if (abs(x) < M(s16, scratch, 0x30C + (actor[0x399] ^ 1) * 2))
                    x -= sign * 0x500;
            }
        case 17: case 18: case 19: case 20:
            if (((actor[0x399] == 0) && (M(s16, BALL, 2) < 0)) ||
                ((actor[0x399] == 1) && (M(s16, BALL, 2) > 0))) {
                s32 magnitude10;
                magnitude10 = abs((s16)oldX);
                if (magnitude10 >= 0x1D37) {
                    x -= sign * 0x1000;
                    z = z * 8 / 20;
                } else if (magnitude10 >= 0xE9C) {
                    x -= sign * 0xE00;
                    z = z * 9 / 20;
                } else {
                    x -= sign * 0xC00;
                    z = z * 11 / 20;
                }
            } else {
                s32 magnitude11;
                magnitude11 = abs(M(s16, BALL, 2));
                if (magnitude11 < 0x110A) {
                    x -= sign * 0xB00;
                    z = z * 13 / 20;
                } else if (magnitude11 < 0x1990) {
                    x -= sign * 0xB00;
                    z = z * 15 / 20;
                } else x -= sign * 0xB00;
            }
            break;
        }
        if (abs(x) >= 0x23E3) {
            s16 edge = 0x23E2;
            if (x < 0) edge = -0x23E2;
            x = edge;
            if (abs(edge - M(s16, BALL, 2)) < 0x928)
                x = M(s16, BALL, 2) - sign * 0x928;
            else {
                s16 result = 0x28F5;
                if (edge < 0) result = -0x28F5;
                x = result;
            }
        }
    }
    if (abs(x) >= 0x2A21) {
        s16 result = -0x2A20;
        if (x > 0) result = 0x2A20;
        x = result;
    }
    if (abs(z) >= 0x20D1) {
        s16 result = -0x20D0;
        if (z > 0) result = 0x20D0;
        z = result;
    }
    {
        s32 currentZ = z;
        s32 currentBallZ = M(s16, BALL, 6);
        dz = currentZ - currentBallZ;
        if (abs(dz) < 0x500) {
            s16 result = currentBallZ + 0x500;
            if (dz < 0) result = currentBallZ - 0x500;
            z = result;
        }
    }
    ball = BALL;
    {
        s32 associatedX = M(s16, ball, 2);
        s32 distanceZ;
        dx = associatedX - x;
        ballZ = M(s16, ball, 6);
        distanceZ = ballZ - z;
        if ((s32)((u32)dx * dx + (u32)distanceZ * distanceZ) <= 0x53DC21) {
            angle = func_8005B36C(associatedX, ballZ, M(s16, actor, 2), M(s16, actor, 6));
            x = M(s16, BALL, 2) + func_8001E694(angle, 0x948);
            z = M(s16, BALL, 6) + func_8001E5A4(angle, 0x948);
        }
    }
    *outX = x;
    *outZ = z;
}
