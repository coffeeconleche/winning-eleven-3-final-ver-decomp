#include "common.h"

/* Slot one consumes its selector and replacement word. */
extern s32 dispatch(u32, u32) __asm__("func_800BA798");

s32 func_800C5114(u32 value)
{
    return dispatch(1, value);
}
