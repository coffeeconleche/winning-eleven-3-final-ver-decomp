#include "common.h"

extern void func_800C4D98(u32, u16 *, u16 *);

s32 func_800BDE58(u32 index, u16 *left, u16 *right)
{
    if ((u16)index < 0x18) {
        func_800C4D98((s16)index, left, right);
        return 0;
    }
    return -1;
}
