#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

extern u8 D_8010A418[], D_8010A41A[], D_800E81E0[];

s32 func_800BDFA4(u32 index, u32 left, u32 right)
{
    s32 voice;
    s32 offset;
    s32 scaledRight;
    s32 scaledLeft;
    u32 flags;
    register s32 result MATCH_REG("v0");

    if ((u16)index < 0x18)
        goto valid;
    result = -1;
    goto finish;
valid:
    result = 0;
    {
        register s32 rightWord MATCH_REG("v1") = (s16)right;
        /* Keep the narrowed addend in v1 through the multiply by 129. */
        __asm__("" : : "r"(rightWord));
        scaledRight = rightWord * 129;
    }
    voice = (s16)index;
    offset = voice * 16;
    *(u16 *)(D_8010A41A + offset) = (u16)scaledRight;
    scaledLeft = (s16)left * 129;
    flags = D_800E81E0[voice];
    *(u16 *)(D_8010A418 + offset) = (u16)scaledLeft;
    D_800E81E0[voice] = flags | 3;
finish:
    return result;
}
