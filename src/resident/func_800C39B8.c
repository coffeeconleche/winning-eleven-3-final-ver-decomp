#include "common.h"

extern void func_800C2B18(u32 mode, u32 value, u32 low, u32 high);

void func_800C39B8(u32 mode, u32 value)
{
    func_800C2B18(mode, value, 0xCC, 0xCD);
}
