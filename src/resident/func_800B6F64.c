#include "common.h"

extern const char *D_800D3974[];
extern const char D_8001517C[];

const char *func_800B6F64(u32 raw)
{
    u32 index = (u8)raw;

    if (index >= 0x1C)
        return D_8001517C;
    return D_800D3974[index];
}
