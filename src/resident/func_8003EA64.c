#include "common.h"

extern s32 func_8001E6B8(s32);
extern s32 func_8003EF94(u8 *, u8 *);
extern void func_8003F0D0(u8 *, u8 *);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(s32, s32, s32);
extern void func_8005C2AC(u8 *, s32, s32, s32, s32);
extern u8 D_800FF748[];

/* Native partial record and scratch views, with call-driven reloads retained. */
#define B(n) record[n]
#define H(n) (*(s16 *)(record + (n)))
#define U(n) (*(u16 *)(record + (n)))
#define OB(n) other[n]
#define OH(n) (*(s16 *)(other + (n)))
#define OU(n) (*(u16 *)(other + (n)))
#define OW(n) (*(u32 *)(other + (n)))
#define S(n) (*(u16 *)(scratch + (n)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
/* A full-s16 difference may square above INT_MAX; retain its native low word. */
#define SQ(v) ((u32)((long long)(v) * (v)))

void func_8003EA64(u8 *record, s32 mode)
{
    u8 *base = D_800FF748;
    s32 scaled = (s16)((s16)U(0x3C2) % 24) * 1000;
    u8 *other;
    u8 *scratch = (u8 *)0x1F800000;
    s32 selected;
    s32 difference;
    u16 adjusted;
    s32 dx, dz;
    s32 nearDX, nearDZ, shotDX, shotDZ, ballDX, ballDZ, finalDX, finalDZ;
    u32 distance;
    u32 nearSquare, goalSquare, shotSquare, ballSquare, finalSquare;
    u32 heading;
    u16 goalX, goalZ;
    u32 proximity;
    u16 state;
    {
        s16 active = H(0x3C4);
        other = scaled + base;
        if (!active || *(u8 *)0x1F80029A != 1 || *(u8 *)0x1F8002FC) return;
    }
    selected = mode & 255;
    switch (selected) {
    case 1:
        if (H(0x3C8)) {
            difference = OB(0x3BA) - B(0x3BA);
            switch (difference) {
            case -9: case -8: case -7: case -6: case -5:
            case -4: case -3: case -2: case -1:
                if (B(0x390) == 3) OW(0x3A0) = (OW(0x3A0) * 8) / 10;
                goto minimum;
            case 0:
                if (B(0x390) == 3) OW(0x3A0) = (OW(0x3A0) * 9) / 10;
                if (func_8001E6B8(32)) goto minimum;
                goto cancel;
            case 1:
                if (!func_8001E6B8(24)) goto cancel;
                adjusted = U(0x3C6) - 1;
                goto adjusted_store;
            default:
                if (func_8001E6B8(12)) goto decrement2;
cancel:
                B(0x396) = 16;
                B(0x397) = 0;
                return;
decrement2:
                adjusted = U(0x3C6) - 2;
adjusted_store:
                *(u16 *)(record + 0x3C6) = adjusted;
            }
minimum:
            if (H(0x3C6) < 39) *(u16 *)(record + 0x3C6) = 38;
            goto near_goal;
        }
        func_8005C2AC(record, B(0x38E), B(0x390), B(0x3AA), B(0x3AC));
        nearDX = OH(2) - *(s16 *)0x1F8000F0;
        nearSquare = SQ(nearDX);
        nearDZ = OH(6) - *(s16 *)0x1F8000F4;
        distance = nearSquare + SQ(nearDZ);
        if ((s32)distance < 0x2400 && func_8003EF94(record, other)) return;
near_goal:
        dx = H(2) - (s16)S(0x36);
        goalSquare = SQ(dx);
        dz = H(6) - (s16)S(0x66);
        proximity = goalSquare + SQ(dz);
        if (proximity < 0x7900U) {
            func_8003F0D0(record, other);
            *(s16 *)(record + 0x3C4) = 0;
        }
        break;
    case 2:
        if (B(0x390) >= 8U && B(0x38D) != *(u8 *)0x1F8002AA) {
            B(0x3AB) = func_8005B36C(H(2), H(6), *(s16 *)(CURRENT + 2), *(s16 *)(CURRENT + 6));
            *(s16 *)(record + 0x3CA) = 4;
        }
        heading = func_8005B7CC(B(0x3AB), B(0x3AA), B(0x3CA));
        B(0x3AA) = heading;
        if (!scratch[0x2A9] || (s16)S(0x4E) < -95) return;
        func_8005C2AC(record, B(0x38E), B(0x390), heading & 255, B(0x3AC));
        if (!H(0x3C8)) {
            shotDX = OH(2) - (s16)S(0xF0);
            shotSquare = SQ(shotDX);
            shotDZ = OH(6) - (s16)S(0xF4);
            distance = shotSquare + SQ(shotDZ);
            if ((s32)distance < 0x1000 && func_8003EF94(record, other)) return;
        }
        state = OU(0x38E);
        if (state == 21 || state == 23 || state == 88) proximity = 0x400;
        else {
            proximity = 0x900;
            if (state == 85 && OB(0x390) >= 8U) proximity = 0x5100;
        }
        goalX = S(0x36);
        ballDX = (s16)S(0xF0) - (s16)goalX;
        ballSquare = SQ(ballDX);
        goalZ = S(0x66);
        ballDZ = (s16)S(0xF4) - (s16)goalZ;
        distance = ballSquare + SQ(ballDZ);
        if (distance >= proximity) {
            finalDX = H(2) - (s16)goalX;
            finalSquare = SQ(finalDX);
            finalDZ = H(6) - (s16)goalZ;
            distance = finalSquare + SQ(finalDZ);
            if ((s32)distance >= 0x3100) return;
        }
        *(s16 *)(record + 0x3C4) = 0;
        if (OB(0x3B8)) {
            if ((OW(0x394) & 0xFFFF0000U) == 0x04000000U && OB(0x3D0)) {
                OB(0x3B8) = 0;
                return;
            }
        }
        func_8003F0D0(record, other);
        break;
    }
}
