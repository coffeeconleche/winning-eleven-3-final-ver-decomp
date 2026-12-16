#include "common.h"

extern volatile u8 *D_800D3C14, *D_800D3C18, *D_800D3C1C, *D_800D3C20;

s32 func_800B84C8(const u8 *input)
{
    volatile u8 *dest;
    u8 value;

    /* Select each port bank before reading the bytes that feed it. */
    *D_800D3C14 = 2;
    dest = D_800D3C1C;
    value = input[0];
    *dest = value;
    dest = D_800D3C20;
    value = input[1];
    *dest = value;
    *D_800D3C14 = 3;
    dest = D_800D3C18;
    value = input[2];
    *dest = value;
    dest = D_800D3C1C;
    value = input[3];
    *dest = value;
    *D_800D3C20 = 0x20;
    return 0;
}
