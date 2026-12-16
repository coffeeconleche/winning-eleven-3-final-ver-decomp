#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
extern void D_800B6DFC(void), D_800B6E24(void), D_800B6E4C(void);
extern char D_8001515C[];
extern s32 func_800B6EC4(s32);
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
extern u32 func_800B9510(u32);
extern u32 func_800B9524(u32);
extern s32 func_800AD698(const char *, ...);

s32 func_800B6D78(void)
{
    s32 retry = 4;
    s32 result;
    register s32 success;
    register s32 terminal;

again:
    result = func_800B6EC4(1);
    /* Keep the success literal in the caller-saved comparison register. */
    success = 1;
    KEEP(success);
    if (result != success)
        goto retrying;
    func_800B700C((u32)D_800B6DFC);
    func_800B7020((u32)D_800B6E24);
    func_800B9510((u32)D_800B6E4C);
    func_800B9524(0);
    result = 1;
    goto done;
retrying:
    --retry;
    /* The final failed attempt leaves the retry counter at -1. */
    terminal = -1;
    if (retry != terminal)
        goto again;
    func_800AD698(D_8001515C);
    result = 0;
done:
    return result;
}
