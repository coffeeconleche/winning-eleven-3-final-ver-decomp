#include "common.h"

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern volatile u32 D_800D55C0;

void func_800C3F88(u32 mode)
{
    u32 one = 1;
    /* Reuse the compare constant on the set path. */
    KEEP(one);
    if (mode == one)
        D_800D55C0 = 0;
    else
        D_800D55C0 = one;
}
