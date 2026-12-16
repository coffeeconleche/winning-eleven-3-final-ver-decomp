#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

extern u32 func_800BA738(u32, u32, u32, u32);
extern void func_800C5138(s32);

void func_800C4E78(s32 mode, u32 second, u32 third, u32 fourth)
{
    register s32 selected REG("s0") = mode;

    /* Preserve the original first argument for the zero-mode callback. */
    __asm__("" : "=r"(selected) : "0"(selected));
    if (selected == 0)
        func_800BA738(mode, second, third, fourth);
    func_800C5138(selected);
}
