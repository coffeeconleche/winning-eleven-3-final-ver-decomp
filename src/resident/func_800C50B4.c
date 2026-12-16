#include "common.h"

extern s32 func_800C53D8(void);
extern u32 func_800C546C(void);

s32 func_800C50B4(u32 mode)
{
    s32 result;

    if (mode == 0)
        result = func_800C53D8();
    else
        result = (func_800C546C() >> 24) & 1;
    return result;
}
