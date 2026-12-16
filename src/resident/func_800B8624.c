#include "common.h"

extern volatile u8 *D_800D3C14, *D_800D3C18, *D_800D3C1C, *D_800D3C20;
extern volatile u16 *volatile D_800D3C28;

s32 func_800B8624(void)
{
    /* Four byte writes and four reads use the original stack packet. */
    volatile u8 parameters[4];
    volatile u16 *regs = D_800D3C28;
    u32 volume;
    u32 first = regs[0x1B8 / 2];

    /* Only the first volume pair depends on both status halfwords. */
    if (!first && !regs[0x1BA / 2]) {
        volume = 0x3FFF;
        regs[0x180 / 2] = volume;
        regs[0x182 / 2] = volume;
        regs = D_800D3C28;
    }
    volume = 0x3FFF;
    regs[0x1B0 / 2] = volume;
    regs[0x1B2 / 2] = volume;
    regs[0x1AA / 2] = 0xC001;

    parameters[2] = 0x80;
    parameters[0] = 0x80;
    parameters[3] = 0;
    parameters[1] = 0;
    *D_800D3C14 = 2;
    *D_800D3C1C = parameters[0];
    *D_800D3C20 = parameters[1];
    *D_800D3C14 = 3;
    *D_800D3C18 = parameters[2];
    *D_800D3C1C = parameters[3];
    *D_800D3C20 = 0x20;
    return 0;
}
