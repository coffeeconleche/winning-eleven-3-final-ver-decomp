#include "common.h"

extern u32 D_8010A40C;

u32 func_800C4E2C(u32 value)
{
    u32 *slot = &D_8010A40C;
    u32 previous = *slot;

    *slot = value;
    return previous;
}
