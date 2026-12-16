#include "common.h"

extern s32 func_800BF1FC(s32, s32, s32, u32);

s32 func_800BF450(u32 first, u32 second, u32 tag, u32 extra)
{
    /* This wrapper consumes the first three words of the caller's packed arguments. */
    return func_800BF1FC(0x21, (s16)first, (s16)second, (u16)tag);
}
