#include "common.h"

extern u8 *D_8010C2A8[];

u32 func_800BC328(s32 bank, s32 index)
{
    u8 *base = *(u8 **)((u32)D_8010C2A8 + (s16)bank * 4);
    u8 *record = (u8 *)((u32)base + (s16)index * 176);
    register const u8 *cursor __asm__("$2") = *(const u8 **)record;
    u32 value;
    register u32 scaled __asm__("$2");

    /* Keep the cursor in the same register through the first byte read and advance. */
    value = *cursor;

    cursor++;
    *(const u8 **)record = cursor;
    scaled = 0;
    if (value == 0)
        goto done;
    if (value & 0x80) {
        u32 byte;
        /* Each following byte contributes seven payload bits. */
        value &= 0x7F;
        do {
            value <<= 7;
            cursor = *(const u8 * volatile *)record;
            byte = *cursor;
            *(const u8 **)record = cursor + 1;
            value += byte & 0x7F;
        } while (byte & 0x80);
    }
    {
        u32 prior = *(u32 *)(record + 0x88);
        scaled = value * 10U;
        *(u32 *)(record + 0x88) = prior + scaled;
    }
done:
    return scaled;
}
