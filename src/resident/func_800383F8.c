#include "common.h"

extern u8 D_800FF748[], D_8010C32C[], D_8010C330[];
/* This spelling names the same guest address as D_8010C330 for the reload. */
extern u8 thresholdAgain[] __asm__("D_8010C32C+4");
extern void func_8005B908(u8 *), func_800498AC(u8 *), func_800391B8(u8 *);
extern void func_8005715C(u8 *), func_800AB620(s32);
extern void func_8002B5A4(u8 *, u32), func_8005BA30(u8 *, u32, u32);
extern void func_80038F18(u8 *, u32, u32, u32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern u32 func_8005BD1C(u8 *), func_800381F4(u8 *);
extern u32 func_8005B7CC(u32, u32, u32), func_8005B36C(s32, s32, s32, s32);
extern s32 func_80038C4C(u8 *, u32), func_8003D274(u8 *, u32);
/* Offset-only view shared with the existing func_8003D99C declaration. */
typedef struct {
    u8 unknown0[0x392];
    u8 byte392;
    u8 unknown393[5];
    u8 byte398;
    u8 unknown399[2];
    u8 byte39B;
    u8 unknown39C[8];
    u8 byte3A4;
    u8 unknown3A5[7];
    u8 byte3AC;
} Resident3D99CView;
extern u32 func_8003D99C(Resident3D99CView *, u32, u32);
extern s32 func_8001E6B8(s32);
extern s32 func_8005C7A0(u32), func_8002B1E4(u8 *);

#define B(o) (actor[(o)])
#define S(o) (*(s16 *)(actor + (o)))
#define U(o) (*(u16 *)(actor + (o)))
#define W(o) (*(u32 *)(actor + (o)))
#define SH(o) (*(s16 *)(scratch + (o)))
#define OTHER_S(p,o) (*(s16 *)((p)+(o)))
#define ATTR(base) (*(u32 *)((base) + B(0x392)*12 + B(0x398)*264))
/* Offset views describe existing guest storage; pointer extents and aliasing
 * remain provisional. Signed narrowing and shifts use the PS1 GCC behavior. */
#define SQUARE(n) ((u32)(n)*(u32)(n))
/* These initialized, input-tied constraints preserve the indicated values;
 * the ordinary-C reference for each is SQUARE(n), or (a) - (b) for DX2.
 * The squared sums wrap in u32 before the target's signed comparison. */
#define SQ4(n) ({ register u32 r __asm__("$4") = SQUARE(n); __asm__("" : "=r"(r) : "0"(r)); r; })
#define SQ8(n) ({ register u32 r __asm__("$8") = SQUARE(n); __asm__("" : "=r"(r) : "0"(r)); r; })
#define SQ2(n) ({ register u32 r __asm__("$2") = SQUARE(n); __asm__("" : "=r"(r) : "0"(r)); r; })
#define DX2(a,b) ({ register s32 d __asm__("$2")=(a)-(b); __asm__("" : "=r"(d) : "0"(d)); d; })
#define LAST_SQUARE(n) ({ register u32 last __asm__("$3") = SQUARE(n); __asm__("" : "=r"(last) : "0"(last)); last; })

void func_800383F8(u8 *input)
{
    register u8 *actor = input;
    register u8 *scratch;
    register u8 *base __asm__("$21");
    register u32 one __asm__("$16");
    u8 *other;
    s32 threshold, value;
    u32 direction;
    register s32 random __asm__("$16");
    register s32 power __asm__("$19");
    s16 scratchX, scratchZ;

    one = 1;
    base = D_800FF748;
    __asm__("" : "=r"(base) : "0"(base));
    scratch = (u8 *)0x1F800000;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    B(0x3A7) = one;
    if ((W(0x394) & 0xFFFF0000) == 0x00270000) B(0x397) = 2;
    switch (B(0x397)) {
    case 0:
        B(0x3D1) = one;
        func_8005BD1C(actor);
        if (*(s16 *)0x1F80031C == 1) {
            B(0x396) = one;
            B(0x397) = 0;
            func_8005B908(actor);
            break;
        }
        if (B(0x38D) != ((u8 *)0x1F800000)[0x31E + B(0x399)*2]) {
            other = (u8 *)((u32)((((u8 *)0x1F800000)[0x31E + B(0x399)*2] % 24)*1000) + (u32)base);
            __asm__("" : : "r"(other) : "memory");
            {
                register s32 ax __asm__("$2") = S(2);
                register s32 ox = OTHER_S(other,2);
                register u32 xSquare __asm__("$4");
                register u32 zSquare __asm__("$3");
                ax -= ox;
                xSquare = SQUARE(ax);
                {
                    register s32 az = S(6);
                    register s32 oz __asm__("$3") = OTHER_S(other,6);
                    az -= oz;
                    zSquare = SQUARE(az);
                }
                if ((s32)(xSquare + zSquare) <= 65535) goto attack;
            }
        }
        {
            register s32 limit = -(s32)((((ATTR(D_8010C330) >> 11) & 127) + 100) * 424) / 180 - 64;
            register u32 shifted;
            register s32 narrow;
            register u16 sample;
            SH(0xF2) = limit;
            __asm__("" : : : "memory");
            shifted = (u32)limit << 16;
            sample = *(u16 *)(scratch + 0x56);
            __asm__("" : "=r"(shifted) : "0"(shifted), "r"(sample));
            narrow = (s32)shifted >> 16;
            if ((s16)sample < narrow) {
                threshold = -(s32)((((ATTR(thresholdAgain) >> 11) & 127) + 100) * 424) / 180;
                {
                    register s32 magnitude __asm__("$3") = (s16)sample - threshold;
                    register s32 small;
                    if (magnitude < 0) magnitude = -magnitude;
                    small = magnitude < 64;
                    if (!small) {
            kick:
                        func_80038F18(actor, 0, 0, 0);
                        goto do_action;
                    }
                }
            }
        }
    case 1:
        scratchX = SH(0x3E);
        scratchZ = SH(0x6E);
        if (B(0x396) == 40) U(0x3C2) = 0;
        else U(0x3C2) = (u8)func_800381F4(actor);
        if (S(0x3C2) == 0) direction = B(0x399) << 7;
        else {
            other = base + (S(0x3C2) % 24)*1000;
            direction = func_8005B36C(S(2), S(6), OTHER_S(other,2), OTHER_S(other,6));
        }
        if (func_80038C4C(actor, (u8)direction)) {
            B(0x397) = 2;
            break;
        }
        {
            register u16 left __asm__("$3") = *(u16 *)(scratch + 0x58);
            register u16 right __asm__("$2") = *(u16 *)(scratch + 0xF2);
            if ((s16)left < (s16)right + 96) goto kick;
        }
        if (*(s32 *)(*(u8 **)(scratch + 0x2F4) + 12) > 0) {
            register u32 offset __asm__("$2") = B(0x399);
            register u32 own = B(0x38D);
            offset *= 2;
            offset = (u32)scratch + offset;
            if (own != *(u8 *)((u32)offset + 0x31E)) {
                other = base + (*(u8 *)((u32)offset + 0x31E) % 24)*1000;
                __asm__("" : : "r"(other) : "memory");
                {
                    register s32 ox = OTHER_S(other,2);
                    register s32 oz __asm__("$7") = OTHER_S(other,6);
                    s32 az = S(6), ax = S(2);
                    if ((s32)(SQ8(DX2(ox, scratchX)) + SQ2(oz - scratchZ)) <
                        (s32)(SQ4(ax - scratchX) + LAST_SQUARE(az - scratchZ))) goto attack;
                    {
                        register s32 diffX __asm__("$2") = ax - ox;
                        register u32 xSquare;
                        register s32 diffZ __asm__("$2");
                        xSquare = SQUARE(diffX);
                        __asm__("" : "=r"(xSquare) : "0"(xSquare));
                        diffZ = az - oz;
                        if ((s32)(xSquare + SQ8(diffZ)) <= 0x3FFFF) {
            attack:
                            B(0x396) = 27;
                            B(0x397) = 24;
                            func_8005B908(actor);
                            break;
                        }
                    }
                }
            }
        }
        if (B(0x396) == 40) {
            register u32 side = B(0x399);
            register s32 pos = S(2);
            if (side) {
                register s32 negative = -pos;
                if (negative >= -0x21E2) goto position_failed;
            } else {
                register s32 less = pos < -0x21E2;
                if (!less) goto position_failed;
            }
            {
                register s32 z = S(6);
                if (z < 0) z = -z;
                if (z < 0x12F4) {
                    B(0x396) = 42;
                    B(0x397) = 0;
                    goto do_action;
                }
            }
        }
    position_failed:
        if (B(0x39A)) {
            B(0x396) = 14;
            B(0x397) = 80;
        } else {
            {
                u32 packed = ATTR(D_8010C330);
                s32 product = (s32)((((packed >> 11) & 127) + 100) * 320);
                B(0x396) = 27;
                B(0x397) = 16;
                U(0x3C4) = product / 180;
            }
        }
    do_action:
        func_8005B908(actor);
        break;
    case 2:
        func_8005BD1C(actor);
        U(2) += U(0x3CA);
        U(6) += U(0x3CE);
        {
            register u32 result = func_8005B7CC(B(0x3AB), B(0x3AA), 16);
            register u32 low = (u8)result;
            register s32 angle;
            register s32 adjusted;
            register s32 rem;
            angle = 0x1C0 - low;
            adjusted = angle;
            B(0x3AA) = result;
            if (angle < 0) adjusted = angle + 255;
            rem = angle - ((adjusted >> 8) * 256);
            U(0x26) = rem * 16;
        }
        if (B(0x390) == 4) {
            {
                register u8 *callActor __asm__("$4") = actor;
                register u32 callOne __asm__("$5") = 1;
                register u32 oldState;
                register u32 observedA2 __asm__("$6");
                __asm__("" : : "r"(callOne));
                oldState = B(0x397);
                __asm__("" : : "r"(oldState));
                /* The two-argument helper ignores a2. Preserve the incidental
                 * register value from the caller without adding a formal input. */
                observedA2 = 1;
                __asm__("" : : "r"(observedA2));
                B(0x397) = oldState + 1;
                if ((u8)func_8003D274(callActor,callOne)) {
                    if (B(0x396) == 39) {
                        direction = func_8003D99C((Resident3D99CView *)actor,B(0x3B2),0);
                        random = func_8005C7A0(8);
                        {
                            register u32 index __asm__("$3") = B(0x392);
                            register u32 selector __asm__("$5") = B(0x398);
                            register u32 partA __asm__("$4");
                            register u32 partB __asm__("$3");
                            register u32 offset __asm__("$4");
                            register u32 packed;
                            register s32 nine __asm__("$3");
                            __asm__("" : "=r"(index), "=r"(selector) : "0"(index), "1"(selector));
                            partA = index * 12;
                            partB = selector * 264;
                            offset = partA + partB;
                            packed = *(u32 *)(D_8010C32C + offset);
                            nine = 9;
                            value = func_8001E6B8(nine - (s32)((packed >> 20) & 15));
                        }
                        {
                            register s32 adjusted;
                            register s32 initialPower __asm__("$6");
                            register u32 facing;
                            register u32 clockwise;
                            register u32 difference;
                            register u32 turn;
                            random = (s16)random;
                            adjusted = (s32)((u32)value - 172);
                            facing = B(0x3AA);
                            initialPower = (s32)((u32)random - (u32)adjusted);
                            difference = facing - direction;
                            clockwise = (u8)difference;
                            if (clockwise >= 129) {
                                register s32 reverse = (u8)(direction - facing);
                                turn = reverse >> 2;
                            } else {
                                turn = (s32)clockwise >> 2;
                            }
                            power = (s32)((u32)initialPower - turn);
                        }
                        {
                            register s32 rawRandom;
                            register u8 *nextActor __asm__("$4");
                            __asm__("" : "=r"(power) : "0"(power));
                            rawRandom = func_8005C7A0(2);
                            nextActor = actor;
                            random = rawRandom;
                            value = func_8002B1E4(nextActor);
                        }
                        {
                            register s32 adjusted;
                            register u8 *callActor __asm__("$4") = actor;
                            register u32 callAngle __asm__("$5") = (u8)direction;
                            register u32 callPower __asm__("$6") = power;
                            random = (s16)random;
                            adjusted = (s32)((u32)value - 4);
                            func_8004B0F0(callActor,callAngle,callPower,(u32)random + (u32)adjusted);
                        }
                        (*(u8 **)(scratch + 0x2F4))[0x396] = 4;
                        func_8005715C(actor);
                        func_8002B5A4(actor,0);
                        func_800AB620(0x507);
                    } else func_800391B8(actor);
                }
            }
        }
        break;
    case 3:
        func_8005BD1C(actor);
        {
            register u32 result = func_8005B7CC(B(0x3AB), B(0x3AA), 8);
            register u32 low = (u8)result;
            register s32 angle;
            register s32 adjusted;
            register s32 rem;
            angle = 0x1C0 - low;
            adjusted = angle;
            B(0x3AA) = result;
            if (angle < 0) adjusted = angle + 255;
            rem = angle - ((adjusted >> 8) * 256);
            U(0x26) = rem * 16;
        }
        if (B(0x390) == 0) {
            func_8005BA30(actor,1,0);
            B(0x396) = 0;
            B(0x397) = 0;
        }
        break;
    }
    func_800498AC(actor);
}
