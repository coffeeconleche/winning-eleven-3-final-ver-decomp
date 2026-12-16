#include "common.h"

extern u32 D_800D4EC8[];
extern volatile u32 *D_800D4EC4;
extern void func_800BB1F0(u32 *, u32);
extern void D_800BAFC4(void);
extern u32 func_800BB144(u32, u32);

/* The registered callback consumes the slot and handler address. */
extern u32 registerCallback(u32, void (*)(void)) __asm__("func_800BA768");

u32 func_800BAF78(void)
{
    func_800BB1F0(D_800D4EC8, 8);
    *D_800D4EC4 = 0;
    registerCallback(3, D_800BAFC4);
    return (u32)(unsigned long)func_800BB144;
}
