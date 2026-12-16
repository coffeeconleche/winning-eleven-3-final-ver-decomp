#include "common.h"

extern volatile s32 D_800D3958;

s32 func_800B6F50(s32 mode)
{
    s32 previous = D_800D3958;

    D_800D3958 = mode;
    return previous;
}
