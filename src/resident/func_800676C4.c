#include "common.h"

extern u8 D_800FF748[];

/* Partial flat 32-bit guest-memory views, not historical record types.
 * Side is not assumed binary; indexed storage must be valid and aligned.
 * Predictions and squared distances deliberately retain low-word wrap.
 * Output bytes persist when no eligible row is found. */
void func_800676C4(u32 side, s16 x, s16 z, u8 count)
{
    u8 *base = D_800FF748;
    u8 *row;
    u8 *entry;
    u8 *output;
    u8 *scratch = (u8 *)0x1F800000U;
    s32 start;
    u32 quotient;
    /* Matching-only bindings of the real remainder and loop counter. */
    register u32 remainder __asm__("$4");
    register s32 i __asm__("$9");
    u32 closest;
    u32 second;
    u32 dx;
    u32 dz;
    u32 distance;
    s32 excluded;
    s32 queryX;
    s32 queryZ;

    if ((u8)side == 0) {
        remainder = count;
        quotient = remainder / 24U;
        remainder = (u8)(remainder - quotient * 24U);
        quotient = 2;
        start = (s32)quotient - (s32)remainder;
    } else {
        remainder = count;
        quotient = remainder / 24U;
        remainder = (u8)(remainder - quotient * 24U);
        quotient = 13;
        start = (s32)quotient - (s32)remainder;
    }
    row = (u8 *)((u32)(start * 1000) + (u32)base);
    second = ~0U;
    closest = ~0U;

    for (i = 0; i < count + 10;) {
        excluded = 20;
        queryX = x;
        queryZ = z;
        output = scratch + (u8)side * 2U;
        entry = row + 0x38D;
        if (row[0] != 0) {
            distance = entry[9];
            if (distance != excluded && distance != 53) {
                dx = (u32)*(s16 *)(entry - 0x38B) +
                     (*(u32 *)(entry - 0x385) << 2) - (u32)queryX;
                dz = (u32)*(s16 *)(entry - 0x387) +
                     (*(u32 *)(entry - 0x37D) << 2) - (u32)queryZ;
                distance = dx * dx + dz * dz;
                if (distance <= closest) {
                    output[0x323] = output[0x322];
                    second = closest;
                    closest = distance;
                    output[0x322] = entry[0];
                } else if (distance <= second) {
                    second = distance;
                    output[0x323] = entry[0];
                }
            }
        }
        i++;
        row += 1000;
    }
}
