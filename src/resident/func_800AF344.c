#include "common.h"

extern u32 func_800AF800(u32 first_flag, u32 second_flag, u32 page);
extern u32 func_800AF96C(void *source);

void func_800AF344(u32 *packet, u32 first_flag, u32 second_flag, u32 page, void *source)
{
    /* Publish the packet length before calling the command helpers. */
    ((u8 *)packet)[3] = 2;
    packet[1] = func_800AF800(first_flag, second_flag, (u16)page);
    packet[2] = func_800AF96C(source);
}
