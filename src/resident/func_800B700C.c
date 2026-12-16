#include "common.h"

extern u32 D_800D394C;

u32 func_800B700C(u32 value)
{
    u32 previous = D_800D394C;
    D_800D394C = value;
    return previous;
}
