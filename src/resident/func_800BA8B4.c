#include "common.h"

extern volatile u16 *D_800D4E7C;

u32 func_800BA8B4(u32 value)
{
    volatile u16 *port = D_800D4E7C;
    u32 previous = *port;
    *port = (u16)value;
    return previous;
}
