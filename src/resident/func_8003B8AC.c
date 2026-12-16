#include "common.h"

extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8003D274(u8 *, u32, u32);
extern u32 func_8003D99C(u8 *, u32, u32);
extern s32 func_8001E6B8(s32);
extern s32 func_8002B1E4(u8 *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_800AB620(s32);
extern void func_8002B5A4(u8 *, s32);
extern void func_800571E0(u8 *);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern void func_800498AC(u8 *);

/* Halfword fields in the actor and the current actor in the scratchpad. */
#define H(o) (*(u16 *)(actor + (o)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))

void func_8003B8AC(u8 *arg) {
    register u8 *actor = arg;
    register u8 *scratch;
    u32 phase;
    register u32 direction;
    register s32 strength;
    register s32 random __asm__("$16");
    u32 adjustment;
    u32 distance;
    register u8 *current;
    s32 lateRandom;

    phase = actor[0x397];
    scratch = (u8 *)0x1F800000;
    switch (phase) {
    case 0:
        func_8005BD1C(actor);
        actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 12);
        H(0x26) = ((448 - actor[0x3AA]) % 256) * 16;
        H(2) += H(0x3CA);
        H(6) += H(0x3CE);
        /* State 6 and states outside 2..15 take the default continuation. */
        switch (actor[0x390]) {
        case 2: case 3: case 4: case 5:
            H(4) += H(0x3CC);
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            /* The target compiler shifts negative signed halfwords arithmetically. */
            H(4) -= (s16)H(0x3CC) >> 1;
            break;
        case 15:
            H(4) = 0;
            actor[0x397]++;
            break;
        default:
            break;
        }
        break;
    case 1:
        func_8005BD1C(actor);
        {
            u32 oldZ;
            register u32 oldX __asm__("$2");
            u32 velZ;
            register u32 velX __asm__("$4");
            H(0x3CA) = ((s16)H(0x3CA) * 9) / 10;
            oldZ = H(6);
            H(0x3CE) = ((s16)H(0x3CE) * 9) / 10;
            /* Keep the post-store halfword reloads in the original order. */
            __asm__ volatile("" : : : "memory");
            oldX = H(2);
            velZ = H(0x3CE);
            velX = H(0x3CA);
            H(6) = oldZ + velZ;
            H(2) = oldX + velX;
        }
        if (actor[0x390] == 27) {
            actor[0x396] = 17;
            actor[0x397] = 0;
        }
        break;
    }
    if ((u32)(actor[0x390] - 2) < 7 && (u8)func_8003D274(actor, 1, 1)) {
        direction = func_8003D99C(actor, actor[0x3B2], 0);
        {
            register s32 baseScore = 168 + func_8001E6B8(4);
            register u32 angle = actor[0x3AA];
            register u32 diff = (u32)angle - direction;
            register s32 delta;
            register s32 penalty;
            delta = (u8)diff;
            if ((u32)delta > 128) {
                register s32 inverse = (u8)(direction - angle);
                penalty = inverse >> 3;
            } else {
                penalty = delta >> 3;
            }
            strength = baseScore - penalty;
            /* Empty compiler constraints preserve the initialized C values. */
            __asm__ volatile("" : : "r"(strength));
        }
        {
            register u32 facing = CURRENT[0x3A4];
            register u32 difference = facing - direction;
            register s32 angular;
            angular = (u8)difference;
            if ((u32)angular > 128) {
                register s32 inverse = (u8)(direction - facing);
                if (inverse >= 33) goto far_case;
            } else {
                register s32 within = angular < 33;
                if (!within) goto far_case;
            }
        }
        strength -= 36;
        {
            register s32 roll = func_8001E6B8(4);
            register u8 *arg __asm__("$4") = actor;
            random = roll;
            adjustment = (u32)func_8002B1E4(arg) + 4U;
        }
        goto after_case;
far_case:
        if (actor[0x38D] == scratch[0x2A9]) strength -= 20;
        {
            register s32 roll = func_8001E6B8(12);
            register u8 *arg __asm__("$4") = actor;
            random = roll;
            adjustment = (u32)func_8002B1E4(arg) - 8U;
        }
after_case:
        {
            register u32 extra __asm__("$7") = (u32)random + (u32)adjustment;
            func_8004B0F0(actor, (u8)direction, strength, extra);
        }
        *(u16 *)(CURRENT + 0x3CA) = (u8)(direction - actor[0x3AA]) <= 128;
        /* Save this pointer across the callback; later CURRENT reads are fresh. */
        current = CURRENT;
        lateRandom = func_8001E6B8(2);
        {
            register s32 baseScore = 9 - lateRandom;
            register s32 penalty;
            distance = (u8)(actor[0x3AA] - direction);
            if (distance > 128) {
                register s32 inverse = (u8)(direction - actor[0x3AA]);
                penalty = inverse >> 6;
            } else {
                register s32 direct __asm__("$4") = distance;
                __asm__ volatile("" : "=r"(direct) : "0"(direct));
                penalty = direct >> 6;
            }
            {
                register s32 result __asm__("$2") = baseScore - penalty;
                *(u16 *)(current + 0x3C8) = result;
            }
        }
        CURRENT[0x396] = 4;
        func_800AB620(0x507);
        func_8002B5A4(actor, 1);
        func_800571E0(actor);
    }
    if (actor[0x390] >= 2 && actor[0x38D] != scratch[0x2AA]) {
        lateRandom = func_8001E6B8(4);
        func_8009462C(actor, 10, actor[0x3AA], 0, -4 - lateRandom);
    }
    func_800498AC(actor);
}
