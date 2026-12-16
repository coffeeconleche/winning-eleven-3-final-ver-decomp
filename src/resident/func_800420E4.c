#include "common.h"

extern u8 D_800FF748[], D_800C6D64[], D_800C6D66[];
extern u32 func_8005BD1C(u8 *), func_8005B36C(s32, s32, s32, s32);
extern u32 func_80042B44(u8 *), func_800B1128(u32);
extern u32 func_800484B8(u32, u32, u32), func_8005B7CC(u32, u32, u32);
extern s32 func_80042A60(u8 *), func_8004419C(u8 *, u32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern s32 func_80043018(u8 *, u32, u32), func_80042BE0(u8 *, u8 *, s32);
extern void func_8005B908(u8 *), func_80049F90(u8 *);
extern void func_8005BA30(u8 *, u32, u32), func_800479B8(u8 *, u32);
extern void func_80048AD8(u8 *, u32, u32, u32);
extern void func_80048D94(u8 *, u32, u32, u32);
extern void func_80048FC4(u8 *, u32, u32, u32);

#define B(o) (actor[(o)])
#define H(o) (*(u16 *)(actor + (o)))
#define S(o) (*(s16 *)(actor + (o)))
#define W(o) (*(u32 *)(actor + (o)))
#define SB(o) (scratch[(o)])
#define SH(o) (*(u16 *)(scratch + (o)))
#define SS(o) (*(s16 *)(scratch + (o)))
#define SX(p,o) (*(s16 *)((p) + (o)))
#define SW(p,o) (*(u32 *)((p) + (o)))
#define REF (*(u8 **)(scratch + 0x2F4))
#define SQ(x) ((u32)(x) * (u32)(x))

/* The original forwards the entry value of $s7 when no other actor is selected. */
void func_800420E4(u8 *input)
{
    u8 *actor = input;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base;
    register u8 *other __asm__("$23");
    u8 *reference;
    u32 direction;
    u32 targetDirection;
    register u32 distance __asm__("$16");
    u32 localFlag;
    u32 currentState;
    u32 stay;
    u8 *endActor;
    u32 compared;
    register u32 one __asm__("$16");
    u32 mode;
    u32 otherDistance, turn, selected;
    register u32 actorDistance __asm__("$16");
    s32 x;
    s32 ox;
    s32 oz;
    s32 z, rx, rz, offset, trig;
    register u32 targetX __asm__("$19");
    register u32 targetZ __asm__("$20");

    one = 1;
    B(0x3A7) = one;
    B(0x3D1) = one;
    func_8005BD1C(actor);
    base = D_800FF748;
    __asm__("" : "=r"(base) : "0"(base));
    if (B(0x38D) == SB(0x2A9)) {
        u8 *first = actor;
        first[0x396] = 27;
        first[0x397] = one;
        endActor = first;
        goto finish;
    }
    /* func_8005BD1C preserves $s7; capture that actual entry-value. */
    __asm__("" : "=r"(other));
    mode = SB(0x29A);
    {
        u8 *second = actor;
        if (mode != 1 || SB(0x2FC) || B(0x38D) != SB(0x31E + B(0x399)*2)) {
            second[0x396] = 1;
            second[0x397] = 0;
            endActor = second;
            goto finish;
        }
    }
    H(0x3AE)--;
    H(0x3CC)++;
    direction = func_8005B36C(S(2), S(6), SS(0x36), SS(0x66));
    {
    u32 id = SB(0x2A9);
    if (id) {
        u32 quotient = id / 24;
        u32 remainder;
        register u32 rowOffset __asm__("$2");
        localFlag = 0;
        remainder = (u8)(id - quotient * 24);
        rowOffset = remainder * 1000;
        other = (u8 *)(rowOffset + (u32)base);
        if (B(0x397) == mode && SS(0x31C) < (u8)func_80042B44(actor)) {
            targetX = H(0x3C8);
            targetZ = H(0x3CA);
            targetDirection = B(0x3A4);
        } else {
            offset = func_80042A60(actor);
            {
            u32 work;
            u32 zwork;
            trig = func_8001E694(REF[0x3A8], offset);
            work = SH(0x36) + (u32)trig;
            targetX = work;
            trig = func_8001E5A4(REF[0x3A8], offset);
            {
                register s32 posX __asm__("$4") = S(2);
                register s32 posZ __asm__("$5") = S(6);
                u32 rawZ = SH(0x66);
                H(0x3C8) = targetX;
                zwork = rawZ + (u32)trig;
                targetZ = zwork;
                H(0x3CA) = targetZ;
                __asm__("" : "=r"(zwork) : "0"(zwork));
                targetDirection = func_8005B36C(posX, posZ, (s16)work, (s16)zwork);
            }
            }
        }
    } else {
        func_800484B8(S(2), S(6), B(0x3B4));
        targetX = SH(0xF8);
        targetZ = SH(0xFC);
        {
        s32 check = func_8004419C(actor, (u8)direction);
        __asm__ __volatile__("" : : : "$16");
        localFlag = 1;
        if (check) {
            B(0x3D0) = localFlag;
            H(0x3C8) = H(2);
            H(0x3CA) = H(6);
        } else {
            {
            u32 id = SB(0x31E + ((B(0x399) ^ 1) * 2));
            u32 quotient = id / 24;
            u32 remainder;
            register u32 row __asm__("$2");
            remainder = (u8)(id - quotient * 24);
            row = remainder * 1000;
            other = (u8 *)(row + (u32)base);
            }

            localFlag = 0;
            func_800484B8(SX(other,2), SX(other,6), other[0x3B4]);
            {
                register s32 ax __asm__("$2") = S(2);
                s32 tx = (s16)targetX;
                register u32 xx __asm__("$4");
                register u32 zz __asm__("$3");
                ax -= tx;
                xx = SQ(ax);
                {
                    s32 az = S(6);
                    register s32 tz __asm__("$3") = (s16)targetZ;
                    az -= tz;
                    zz = SQ(az);
                }
                actorDistance = xx + zz;
            }
            {
            s32 sideX = SS(0xF8);
            s32 sideTest;
            if (B(0x399)) sideTest = -sideX < -0x1FE1;
            else sideTest = sideX < -0x1FE1;
            if (sideTest) {
                z = SS(0xFC);
                if (z < 0) z = -z;
                if (z < 0x12F5) goto no_adjust;
            }
            }
            x = SS(0xF8);
            z = SS(0xFC);
            ox = SX(other,2);
            oz = SX(other,6);
            if (SQ(ox-x) + SQ(oz-z) + 0x4000U < actorDistance) {
                reference = REF;
                rx = SX(reference,2);
                rz = SX(reference,6);
                {
                    u32 ax2 = SQ(S(2)-rx);
                    u32 az2 = SQ(S(6)-rz);
                    s32 dx = ox-rx;
                    u32 sx = SQ(dx);
                    s32 dz = oz-rz;
                    u32 sz = SQ(dz);
                    compared = ax2 + az2;
                    otherDistance = sx + sz + 0x4000U;
                }
                if ((s32)otherDistance < (s32)compared && SW(reference,0x3A0) >= 0x2000U) {
                    if (SW(other,0x3A0) < 0x21U) {
                        targetX = B(0x399) ? ox + 0x200 : ox - 0x200;
                        targetZ = *(u16 *)(other + 6);
                    } else {
                        targetX = B(0x399) ? x + 0x200 : x - 0x200;
                        targetZ = (u16)SS(0xFC);
                    }
                    B(0x3D0) = 1;
                    goto store_target;
                }
            }
        no_adjust:
            B(0x3D0) = 0;
        store_target:
            H(0x3C8) = targetX;
            H(0x3CA) = targetZ;
        }
        }
        targetDirection = func_8005B36C(S(2), S(6), (s16)targetX, (s16)targetZ);
    }
    }
    {
        register s32 ax __asm__("$2") = S(2);
        s32 tx = (s16)targetX;
        register u32 xx __asm__("$4");
        register u32 zz __asm__("$3");
        ax -= tx;
        xx = SQ(ax);
        {
            s32 az = S(6);
            register s32 tz __asm__("$3") = (s16)targetZ;
            az -= tz;
            zz = SQ(az);
        }
        distance = func_800B1128(xx + zz) & 0xFFE0;
    }
    currentState = B(0x397);
    switch (currentState) {
    case 0:
        H(0x3CC) = 0;
        B(0x3B0) = 0;
        B(0x397)++;
    case 1:
        if ((u8)localFlag) {
            if (SS(0x31C) >= 2) {
                turn = (u8)(func_8005B36C(S(2), S(6), SS(0xF8), SS(0xFC)) - B(0x3AA));
                if (turn > 128) {
                    {
                    s32 rev;
                    s32 small;
                    rev = (u8)(B(0x3AA) - func_8005B36C(S(2), S(6), SS(0xF8), SS(0xFC)));
                    small = rev < 64;
                    if (!small) goto animation;
                    }
                } else {
                    turn = (u8)(func_8005B36C(S(2), S(6), SS(0xF8), SS(0xFC)) - B(0x3AA));
                    if ((s32)turn >= 64) {
                    animation:
                        if (H(0x38E) != 1) func_8005BA30(actor,1,0);
                    }
                }
            }
            func_80049F90(actor);
        } else {
            if (SB(0x2A9) || B(0x3D0)) selected = *(u16 *)(D_800C6D64 + SB(0x328)*4);
            else selected = 64;
            if (distance < selected) {
                func_8005BA30(actor,14,15);
                B(0x3AA) = func_8005B7CC((u8)direction, B(0x3AA),16);
                if (W(0x3A0) < 19) W(0x3A0) = 0;
                else W(0x3A0) -= 18;
                B(0x3B0) = 4;
                B(0x397) = 2;
            } else if (func_80043018(actor,(u8)direction,distance)) {
                B(0x397) = 3;
            } else {
                {
                u32 referenceAngle = REF[0x3A8];
                s32 forward = (u8)(referenceAngle - direction);
                s32 reverse;
                if ((u32)forward > 128) {
                    reverse = (u8)(direction - referenceAngle);
                    if (reverse >= 112) goto distance_test;
                    goto regular_move;
                } else {
                    if (forward < 112) goto regular_move;
                distance_test:;
                }
                if (distance < 512) {
                    func_80048FC4(actor,(u8)targetDirection,(u8)direction,(u16)distance);
                } else {
                regular_move:
                    func_80048AD8(actor,(u8)targetDirection,(u8)direction,(u16)distance);
                }
                }
            }
        }
        break;
    case 2:
        H(0x3CC) += 3;
        func_8005BA30(actor,14,15);
        B(0x3AA) = func_8005B7CC((u8)direction,B(0x3AA),16);
        B(0x3A4) = targetDirection;
        if (W(0x3A0) < 19) W(0x3A0) = 0;
        else W(0x3A0) -= 18;
        if (!(u8)localFlag) {
            if (B(0x3B0)) B(0x3B0)--;
            else {
                if (SB(0x2A9)) {
                    if (*(u16 *)(D_800C6D66 + SB(0x328)*4) >= distance) goto after_switch;
                    goto state_one;
                } else {
                stay = distance < 129;
                    goto common_test;
                }
            }
        }
        break;
    case 3:
        H(0x3AE) -= 2;
        if (SB(0x2A9)) {
            trig = func_8001E694(REF[0x3A8], 0x300);
            SH(0xF8) = SH(0x36) + trig;
            trig = func_8001E5A4(REF[0x3A8], 0x300);
            SH(0xFC) = SH(0x66) + trig;
        } else {
            SH(0xF8) = targetX;
            SH(0xFC) = targetZ;
        }
        func_800479B8(actor,1);
        {
        register s32 ax __asm__("$2") = S(2);
        s32 tx = SS(0xF8);
        register u32 xx __asm__("$6");
        register u32 zz __asm__("$3");
        ax -= tx;
        xx = SQ(ax);
        {
            s32 az = S(6);
            register s32 tz __asm__("$3") = SS(0xFC);
            az -= tz;
            zz = SQ(az);
        }
        if (!func_80043018(actor,(u8)direction,xx+zz)) {
            B(0x3B0) = 0;
            B(0x397) = 4;
        }
        }
        break;
    case 4:
        func_80048D94(actor,B(0x3A4),(u8)direction,255);
        {
            u32 count = B(0x3B0);
            count++;
            B(0x3B0) = count;
            __asm__("" : "=r"(count) : "0"(count) : "memory");
            stay = (u8)count < 4;
        }
        goto common_test;
        break;
    }
    goto after_switch;
common_test:
    if (stay) goto after_switch;
state_one:
    B(0x397) = 1;
after_switch:
    func_80042BE0(actor,other,(u8)direction);
    endActor = actor;
finish:
    func_8005B908(endActor);
}
