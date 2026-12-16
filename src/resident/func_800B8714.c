#include "common.h"

extern u32 D_800D3950, D_800D394C, D_800D3960, D_800D395C;
extern u32 func_800BA738(u32, u32, u32, u32);
extern void D_800B8CA0(void);
extern u32 installCallback(u32, void (*)(void)) __asm__("func_800BA768");

u32 func_800B8714(u32 first, u32 second, u32 third, u32 fourth)
{
    D_800D3950 = 0;
    D_800D394C = 0;
    D_800D3960 = 0;
    D_800D395C = 0;
    /* Forward the incoming callback words before registering slot two. */
    func_800BA738(first, second, third, fourth);
    return installCallback(2, D_800B8CA0);
}
