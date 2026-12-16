#include "common.h"

extern void func_800BF364(s32, u32, u32, u32, u32, u32);

void func_800BCEF8(u32 first, u32 second, u32 third, u32 fourth)
{
    register u32 secondHigh __asm__("$8") = second >> 8;

    /* Extract the second packed word before setting up the stack arguments. */
    __asm__("" : "=r"(secondHigh) : "0"(secondHigh));
    func_800BF364((s16)(first >> 8), (u8)first, (u16)secondHigh, (u8)second,
                  (u16)third, (u16)fourth);
}
