#include "common.h"

/* Partial native guest access views, not original structure or API types.
 * Scratch storage is persistent: 51A84 may return without updating it, and
 * writes no output beyond byte23. Copy all32 existing bytes, including the
 * untouched final two words; do not replace this with a local initializer.
 * Valid actor/table/pointer storage and guest-address mapping are required.
 * Word products/addition wrap before the signed distance comparison. */

#define B(o) actor[o]
#define H(o) (*(u16 *)(actor + (o)))
#define S(o) (*(s16 *)(actor + (o)))
#define W(o) (*(u32 *)(actor + (o)))
#define SB(o) scratch[o]
#define SH(o) (*(u16 *)(scratch + (o)))
#define SW(o) (*(u32 *)(scratch + (o)))
typedef struct { u32 words[8]; } ScratchCopy;
extern s32 D_800E7658;
extern u8 D_800CA58C[];
extern u32 func_8005BD1C(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005B864(u8 *, u16);
extern void func_8005BA78(u8 *, u32, u32);
extern void func_8005C7EC(u8 *);
extern void func_80050510(u32);
extern void func_80051A84(void *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_8004B278(void);
extern void func_80049A94(u8 *, u32, u32, s32, s32);
extern void func_80076D44(void);

void func_8007AD20(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 value;
    /* Initialized actor ID / next-state carrier, consumed at the shared store. */
    register u32 next __asm__("$2");
    s32 power;
    s32 z;
    u32 dx, dz;
    u32 angle;
    switch (B(0x397)) {
    case 0:
        func_8005BD1C(actor);
        { u32 scratchId = SB(0x2AD);
        /* Measured load-order boundary; no operands, clobbers or instruction. */
        __asm__("");
        next = B(0x38D);
        if (next == scratchId) next = 3; else next = 4; }
        goto setStateAndClear;
    case 1:
        if ((H(0x38E) == 0x38 && B(0x390) < 13) ||
            (H(0x38E) == 0x3C && B(0x390) < 45))
            func_8005BD1C(actor);
        if (SB(0x29B)) {
            next = B(0x397) + 1;
setStateAndClear:
            B(0x397) = next;
        }
        W(0x3A0) = 0;
        break;
    case 2:
        func_8005BD1C(actor);
        if (B(0x390) == 0) {
            if (H(0x38E) != 1)
                func_8005BA30(actor, 1, (u8)func_8001E6B8(21));
            B(0x397) = 4;
        }
        break;
    case 3:
        func_8005BD1C(actor);
        angle = func_8005B36C(S(2), S(6), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6));
        B(0x3AA) = func_8005B7CC((u8)angle, B(0x3AA), 16);
        func_8005B864(actor, 28);
        if (SB(0x2A8) || B(0x39B)) goto state4;
        z = S(6);
        if ((z < 0 ? -z : z) > 8576) goto state4;
        dx = (u32)((s32)S(2) - *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2));
        dz = (u32)(z - *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6));
        /* Full signed-halfword deltas; unsigned multiplication and sum wrap. */
        if ((s32)(dx * dx + dz * dz) < 0x4000) goto state4;
        if (SB(0x29B)) {
state4:
            B(0x397) = 4;
        } else {
            func_8005BA78(actor, 2, B(0x390));
        }
        break;
    case 4: {
        u32 one = 1;
        if (H(0x38E) != 1)
            func_8005BA30(actor, 1, (u8)func_8001E6B8(21));
        func_8005BD1C(actor);
        if (SB(0x29A) == one || SB(0x29B)) {
            B(0x396) = 0;
            B(0x397) = 0;
        }
        break;
    }
    case 5:
        if (D_800E7658 < 16) {
            SH(0x294) = 0;
            break;
        }
        SH(0x294)++;
        func_8005C7EC(actor);
        if (B(0x39A) == 0) {
            if (H(0x3D4) & 0x8000) B(0x3AA) += 4;
            else if (H(0x3D4) & 0x2000) B(0x3AA) -= 4;
        } else {
            { register s32 ballX __asm__("$2") = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
            /* The actual signed coordinate remains the source of either arm. */
            __asm__("" : : "r"(ballX));
            value = -ballX;
            if (B(0x399) == 0) value = ballX; }
            if (SH(0x294) >= 31) {
                if ((s16)value < 0x23E2 || func_8001E6B8(4))
                    H(0x3D6) = SH(0x16 + 2 * B(0x398));
                else
                    H(0x3D6) = SH(0x1A + 2 * B(0x398));
            }
            if ((u16)(value - 0xCC8) < 0x171A)
                B(0x3AA) = func_8005B7CC((B(0x399) << 7) & 0x80, B(0x3AA), 1);
        }
        { s32 phase; u32 turn;
        turn = func_8005B7CC(B(0x3AA), B(0x3AB), 40);
        B(0x3AA) = turn;
        phase = 448 - (u8)turn;
        H(0x26) = (phase % 256) << 4; }
        if (H(0x3D6) & SH(0x16 + 2 * B(0x398))) H(0x3C2) = 0;
        else if (H(0x3D6) & SH(0x1A + 2 * B(0x398))) H(0x3C2) = 1;
        else break;
        func_80050510(0);
        if (B(0x39A) == 0) {
            SB(0x2F2) = 3;
            func_80051A84(scratch + 0x1F0);
            *(ScratchCopy *)(scratch + 0x210) = *(ScratchCopy *)(scratch + 0x1F0);
            SB(0x309) = 2;
        }
        SB(0x2C0) = 1;
        B(0x397)++;
        break;
    case 6:
        func_8005BD1C(actor);
        if (B(0x390) == 11) {
            if (S(0x3C2) == 0) {
                value = func_8001E6B8(4) + 128;
                power = 2;
            } else {
                value = func_8001E6B8(8) + 128;
                power = func_8001E6B8(3) + 22;
            }
            func_8004B0F0(actor, B(0x3AA), value, power);
            B(0x3D1) = 0;
            SW(0x2B0) = 6;
            func_8004B278();
            func_80049A94(actor, 0, 1, (s16)SH(0x2B4), (s16)SH(0x2B6));
            SH(0x31C) = 4;
            func_80076D44();
        }
        func_8005B864(actor, (u16)((D_800CA58C[B(0x390)] * 32) / 20));
        if (B(0x390) == 0) {
            func_8005BA30(actor, 2, 0);
            W(0x3A0) = 0x30;
            B(0x397)++;
        }
        break;
    case 7:
        func_8005BD1C(actor);
        if (B(0x390) >= 10) {
            func_8005BA30(actor, 1, 0);
            W(0x3A0) = 0;
            B(0x397)++;
        }
        angle = func_8005B36C(S(2), S(6), S(2), 0);
        B(0x3AA) = func_8005B7CC((u8)angle, B(0x3AA), 12);
        func_8005B864(actor, H(0x3A0));
        break;
    case 8:
        func_8005BD1C(actor);
        if (B(0x38D) != SB(0x2AC)) {
            B(0x396) = 0;
            B(0x397) = 0;
        }
        break;
    }
}
