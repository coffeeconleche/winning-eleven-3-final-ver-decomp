#include "common.h"

extern u16 D_800E6AD6;
extern s16 D_800E6ADC, D_800E6B4C, D_800E6B76;
extern s16 D_800E6B6C;
extern void func_800A95E8(void);
extern void func_800BCC58(u32, s32, s32);
extern s32 func_800BA518(s32);

void func_800ABB94(void)
{
    for (;;) {
        register s32 next __asm__("$2") = D_800E6AD6 - 15;
        s32 nextArg;
        s32 volume;
        register s32 gain __asm__("$2");
        s32 product;
        register s32 rounded __asm__("$2");
        s32 adjusted;

        /* Preserve the full subtraction and its stored low halfword. */
        nextArg = next;
        __asm__("" : "=r"(nextArg) : "0"(nextArg));
        D_800E6AD6 = (u16)next;
        next = (s32)((u32)next << 16);
        volume = next >> 16;
        __asm__("" : "=r"(volume) : "0"(volume));
        if (volume <= 0) {
            D_800E6ADC = 0;
            D_800E6AD6 = 0;
            func_800A95E8();
            D_800E6B4C = 0;
            D_800E6B76 = 0;
            return;
        }
        gain = D_800E6B6C;
        product = volume * gain;
        D_800E6ADC = (s16)nextArg;
        /* Round division by 128 toward zero before narrowing the output. */
        rounded = product;
        if (product < 0)
            rounded = product + 127;
        rounded = (s32)((u32)rounded << 9);
        adjusted = rounded >> 16;
        __asm__ volatile(".Lfade_volume_ready:" : : "r"(adjusted) : "$4");
        func_800BCC58(0, adjusted, adjusted);
        func_800BA518(0);
    }
}
