#include "types.h"

extern u8 D_800FF748[];
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8005CE30(u32);

/* The two inputs and the scan cursor are partial views of 1,000-byte
 * records. Their full layouts and the gameplay meaning are not established.
 * Calls and the reads following them stay separate because records can alias
 * other game storage. Empty constraints bind only initialized values. */
s32 func_80066414(u8 *first, u8 *second)
{
    u8 *row = D_800FF748;
    u8 *coordinate;
    register s32 index __asm__("s3");
    s16 sign;
    s32 multiplier;
    u32 angle;
    s32 dz;
    s32 absolute;
    s32 second_x;
    s32 dx;
    u32 distance;
    s32 row_x;
    s32 input_x;
    register s32 row_projection __asm__("v0");
    register s32 input_projection __asm__("v1");
    s32 result;

    if (first == second)
        goto fail;
    angle = func_8005B36C(*(s16 *)(first + 2), *(s16 *)(first + 6),
                          *(s16 *)(second + 2), *(s16 *)(second + 6));
    if (((angle - first[0x3AA]) & 255) >= 129U) {
        s32 good;
        angle = func_8005B36C(*(s16 *)(first + 2), *(s16 *)(first + 6),
                              *(s16 *)(second + 2), *(s16 *)(second + 6));
        result = 0;
        good = (s32)((first[0x3AA] - angle) & 255) < 41;
        if (good) {
            __asm__ volatile("");
            goto aligned;
        }
        return result;
    } else {
        angle = func_8005B36C(*(s16 *)(first + 2), *(s16 *)(first + 6),
                              *(s16 *)(second + 2), *(s16 *)(second + 6));
        result = 0;
        if ((s32)((angle - first[0x3AA]) & 255) >= 41)
            return result;
    }
aligned:
    {
        register s32 a __asm__("$3") = *(s16 *)(first + 6);
        s32 b = *(s16 *)(second + 6);

        dz = a - b;
    }
    absolute = __builtin_abs(dz);
    result = 0;
    if (absolute >= 1690)
        return result;
    second_x = *(s16 *)(second + 2);
    absolute = __builtin_abs(second_x);
    result = 0;
    if (absolute >= 10211)
        return result;
    dx = *(s16 *)(first + 2) - second_x;
    /* The preceding bounds ensure |dx| <= 42978 and |dz| <= 1689;
     * their squares and sum fit in signed 32-bit arithmetic. */
    {
        s32 x2 = dx * dx;

        {
            s32 z2 = dz * dz;
            __asm__("" : "=r"(z2) : "0"(z2), "r"(x2));
            distance = x2 + z2;
        }
    }
    result = 0;
    if (distance < 4096U)
        return result;

    sign = -1;
    if (first[0x399] == 0)
        sign = 1;
    index = 0;
    row += (func_8005CE30(first[0x38D]) & 255) * 1000 + 1000;
    multiplier = sign;
    coordinate = row + 6;
    do {
        if (*row != 0) {
            row_x = *(s16 *)(coordinate - 4);
            input_x = *(s16 *)(second + 2);
            row_projection = multiplier * row_x;
            input_projection = multiplier * input_x;
            if (row_projection >= input_projection) {
                angle = func_8005B36C(input_x, *(s16 *)(second + 6),
                                      row_x, *(s16 *)coordinate);
                if ((((u32)second[0x399] << 7) - angle & 255) >= 129U) {
                    angle = func_8005B36C(*(s16 *)(second + 2), *(s16 *)(second + 6),
                                          *(s16 *)(coordinate - 4), *(s16 *)coordinate);
                    result = 0;
                    if ((s32)((angle - ((u32)second[0x399] << 7)) & 255) < 32)
                        return result;
                    index++;
                    goto advance;
                } else {
                    angle = func_8005B36C(*(s16 *)(second + 2), *(s16 *)(second + 6),
                                          *(s16 *)(coordinate - 4), *(s16 *)coordinate);
                    if ((s32)((((u32)second[0x399] << 7) - angle) & 255) < 32) {
fail:
                        __asm__ volatile("");
                        return 0;
                    }
                    index++;
                    goto advance;
                }
            }
        }
        index++;
advance:
        coordinate += 1000;
        row += 1000;
    } while ((u32)(index & 255) < 10);
    return 1;
}
