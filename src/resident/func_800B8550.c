#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

extern volatile u8 *volatile D_800D3C14, *volatile D_800D3C20, *volatile D_800D3C1C;
extern volatile u32 *volatile D_800D3C24;
extern volatile u8 D_800D3C2C[];

void func_800B8550(void)
{
    register u32 one __asm__("$4");
    register u32 clear __asm__("$3");
    register volatile u8 *state __asm__("$3");
    register u32 masked __asm__("$2");
    register volatile u8 *port __asm__("$4");
    register volatile u32 *last __asm__("$3");

    *D_800D3C14 = 1;
    masked = *D_800D3C20 & 7;
    KEEP(masked);
    if (masked) {
        one = 1;
        clear = 7;
        do {
            *D_800D3C14 = one;
            *D_800D3C20 = clear;
            *D_800D3C1C = clear;
        } while (*D_800D3C20 & 7);
    }

    state = D_800D3C2C;
    KEEP(state);
    state[2] = 0;
    state[1] = state[2];
    port = D_800D3C14;
    state[0] = 2;
    *port = 0;
    *D_800D3C20 = 0;
    last = D_800D3C24;
    /* The compiler schedules the final device write in the return delay slot. */
    *(u32 *)last = 0x1325;
}
