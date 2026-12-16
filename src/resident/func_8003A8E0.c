#include "common.h"

/* Offsets describe existing resident records and scratchpad storage; their
 * full layouts and the historical helper prototypes remain unconfirmed. */

extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8003D274(u8 *, u32, u32);
extern u32 func_8003D99C(u8 *, u32, u32);
extern s32 func_8001E6B8(s32);
extern s32 func_8002B1E4(u8 *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_800AB620(s32);
extern void func_8002B5A4(u8 *, s32);
extern void func_8005707C(void *);
extern void func_8005BA30(u8 *, u32, u32);
extern s32 func_8004E5A8(u32);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern void func_800498AC(u8 *);

#define B(o) (actor[(o)])
#define U(o) (*(u16 *)(actor + (o)))
#define H(o) (*(s16 *)(actor + (o)))
#define P (*(u8 **)(scratch + 0x2F4))

void func_8003A8E0(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 selected;
    s32 power;
    u32 speed;
    s32 v;

    switch (B(0x397)) {
    case 0:
        func_8005BD1C(actor);
        {
            u32 raw = func_8005B7CC(B(0x3AB), B(0x3AA), 16);
            s32 phase = (u8)raw;
            s32 angle;
            u32 frame;
            B(0x3AA) = raw;
            angle = ((448 - phase) % 256) * 16;
            frame = B(0x390);
            U(0x26) = angle;
            if (frame != 0)
                B(0x397)++;
        }
        break;
    case 1:
        func_8005BD1C(actor);
        {
            u32 raw = func_8005B7CC(B(0x3AB), B(0x3AA), 16);
            s32 phase = (u8)raw;
            B(0x3AA) = raw;
            U(0x26) = ((448 - phase) % 256) * 16;
        }
        U(2) += U(0x3CA);
        U(4) += U(0x3CC);
        U(6) += U(0x3CE);
        if (B(0x390) < 8)
            break;
        if ((u8)func_8003D274(actor, 1, 1)) {
            selected = func_8003D99C(actor, B(0x3B2), 1);
            func_8001E6B8(8);
            if (func_8001E6B8(3)) {
                power = func_8001E6B8(4) + 0xA8;
                v = func_8001E6B8(12);
                {
                    u32 adjusted = (u32)func_8002B1E4(actor) + 2U;

                    speed = (u32)v + adjusted;
                }
            } else {
                power = func_8001E6B8(4) + 0xAC;
                speed = (u32)func_8001E6B8(4) - 15U;
            }
            func_8004B0F0(actor, (u8)selected, power, speed);
            v = func_8001E6B8(2);
            *(u16 *)(P + 0x3CA) = v;
            v = func_8001E6B8(3);
            *(u16 *)(P + 0x3C8) = 9 - v;
            func_800AB620(0x507);
            P[0x396] = 4;
            func_8002B5A4(actor, 10);
            func_8005707C(actor);
        }
        B(0x397)++;
        break;
    case 2:
        func_8005BD1C(actor);
        U(2) += U(0x3CA);
        U(6) += U(0x3CE);
        H(4) = (H(4) * 8) / 10;
        H(0x3CA) = (H(0x3CA) * 9) / 10;
        H(0x3CE) = (H(0x3CE) * 9) / 10;
        if (B(0x390) == 15) {
            H(0x3CA) = 0;
            H(0x3CE) = 0;
            H(4) = 0;
        }
        if (B(0x390) == 0) {
            u32 raw = B(0x3AA) + 128;
            s32 phase = (u8)raw;
            B(0x3AA) = raw;
            U(0x26) = ((448 - phase) % 256) * 16;
            func_8005BA30(actor, 33, 0);
            B(0x3AD) = 0;
            B(0x396) = 17;
            B(0x397) = 0;
        }
        break;
    }
    if (*(u32 *)(scratch + 0x2B0) != 4 || B(0x38D) != scratch[0x2AA]) {
        s32 level = func_8004E5A8(B(0x3AA));
        func_8009462C(actor, 12, B(0x3AA), 4, level);
    }
    func_800498AC(actor);
}
