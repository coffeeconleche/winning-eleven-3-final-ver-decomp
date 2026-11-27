#include "common.h"

extern void func_800AE7E0(s16 *rectangle, u32 *source);
extern u32 func_800ADB14(s32 first, u32 second);

u16 func_800AD920(u32 *source, s32 x, u32 y)
{
    s16 rectangle[4];
    register u32 result __asm__("$2");

    rectangle[2] = 0x100;
    rectangle[0] = (s16)x;
    rectangle[1] = (s16)y;
    rectangle[3] = 1;
    func_800AE7E0(rectangle, source);
    /* Narrow the packed result before restoring the saved registers. */
    result = (u16)func_800ADB14(x, y);
    __asm__ volatile("" : : "r"(result));
    return result;
}
