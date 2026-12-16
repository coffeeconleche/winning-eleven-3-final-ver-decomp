#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

extern volatile u16 *D_800D558C;
extern u32 D_800D55B4;

void func_800C1C44(u32 index, u32 value, u32 shifted)
{
    register unsigned long offset REG("v0") = index * 2U;

    if (shifted == 0) {
        register unsigned long base REG("v1") = (unsigned long)D_800D558C;
        offset += base;
        *(volatile u16 *)offset = value;
    } else {
        register unsigned long base REG("a0") = (unsigned long)D_800D558C;
        register u32 shift REG("v1");
        register u32 word REG("v1");

        shift = D_800D55B4;
        offset += base;
#if defined(_PSYQ) && defined(__mips__)
        /* SRLV uses the low five bits of the count. */
        __asm__("srlv %0,%1,%2" : "=r"(word) : "r"(value), "0"(shift), "r"(offset));
#else
        word = value >> (shift & 31U);
#endif
        *(volatile u16 *)offset = word;
    }
}
