#include "common.h"

void func_800B5368(u8 *block)
{
    u32 *header = (u32 *)block;
    u32 flags;
    u32 newFlags;
    s32 count;
    s32 index;
    register volatile u32 *record __asm__("$5");

    /* Keep the header in one register as it advances through the two words. */
    __asm__("" : "=r"(header) : "0"(header));
    flags = *header;
    if (flags & 1)
        return;
    newFlags = flags | 1;
    *header = newFlags;
    header += 1;
    __asm__("" : "=r"(header) : "0"(header));
    index = 0;
    count = (s32)*header;
    header += 1;
    if (count <= 0)
        return;

    __asm__("" : "=r"(header) : "0"(header));
    /* All three offsets are relative to the first record. */
    record = header;
    do {
        register u32 first __asm__("$2");
        u32 fifth;

        ++index;
        first = record[0];
        fifth = record[4];
        record[0] = first + (u32)header;
        first = record[2];
        record[4] = fifth + (u32)header;
        record[2] = first + (u32)header;
        record += 7;
    } while (index < count);
}
