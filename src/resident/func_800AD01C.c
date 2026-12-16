#include "common.h"

extern volatile u32 *D_800CEA44;
extern u32 D_800CEA4C[];

s32 func_800AD01C(u32 selector)
{
    u32 offset = (u16)selector * 4U;
    volatile u32 *registers = D_800CEA44;
    u32 mask = *(u32 *)((u8 *)D_800CEA4C + offset);

    registers[1] &= ~mask;
    return 1;
}
