#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef struct {
    u32 prefix[2];
    s32 (*clear)(u32, void *, u32, u32);
    u32 context;
} ClearDispatch;

extern ClearDispatch *D_800CEABC;
extern const char D_80014F3C[];
extern void func_800AE59C(const char *, void *);

s32 func_800AE6B8(void *rect, u32 red, u32 green, u32 blue)
{
    ClearDispatch *dispatch;
    void *savedRect = rect;
    register u32 savedRed MATCH_REG("s2");
    u32 savedGreen;
    u32 savedBlue;
    const char *message;
    register void *firstRect MATCH_REG("a1");
    register void *callbackRect MATCH_REG("a1");

    message = D_80014F3C;
    /* Load the log label before preserving the color arguments. */
    __asm__("" : : "r"(message));
    savedRed = red;
    firstRect = savedRect;
    savedGreen = green;
    savedBlue = blue;
    func_800AE59C(message, firstRect);
    callbackRect = savedRect;
    /* Only the low byte of each color argument reaches the callback. */
    savedBlue = (u8)savedBlue << 16;
    savedGreen = (u8)savedGreen << 8;
    savedBlue |= savedGreen;
    savedRed = (u8)savedRed;
    dispatch = D_800CEABC;
    return dispatch->clear(dispatch->context, callbackRect, 8, savedBlue | savedRed);
}
