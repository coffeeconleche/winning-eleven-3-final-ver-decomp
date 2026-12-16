#include "common.h"

extern volatile u32 *D_800CEB9C;
extern u8 D_800E7090[];

u32 func_800B01D0(u32 command)
{
    /* Send the full command, then cache its low byte by opcode. */
    *D_800CEB9C = command;
    D_800E7090[command >> 24] = (u8)command;
    return command >> 24;
}
