#include "types.h"

extern u8 D_8010C1D8[];
extern u8 D_8010C32E[];
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_80065440(u8 *, u32, u32, u32);

/* Partial views of 1,000-byte records; field meanings are provisional.
 * The helper calls can change record contents, so coordinates and side bytes
 * are read again at their observed points. Empty register constraints bind
 * initialized values. The three assembler-mode pairs allow a compiler-made
 * zero move in the branch delay slot: each exit predicate is already zero
 * on its taken path. */
s32 func_80066150(u8 *first, u8 *second)
{
    s32 second_z;
    register s32 abs_second_z __asm__("a3");
    s32 first_x;
    register s32 first_z __asm__("t0");
    s32 second_x;
    register s32 absolute __asm__("v0");
    s32 dz;
    s32 later_first_z;
    s32 later_second_z;
    s32 dx;
    u32 distance;
    s16 offset;
    s32 test;
    u32 angle;
    u32 difference;
    u32 extra;
    u32 table_index;
    u32 side;
    s32 result;

    if (first == second)
        goto fail;
    if (D_8010C1D8[0] != 0)
        return 0;
    {
        register s32 z __asm__("v0") = 0;
        __asm__ volatile("" : "=r"(z) : "0"(z));
    }
    second_z = *(s16 *)(second + 6);
    abs_second_z = second_z;
    if (second_z < 0)
        abs_second_z = -abs_second_z;
    if (abs_second_z >= 7681)
        goto fail;
    if (abs_second_z < 4852) {
        result = 0;
        goto fastout;
    }
    {
        register s32 z __asm__("v0") = 0;
        __asm__ volatile("" : "=r"(z) : "0"(z));
    }
    first_x = *(s16 *)(first + 2);
    absolute = first_x;
    if (first_x < 0)
        absolute = -absolute;
    {
        s32 pred = (absolute < 9187);

        __asm__ volatile(".set\tnoreorder");
        if (!pred)
            return pred;
        {
            register s32 z __asm__("v0") = 0;
            __asm__ volatile(".set\treorder" : "=r"(z) : "0"(z));
        }
    }
    first_z = *(s16 *)(first + 6);
    dz = first_z - second_z;
    absolute = dz;
    if (dz < 0)
        absolute = -absolute;
    {
        s32 pred = (absolute < 5633);

        __asm__ volatile(".set\tnoreorder");
        if (!pred)
            return pred;
        {
            register s32 z __asm__("v0") = 0;
            __asm__ volatile(".set\treorder" : "=r"(z) : "0"(z));
        }
    }
    second_x = *(s16 *)(second + 2);
    absolute = second_x;
    if (second_x < 0)
        absolute = -absolute;
    if (absolute >= 10211)
        goto fail;
    dx = first_x - second_x;
    /* Prior bounds make both signed squares and their sum fit signed32. */
    dx = dx * dx;
    dz = dz * dz;
    distance = dx + dz;
    if (distance > 0x4000000U)
        return 0;
    {
        s32 pred = (distance > 0x8FFFFU);

        __asm__ volatile(".set\tnoreorder");
        if (!pred)
            return pred;
        {
            s32 z = 0;
            __asm__ volatile(".set\treorder" : "=r"(z) : "0"(z));
        }
    }
    side = first[0x399];
    absolute = first_z;
    if (first_z < 0)
        absolute = -absolute;
    offset = -768;
    if (abs_second_z < absolute)
        offset = 768;
    if (side == 0) {
        test = second_x - offset < first_x;
    } else {
        test = first_x < second_x + offset;
    }
    if (test)
        return 0;
    angle = func_8005B36C(*(s16 *)(first + 2), *(s16 *)(first + 6),
                         *(s16 *)(second + 2), *(s16 *)(second + 6));
    if ((func_80065440(first, angle & 255, 8, distance) & 255) == 0)
        return 0;
    {
        register s32 x1 __asm__("a0") = *(s16 *)(first + 2);
        s32 z1 = *(s16 *)(first + 6);
        s32 z2 = *(s16 *)(second + 6);
        register s32 x2 __asm__("a2") = *(s16 *)(second + 2);

        later_first_z = z1;
        later_second_z = z2;
        absolute = later_first_z - later_second_z;
        difference = absolute;
        if (absolute < 0) {
            difference = -difference;
        }
        angle = func_8005B36C(x1, later_first_z, x2, later_second_z);
    }
    angle = func_8005B7CC((first[0x399] << 7) & 128, angle & 255, 32);
    /* The reread halfwords may differ by 65535. Widen before squaring,
     * then retain the low word passed to the helper. */
    if ((func_80065440(first, angle & 255, 16,
                      (u32)((long long)(s32)difference * (s32)difference)) & 255) != 0)
        goto classify;
fail:
    return 0;
classify:
    extra = 0;
    if (difference >= 4225)
        extra = 32;
    else if (difference >= 2817)
        extra = 16;
    else if (difference >= 2113)
        extra = 8;
    else if (difference >= 1690)
        extra = 4;
    {
        u8 *rsecond = second;
        u32 dist = ((distance * 3U) >> 1) + 0x900000U;

        {
            u32 h = (first[0x399] << 7) & 128;
            u32 n = first[0x392];
            u32 u = first[0x398];

            table_index = n * 12 + u * 264;
            {
                u32 q = *(u16 *)(D_8010C32E + table_index);
                u32 threshold;

                threshold = extra + 33;

                result = (func_80065440(rsecond, h, (threshold - (q & 15)) & 255,
                                        dist) & 255) != 0;
                goto fastout;
            }
        }
    }
fastout:
    return result;
}
