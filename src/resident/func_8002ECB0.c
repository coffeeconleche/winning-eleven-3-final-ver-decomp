#include "common.h"

extern u8 D_800FF748[];
extern u8 D_8010C328[];
extern s16 D_800C6C98[];
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_80067860(u32, s32, s32, u32, u32, u32);

/* Matching-only GCC 2.7.2.SN16.3.7.0003 value view. The retained x
 * constraint keeps the initialized full product in HI/LO. In this exact
 * compiler context the first scalar projection emits MFHI; this is not
 * ordinary little-endian C field order. Removing the product constraints
 * can spill the pair and make that projection read the low word instead.
 * Verify the emitted producer/read and all LO lifetimes after changes.
 * The guarded fallback uses ordinary n % 24U. For every u32 n, the correct
 * arithmetic is h=((u64)n*0xAAAAAAABU)>>32, q=h>>4, r=n-q*24U.
 */
typedef union {
    unsigned long long full;
    struct { u32 high, low; } words;
} ECB0MatchingProduct;

u32 func_8002ECB0(u8 *input, u32 initialAngle, u32 range)
{
    register u8 *actor __asm__("$19") = input;
    u8 *scratch;
    u8 direction;
    register u32 angle __asm__("$20") = initialAngle;
    s32 extra;
    s32 x;
    register u32 folded __asm__("$5");
    u32 special;
    s32 pass;
    s32 step;
    s32 candidate;
    u8 *other;
    u8 *player_base;
    s32 dx;
    s32 dz;
    u32 distance;
    u8 *reference;
    u32 desired;
    s32 tolerance;
    u32 delta;

    scratch = (u8 *)0x1F800000;
    x = *(s16 *)(actor + 2);
    if (actor[0x399]) {
        if (-x < 0x1991) extra = 0;
        else goto extra_table;
    } else if (x >= 0x1991) {
extra_table:
        extra = D_800C6C98[*(u32 *)((u32)D_8010C328 + actor[0x392] * 12U + actor[0x398] * 264U) & 15];
    } else extra = 0;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    {
        u32 range_low = range * range;
        register u32 angle_argument __asm__("$7");
        register u32 tolerance_byte __asm__("$2");
        u32 side_argument;
        s32 x_argument;
        s32 z_argument;
        __asm__("");
        angle_argument = angle & 255;
        {
            register s32 extra_view __asm__("$8") = extra;
            __asm__("" : : "r"(extra_view));
            side_argument = actor[0x399];
            __asm__("" : "=r"(side_argument) : "0"(side_argument));
            x_argument = *(s16 *)(actor + 2);
            z_argument = *(s16 *)(actor + 6);
            __asm__("" : "=r"(extra_view) : "0"(extra_view), "r"(x_argument), "r"(z_argument));
            tolerance_byte = (extra_view + 16) & 255;
            side_argument ^= 1;
        }
        __asm__("" :  : "l"(range_low), "r"(side_argument));
        func_80067860(side_argument, x_argument, z_argument, angle_argument, tolerance_byte,
            ({
                register u32 range_square __asm__("$8");
                __asm__("");
                range_square = range_low;
                __asm__("" :  : "r"(range_square));
                range_square;
            }));
    }
    {
        u8 *sentinel_base = scratch;
        u32 sentinel_offset = (actor[0x399] ^ 1U) * 2U;
        if (*(u8 *)((u32)sentinel_base + sentinel_offset + 0x322U) == 255) return angle & 255;
    }
    {
        register u32 negative_word __asm__("$3") = 0U - angle;
        if ((negative_word & 255) < 129)
            folded = negative_word & 127;
        else
            folded = angle & 127;
    }
    x = *(s16 *)(actor + 2);
    if (actor[0x399]) {
        if (-x < -0x1FE1) {
            special = 0;
            __asm__("" :  : "r"(actor));
            goto ordinary;
        }
    } else if (x < -0x1FE1) { special = 0; goto ordinary; }
    x = *(s16 *)(actor + 2);
    if (actor[0x399]) {
        if (-x >= 0x23E2) {
            special = 0;
            __asm__("" : "=r"(actor) : "0"(actor));
            goto ordinary;
        }
    } else if (x >= 0x23E2) { special = 0; goto ordinary; }
    {
        u32 side = actor[0x399];
        register u32 in_window __asm__("$2");
        if (side == 0) {
            in_window = (folded - 32) & 255;
            in_window = in_window < 49;
            if (in_window) goto reflect_angle;
        }
        special = 0;
        if (side != 1) goto ordinary;
        in_window = (folded - 48) & 255;
        in_window = in_window < 49;
        if (!in_window) goto last_window_failed;
reflect_angle:
        {
            u32 scaled_side = actor[0x399];
            register u32 angle_byte __asm__("$3");
            s32 axis_delta;
            s32 reflection;
            register s32 quotient_word __asm__("$2");
            register u32 turn_test __asm__("$2");
            special = 1;
            angle_byte = angle & 255;
            scaled_side *= 128U;
            __asm__("" : "=r"(scaled_side) : "0"(scaled_side));
            axis_delta = (s32)scaled_side - (s32)angle_byte;
            reflection = axis_delta + 256;
            quotient_word = reflection / 256;
            __asm__("" :  : "r"(quotient_word));
            {
                register s32 reflection_view __asm__("$3") = reflection;
                __asm__("" : : "r"(reflection_view));
                folded = reflection_view - quotient_word * 256;
            }
            {
                register u32 direction_word __asm__("$8") = 253;
                direction = direction_word;
            }
            turn_test = (folded & 255) < 129;
            if (turn_test) {
                register u32 direction_word __asm__("$8") = 3;
                direction = direction_word;
            }
        }
    }
ordinary:
    {
    __asm__("");
last_window_failed:
    pass = 0;
    step = 3;
    player_base = D_800FF748;
next_pass:
    candidate = 0;
next_candidate:
    {
        register u32 candidate_address __asm__("$2") = (actor[0x399] ^ 1U) * 2U + (u32)scratch + candidate;
        u32 candidate_id;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_DIVISION)
        ECB0MatchingProduct reciprocal_product;
        register u32 reciprocal_high __asm__("$8");
        register u32 quotient __asm__("$3");
        register u32 reciprocal_magic __asm__("$2");
#endif
        u32 remainder_word;
        candidate_id = *(u8 *)(candidate_address + 0x322U);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_DIVISION)
        reciprocal_magic = 0xAAAAAAABU;
        reciprocal_product.full = (unsigned long long)candidate_id * reciprocal_magic;
        __asm__("" :  : "x"(reciprocal_product.full));
        reciprocal_high = reciprocal_product.words.high;
        __asm__("" :  : "r"(reciprocal_high));
        quotient = reciprocal_high >> 4;
        __asm__("" :  : "r"(quotient));
        remainder_word = (candidate_id - quotient * 24U) & 255;
#else
        remainder_word = candidate_id % 24U;
#endif
        {
            register u32 record_offset __asm__("$16") = remainder_word * 1000U;
            register u8 *base_view __asm__("$8");
            __asm__("" :  : "r"(record_offset));
            base_view = player_base;
            __asm__("" : : "r"(base_view));
            other = base_view + record_offset;
        }
    }
    {
        u32 square_x;
        register u32 square_z __asm__("$3");
        __asm__("");
        dx = *(s16 *)(actor + 2);
        dx -= *(s16 *)(other + 2);
        {
            register u32 square_low __asm__("lo") = (u32)dx * (u32)dx;
            __asm__("" : "=l"(square_low) : "0"(square_low));
            square_x = square_low;
        }
        dz = *(s16 *)(actor + 6);
        dz -= *(s16 *)(other + 6);
        {
            register u32 square_low __asm__("lo") = (u32)dz * (u32)dz;
            __asm__("" :  : "l"(square_low));
            square_z = square_low;
        }
        __asm__("" :  : "r"(square_z));
        distance = func_800B1128(square_x + square_z) >> 8;
    }
    {
        register u32 projected_x_product __asm__("$9");
        register u32 projected_z_product __asm__("$3");
        u32 product_z_low;
        register s32 argument_x __asm__("$6");
        s32 argument_z;
        s32 reference_x;
        s32 reference_z;
        {
            u32 product_x_low = *(u32 *)(other + 8) * distance;
            __asm__("" : "=l"(product_x_low) : "0"(product_x_low));
            projected_x_product = product_x_low;
        }
        __asm__("" :  : "r"(projected_x_product));
        product_z_low = *(u32 *)(other + 16) * distance;
        __asm__("" :  : "l"(product_z_low));
        argument_x = *(u16 *)(other + 2);
        argument_z = *(u16 *)(other + 6);
        argument_x = (s16)((u32)argument_x + projected_x_product);
        reference = *(u8 **)(scratch + 0x2F4);
        reference_x = *(s16 *)(reference + 2);
        reference_z = *(s16 *)(reference + 6);
        __asm__("" :  : "r"(reference_x), "r"(reference_z));
        projected_z_product = product_z_low;
        __asm__("" :  : "r"(projected_z_product));
        argument_z = (u32)argument_z + projected_z_product;
        argument_z = (s16)argument_z;
        desired = func_8005B36C(reference_x, reference_z, argument_x, argument_z);
    }
    switch (distance) {
    case 0:
    case 1:
    case 2: tolerance = 18; break;
    case 3:
    case 4: tolerance = 16; break;
    case 5: tolerance = 14; break;
    default: tolerance = 12; break;
    }
    {
        register s32 extra_view __asm__("$8") = extra;
        s32 tolerance_word;
        __asm__("" : : "r"(extra_view));
        tolerance_word = tolerance + extra_view;
    delta = (desired - angle) & 255;
    if (delta >= 129) {
        u32 reverse_word = (angle - desired) & 255;
        reverse_word = reverse_word < (u32)tolerance_word;
        if (!reverse_word) goto candidate_failed;
        goto adjust;
    } else {
        u32 forward_test = delta < (u32)tolerance_word;
        if (forward_test) goto adjust;
    }
    }
candidate_failed:
    if (candidate == 1) return angle & 255;
    {
        u8 *sentinel_base = scratch;
        u32 sentinel_offset = (actor[0x399] ^ 1U) * 2U;
        if (*(u8 *)((u32)sentinel_base + sentinel_offset + 0x323U) == 255) return angle & 255;
    }
    candidate++;
    if (candidate < 2) goto next_candidate;
adjust:
    {
        register u32 special_view __asm__("$23") = special;
        __asm__("" : "=r"(special_view) : "0"(special_view));
        special = special_view;
    }
    if (special) {
        register u32 direction_word __asm__("$8") = direction;
        angle += direction_word;
    }
    else if (!(pass & 1)) angle += step;
    else angle -= step;
    pass++;
    step += 3;
    if (pass < 16) goto next_pass;
    return angle & 255;
    }
}
