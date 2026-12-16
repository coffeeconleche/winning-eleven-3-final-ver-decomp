#include "common.h"

/* This call site explicitly supplies the selector and callback word. */
extern s32 installCallback(u32, u32) __asm__("func_800BA798");

s32 func_800C50F0(u32 value)
{
    return installCallback(0, value);
}
