#include "common.h"

extern volatile u16 D_800E6B2A;
extern u16 D_800F0F30, D_800F0F32;
extern u32 D_800F0F2C;
extern void func_800C44A8(void *attributes);

void func_800AAA10(void)
{
    u32 *mask = &D_800F0F2C;
    u32 volume;
    u16 latest;

    /* Keep the mask address separate from the attribute record's base. */
    __asm__("" : "=r"(mask) : "0"(mask));
    *mask = 3;
    volume = D_800E6B2A;
    *(u32 *)((unsigned long)mask - 4U) = 0x400000U;
    volume -= 0x320U;
    D_800E6B2A = (u16)volume;
    /* Schedule the move to the record base after the countdown store. */
    __asm__("" : "=r"(mask) : "0"(mask), "r"(volume) : "memory");
    mask = (u32 *)((unsigned long)mask - 4U);
    if ((s16)(u16)volume < 0)
        D_800E6B2A = 0;

    latest = D_800E6B2A;
    D_800F0F30 = latest;
    D_800F0F32 = latest;
    func_800C44A8(mask);
}
