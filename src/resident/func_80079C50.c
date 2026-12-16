#include "common.h"

extern u8 *scratch_current __asm__("0x1F8002F4");
extern u32 func_800B1128(u32);
extern u8 *func_8001D004(u32);

void func_80079C50(u8 *object)
{
    u8 *current = scratch_current;
    u32 side = object[0x399];
    s32 x = *(s16 *)(current + 2);
    register s32 first __asm__("$6");
    register s32 z __asm__("$2");
    s32 z_squared;
    register s32 second __asm__("$2");
    s32 x_product;
    u32 distance;
    u8 *packet;

    /* Keep both reads of the side byte and both coordinate offsets. */
    __asm__("" : "=r"(x), "=r"(side) : "0"(x), "1"(side));
    first = x + 0x3320;
    if (!side)
        first = x - 0x3320;

    /* Reload the scratchpad pointer for the second coordinate. */
    __asm__ volatile("" : : : "memory");
    current = scratch_current;
    z = *(s16 *)(current + 6);
    z_squared = z * z;
    side = object[0x399];
    __asm__("" : "=r"(x), "=r"(side) : "0"(x), "1"(side), "r"(z_squared));
    second = x + 0x3320;
    if (!side)
        second = x - 0x3320;
    x_product = first * second;
    distance = func_800B1128((u32)x_product + (u32)z_squared) >> 8;

    packet = func_8001D004(70);
    {
        /* Schedule the reciprocal for /100 before the halfword mask. */
        u32 magic = 0x51EB851FU;
        __asm__("" : "=r"(distance) : "0"(distance), "r"(magic));
    }
    distance &= 0xFFFF;
    packet[3] = (u16)(distance / 100U) * 16;
    packet[0x1B] = (u16)(distance % 10U) * 16;
    packet[0xF] = (u16)((u16)(distance % 100U) / 10U) * 16;
}
