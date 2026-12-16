#include "common.h"

extern s32 func_800BF450(u32, u32, u32, u32);

void func_800BCEB8(s32 first, s32 second)
{
    u32 tag = (u32)second >> 8;
    s32 highFirst = (s32)((u32)first << 8) >> 16;
    func_800BF450(highFirst, (u8)first, (u16)tag, (u8)second);
}
