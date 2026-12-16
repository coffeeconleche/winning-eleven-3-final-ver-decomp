#include "common.h"

/* Existing storage views; table extent and complete record layouts unknown. */
extern u8 D_8010C330[];
extern u8 *scratch2F4 __asm__("0x1F8002F4");

/* For the pinned GCC 2.7.2 profile, the old compiler's HI/LO-resident
 * union projects HI through words.low. The initialized x constraint keeps
 * the signed product in HI/LO. Other compilers use the ordinary high word. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
#define RECIPROCAL_HIGH(n, m) ({ \
    union { long long full; struct { u32 low; s32 high; } words; } product; \
    register s32 high __asm__("$13"); \
    product.full = (long long)(n) * (m); \
    __asm__("" : : "x"(product.full)); \
    high = (s32)product.words.low; \
    __asm__("" : : "r"(high)); \
    high; \
})
#else
#define RECIPROCAL_HIGH(n, m) ((s32)(((long long)(n) * (m)) >> 32))
#endif

s32 func_80053D34(u8 *actor)
{
    u8 *record = actor;
    u32 own = record[0x3A4];
    register u32 other __asm__("$5") = scratch2F4[0x3A4];
    u32 difference = (u8)(other - own);
    register s32 size __asm__("$10");
    register s16 *cursor __asm__("$6");
    s32 numeratorSign;
    s32 lower;
    register u32 word __asm__("$2");
    s32 index;
    register s32 quotient __asm__("$2");
    register s32 reciprocal __asm__("$11");

    /* Gate on the wrapped byte difference before testing signed thresholds. */
    if (difference > 128) {
        register s32 reverse __asm__("$2") = (u8)(own - other);
        if (reverse >= 64) {
            return 0;
        }
        index = 1;
    } else if ((s32)difference >= 64) {
        return 0;
    } else {
        index = 1;
    }

    /* Both height bounds use the signed /180 reciprocal sequence. */
    reciprocal = (s32)0xB60B60B7U;
    word = *(u32 *)(D_8010C330 + record[0x392] * 12 + record[0x398] * 264);
    word >>= 11;
    word &= 127;
    size = word + 100;
    cursor = (s16 *)0x1F800002;
    {
        s32 scaled = size * 512;
        lower = -scaled;
    }
    numeratorSign = lower >> 31;
    do {
        s32 height;
        s32 productHigh;

        productHigh = RECIPROCAL_HIGH(lower, reciprocal);
        height = cursor[0x26];
        quotient = ((productHigh + lower) >> 7) - numeratorSign;
        if (quotient < height) {
            s32 upper = -(size * 320);
            productHigh = RECIPROCAL_HIGH(upper, reciprocal);
            quotient = (productHigh + upper) >> 7;
            upper >>= 31;
            quotient -= upper;
            if (height < quotient) {
                register u32 firstMotion __asm__("$2") = *(u32 *)(record + 8);
                register u32 firstStep __asm__("$14");
                /* Motion deltas and squared distances use the low 32 bits. */
                firstStep = firstMotion * (u32)index;
                {
                    register u32 secondMotion __asm__("$2") = *(u32 *)(record + 0x10);
                    register u32 secondStep __asm__("$5") = secondMotion * (u32)index;
                    register s32 first __asm__("$2") =
                        (s32)((u32)*(s16 *)(record + 2) + firstStep - (u32)cursor[0x1A]);
                    register u32 square __asm__("$4") = (u32)first * (u32)first;
                    register s32 second __asm__("$2") =
                        (s32)((u32)*(s16 *)(record + 6) + secondStep - (u32)cursor[0x32]);
                    register u32 secondSquare __asm__("$3") = (u32)second * (u32)second;

                    if ((s32)(square + secondSquare) < 0x9000) {
                        return 1;
                    }
                }
            }
        }
        index++;
        cursor++;
    } while (index < 8);
    return 0;
}
