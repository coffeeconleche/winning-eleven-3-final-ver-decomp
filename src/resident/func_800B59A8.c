#include "common.h"

extern s32 D_8010C298;
extern const char D_800150AC[];
extern void func_800AD698(const char *, ...);

void func_800B59A8(u32 modeWord)
{
    s32 mode = (s32)modeWord;
    register s32 two __asm__("$2");
    /* Both edges of the split set up the same comparison constant in v0.
     * The empty input keeps the load live on the lower edge so GCC can share that load in the delay slot. */
    if (mode == 1)
        goto update;
    if (mode < 2) {
        two = 2;
        __asm__("" : : "r"(two));
        if (mode == 0)
            goto clear;
        goto diagnostic;
    }
    two = 2;
    if (mode == two)
        goto update;
    if (mode == 3)
        goto update;
    goto diagnostic;

clear:
    D_8010C298 = 0;
    return;

update:
    D_8010C298 = mode;
    return;

diagnostic:
    func_800AD698(D_800150AC, mode);
}
