#include "common.h"

extern u32 *D_800D55F4;

s32 func_800C2EF8(u32 address)
{
    register u32 *first __asm__("$2") = D_800D55F4;
    u32 skip = 0x80000000U;
    u32 stop;
    u32 mask;
    u32 *entry;
    s32 result;


    /* Keep the null-table and end-marker returns at their native sites. */
    if (first != 0)
        goto scan;
    __asm__("" : "=r"(first) : "0"(first));
    result = 0;
    goto done;
scan:
    stop = 0x40000000U;
    mask = 0x0FFFFFFFU;
    entry = first;
    for (;;) {
        u32 header = entry[0];

        /* Skip entries flagged by bit 31 before considering bit 30. */
        if (header & skip)
            goto advance;
        if (header & stop)
            goto exhausted;
        header &= mask;
        if (address <= header)
            goto found;
        if (address < header + entry[1])
            goto found;
    advance:
        entry += 2;
    }
exhausted:
    result = 0;
    __asm__ volatile("" : : "r"(result));
    goto done;
found:
    result = 1;
done:
    return result;
}
