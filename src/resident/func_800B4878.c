#include "common.h"

extern u32 func_800AD050(u32 selector);

void func_800B4878(void)
{
    func_800AD050(0xF2000001U);
}
