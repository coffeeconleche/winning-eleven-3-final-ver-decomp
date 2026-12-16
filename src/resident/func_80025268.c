#include "common.h"

/* Call-site views: only the arguments consumed along this routine's paths. */

extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_80045504(u8 *, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_80049828(u8 *, u32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern s32 func_8001E6B8(s32);
extern void func_8005B908(u8 *);
extern u8 D_8010C32A[];

#define U(n) (*(u16 *)(actor + (n)))
#define H(n) (*(s16 *)(actor + (n)))
#define W(n) (*(u32 *)(actor + (n)))
#define SH(n) (*(u16 *)(scratch + (n)))
#define SP(n) (*(u8 **)(scratch + (n)))

void func_80025268(u8 *actor)
{
    u8 *scratch;
    register u32 temporary __asm__("$16") = 1;
    /* Initialized source view of the actual remaining halfword. */
    struct { u32 value; } remaining = { U(0x3AE) };
    s32 state = actor[0x397];
    register s32 resume __asm__("$3");
    u32 selector;
    u8 *changeActor;

    /* This pointer's lifetime begins after the entry captures. */
    scratch = (u8 *)0x1F800000;
    actor[0x3A7] = temporary;
    U(0x3AE) = remaining.value - 2;
    switch (state) {
    case 0:
        {
            u8 angle;
            u32 maximum;
            register u32 next __asm__("$2");
            u32 side;
            s32 nibble;
            func_8005BD1C(actor);
            angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], actor[0x3C8]);
            side = actor[0x399];
            actor[0x3AA] = angle;
            actor[0x3A4] = angle;
            SH(0x31C) = (side ^ 1) + 2;
            if (actor[0x39B] != 0) {
                next = W(0x3A0);
                next += 4;
                next += actor[0x3B3];
                /* Preserve the native pair of byte observations, not an MMIO claim. */
                maximum = *(const volatile u8 *)(actor + 0x3B3) - 3;
            } else {
                register u32 step __asm__("$3") = (u8)(*(const volatile u8 *)(actor + 0x3B3) / 6U);
                maximum = actor[0x3B3];
                next = W(0x3A0) + step;
            }
            W(0x3A0) = next;
            if (maximum < W(0x3A0)) W(0x3A0) = maximum;
            if ((u8)func_80045504(actor, 2) != 0) break;
            actor[0x3B0] -= 1;
            if (actor[0x3B0] != 0 && actor[0x3AA] != actor[0x3AB]) break;
            scratch[0x332] += 1;
            func_8005BA30(actor, 0x34, actor[0x390]);
            actor[0x396] = 1;
            actor[0x397] = 0;
            {
                u8 *entry = D_8010C32A;
                entry += actor[0x392] * 12 + actor[0x398] * 264;
                nibble = *(u16 *)entry & 15;
            }
            if (nibble < 7) {
                u16 base = ((W(0x3A0) + actor[0x3B3] * 3U) >> 2) - nibble + 16;
                s32 random;
                u32 strength = func_80049828(actor, base);
                s32 divisor = 3;
                /* Initialized, consumed identities below emit no instructions. */
                __asm__("" : "=r"(divisor) : "0"(divisor));
                temporary = (u8)strength;
                random = func_8001E6B8(divisor);
                func_8004B0F0(actor, actor[0x3AB], temporary, (u32)random);
                scratch[0x2A9] = actor[0x38D];
                {
                    u8 *entry = D_8010C32A;
                    s32 nextNibble;
                    entry += actor[0x392] * 12 + actor[0x398] * 264;
                    nextNibble = *(u16 *)entry & 15;
                    actor[0x3D0] = 10 - nextNibble;
                }
                SP(0x2F4)[0x3B0] = 4;
                actor[0x397] = 2;
            }
            SH(0x31C) = 128;
        }
        break;
    case 0x10:
        func_8005BD1C(actor);
        if (actor[0x390] == 3 && actor[0x38D] == scratch[0x2A8]) {
            u8 strength;
            u32 turn = actor[0x3AC];
            u32 heading;
            __asm__("" : "=r"(turn) : "0"(turn));
            heading = actor[0x3AB];
            temporary = heading + 2;
            if (turn == 0) temporary = heading - 2;
            strength = func_80049828(actor, 0x34);
            func_8004B0F0(actor, (u8)temporary, (u32)strength + H(0x3CA), 0);
            __asm__("" : "=r"(scratch) : "0"(scratch));
            scratch[0x2A9] = actor[0x38D];
            SH(0x31C) = (actor[0x399] ^ 1) - U(0x3CA);
            actor[0x3D1] = 0;
        }
        if (actor[0x390] >= 3) {
            u8 angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], 10);
            s32 step = (actor[0x3B3] - 8) / 6;
            u32 maximum, next;
            actor[0x3AA] = angle;
            actor[0x3A4] = angle;
            next = W(0x3A0) + step;
            maximum = actor[0x3B3] - 8;
            W(0x3A0) = next;
            if (maximum < W(0x3A0)) W(0x3A0) = maximum;
        } else {
            W(0x3A0) += 2;
            if (W(0x3A0) > 34) W(0x3A0) = 34;
        }
        if ((u8)func_80045504(actor, 3) != 0) break;
        changeActor = actor;
        if (actor[0x390] != H(0x3CC)) break;
        selector = 0x34;
        goto change_eight;
    case 0x30:
        func_8005BD1C(actor);
        if (actor[0x390] == 3 && actor[0x38D] == scratch[0x2A8]) {
            u8 strength;
            u32 turn = actor[0x3AC];
            u32 heading;
            __asm__("" : "=r"(turn) : "0"(turn));
            heading = actor[0x3AB];
            temporary = heading - 4;
            if (turn == 0) temporary = heading + 4;
            strength = func_80049828(actor, 0x2E);
            func_8004B0F0(actor, (u8)temporary, strength, 0);
            __asm__("" : "=r"(scratch) : "0"(scratch));
            scratch[0x2A9] = actor[0x38D];
            {
                u8 side = actor[0x399] ^ 1;
                __asm__("" : "=r"(side) : "0"(side));
                SH(0x31C) = side;
            }
            actor[0x3D1] = 0;
        }
        if (actor[0x390] >= 3) {
            u8 angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], 12);
            s32 step = (actor[0x3B3] - 12) / 6;
            u32 maximum, next;
            actor[0x3AA] = angle;
            actor[0x3A4] = angle;
            next = W(0x3A0) + step;
            maximum = actor[0x3B3] - 12;
            W(0x3A0) = next;
            if (maximum < W(0x3A0)) W(0x3A0) = maximum;
        } else {
            W(0x3A0) += 2;
            if (W(0x3A0) > 34) W(0x3A0) = 34;
        }
        if ((u8)func_80045504(actor, 3) != 0) break;
        changeActor = actor;
        if (actor[0x390] != H(0x3CC)) break;
        selector = 0x26;
change_eight:
        func_8005BA30(changeActor, selector, 8);
        SH(0x31C) = 128;
        resume = H(0x3C6);
        if (resume != 255) goto restore_state;
        actor[0x396] = 1;
        actor[0x3D0] = 0;
        actor[0x397] = 2;
        break;
    case 0x50:
        func_8005BD1C(actor);
        if (actor[0x390] >= 3) actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 14);
        if (W(0x3A0) < 27) W(0x3A0) = 10;
        else W(0x3A0) -= 16;
        if (actor[0x390] == 4) {
            u32 selected = scratch[0x2A8];
            if (actor[0x38D] == selected) {
                u8 strength = func_80049828(actor, 0x26);
                func_8004B0F0(actor, actor[0x3AB], strength, 0);
                scratch[0x2A9] = actor[0x38D];
                SH(0x31C) = (actor[0x399] ^ 1) - 4;
                actor[0x3D1] = 0;
            }
            actor[0x3A4] = actor[0x3AB];
            actor[0x397] += 1;
        } else actor[0x3A4] = actor[0x3AA];
        func_80045504(actor, 3);
        break;
    case 0x51:
        func_8005BD1C(actor);
        actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 12);
        if ((u8)func_80045504(actor, 3) != 0) break;
        if (actor[0x390] != 0) break;
        func_8005BA30(actor, 0x34, 9);
        SH(0x31C) = 128;
        resume = H(0x3C6);
        if (resume != 255) {
restore_state:
            {
                register u32 restored __asm__("$4") = (u32)resume;
                actor[0x396] = restored;
            }
            actor[0x397] = 0;
        } else {
            actor[0x3D0] = 0;
            actor[0x396] = temporary;
            actor[0x397] = 2;
        }
        break;
    case 0x60:
    case 0x70:
        {
            u8 angle;
            u32 cursor;
            func_8005BD1C(actor);
            angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], actor[0x3C8]);
            cursor = actor[0x390];
            actor[0x3AA] = angle;
            actor[0x3A4] = angle;
            if (cursor == 9) {
                u8 target = actor[0x3AB];
                actor[0x396] = 0;
                actor[0x397] = 0;
                actor[0x3AA] = target;
            }
        }
        func_80045504(actor, 2);
        break;
    }
    func_8005B908(actor);
}
