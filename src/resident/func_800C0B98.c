#include "common.h"

extern s8 D_800FB578;

s32 func_800C0B98(u32 count)
{
    u32 shifted;
    u32 adjusted;

    /* The range check uses the wrapped byte after subtracting one. */
    adjusted = count - 1U;
    if ((u8)adjusted >= 0x18) {
        return -1;
    }
    shifted = count << 24;
    D_800FB578 = (s8)count;
    return (s32)shifted >> 24;
}
