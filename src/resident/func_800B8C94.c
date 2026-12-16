#include "common.h"

extern u32 D_800D3B94[];

void func_800B8C94(u32 value)
{
    /* This word lies at D_800D3BF8 inside the existing data block. */
    D_800D3B94[0x64 / 4] = value;
}
