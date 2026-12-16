#include "common.h"

/* Interpolate between adjacent Q12 pitch scales. The PsyQ build retains
 * the running product in HI:LO across loop iterations.
 */
#if defined(__mips__) && defined(_PSYQ) && __GNUC__ == 2
u32 func_800C4AA8(u32 value, u32 position)
{
    register u32 scale asm("$3") = 0x103b;
    register u32 lower asm("$8");
    register s32 i asm("$6");
    register s32 steps asm("$7");
    register u32 upper asm("$9");
    register u32 residual asm("$2");
    u32 saved;

    asm("" : "=r"(scale) : "0"(scale));
    upper = value * scale;
    lower = value << 12;
    i = 0;
    steps = position >> 5;
    position &= 31;
    saved = upper;
    if (steps != 0) {
        register u32 product, low;
        asm("" : "=r"(scale) : "0"(scale));
        {
            long long pair = (long long)(s32)value * (s32)scale;
            asm volatile("" : : "x"(pair));
        }
        do {
            /* No intervening multiplication has replaced the previous LO. */
            asm volatile("" : "=l"(low));
            lower = low;
            {
                register u32 bits asm("$2") = (((scale << 6) + scale) << 4) - scale;
                bits <<= 2;
                asm("" : "=r"(bits) : "0"(bits), "r"(lower));
                scale = bits - scale;
            }
            asm("" : "=r"(scale) : "0"(scale), "r"(lower));
            scale >>= 12;
            product = value * scale;
            i++;
            asm("" : "=r"(i) : "0"(i));
            upper = product;
            saved = upper;
        } while (i < steps);
    }
    asm("" : : "m"(saved));
    upper = saved;
    asm("" : : "r"(upper));
    residual = (upper - lower) >> 5;
    upper = residual * position;
    asm("" : : "r"(upper));
    return (lower + upper) >> 12;
}
#else
u32 func_800C4AA8(u32 value, u32 position)
{
    u32 scale = 0x103b;
    u32 lower = value << 12;
    u32 upper = value * scale;
    u32 steps = position >> 5;

    while (steps != 0) {
        lower = upper;
        scale = (scale * 4155U) >> 12;
        upper = value * scale;
        steps--;
    }

    return (lower + ((upper - lower) >> 5) * (position & 31)) >> 12;
}
#endif
