#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

extern u16 WidthBits __asm__("D_800CEAC8 + 0");
extern u16 HeightBits __asm__("D_800CEACA + 0");
extern s16 D_800CEAC8;
extern s16 D_800CEACA;

u32 func_800AF8B8(s32 x, s32 y)
{
    register s32 current __asm__("$6");
    register s32 selected __asm__("$2");
    register s32 selectedX __asm__("$4");
    register s32 selectedY __asm__("$5");
    register u32 raw __asm__("$2");
    register s32 edge __asm__("$2");
    register s32 upper __asm__("$6");
    register u32 code __asm__("$4");
    register u32 xBits __asm__("$2");
    register u32 yBits __asm__("$3");

    /* Negative low halfwords clamp to zero before reading a bound. */
    raw = (u32)x << 16;
    current = (s32)raw >> 16;
    selected = 0;
    if (current < 0)
        goto xDone;
    edge = D_800CEAC8;
    edge -= 1;
    /* Compare the signed read, then use the independent raw reload. */
    edge = edge < current;
    KEEP(edge);
    upper = WidthBits;
    if (edge) {
        selected = upper - 1;
        goto xDone;
    }
    selected = x;

xDone:
    selectedX = selected;
    raw = (u32)y << 16;
    current = (s32)raw >> 16;
    if (current < 0)
        goto yZero;
    edge = D_800CEACA;
    edge -= 1;
    edge = edge < current;
    KEEP(edge);
    upper = HeightBits;
    if (!edge) {
        yBits = (u32)y & 0x3FFU;
        goto pack;
    }
    selectedY = upper - 1;
    goto mask;
yZero:
    selectedY = 0;
mask:
    yBits = (u32)selectedY & 0x3FFU;

pack:
    yBits <<= 10;
    xBits = (u32)selectedX & 0x3FFU;
    /* This packet sets the lower-right drawing-area coordinate. */
    code = 0xE4000000U;
    xBits |= code;
    return yBits | xBits;
}
