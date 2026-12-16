#include "common.h"

extern volatile u8 D_800CEAC6;
extern s32 (*D_800CEAC0)(char *, ...);
extern char D_80014ED4[];

u32 func_800AE43C(u32 value)
{
    volatile u8 *state = &D_800CEAC6;
    u32 previous;

    if (*state >= 2)
        D_800CEAC0(D_80014ED4, value);
    /* The word follows the selector byte by ten bytes. */
    previous = *(volatile u32 *)(state + 0xA);
    *(volatile u32 *)(state + 0xA) = value;
    return previous;
}
