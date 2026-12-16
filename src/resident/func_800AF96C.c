#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef struct {
    u8 x, xHigh, y, yHigh;
    s16 width, height;
} TextureWindow;

u32 func_800AF96C(TextureWindow *window)
{
    /* The four grid values occupy the observed 16-byte stack frame. */
    volatile s32 grid[4];
    register TextureWindow *rect MATCH_REG("a0") = window;
    s32 x;
    register s32 y MATCH_REG("v0");
    register s32 maskX MATCH_REG("a2");
    register s32 maskY MATCH_REG("v1");
    register u32 command MATCH_REG("v0");
    register u32 opcode MATCH_REG("a0");

    if (rect)
        goto encode;
#ifdef __mips__
    /* End the pointer register lifetime before forming the null result. */
    __asm__("" : : : "a0");
#endif
    command = 0;
    goto finish;
encode:
    /* Preserve the input register through the two coordinate loads. */
    __asm__("" : "=r"(rect) : "0"(rect));
    x = rect->x >> 3;
    grid[0] = x;
    maskX = rect->width;

    /* Wrap the negated dimensions to a byte before dividing by eight. */
    maskX = -maskX & 0xFF;
    /* Keep this and the height shift arithmetic after the byte mask. */
    __asm__("" : "=r"(maskX) : "0"(maskX));
    maskX >>= 3;
    grid[2] = maskX;
    y = rect->y;
    x = (u32)x << 10;
    y >>= 3;
    grid[1] = y;
    y = (u32)y << 15;
    maskY = rect->height;

    opcode = 0xE2000000U;
    x |= opcode;
    command = (u32)y | (u32)x;
    maskY = -maskY & 0xFF;
    __asm__("" : "=r"(maskY) : "0"(maskY));
    maskY >>= 3;
    command |= (u32)maskY << 5;
    command |= (u32)maskX;
    grid[3] = maskY;
finish:
    return command;
}
