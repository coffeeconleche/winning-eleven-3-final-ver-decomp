#include "common.h"

extern u8 D_800CE86C[];
extern u8 D_800F1040[];

void func_800AB03C(void)
{
    s32 index;
    s32 offset;

    index = 0;
    offset = 0;
    /* Copy the first byte of each eight-byte record in index order. */
    do {
        D_800F1040[index] = D_800CE86C[offset];
        index++;
        offset += 8;
    } while (index < 39);
}
