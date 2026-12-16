#include "common.h"

extern u8 D_800E78F5[];
extern u8 D_800E78D8[], D_800E78DC[];

void func_800BFCD8(u32 voice)
{
    u32 offset = (u8)voice * 54;

    D_800E78F5[offset] = 0;
    *(u16 *)(D_800E78D8 + offset) = 0;
    *(u16 *)(D_800E78DC + offset) = 0;
}
