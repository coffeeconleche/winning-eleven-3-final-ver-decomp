#include "common.h"

extern u8 *volatile D_8010CD8C;

void func_800B9908(u32 first, u32 count)
{
    u32 i = 0;

    if (count == 0)
        return;
    do {
        u32 offset = (i + first) * 32U;
        /* Read the table base again for each 32-byte record. */
        u8 *base = D_8010CD8C;

        *(u32 *)((unsigned long)base + offset) = 0;
        ++i;
    } while (i < count);
}
