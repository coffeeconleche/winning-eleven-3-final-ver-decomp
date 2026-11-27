#include "common.h"

extern u8 D_800CEAC6;
extern s32 (*D_800CEAC0)(const char *, ...);

s32 func_800AE32C(s32 selector)
{
    volatile u8 *state = &D_800CEAC6;
    s32 previous = *(u8 *)state;

    *state = (u8)selector;
    if ((u8)selector != 0) {
        s32 (*log)(const char *, ...) = D_800CEAC0;
        register u32 level __asm__("$5");
        register u32 before __asm__("$6");
        register u32 after __asm__("$7");
        u32 format;

        /* Fetch the callback before reading the three bytes for its arguments. */
        __asm__("" : "=r"(log) : "0"(log));
        level = *state;
        before = *(volatile u8 *)((u32)state - 2U);
        after = *(volatile u8 *)((u32)state + 1U);
        /* Leave the format address's low displacement in the call delay slot. */
        __asm__("" : : "r"(after) : "$4");
        format = 0x80010000U;
        __asm__("" : "=r"(format) : "0"(format));
        log((const char *)(format + 0x4E94), level, before, after);
    }
    return previous;
}
