#include "common.h"

extern volatile u8 *D_800D3C14, *D_800D3C20;
extern volatile u32 *D_800D3C24, *D_800D3C48, *D_800D3C4C;
extern volatile u32 *D_800D3C50, *D_800D3C54, *D_800D3C58;

s32 func_800B8AA8(u32 address, u32 count)
{
    volatile u8 *status;
    volatile u32 *control;

    *D_800D3C14 = 0;
    *D_800D3C20 = 0x80;
    *D_800D3C48 = 0x20943;
    *D_800D3C24 = 0x1323;
    *D_800D3C4C |= 0x8000;
    *D_800D3C50 = address;
    *D_800D3C54 = count | 0x10000;

    status = D_800D3C14;
    while (!(*status & 0x40)) {
    }
    /* Start the transfer, then poll the freshly loaded control pointer. */
    *D_800D3C58 = 0x11000000;
    control = D_800D3C58;
    if (*control & 0x1000000) {
        register volatile u32 *poll = control;
        register u32 mask = 0x1000000;
        do {
        } while (*poll & mask);
    }
    *D_800D3C24 = 0x1325;
    return 0;
}
