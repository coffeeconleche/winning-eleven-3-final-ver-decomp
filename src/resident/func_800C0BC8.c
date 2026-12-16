#include "common.h"

extern s32 func_800C0C58(void *, s32, u32, u32);

s32 func_800C0BC8(void *data, u32 bank)
{
    return (s16)func_800C0C58(data, (s16)bank, 0, 0);
}
