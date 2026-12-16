#include "common.h"

typedef union {
    u32 words[2];
    s16 halfwords[4];
} Rectangle;

void func_800ADF68(u32 *output, const Rectangle *rectangle)
{
    s32 width = rectangle->halfwords[2];
    s32 height = rectangle->halfwords[3];
    /* Signed halfwords keep the product and its rounding step in range. */
    s32 count = (width * height + 1) / 2;
    u32 end = (u32)count + 4U;

    if ((u32)count >= 13U)
        end = 0;
    ((u8 *)output)[3] = (u8)end;
    output[1] = 0xA0000000U;
    /* Reload the rectangle words after the two header writes. */
    output[2] = ((volatile const Rectangle *)rectangle)->words[0];
    output[3] = ((volatile const Rectangle *)rectangle)->words[1];
    *(u32 *)((unsigned long)output + (end << 2)) = 0x01000000U;
}
