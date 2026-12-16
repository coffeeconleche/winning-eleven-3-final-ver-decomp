#include "common.h"

extern volatile u16 D_800E6B2A;
extern u16 D_800F0F30, D_800F0F32;
extern void func_800AAC90(void);
extern void func_800C44A8(void *attributes);

void func_800AAA7C(void)
{
    u32 volume = D_800E6B2A - 0x32U;
    u16 *left;
    u16 latest;

    D_800E6B2A = (u16)volume;
    if ((s16)(u16)volume < 0) {
        D_800E6B2A = 0;
        func_800AAC90();
    }
    /* Sample the halfword again after the threshold callback. */
    latest = D_800E6B2A;
    __asm__("" : : "r"(latest) : "memory");
    left = &D_800F0F30;
    *left = latest;
    D_800F0F32 = latest;
    func_800C44A8((void *)((unsigned long)left - 8U));
}
