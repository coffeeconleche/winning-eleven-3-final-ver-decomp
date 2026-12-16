#include "common.h"

/* Partial measured guest access views, not recovered original structures.
 * Register annotations select matching-only allocation of consumed values. */
extern u8 D_800FF748[];
extern u8 D_8010C330[];
extern u8 D_8010C32E[];
extern u8 D_800C6C4B;
extern u32 func_8002A8F4(u8 *);
extern s32 func_8005CE30(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8002BAEC(u8 *, u8 *, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern void func_80049DF0(u8 *, u32, u32, u32);
extern s32 func_8001E6B8(s32);
extern s32 func_8005385C(u8 *, u32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_8004B414(void);

#define B(o) record[o]
#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))
#define OS(o) (*(s16 *)(other + (o)))
#define SH(o) (*(s16 *)(scratch + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))
#define ATTRIBUTE(o) (*(u32 *)(D_8010C330 + B(0x392) * 12 + B(0x398) * 264 + (o)))
#define NIBBLE (*(u16 *)(D_8010C32E + B(0x392) * 12 + B(0x398) * 264) & 15)

void func_80029928(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *other;
    register u32 distance __asm__("$19");
    u32 reference, aim, delta, current, initial;
    u32 edge_distance;
    u32 zsquare;
    s32 edge1;
    s32 x;
    register s32 edge2 __asm__("$2");
    register s32 z __asm__("$2");

    B(0x3D1) = 4;
    initial = func_8002A8F4(record);
    {
        register u32 selector __asm__("$2") = (u8)func_8005CE30(B(0x38D));
        register u8 *base __asm__("$5") = D_800FF748;
        selector = (u8)(selector % 24U);
        other = base + selector * 1000;
    }
    /* Each product and sum keeps the native low 32 bits, including overflow. */
    x = S(2);
    {
        register u32 dxsquare __asm__("$5");
        register u32 dzsquare __asm__("$3");
        {
            register s32 difference __asm__("$2") = x - OS(2);
            dxsquare = (u32)difference * (u32)difference;
        }
        {
            s32 other_z = OS(6);
            register s32 difference __asm__("$2") = S(6) - other_z;
            dzsquare = (u32)difference * (u32)difference;
        }
        distance = dxsquare + dzsquare;
    }
    if (B(0x399) == 0) edge1 = x - 0x3320;
    else edge1 = x + 0x3320;
    z = S(6);
    zsquare = (u32)z * (u32)z;
    edge2 = x + 0x3320;
    if (B(0x399) == 0) edge2 = x - 0x3320;
    edge_distance = (u32)edge1 * (u32)edge2 + zsquare;
    if (edge_distance < distance) distance = edge_distance;
    reference = func_8005B36C(S(2), S(6), SH(0x40), SH(0x70));
    current = B(0x3AA);
    delta = (reference - current) & 255;
    if (delta >= 0x81) {
        if ((s32)((current - reference) & 255) >= 0x40) goto reload;
    } else if ((s32)delta >= 0x40) goto reload;
    goto heading;
reload:
    reference = B(0x3AA);
heading:
    aim = ((initial - reference + 8) & 255) >> 4;
    switch ((u8)aim) {
    case 0: case 1: case 2: case 14: case 15:
        initial &= 255;
        B(0x3AC) = (ATTRIBUTE(0) >> 4) & 1;
        aim = func_8005B7CC(initial, reference & 255, 10);
        if (distance <= 0x78FFFFU) {
            if (func_8002BAEC(record, other, initial)) H(0x3C2) = 2;
            func_8005BA30(record, 0x10, 5);
            func_80049DF0(record, aim & 255, 9, 4);
            B(0x397) = 5;
        } else {
            if (B(0x38D) == scratch[0x2A8] && W(0x3A0) < 0x30U) W(0x3A0) = 0x30;
            if (distance <= 0x23FFFFFU || (aim & 255) == 2 || (aim & 255) == 14) {
                func_8005BA30(record, 15, 21);
                if (W(0x3A0) >= B(0x3B4)) H(0x3C8) = func_8001E6B8(8) + 0xF8;
                else H(0x3C8) = func_8001E6B8(8) + 0xF0;
                func_80049DF0(record, aim & 255, 26, 5);
            } else {
                func_8005BA30(record, 15, 16);
                if (W(0x3A0) >= B(0x3B4)) H(0x3C8) = func_8001E6B8(16) + 0x100;
                else H(0x3C8) = func_8001E6B8(16) + 0xF8;
                func_80049DF0(record, aim & 255, 26, 10);
            }
            B(0x397) = 3;
        }
        break;
    case 3: case 4: case 5: case 11: case 12: case 13:
        if (distance <= 0x78FFFFU && 9 - NIBBLE < 3) {
            if (!func_8005385C(record, 1)) return;
            B(0x3AC) = ((aim & 255) >> 3) ^ 1;
            func_8005BA30(record, 18, 0);
            aim = initial + 40;
            aim = func_8005B7CC(aim & 255, reference & 255, 12);
            func_80049DF0(record, aim & 255, 4, 4);
            if (func_8002BAEC(record, other, initial & 255)) H(0x3C2) = 2;
            B(0x397) = 7;
        } else {
            u32 turned;
            B(0x3AC) = (aim & 255) >> 3;
            func_8005BA30(record, 15, 21);
            aim = func_8005B7CC(initial & 255, reference & 255, 16);
            B(0x3AB) = aim;
            turned = func_8005B7CC(aim & 255, B(0x3AA), 16);
            B(0x3AA) = turned;
            func_80049DF0(record, turned & 255, 26, 5);
            H(0x3C8) = 0xD0;
            B(0x397) = 3;
            return;
        }
        break;
    case 6: case 7: case 8: case 9: case 10:
        if (!func_8005385C(record, 1)) {
            B(0x3D1) = 2;
            return;
        }
        {
            u8 *ball = BALL;
            scratch[0x2A8] = B(0x38D);
            ball[0x396] = 3;
        }
        if (W(0x3A0) == 0) {
            B(0x3AC) = ((reference - initial) & 255) < 129;
            func_8005BA30(record, 84, 0);
            {
                u32 side = B(0x3AC);
                register u32 heading_byte __asm__("$3") = reference & 255;
                if (side == 0) aim = heading_byte + 84;
                else aim = heading_byte - 84;
            }
            func_8004B0F0(record, aim & 255, 26, 0);
            func_8004B414();
            {
                u32 side = B(0x3AC);
                u32 offset;
                u32 heading_byte;
                B(0x3D1) = 0;
                offset = D_800C6C4B;
                heading_byte = reference & 255;
                if (side != 0) aim = heading_byte - offset;
                else aim = heading_byte + offset;
            }
            func_80049DF0(record, aim & 255, 7, 7);
            aim = reference;
            B(0x397) = 9;
        } else {
            func_8005BA30(record, 22, 0);
            if (W(0x3A0) < 49U) B(0x3D0) = 4;
            else B(0x3D0) = 6;
            B(0x397) = 8;
        }
        break;
    }
    B(0x3AA) = func_8005B7CC(aim & 255, B(0x3AA), 10);
    B(0x3AB) = aim;
}
