#include "types.h"

extern u8 D_800FF748[];
extern u8 D_8010C32F[];
extern u8 D_8010C330[];
extern s32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_80090EE0(u8 *, u32, u32, u32, u32);
extern s32 func_80090968(u8 *, u32, u32, u32);
extern s32 func_80091518(u8 *, u32, s32, s32);

#define H(o) (*(s16 *)(actor + (o)))
#define B(o) (*(u8 *)(actor + (o)))
#define S(o) (*(s16 *)(0x1F800000 + (o)))
#define U(o) (*(u16 *)(scratch + (o)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define ATTR (((*(u32 *)(D_8010C330 + B(0x392)*12 + B(0x398)*264) >> 11) & 127) + 100)

s32 func_80090370(u8 *argument)
{
    u8 *actor = argument;
    u8 *scratch = (u8 *)0x1F800000;
    u16 ballX;
    u16 ballZ;
    s16 wordX;
    u16 rawZ;
    register u8 *bank __asm__("$14");
    s32 wordZ;
    s16 nextX, nextZ;
    s16 x, z;
    s32 dx, dz, ex, ez, fx, fz;
    s32 distance, nextDistance, otherDistance;
    s32 angle;
    u16 reference;
    u8 direction;
    s32 speed;
    s32 absolute;
    u8 *other;
    u8 selected;
    u32 delta;

    wordX = S(0x48);
    rawZ = *(u16 *)0x1F800078;
    bank = D_800FF748;
    ballX = wordX;
    ballZ = rawZ;
    if ((u32)(__builtin_abs(wordX) - 9250) >= 3870 ||
        __builtin_abs((s16)rawZ) >= 4853)
        return 0;
    wordZ = (s16)rawZ;
    __asm__("" : "=r"(bank) : "0"(bank));
    if (S(0x60) < -(s32)(ATTR * 864) / 180)
        return 0;
    x = H(2);
    { s32 difference = x - wordX; dx = (u32)((long long)difference*difference); }
    z = H(6);
    { s32 difference = z - wordZ; dz = (u32)((long long)difference*difference); }
    nextX = S(0x4A);
    { s32 difference = x - (s16)nextX; ex = (u32)((long long)difference*difference); }
    nextZ = S(0x7A);
    { s32 difference = z - (s16)nextZ; ez = (u32)((long long)difference*difference); }
    {
        u32 entry = *(u8 *)(0x1F80031E + (B(0x399) ^ 1)*2);
        selected = (u8)(entry % 24U);
    }
    {
        u32 offset = selected*1000;
        other = (u8 *)(offset+(u32)bank);
    }
    { s32 difference = *(s16 *)(other+2) - wordX; fx = (u32)((long long)difference*difference); }
    { s32 difference = *(s16 *)(other+6) - wordZ; fz = (u32)((long long)difference*difference); }
    distance = (s32)((u32)dx + dz);
    otherDistance = (s32)((u32)fx + fz);
    nextDistance = (s32)((u32)ex + ez);
    {
    s32 staminaBucket = (u8)(B(0x3B9)/10);
    if (S(0x31C) < 19 - staminaBucket) {
      if (__builtin_abs((s32)(s16)nextX) < 13024) {
        if ((u32)((CURRENT[0x3A4] - func_8005B36C(x,z,(s16)nextX,(s16)nextZ)) & 255) >= 129U) {
            if (((func_8005B36C(H(2),H(6),(s16)nextX,(s16)nextZ) - CURRENT[0x3A4]) & 255) >= 37)
                goto speedCheck;
            else
                goto nextCheck;
        } else {
            if (((CURRENT[0x3A4] - func_8005B36C(H(2),H(6),(s16)nextX,(s16)nextZ)) & 255) < 37)
                goto nextCheck;
        }
speedCheck:
        {
          s32 scaled = ATTR * 1280;
          s32 product = (scaled / 180) * scaled;
          if (nextDistance < product / 180)
              return 0;
        }
      }
    }
    }
nextCheck:
    if (nextDistance < distance && (s32)((u32)distance + 0x40000) < otherDistance && distance > 0x9000) {
        angle = func_8005B36C(H(2),H(6),nextX,nextZ);
        {
        register s32 cutoff __asm__("$2") = -(s32)(ATTR * 736)/180;
        register u16 rawHeight __asm__("$4") = U(0x62);
        cutoff += 6;
        cutoff -= D_8010C32F[B(0x392)*12+B(0x398)*264] & 15;
        if (cutoff < (s16)rawHeight) {
            absolute = __builtin_abs((s32)nextX);
            if (absolute < 13024) {
                speed = __builtin_abs(H(2)+128);
                if (absolute >= speed) goto fallback;
                {
                s32 facing = CURRENT[0x3A4];
                delta = (angle-facing) & 255;
                if (delta >= 129U) {
                    s32 reverse = (facing-angle)&255;
                    if (reverse >= 56)
                        return 0;
                    __asm__ ("" : "=r"(actor) : "0"(actor));
                    goto fallback;
                } else if ((s32)delta < 56) {
                    goto fallback;
                } else {
                    return 0;
                }
                }
            }
        }
        }
    }
fallback:
    reference = func_8005B36C(H(2),H(6),(s16)U(0x36),(s16)U(0x66));
    direction = func_8005B36C(H(2),H(6),(s16)ballX,(s16)ballZ) & 255;
    reference &= 255;
    if (func_80090EE0(actor,distance,otherDistance,direction,reference) & 255)
        return 1;
    if (func_80090968(actor,distance,direction,reference) & 255)
        return 1;
    {
        u32 result = func_80091518(actor,distance,direction,reference) & 255;
        if (result != 0) result = 1;
        return result;
    }
}
