#include "common.h"

extern u32 func_800C1B5C(const void *data, u32 size);
extern volatile u32 D_800D55C4;
extern u32 D_800D55C0;

u32 func_800C3D58(void *data, u32 size)
{
    if (size > 0x7EFF0U)
        size = 0x7EFF0U;
    func_800C1B5C(data, size);
    if (D_800D55C4 == 0)
        D_800D55C0 = 0;
    return size;
}
