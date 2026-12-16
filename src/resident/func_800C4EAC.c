#include "common.h"

extern u32 D_800D5900[16];
extern u32 D_800D5940[16];
extern u32 D_800D5984[32];

u32 *func_800C4EAC(u32 *destination)
{
    u32 *out;
    u32 *source;
    s32 remaining;

    /* Copy forward, reading each word immediately before its store. */
    out = destination;
    source = D_800D5900;
    remaining = 15;
    do {
        u32 value = *source++;
        --remaining;
        *out++ = value;
    } while (remaining != -1);

    out = destination + 16;
    source = D_800D5940;
    remaining = 15;
    do {
        u32 value = *source++;
        --remaining;
        *out++ = value;
    } while (remaining != -1);

    out = destination + 32;
    source = D_800D5984;
    remaining = 31;
    do {
        u32 value = *source++;
        --remaining;
        *out++ = value;
    } while (remaining != -1);

    return destination;
}
