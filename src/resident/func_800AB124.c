#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

extern u16 D_800CE738[];
extern s16 D_800E6AD6, D_800E6ADC, D_800E6B6C;
extern void func_800BCC58(u32, s32, s32);

void func_800AB124(s32 index)
{
    register u32 raw MATCH_REG("a0") = D_800CE738[(s16)index];
    s32 left;
    s32 gain;
    register s32 right MATCH_REG("a2");
    s32 sample;
    s32 leftOutput;
    register s32 shifted MATCH_REG("v0");

    left = D_800E6AD6;
    shifted = (s32)(raw << 16);
    /* Keep the unsigned table load and its separate signed view. */
    __asm__("" : "=r"(shifted) : "0"(shifted));
    gain = shifted >> 16;
    left *= gain;

    D_800E6B6C = (s16)raw;
    /* The bias makes the division by 128 truncate toward zero. */
    if (left < 0)
        left += 127;
    sample = D_800E6ADC;
    /* Keep the second signed load ahead of the right product. */
    __asm__("" : : "r"(sample));
    right = sample * gain;
    /* The shifts also narrow each scaled result to a signed halfword. */
    shifted = (s32)((u32)left << 9);
    leftOutput = shifted >> 16;
    if (right < 0)
        right += 127;
    right = (s32)((u32)right << 9);
    func_800BCC58(0, leftOutput, right >> 16);
}
