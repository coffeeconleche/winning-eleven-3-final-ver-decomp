#include "common.h"

#if defined(__mips__)
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

extern u8 D_800CE9D8[], D_800E6B00;
extern s16 D_800E6AD6, D_800E6ADC, D_800E6B6C, D_800E6B4C;
extern s16 D_800E6BA4;
extern u16 D_8010CD7E;
extern s32 func_800A920C(s32);
extern void func_800BCC58(u32, s32, s32);

void func_800AC084(s32 selector)
{
    u32 offset = ((u32)selector - 0x200U) * 6U;
    unsigned long cursor;
    s32 i;
    s32 gain;
    s32 left;
    s32 initial;
    register s32 right REG("a2");
    register s32 source REG("v0");
    s32 scale;
    s32 aLeft;

    D_800E6B00 = 0;
    D_800E6BA4 = 0;
    D_800E6AD6 = D_800CE9D8[offset];
    D_800E6ADC = (D_800CE9D8 + 1)[offset];
    func_800A920C(selector);

    i = 15;
    cursor = (unsigned long)&D_8010CD7E;
    D_800E6B4C = 4;
    do {
        *(u16 *)cursor = 0;
        --i;
        cursor -= 2;
    } while (i >= 0);

    /* Divide signed products by 128 toward zero, retaining the low halfwords. */
    initial = D_800E6AD6;
    gain = D_800E6B6C;
    left = initial * gain;
    if (left < 0)
        left += 127;
    source = D_800E6ADC;
    right = source * gain;
    scale = (u32)left << 9;
    aLeft = scale >> 16;
    if (right < 0)
        right += 127;
    func_800BCC58(0, aLeft, (s32)((u32)right << 9) >> 16);
}
