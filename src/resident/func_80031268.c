#include "common.h"

extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, s32, u32, s32);
extern void func_80054A1C(u8 *);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(s32, s32, s32);
extern void func_8005BA30(u8 *, s32, s32);
extern void func_8005BA78(u8 *, s32, s32);
extern s32 func_8005C7A0(s32);
extern u8 D_8010C32C[];

/* Native partial record/scratch views. Calls may change either access view. */
#define B(n) record[n]
#define H(n) (*(s16 *)(record + (n)))
#define U(n) (*(u16 *)(record + (n)))
#define W(n) (*(u32 *)(record + (n)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define STAT ((s32)((*(u32 *)(D_8010C32C + B(0x392) * 12 + B(0x398) * 264) >> 12) & 15))

void func_80031268(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 perturbation;
    s32 heading;
    s32 reduced;
    s32 reference;
    u8 facing;
    u32 delta;
    s32 close;
    u32 speed;
    s32 statGate;
    s32 statClamp;
    s32 statRandom;
    u32 statIndex;
    u32 power;
    u32 low, high;
    s32 state;

    perturbation = func_8005C7A0(3);
    B(0x3D1) = 0;
    heading = B(0x3AB) + perturbation;
    if (U(0x38E) == 1 && *(u32 *)(CURRENT + 0x3A0) > 0x6000U) {
        func_8005BA30(record, 22, 1);
        reduced = heading & 255;
        func_8004B0F0(record, reduced, ((*(u32 *)(CURRENT + 0x3A0) >> 8) * 3) / 10 + func_8001E6B8((9 - STAT) * 2), 1);
        scratch[0x2A9] = B(0x38D);
        CURRENT[0x3B0] = 4;
        *(s16 *)(scratch + 0x31C) = B(0x399) ^ 1;
        B(0x3AA) = func_8005B7CC(reduced, B(0x3AA), 12);
        B(0x3D0) = 3;
        B(0x397) = 21;
        return;
    }

    func_80054A1C(record);
    reference = func_8005B36C(H(2), H(6), *(s16 *)(CURRENT + 2), *(s16 *)(CURRENT + 6));
    if (U(0x38E) == 1) goto fallback;
    facing = B(0x3AA);
    delta = (reference - facing) & 255;
    if (delta >= 129U) close = ((facing - reference) & 255) < 65;
    else close = (s32)delta < 65;
    if (close) {
        if (W(0x3A0) < (u32)(B(0x3B4) - 8)) goto fallback;
        speed = *(u32 *)(CURRENT + 0x3A0);
        if (speed <= 0x5000U) {
            if (speed < 0x5000U) goto fallback;
            statGate = STAT;
            if (9 - statGate < 2) goto fallback;
            if (!func_8001E6B8(7 - statGate)) goto fallback;
        }
    }

    /* Keep this native byte index explicit: GCC272 otherwise reserves a dead
     * address pseudo's spill slot after combining the following table read. */
    statIndex = B(0x392) * 12 + B(0x398) * 264;
    statRandom = (s32)((*(u32 *)(D_8010C32C + statIndex) >> 12) & 15);
    power = (*(u32 *)(CURRENT + 0x3A0) * 7) / 2560 + func_8001E6B8((9 - statRandom) * 4);
    statClamp = STAT;
    low = 83 - statClamp;
    if (power < low) {
        power = low;
        goto clamped;
    } else {
        high = 87 - statClamp;
        if (high < power) power = high;
    }
clamped:
    /* Unsigned negation preserves the target word even for INT_MIN. */
    func_8004B0F0(record, heading & 255, power, (s32)(0U - *(u32 *)(CURRENT + 12)) / 736);
    scratch[0x2A9] = B(0x38D);
    CURRENT[0x3B0] = 10;
    *(u16 *)(scratch + 0x31C) = (B(0x399) ^ 1) & 255;
    facing = B(0x3AA);
    delta = (reference - facing) & 255;
    if (delta >= 129U) {
        if (((facing - reference) & 255) < 65) {
            __asm__ volatile(""); /* turn_fence */
            goto fallback;
        }
        goto turn;
    }
    if ((s32)delta >= 65) {
turn:
        func_8005BA30(record, 42, 15);
        B(0x3AA) = func_8005B7CC(heading & 255, B(0x3AA), 12);
        B(0x3AC) = (u32)((heading - reference) & 255) < 129U;
        B(0x3D0) = 8;
        B(0x397) = 22;
        return;
    }
fallback:
    state = H(0x3CC);
    switch (state) {
    case 4:
        B(0x396) = 4;
        B(0x3B1) = 0;
        B(0x3B0) = 0;
        *(s16 *)(record + 0x3C2) = 0;
        B(0x397) = 1;
        return;
    case 255:
        if (B(0x38D) == scratch[0x2A8]) {
            func_8005BA78(record, 52, B(0x390));
            B(0x396) = 1;
        } else B(0x396) = 3;
        B(0x397) = 0;
        return;
    default:
        B(0x397) = 0;
        B(0x396) = U(0x3CC);
        return;
    }
}
