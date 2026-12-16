#include "common.h"

extern u32 D_8010CE68, D_8010C1CC, D_8010C1C4, D_8010C1C0;
extern u32 D_800FF680, D_800EF91C, D_800E7654;
extern u16 D_800E81CC;
extern void func_800B9908(u32 first, u32 count);

void func_800B95F8(void)
{
    u32 count = D_8010CE68;

    D_8010C1CC = 0;
    D_8010C1C4 = 0;
    D_8010C1C0 = 0;
    D_800FF680 = 0;
    /* Clear the first count record headers before resetting the remaining state. */
    func_800B9908(0, count);
    D_800EF91C = 0;
    D_800E81CC = 0;
    D_800E7654 = 0;
}
