#include "common.h"

extern volatile u32 *D_800D5A44, *D_800D5A0C, *D_800D5A10;
extern volatile u32 *D_800D5A3C, *D_800D5A14;
extern s32 func_800C5344(void);

void func_800C5228(u32 *request, u32 bytes)
{
    u32 blocks;

    /* The status wait precedes every DMA register access. */
    func_800C5344();
    blocks = bytes >> 5;
    *D_800D5A44 |= 0x88;
    *D_800D5A0C = (u32)(unsigned long)(request + 1);
    *D_800D5A10 = (blocks << 16) | 0x20;
    *D_800D5A3C = request[0];
    *D_800D5A14 = 0x01000201;
}
