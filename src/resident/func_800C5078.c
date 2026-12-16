#include "common.h"

extern s32 func_800C5344(void);
extern u32 func_800C546C(void);

s32 func_800C5078(u32 mode)
{
    s32 result;

    if (mode == 0)
        result = func_800C5344();
    else
        result = (func_800C546C() >> 29) & 1;
    return result;
}
