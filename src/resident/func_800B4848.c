#include "common.h"

extern u32 func_800ACFB4(u32 selector);

s32 func_800B4848(void)
{
    return func_800ACFB4(0xF2000001U);
}
