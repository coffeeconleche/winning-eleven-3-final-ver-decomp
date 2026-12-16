#include "common.h"

extern s32 D_800D4EF4;

s32 func_800BB218(s32 value)
{
    s32 previous = D_800D4EF4;
    D_800D4EF4 = value;
    return previous;
}
