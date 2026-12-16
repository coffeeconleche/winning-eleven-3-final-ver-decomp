#include "common.h"

extern u16 D_800CE738[];
extern u16 D_800E6B6C, D_800E6AD6, D_800E6ADC;
extern void func_800BCC58(u32 index, s32 left, s32 right);
extern void func_800AB240(s32 index);

void func_800AB1A8(s32 index)
{
    s32 slot;
    u32 low = (u32)index << 16;
    u32 midway;
    s32 other;
    register u32 signedWord __asm__("$2");
    s32 first;
    u32 level;
    s32 volume;
    s32 left;
    s32 right;

    /* Index the linked table with the sign-extended low halfword. */
    slot = (s32)low >> 16;
    {
        register u32 offset __asm__("$2") = (u32)slot << 1;
        level = *(u16 *)((u32)D_800CE738 + offset);
    }
    first = (s16)D_800E6AD6;
    signedWord = level << 16;
    volume = (s32)signedWord >> 16;
    left = first * volume;
    D_800E6B6C = level;
    /* Bias negative products so division by 128 rounds toward zero. */
    if (left < 0)
        left += 127;
    other = (s16)D_800E6ADC;
    right = other * volume;
    midway = (u32)left << 9;
    volume = (s32)midway >> 16;
    if (right < 0)
        right += 127;
    func_800BCC58(0, volume, (s32)((u32)right << 9) >> 16);
    func_800AB240(slot);
}
