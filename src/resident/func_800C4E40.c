#include "common.h"

extern u32 D_8010A410;

u32 func_800C4E40(u32 value)
{
    /* Use a single address for the read and replacement. */
    u32 *slot = &D_8010A410;
    u32 previous = *slot;

    *slot = value;
    return previous;
}
