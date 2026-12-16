#include "common.h"

extern u32 D_8010A408;

u32 func_800C4E18(u32 value)
{
    u32 *slot = &D_8010A408;
    u32 previous = *slot;

    *slot = value;
    return previous;
}
