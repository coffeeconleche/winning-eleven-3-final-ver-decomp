#include "common.h"

extern void func_800C59A8(u32);
extern void func_800C5998(u32, u32, u32);

void func_800C5958(u32 value)
{
    func_800C59A8(value);
    func_800C5998(value, 0x3F, 0);
}
