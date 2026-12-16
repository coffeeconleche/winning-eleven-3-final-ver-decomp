#include "common.h"

extern u8 *D_800CEA48;

s32 func_800AD050(u32 selector)
{
    s32 index = (u16)selector;

    if (index >= 3)
        return 0;
    *(u16 *)(D_800CEA48 + index * 16) = 0;
    return 1;
}
