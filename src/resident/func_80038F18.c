#include "common.h"

extern u32 func_800484F8(s32, s32, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_80048FC4(u8 *, u32, u32, u32);
extern void func_800479B8(u8 *, u32);

void func_80038F18(u8 *actor, s32 offsetX, s32 offsetZ, u32 mode)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 heading = offsetZ;
    s32 duration;
    u32 distance;
    s32 dx, dz;
    u32 movement;

    duration = (u8)func_800484F8(*(s16 *)(actor + 2), *(s16 *)(actor + 6),
                                  actor[0x3B4], (u8)mode);
    if (((u32)offsetX << 16) != 0) {
        *(u16 *)(scratch + 0xF8) += offsetX;
        *(u16 *)(scratch + 0xFC) += heading;
    }
    if (*(s16 *)(scratch + 0xF8) >= 0x3320)
        *(s16 *)(scratch + 0xF8) = 0x3320;
    else if (*(s16 *)(scratch + 0xF8) < -0x331F)
        *(s16 *)(scratch + 0xF8) = -0x3320;
    heading = func_8005B36C(*(s16 *)(actor + 2), *(s16 *)(actor + 6),
                             *(s16 *)(scratch + 0x36), *(s16 *)(scratch + 0x66));
    dx = *(s16 *)(actor + 2) - *(s16 *)(scratch + 0xF8);
    dz = *(s16 *)(actor + 6) - *(s16 *)(scratch + 0xFC);
    distance = func_800B1128((u32)dx * (u32)dx + (u32)dz * (u32)dz);
    if (distance < 64) {
        if (*(u16 *)(actor + 0x38E) != 1) func_8005BA30(actor, 1, 0);
        actor[0x3A4] = actor[0x3AA] = func_8005B7CC((u8)heading, actor[0x3AA], 16);
        if (*(u32 *)(actor + 0x3A0) < 19)
            *(u32 *)(actor + 0x3A0) = 0;
        else
            *(u32 *)(actor + 0x3A0) -= 18;
    } else {
        u32 direction = func_8005B36C(*(s16 *)(actor + 2), *(s16 *)(actor + 6),
                                       *(s16 *)(scratch + 0xF8), *(s16 *)(scratch + 0xFC));
        if (duration < 9) duration = 1;
        else duration -= 8;
        movement = distance / duration;
        if (*(u16 *)(actor + 0x38E) == 4) movement += 8;
        if (distance < 256 && movement < 41)
            func_80048FC4(actor, (u8)direction, (u8)heading, (u16)distance);
        else {
            u32 flag;
            u8 *arg;
            if (*(s16 *)(scratch + 0x31C) >= 24) {
                arg = actor;
                flag = 1;
            } else {
                arg = actor;
                flag = 0;
            }
            func_800479B8(arg, flag);
        }
    }
    if (actor[0x38D] == scratch[0x2A9]) {
        actor[0x396] = 0x1B;
        actor[0x397] = 1;
    } else if (scratch[0x29A] != 1 || scratch[0x2FC] != 0) {
        actor[0x396] = 0;
        actor[0x397] = 0;
    }
}

