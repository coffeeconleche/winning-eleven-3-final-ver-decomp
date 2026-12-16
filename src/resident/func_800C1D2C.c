#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern volatile u16 *D_800D558C;
extern u32 D_800D55B4;

u32 func_800C1D2C(u32 index, s32 mode)
{
    volatile u16 *base = D_800D558C;
    register unsigned long address REG("a0") = index * 2U + (unsigned long)base;
    register s32 direct REG("v0");
    register u32 word REG("a0");
    register u32 result REG("v0");

#ifdef __mips__
    /* Materialize the compare sentinel after the address calculation. */
    __asm__("" : : "r"(address) : "v0");
#endif
    direct = -1;
    __asm__("" : "=r"(address) : "0"(address), "r"(direct));
    word = *(volatile u16 *)address;
    if (mode != direct) {
        register u32 count REG("v0") = D_800D55B4;

#if defined(_PSYQ) && defined(__mips__)
        /* The original jump carries the shift in its delay slot. */
        __asm__ volatile(
            ".set noreorder\n"
            "j .L_800C1D2C_return\n"
            "sllv %0,%1,%2\n"
            ".set reorder"
            : "=r"(result)
            : "r"(word), "0"(count));
#else
        return word << (count & 31U);
#endif
    }
    /* The shift path jumps over this copy into the return register. */
    KEEP(word);
    result = word;
#if defined(_PSYQ) && defined(__mips__)
    /* Both paths arrive here with the return word in v0. */
    __asm__ volatile(".L_800C1D2C_return:" : "=r"(result) : "0"(result));
#endif
    return result;
}
