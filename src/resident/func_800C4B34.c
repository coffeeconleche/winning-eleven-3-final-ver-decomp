#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define NATIVE_REG(reg) __asm__(reg)
#define KEEP(statement) statement
/* Each MULT clobbers HI and supplies a block-local LO output. The MFLO
 * reads are explicitly ordered inside this uninterrupted product sequence. */
#define PRODUCT_BEGIN(state, lhs, rhs) \
    do { u32 low; \
    __asm__ volatile("mult %1,%2" : "=l"(low) : "r"(lhs), "r"(rhs) : "hi"); \
    } while (0)
#define PRODUCT_LOW(out, state, before1, before2) \
    __asm__ volatile("mflo %0" : "=r"(out) : "r"(before1), "r"(before2))
#else
#define NATIVE_REG(reg)
#define KEEP(statement) ((void)0)
#define PRODUCT_BEGIN(state, lhs, rhs) ((state) = (u32)((long long)(s32)(lhs) * (s32)(rhs)))
#define PRODUCT_LOW(out, state, before1, before2) ((out) = (state))
#endif

u16 func_800C4B34(u32 first, u32 firstFine, u32 second, u32 secondFine)
{
    s32 start = ((u32)(u16)first << 7) + (u16)firstFine;
    s32 end = ((u32)(u16)second << 7) + (u16)secondFine;
    s32 delta = end - start;
    s32 distance = delta < 0 ? -delta : delta;
    register s32 quotient NATIVE_REG("$3");
    s32 step;
    register s32 triple NATIVE_REG("$2");
    register s32 remainder NATIVE_REG("$3");
    register u32 scaled NATIVE_REG("$2");
    u32 seed;
    u32 base;
    u32 factor;
    u32 previous;
    volatile u32 product;
    u32 current;
    u32 fine;
    s32 count;
    register s32 i NATIVE_REG("$5");
    register s32 magnitude NATIVE_REG("$2");
    u32 result;

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
    {
        union { long long full; struct { s32 high; u32 low; } words; } reciprocal;
        register s32 high NATIVE_REG("$9");
        s32 sign;
        register s32 top NATIVE_REG("$3");
        reciprocal.full = (long long)distance * 0x2AAAAAABLL;
        KEEP(__asm__("" : : "x"(reciprocal.full)));
        sign = distance >> 31;
        high = reciprocal.words.high;
        KEEP(__asm__("" : : "r"(high), "r"(sign)));
        top = high >> 8;
        quotient = top - sign;
    }
#else
    quotient = distance / 0x600;
#endif
    KEEP(__asm__("" : "=r"(quotient) : "0"(quotient)));
    step = quotient;
    triple = step * 0x600;
    remainder = distance - triple;
    /* Negative distances round up to the preceding group boundary. */
    if (delta >= 0) {
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
        seed = 0x1000U;
        __asm__("sllv %0,%1,%2" : "=r"(scaled) : "0"(seed), "r"(step));
#else
        scaled = 0x1000U << ((u32)step & 31U);
#endif
    } else {
        s32 group = 0x600;
        if (remainder != 0) {
            ++step;
            remainder = group - remainder;
        }
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
        seed = 0x1000U;
        __asm__("srav %0,%1,%2" : "=r"(scaled) : "0"(seed), "r"(step));
#else
        scaled = 0x1000U >> ((u32)step & 31U);
#endif
    }
    KEEP(__asm__("" : "=r"(scaled) : "0"(scaled)));
    /* Store the upper endpoint in the original 8-byte frame. */
    base = (u16)scaled;
    KEEP(__asm__("" : "=r"(base) : "0"(base)));
    factor = 0x103B;
    PRODUCT_BEGIN(current, base, factor);
    previous = base << 12;
    i = 0;
    magnitude = remainder;
    if (remainder < 0)
        magnitude = -magnitude;
    count = (u32)magnitude >> 5;
    fine = (u32)magnitude & 31U;
    {
        register u32 ready NATIVE_REG("$9");
        PRODUCT_LOW(ready, current, fine, count);
        product = ready;
    }
    if (count != 0) {
        s32 more;
        PRODUCT_BEGIN(current, base, factor);
        do {
            u32 prefix;
            register u32 ready NATIVE_REG("$9");

            KEEP(__asm__("" : "=r"(factor) : "0"(factor)));
            /* Scale by 4155 and carry the earlier low product forward. */
            prefix = (((factor << 6) + factor) * 16U - factor) * 4U;
            PRODUCT_LOW(previous, current, prefix, factor);
            factor = prefix - factor;
            KEEP(__asm__("" : "=r"(factor) : "0"(factor)));
            factor >>= 12;
            PRODUCT_BEGIN(current, base, factor);
            ++i;
            more = i < count;
            PRODUCT_LOW(ready, current, more, i);
            product = ready;
        } while (more);
    }
    {
        register u32 saved NATIVE_REG("$9") = product;
        register u32 addend NATIVE_REG("$9");
        register u32 subtotal NATIVE_REG("$2");
        subtotal = saved - previous;
        addend = (s32)(subtotal >> 5) * (s32)fine;
        subtotal = previous + addend;
        result = subtotal >> 12;
    }
    /* The pitch field saturates at 14 bits. */
    if (result >= 0x4000)
        result = 0x3FFF;
    return (u16)result;
}

#undef PRODUCT_LOW
#undef PRODUCT_BEGIN
#undef KEEP
#undef NATIVE_REG
