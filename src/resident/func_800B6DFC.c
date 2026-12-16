#include "common.h"

extern void func_800B6E78(u32 eventClass, u32 spec);

void func_800B6DFC(void)
{
    func_800B6E78(0xF0000003U, 0x20);
}
