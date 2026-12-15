#include "common.h"

extern u32 func_800C2B18(u32, u32, u32, u32);

void func_800C2AE8(u32 command, u32 value)
{
    func_800C2B18(command, value, 0xCA, 0xCB);
}
