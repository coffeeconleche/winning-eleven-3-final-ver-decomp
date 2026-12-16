#include "common.h"

extern u32 D_800D3C68[];
extern void (*D_800D3C64)(u32, u32);
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
extern u32 func_800B7450(u32, u32, u32, u32);
extern u32 func_800B7170(u32, u8 *);

void func_800B8FF8(void)
{
    volatile u32 *state = D_800D3C68;
    u32 step;
    u32 head;
    u32 remaining;
    u32 count;

    step = state[4];
    head = state[2];
    state[2] = head + step * 4;
    remaining = state[5];
    state[5] = remaining - 1;
    count = state[8];
    state[8] = count + 1;
    if (state[5] == 0) {
        void (*callback)(u32, u32);

        func_800B700C(state[9]);
        func_800B7020(state[10]);
        if (state[12] & 1) {
            register u32 arg1 __asm__("$5");
            register u32 arg2 __asm__("$6");
            register u32 arg3 __asm__("$7");

            /* The command wrapper forwards the native a2 and a3 words.
             * Capture the argument registers left by the preceding call. */
            __asm__("" : "=r"(arg1), "=r"(arg2), "=r"(arg3));
            func_800B7450(state[11], arg1, arg2, arg3);
        }
        func_800B7170(9, 0);
        callback = D_800D3C64;
        if (callback)
            callback(2, state[13]);
    }
}
