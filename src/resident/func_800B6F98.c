#include "common.h"

extern const char *D_800D39F4[];
extern const char D_8001517C[];

const char *func_800B6F98(u32 raw)
{
    u32 index = (u8)raw;

    if (index >= 7)
        return D_8001517C;
    return D_800D39F4[index];
}
