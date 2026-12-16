#include "common.h"

extern u16 D_800EF868[];

void func_800B4958(s32 x, s32 y)
{
    u16 *coordinates = D_800EF868;
    /* Use one base address for the adjacent halfword writes. */
    __asm__("" : "=r"(coordinates) : "0"(coordinates));
    coordinates[0] = (u16)x;
    coordinates[1] = (u16)y;
}
