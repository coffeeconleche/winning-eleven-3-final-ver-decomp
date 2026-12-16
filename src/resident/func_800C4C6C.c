#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define NATIVE_REG(reg) __asm__(reg)
#define KEEP(statement) statement
#define SCAN_SHIFT(o, v, n) __asm__("srav %0,%1,%2" : "=r"(o) : "r"(v), "r"(n))
#define BASE_SHIFT(o, n) __asm__("sllv %0,%1,%2" : "=r"(o) : "r"(one), "r"(n))
#else
#define NATIVE_REG(reg)
#define KEEP(statement) ((void)0)
#define SCAN_SHIFT(o, v, n) ((o) = (v) >> ((u32)(n) & 31U))
#define BASE_SHIFT(o, n) ((o) = 1U << ((u32)(n) & 31U))
#endif

u32 func_800C4C6C(u32 first, u32 fine, u32 input)
{
    u32 firstWord = first;
    u32 targetWord = input;
    u32 raw = input;
    register u32 inverse NATIVE_REG("$6");
    s32 highest;
    register s32 scan NATIVE_REG("$10");
    u32 bitWord;
    s32 relative;
    u32 base;
    u32 factor;
    register u32 target NATIVE_REG("$6");
    register s32 band NATIVE_REG("$10");
    register s32 slot NATIVE_REG("$2");
    u32 current;
    u32 one;
    s32 coarse;
    s32 remainder;

    KEEP(__asm__("" : "=r"(raw) : "0"(raw), "r"(targetWord)));
    /* Find the highest set bit of the input halfword. */
    inverse = ~raw;
    highest = 0;
    scan = 15;
    inverse = (u16)inverse;
    SCAN_SHIFT(bitWord, inverse, scan);
scan_loop:
    KEEP(__asm__("" : "=r"(bitWord) : "0"(bitWord)));
    if (bitWord & 1U)
        goto next_bit;
    highest = scan;
    goto scan_done;
next_bit:
    --scan;
    SCAN_SHIFT(bitWord, inverse, scan);
    if (scan >= 0)
        goto scan_loop;
scan_done:
    /* Search 48 bands of 32 intervals using unsigned fixed-point bounds. */
    relative = highest - 12;
    one = 1;
    BASE_SHIFT(base, highest);
    KEEP(__asm__("" : "=r"(base) : "0"(base)));
    factor = 0x1000;
    band = 0;
    target = (u16)targetWord;
    KEEP(__asm__("" : "=r"(factor) : "0"(factor)));
    current = (s32)base * (s32)factor;
    do {
        u32 start;
        u32 prefix;
        register u32 limit NATIVE_REG("$3");
        register u32 gap NATIVE_REG("$2");
        u32 lower;
        u32 increment;
        u32 upper;
        s32 segment;
        s32 bandStart;

        /* The shift/add sequence below scales the factor by 4155. */
        prefix = (((factor << 6) + factor) * 16U - factor) * 4U;
        start = current;
        KEEP(__asm__("" : "=r"(prefix), "=r"(start) : "0"(prefix), "1"(start)));
        factor = prefix - factor;
        factor >>= 12;
        current = (s32)base * (s32)factor;
        segment = 0;
        bandStart = band << 5;
        KEEP(__asm__("" : : "r"(segment), "r"(bandStart)));
        lower = 0;
        KEEP(__asm__("" : "=l"(current) : "0"(current), "r"(segment), "r"(bandStart), "r"(lower)));
        limit = current;
        KEEP(__asm__("" : : "r"(limit)));
        gap = limit - start;
        increment = gap >> 5;
        upper = increment;
        do {
            u32 lowBound = start + lower;
            register u32 highBound NATIVE_REG("$3") = start + upper;
            KEEP(__asm__("" : "=r"(lowBound), "=r"(highBound) : "0"(lowBound), "1"(highBound)));
            if (target >= (lowBound >> 12) && target < (highBound >> 12)) {
                slot = bandStart + segment;
                goto pack;
            }
            upper += increment;
            ++segment;
            lower += increment;
        } while (segment < 32);
        ++band;
        current = (s32)base * (s32)factor;
    } while (band < 48);

    /* Saturate the fine index when no interval covers the input. */
    slot = 0x600;
pack:
    /* Quotient and remainder select the high and low parts of the word. */
    {
        s32 biased = slot;
        s32 q;
        register u32 scale NATIVE_REG("$4");
        u32 adjustment;
        register u32 high NATIVE_REG("$2");
        u32 low;
        if (slot < 0)
            biased = slot + 127;
        q = biased >> 7;
        scale = (u32)q << 7;
        remainder = slot - scale;
        high = (u16)firstWord + (u32)q;
        adjustment = (u32)relative * 12U;
        high += adjustment;
        low = (u16)fine + (u32)remainder;
        return (high << 8) | low;
    }
}

#undef BASE_SHIFT
#undef SCAN_SHIFT

#undef KEEP
#undef NATIVE_REG
