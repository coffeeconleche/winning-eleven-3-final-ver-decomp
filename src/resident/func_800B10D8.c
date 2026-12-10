#include "common.h"

s32 func_800B10D8(void *destination, u32 value, u32 count)
{
    u8 *bytes = destination;
    u32 remaining = count - 1;

    if (count != 0) {
        do {
            *bytes++ = (u8)value;
        } while (--remaining != (u32)-1);
    }
    /* The countdown leaves all bits set even when count is zero. */
    return (s32)remaining;
}
