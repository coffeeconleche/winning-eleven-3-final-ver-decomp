#include "common.h"

extern volatile u32 D_800D5578;
extern volatile u32 D_800D5144;
extern volatile u32 D_800D5140;
extern volatile u32 D_800D5118;
extern volatile u16 D_800F0EA8[];
extern u8 *D_800D558C;

void func_800C3B98(s32 mode, u32 mask)
{
    u32 high;
    register u32 state __asm__("$2");
    volatile u16 *pending;
    volatile u16 *ports;
    volatile u16 *enabledPorts;

    /* Two halfword ports carry the 24-bit mask. */
    mask &= 0x00FFFFFFU;
    high = mask >> 16;
    if (mode != 0) {
        if (mode != 1)
            goto done;
        if (D_800D5578 & 1) {
            pending = D_800F0EA8;
            __asm__("" : "=r"(pending) : "0"(pending));
            pending[0] = (u16)mask;
            pending[1] = (u16)high;
            D_800D5144 |= 1;
            D_800D5140 |= mask;
            if (pending[2] & mask)
                pending[2] = pending[2] & ~mask;
            if (pending[3] & high)
                pending[3] = pending[3] & ~high;
            goto done;
        }
        /* Fetch both addresses before the port writes. */
        state = D_800D5118;
        enabledPorts = (volatile u16 *)D_800D558C;

        state |= mask;
        enabledPorts[0x188 / 2] = (u16)mask;
        enabledPorts[0x18A / 2] = (u16)high;
    } else {
        if (D_800D5578 & 1) {
            pending = D_800F0EA8;
            __asm__("" : "=r"(pending) : "0"(pending));
            pending[2] = (u16)mask;
            pending[3] = (u16)high;
            D_800D5144 |= 1;
            D_800D5140 &= ~mask;
            if (pending[0] & mask)
                pending[0] = pending[0] & ~mask;
            if (pending[1] & high)
                pending[1] = pending[1] & ~high;
            goto done;
        }
        ports = (volatile u16 *)D_800D558C;
        ports[0x18C / 2] = (u16)mask;
        ports[0x18E / 2] = (u16)high;
        state = D_800D5118;
        state &= ~mask;
    }

    D_800D5118 = state;
done:
    __asm__ volatile("" : : : "memory");
}
