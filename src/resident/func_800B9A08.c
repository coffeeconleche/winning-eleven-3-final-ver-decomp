#include "common.h"

extern u32 D_8010CD84, D_800F0F6C, D_8010CD58;

void func_800B9A08(u32 request, u32 sector, u32 limit)
{
    D_8010CD84 = request;
    D_800F0F6C = sector;
    D_8010CD58 = limit;
}
