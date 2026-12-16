#include "common.h"

extern s32 func_800C083C(u32, u16 *, u16 *);

s32 func_800BD0D0(u32 bank, u32 row, u16 *left, u16 *right)
{
    return func_800C083C((s16)(bank | (row << 8)), left, right);
}
