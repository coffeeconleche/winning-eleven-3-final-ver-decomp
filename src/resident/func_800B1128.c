#include "common.h"

#if defined(__mips__) && __GNUC__ == 2
#define WE3_RETAIL_LZ_SCHEDULING 1
#define LZ_REGISTER(reg) __asm__(reg)
#else
#define LZ_REGISTER(reg)
#endif

#if defined(__mips__)
typedef u32 TableAddress;

/* LZCS receives the source word. Wait two instructions before reading
 * LZCR, which counts leading bits equal to the sign bit. */
#define READ_LEADING_SIGN_BITS(result, input) \
    __asm__ volatile(".set noreorder\nmtc2 %1,$30\nnop\nnop\nmfc2 %0,$31\n.set reorder" \
                     : "=r"(result) : "r"(input) : "memory")
#else
#include <stdint.h>
typedef uintptr_t TableAddress;

static s32 count_leading_sign_bits(u32 input)
{
    u32 bits = (input >> 31) ? ~input : input;
    s32 count = 32;

    while (bits != 0) {
        --count;
        bits >>= 1;
    }
    return count;
}

#define READ_LEADING_SIGN_BITS(result, input) ((result) = count_leading_sign_bits(input))
#endif

extern s16 D_800CEBE4[];

u32 func_800B1128(u32 input)
{
    s32 leading;
    register s32 limit LZ_REGISTER("$1");
    register s32 evenLeading LZ_REGISTER("$10");
    register s32 scale LZ_REGISTER("$9");
    register s32 shift LZ_REGISTER("$11");
    register s32 normalized LZ_REGISTER("$12");
    register s32 entry LZ_REGISTER("$13");
#ifdef WE3_RETAIL_LZ_SCHEDULING
    register u32 parity __asm__("$8");
    register u32 result __asm__("$2");
#endif

    READ_LEADING_SIGN_BITS(leading, input);
    limit = 32;
    if (leading != limit) {
#ifdef WE3_RETAIL_LZ_SCHEDULING
        /* Keep the count check's delay slot empty. Retail computes parity
         * here, then uses only the even count for the lookup and scale. */
        __asm__ volatile(".Lroot_nonzero:" : : : "memory");
        parity = leading & 1;
        __asm__("" : : "r"(parity));
#endif
        limit = ~1;
        evenLeading = leading & limit;

#ifdef WE3_RETAIL_LZ_SCHEDULING
        /* Keep the even count ahead of the scale literal. The bound
         * temporaries preserve the handwritten register allocations. */
        __asm__("" : "=r"(evenLeading) : "0"(evenLeading));
        scale = 31;
        __asm__("sub %0,%0,%2" : "=r"(scale) : "0"(scale), "r"(evenLeading));
        scale >>= 1;

        /* The right-shift entry also fills the left path's branch delay
         * slot. The early-clobber outputs keep both input words intact. */
        __asm__ volatile(
            ".set noreorder\n"
            "addi %1,%3,-24\n"
            "bltz %1,.Lroot_shift_right\n"
            "nop\n"
            "sllv %0,%2,%1\n"
            "b .Lroot_index\n"
            ".Lroot_shift_right:\n"
            "addiu %1,$0,24\n"
            "sub %1,%1,%3\n"
            "srav %0,%2,%1\n"
            ".Lroot_index:\n"
            "addi %0,%0,-64\n"
            ".set reorder"
            : "=&r"(normalized), "=&r"(shift) : "r"(input), "r"(evenLeading));
#else
        scale = (31 - evenLeading) >> 1;
        shift = evenLeading - 24;
        if (shift >= 0) {
            normalized = (s32)(input << ((u32)shift & 31U));
        } else {
            u32 signMask = 0U - (input >> 31);
            u32 count = (u32)(24 - evenLeading) & 31U;
            normalized = (s32)(((input ^ signMask) >> count) ^ signMask);
        }
        normalized -= 64;
#endif

        entry = *(const s16 *)((TableAddress)D_800CEBE4 + (TableAddress)normalized * 2U);
#ifdef WE3_RETAIL_LZ_SCHEDULING
        __asm__ volatile("sllv %0,%0,%2" : "=r"(entry) : "0"(entry), "r"(scale));
        result = (u32)entry >> 12;
        /* The normal leaf return exits here. GCC supplies the separate
         * zero-path return below, where GAS schedules the zero literal. */
        __asm__ volatile(
            ".set noreorder\n"
            "jr $31\n"
            "nop\n"
            ".set reorder" : : "r"(result));
#else
        return ((u32)entry << ((u32)scale & 31U)) >> 12;
#endif
    }
#ifdef WE3_RETAIL_LZ_SCHEDULING
    __asm__ volatile("addiu %0,$0,0" : "=r"(leading));
    return (u32)leading;
#else
    return 0;
#endif
}

#undef READ_LEADING_SIGN_BITS
#undef LZ_REGISTER
#undef WE3_RETAIL_LZ_SCHEDULING
