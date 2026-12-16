#include "common.h"

void func_800AD7F8(u8 *left, u8 *right, u32 count)
{
    /* Read both bytes before either store, including for overlapping regions. */
    u32 i = 0;
    if (count) {
        do {
            u8 *leftByte = left + i;
            u8 *rightByte = right + i;
            u8 saved = *leftByte;
            u8 next = *rightByte;
            ++i;
            *leftByte = next;
            *rightByte = saved;
        } while (i < count);
    }
}
