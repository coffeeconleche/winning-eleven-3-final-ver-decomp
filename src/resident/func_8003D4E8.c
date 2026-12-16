#include "common.h"

/* Native word interfaces and partial actor/scratch access views only.
 * Full input-word, byte and halfword domains are preserved. Radius arithmetic
 * wraps unsigned; signed extraction uses the PS1 arithmetic-right-shift view.
 * Empty constraints retain initialized, later-consumed values or measured
 * scheduling boundaries; they emit no instructions or memory clobbers. */

typedef struct {
    u8 unknown[2];
    s16 half2;
    u8 unknown4[2];
    s16 half6;
    u8 unknown8[0x391];
    u8 byte399;
} Resident533F4View;

extern s32 func_8001E6B8(s32);
extern s32 func_800533F4(Resident533F4View *, u32, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B61C(u32, u32, u32, u32);
extern s32 func_8005C7A0(u32);

#define SIDE (*(volatile u8 *)(record + 0x399))
#define X (*(s16 *)(record + 2))
#define Z (*(s16 *)(record + 6))

s32 func_8003D4E8(u8 *recordInput, s32 indexInput)
{
    u8 *record = recordInput;
    s32 index;
    register volatile s32 goal __asm__("$22");
    register volatile s32 x __asm__("$23");
    register volatile s32 z __asm__("$21");
    s32 position;
    register u32 side __asm__("$2");
    u32 offset;
    register s32 firstA __asm__("$4");
    s32 original;
    s32 direction;
    register s32 a __asm__("$19");
    register s32 b __asm__("$2");
    register s32 squareZ __asm__("$2");
    register s32 randomTerm __asm__("$16");
    s32 secondTerm;
    s32 stableX;
    s32 c;
    s32 initialRandom;
    register u32 randomLimit __asm__("$4");
    register Resident533F4View *helperRecord __asm__("$4");
    s32 distance;
    register s32 goalDistance __asm__("$3");
    register s32 absoluteZ __asm__("$5");
    register u32 shiftedZ __asm__("$2");
    s32 axis;
    s32 turn;
    s32 result;
    s32 random;
    s32 random2;
    register s32 wide __asm__("$16");
    register u32 radius __asm__("$7");
    register u32 product __asm__("$8");
    u32 delta;
    u8 *scratch;

    goal = -0x3320;
    index = indexInput;

    scratch = (u8 *)0x1F800000;
    if (SIDE == 0) {
        goal = 0x3320;
    }

    {
        register s32 firstX __asm__("$4") = *(s16 *)(scratch + (index & 255) * 2 + 0x36);
        register s32 firstZ __asm__("$5") = *(s16 *)(scratch + (index & 255) * 2 + 0x66);
        x = firstX;
        z = firstZ;
        original = func_8005B61C(firstX, firstZ, (s16)goal, 0);
        __asm__("" : "=r"(original) : "0"(original));
    }

    side = SIDE;
    position = X;
    if (side != 0) {
        direction = original;
        if (position > 0) {
            goto done;
        }
    } else {
        direction = original;
        if (position < 0) {
            goto done;
        }
        __asm__("" : "=r"(record) : "0"(record));
        side = SIDE;
        position = X;
    }
    if (side != 0 ? -position >= 0x23E3 : position >= 0x23E3) {
        offset = (index & 255) * 2;

        if (*(s16 *)((u32)offset + (u32)scratch + 0x4E) >= -0x13F) {
            __asm__("" : "=r"(x) : "0"(x));
            wide = (s16)x;
            direction = func_8005B36C(wide, (s16)z, (s16)goal, 0);
            __asm__("" : "=r"(z) : "0"(z));
            firstA = wide + 0x3320;
            if (SIDE == 0) {
                firstA = wide - 0x3320;
            }
            squareZ = (s16)z;
            radius = (u32)squareZ * (u32)squareZ;
            __asm__("" : "=r"(wide) : "0"(wide));
            b = SIDE != 0 ? wide + 0x3320 : wide - 0x3320;

            product = (u32)firstA * (u32)b;
            radius = product + radius;
            __asm__("");
            helperRecord = (Resident533F4View *)record;

            result = direction & 255;
            if ((u8)func_800533F4(helperRecord, result, 16, radius) == 0) {
                return result;
            }
            random = func_8005C7A0(128);

            wide = (s16)x;
            direction = func_8005B36C(wide, (s16)z, (s16)goal, (s16)(random + 672));
            stableX = wide;
            if (SIDE == 0) {
                a = stableX - 0x3320;
            } else {
                a = stableX + 0x3320;
            }
            initialRandom = func_8005C7A0(128);
            randomLimit = 128;
            __asm__("" : : "r"(randomLimit));
            randomTerm = initialRandom;
            random2 = func_8005C7A0(randomLimit);
            c = (s16)z - 672;
            randomTerm = c - (s16)randomTerm;
            secondTerm = c - (s16)random2;
            radius = (u32)randomTerm * (u32)secondTerm;
            b = SIDE != 0 ? stableX + 0x3320 : stableX - 0x3320;

            product = (u32)a * (u32)b;
            radius = product + radius;
            __asm__("");
            helperRecord = (Resident533F4View *)record;

            result = direction & 255;
            if ((u8)func_800533F4(helperRecord, result, 16, radius) == 0) {
                return result;
            }
            random = func_8005C7A0(128);

            wide = (s16)x;
            direction = func_8005B36C(wide, (s16)z, (s16)goal, (s16)-(random + 672));
            stableX = wide;
            if (SIDE == 0) {
                a = stableX - 0x3320;
            } else {
                a = stableX + 0x3320;
            }
            initialRandom = func_8005C7A0(128);
            randomLimit = 128;
            __asm__("" : : "r"(randomLimit));
            randomTerm = initialRandom;
            random2 = func_8005C7A0(randomLimit);
            c = (s16)z;

            randomTerm = (s16)randomTerm + 672;
            randomTerm = c + randomTerm;
            random2 = (s16)random2 + 672;
            secondTerm = c + random2;
            radius = (u32)randomTerm * (u32)secondTerm;
            b = SIDE != 0 ? stableX + 0x3320 : stableX - 0x3320;

            product = (u32)a * (u32)b;
            radius = product + radius;
            __asm__("");
            helperRecord = (Resident533F4View *)record;

            result = direction & 255;
            if ((u8)func_800533F4(helperRecord, result, 16, radius) == 0) {
                return result;
            }
        }
    }
    distance = (s16)x;
    goalDistance = (s16)goal;
    distance -= goalDistance;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance >= 768) {
        axis = SIDE * 128;
        delta = (original - axis) & 255;
        if (delta >= 129U) {
            if (((axis - original) & 255) >= 49) {
                goto fallback_z;
            }
            goto random_direction;
        } else if ((s32)delta < 49) {
            goto random_direction;
        }
    }
fallback_z:
    shiftedZ = (u32)z << 16;

    absoluteZ = (s32)shiftedZ >> 16;
    distance = absoluteZ;
    if (absoluteZ < 0) {
        distance = -distance;
    }
    if (distance < 896) {
        direction = func_8005B61C((s16)x, absoluteZ, (s16)goal, Z);
    } else {
        direction = original;
    }
    goto done;

random_direction:
    if (func_8001E6B8(2) != 0) {
        turn = func_8005C7A0((s16)(func_8005C7A0(128) + 672));
    } else {
        if (Z > 0) {
            turn = func_8005C7A0(128) + 672;
        } else {
            turn = -(func_8005C7A0(128) + 672);
        }
        if (func_8001E6B8(2) == 0) {
            turn = -turn;
        }
    }
    direction = func_8005B61C((s16)x, (s16)z, (s16)goal, (s16)turn);
done:
    return direction & 255;
}
