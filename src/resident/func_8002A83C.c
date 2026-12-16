#include "common.h"

extern u32 func_8005B99C(u8 *);
extern u8 *func_8001D004(u32);

void func_8002A83C(u8 *actor, u32 input)
{
    u32 value = input;
    u32 raw;
    u32 side;
    u32 key;
    register u8 *packet __asm__("$17");

    if (actor[0x39A])
        return;

    if (*(u8 *)0x1F8002E2 == 2) {
        raw = func_8005B99C(actor);
    } else {
        raw = actor[0x399];
    }
    side = (u8)raw;

    switch (side) {
    default:
        /* This path uses the caller's incoming $s1 as the native base. */
        __asm__("" : "=r"(packet));
        break;
    case 0:
        key = 7;
        goto lookup;
    case 1:
        key = 8;
    lookup:
        packet = func_8001D004(key);
        break;
    }
    if ((u8)value >= 17)
        value = 16;
    packet[1] = (u8)value * 6;
}
