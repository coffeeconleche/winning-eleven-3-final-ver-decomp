#include "common.h"

extern u8 D_800FF748[];
extern u32 D_8010C328[];
extern u32 D_800CA618[];
extern u32 func_8004968C(u8 *, s16, s16);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E6B8(u32);
extern void func_8004840C(u8 *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_8005BA30(u8 *, u32, u32);

#define H(p,o) (*(s16 *)((p)+(o)))
#define U(p,o) (*(u16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))
#define SQUARE(v) ((u32)(v) * (u32)(v))

/* Recovered byte/halfword/word access views, not original structure types.
 * Squares and their sums keep the native low-word wrapping over every s16
 * coordinate pair.  The three register bindings retain consumed pointers or
 * arithmetic values; they add no storage, instructions, or helper arguments.
 * The complete heading helper returns its final masked word (0..255). */

s32 func_8008ABA8(u8 *actor, s32 level)
{
    u8 *players = D_800FF748;
    register u8 *scratch __asm__("$20") = (u8 *)0x1F800000;
    u8 *indexed;
    u8 *side;
    u8 *other;
    u8 *reference;
    u16 x, z, half;
    s32 value, dx1, dx2, dz2, dx3, dz3, dx4, dz4;
    register s32 dz1 __asm__("$4");
    u32 distance, first, second, heading, delta, limit;
    register u32 selected __asm__("$5");
    s32 targetX;
    s32 targetZ;
    u8 nearby, skill, mode;
    s32 currentHeading, sx, sz;
    u32 duration;
    s32 angle;

    if (*(u8 *)0x1F80029A == 1) {
        if (*(u8 *)0x1F8002A9 == 0 && actor[0x38D] != *(u8 *)0x1F8002AA) {
            if (*(s16 *)0x1F80031C < 19 - (u8)(actor[0x3B9] / 10U))
                return 0;
        }
        indexed = (u8 *)((8U - (u32)level) * 2U + (u32)scratch);
        if (H(indexed, 0x4E) < -96)
            return 0;
        x = U(indexed, 0x36);
        z = U(indexed, 0x66);
        if (U(scratch, 0xE0) != 0)
            return 0;
        value = (s16)z;
        if (value < 0) value = -value;
        if (value < 0x12F4) {
            value = (s16)x;
            if (actor[0x399]) value = -value;
            if (value < -0x2421) {
                value = (s32)((u32)(s32)(s16)U(scratch, 0x4C) + (u32)(*(s32 *)(*(u8 **)(scratch + 0x2F4) + 8) >> 5));
                if (actor[0x399]) value = (s32)(0U - (u32)value);
                if (value < -0x3320) return 0;
                side = scratch + actor[0x399] * 2;
                selected = side[0x31E];
                selected = (u8)((u32)selected % 24U);
                targetX = (s16)x;
                targetZ = (s16)z;
                dx1 = H(actor, 2) - targetX;
                dz1 = H(actor, 6) - targetZ;
                first = SQUARE(dx1);
                second = SQUARE(dz1);
                other = players + selected * 1000;
                dx2 = H(other, 2) - targetX;
                dz2 = H(other, 6) - targetZ;
                distance = first + second;
                if (SQUARE(dx2) + SQUARE(dz2) < distance) return 0;
                half = U(scratch, 0x2B8);
                if ((s16)half != 0x7FFF && func_8004968C(actor, (s16)half, (s16)U(scratch, 0x2BA)) < distance)
                    return 0;
                heading = func_8005B36C(H(actor, 2), H(actor, 6), (s16)x, (s16)z);
                currentHeading = actor[0x3AA];
                delta = (u8)(heading - currentHeading);
                if (delta >= 129U) value = ((currentHeading - (s32)heading) & 255) < 49;
                else value = (s32)delta < 49;
                if (!value) return 0;
                nearby = (u8)scratch[0x2A9];
                if (nearby && actor[0x38D] != (s32)(u8)nearby) {
                    other = players + (u8)((u32)(u8)nearby % 24U) * 1000;
                    if (other[0x396] == 4 && func_8001E6B8(4) == 0 &&
                        (reference = *(u8 **)(scratch + 0x2F4),
                         dx3 = H(other, 2) - H(reference, 2),
                         dz3 = H(other, 6) - H(reference, 6),
                         (s32)(SQUARE(dx3) + SQUARE(dz3)) <= 0x24000)) {
                        value = D_800CA618[(*(u32 *)((u8 *)D_8010C328 + actor[0x392] * 12 + actor[0x398] * 264)) & 15];
                        value = SQUARE(value);
                        if ((u32)value < distance) return 0;
                        func_8004840C(actor);
                        U(actor, 0x3C2) = U(scratch, 0xF8);
                        U(actor, 0x3C6) = U(scratch, 0xFC);
                    } else {
                        skill = actor[0x3B4];
                        if ((u32)(skill * skill * 81 + 0xC400) < distance) return 0;
                        if ((s16)U(scratch, 0x5E) < -192) return 0;
                        U(actor, 0x3C2) = U(scratch, 0x46);
                        U(actor, 0x3C6) = U(scratch, 0x76);
                    }
                } else {
                    duration = W(actor, 0x3A0);
                    if (duration >= 49U) value = duration * (9U - (u32)level) + 128U;
                    else value = (9U - (u32)level) * 48U + 128U;
                    value = SQUARE(value);
                    if ((u32)value < distance) return 0;
                    if (H((u8 *)((8U - (u32)level) * 2U + (u32)scratch), 0x4E) < -192) {
fail:
                        return 0;
                    }
                    U(actor, 0x3C2) = x;
                    U(actor, 0x3C6) = z;
                }
                actor[0x3AB] = heading;
                mode = (u8)((actor[0x399] << 7) - heading) >= 129U;
                actor[0x3AC] = mode;
                func_8005C2AC(actor, 0x67, 8, (u8)heading, mode);
                sx = (s16)x;
                dx4 = (s16)U(scratch, 0xF0) - sx;
                sz = (s16)z;
                dz4 = (s16)U(scratch, 0xF4) - sz;
                heading = func_800B1128(SQUARE(dx4) + SQUARE(dz4)) / (9U - (u32)level);
                limit = actor[0x3B4] + 8;
                if (limit < heading) heading = limit;
                angle = (u8)func_8005B36C((s16)U(scratch, 0xF0), (s16)U(scratch, 0xF4), sx, sz);
                W(actor, 8) = func_8001E694(angle, heading);
                W(actor, 0x10) = func_8001E5A4(angle, heading);
                U(actor, 0x3CE) = 0;
                actor[0x3D1] = 0;
                U(actor, 4) = 0;
                func_8005BA30(actor, 0x67, (u8)level);
                actor[0x396] = 0x91;
                actor[0x397] = 0;
                return 1;
            }
        }
    }
    goto fail;
}

