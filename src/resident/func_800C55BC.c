#include "common.h"

extern u32 D_800C55B8;

u32 func_800C55BC(s32 interval)
{
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    register u32 *slot __asm__("$8") = &D_800C55B8;
    register u32 previous __asm__("$2");
    register u32 fallback __asm__("$1");

    __asm__("" : "=r"(slot) : "0"(slot));
    /* The original uses trapping subtraction before it selects the update. */
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "addi $1,%2,-1\n\t"
        "blez $1,.Lcutoff\n\t"
        "lw %0,0(%1)\n\t"
        "sll $1,%2,1\n\t"
        "jr $31\n\t"
        "sw $1,0(%1)\n"
        ".Lcutoff:\n\t"
        ".set reorder"
        : "=r"(previous) : "r"(slot), "r"(interval) : "memory");
    fallback = 0xFFFFFFU;
    *slot = fallback;
    return previous;
#else
    u32 previous;
    if (interval == (-2147483647 - 1))
        __builtin_trap();
    previous = D_800C55B8;
    D_800C55B8 = interval > 1 ? (u32)interval << 1 : 0xFFFFFFU;
    return previous;
#endif
}
