#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

extern volatile u16 *D_800D558C;

void func_800C4DF8(s32 index, u16 *destination)
{
    unsigned long base = (unsigned long)D_800D558C;
    u32 offset = (u32)index * 16U;
    register unsigned long address REG("a0") = offset + base;
    /* The register view has a 16-byte stride and a halfword at +0xC. */
    *destination = *(volatile u16 *)(address + 0xC);
}
