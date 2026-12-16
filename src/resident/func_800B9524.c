#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
extern u32 D_800D3C98;

u32 func_800B9524(u32 value)
{
    register unsigned long address REG("v1") = (unsigned long)&D_800D3C98;
    u32 previous;

    previous = *(u32 *)address;
    /* Preserve the original rebased store and its +0x30 displacement. */
    address -= 0x30;
    KEEP(address);
    *(u32 *)(address + 0x30) = value;
    return previous;
}
