#include "common.h"

extern volatile u8 *volatile D_800D3C14;
extern volatile u8 *volatile D_800D3C20;
extern volatile u32 *volatile D_800D3C24;
extern volatile u32 *volatile D_800D3C48;
extern volatile u32 *volatile D_800D3C4C;
extern volatile u32 *volatile D_800D3C50;
extern volatile u32 *volatile D_800D3C54;
extern volatile u32 *volatile D_800D3C58;

u32 func_800B8BA8(u32 address, u32 blockControl)
{
    volatile u8 *status;
    volatile u32 readback;
    u32 control = 0x21020843U;

    *D_800D3C14 = 0;
    *D_800D3C20 = 0x80;
    *D_800D3C48 = control;
    *D_800D3C24 = 0x1325;
    *D_800D3C4C |= 0x8000;
    *D_800D3C50 = address;
    *D_800D3C54 = blockControl | 0x10000;
    status = D_800D3C14;
    while (!(*status & 0x40)) {
    }
    *D_800D3C58 = 0x11400100;
    /* Retail reloads the port pointer and writes the readback to its local slot. */
    readback = *D_800D3C58;
    return 0;
}
