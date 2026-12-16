#include "common.h"

extern s32 func_800C53D8(void);
extern volatile u32 *D_800D5A18, *D_800D5A1C, *D_800D5A20, *D_800D5A44;

void func_800C52B8(u32 address, u32 bytes)
{
    u32 blocks;

    /* Wait for the output DMA channel before programming its live registers. */
    func_800C53D8();
    *D_800D5A44 |= 0x88U;
    blocks = bytes >> 5;
    *D_800D5A20 = 0;
    *D_800D5A18 = address;
    *D_800D5A1C = (blocks << 16) | 0x20U;
    *D_800D5A20 = 0x01000200U;
}
