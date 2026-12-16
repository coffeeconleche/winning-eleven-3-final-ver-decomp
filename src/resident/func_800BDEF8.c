#include "common.h"

extern void func_800C4D98(s32, u16 *, u16 *);

s32 func_800BDEF8(u32 index, s16 *left, s16 *right)
{
    u16 rawLeft;
    u16 rawRight;
#ifdef __mips__
    register s32 result __asm__("v0");
#else
    s32 result;
#endif

    /* Validate the low halfword before passing its signed view to the helper. */
    if ((u16)index >= 24) {
        result = -1;
        goto finish;
    }
    func_800C4D98((s16)index, &rawLeft, &rawRight);
    *left = (s16)rawLeft / 129;
    *right = (s16)rawRight / 129;
    result = 0;
finish:
    return result;
}
