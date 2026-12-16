#include "common.h"

extern u16 D_8010A418[], D_8010A41A[];
extern u8 D_800E81E0[];

s32 func_800BDE94(u32 index, u32 left, u32 right)
{
    s32 slot;
    u32 offset;
    u32 flags;

    if ((u16)index < 0x18) {
        slot = (s16)index;
        offset = (u32)slot * 16;
        *(volatile u16 *)((u8 *)D_8010A41A + offset) = (u16)right;
        flags = ((volatile u8 *)D_800E81E0)[slot];
        *(volatile u16 *)((u8 *)D_8010A418 + offset) = (u16)left;
        ((volatile u8 *)D_800E81E0)[slot] = flags | 3;
        return 0;
    }
    return -1;
}
