#include "common.h"

extern u32 D_800D3C98;
extern s32 func_800B7474(s32);
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
extern u32 func_800B7450(u32, u32, u32, u32);
extern u32 func_800B7170(u32, u8 *);

void func_800B92B4(void)
{
    volatile u32 *flags = &D_800D3C98;
    volatile u32 *state = (volatile u32 *)((u32)flags - 0x30U);

    if (*flags & 1) {
        func_800B7474(0);
        /* Rebuild the state base on the path that calls the helper. */
        __asm__("" : "+r"(flags));
        state = (volatile u32 *)((u32)flags - 0x30U);
    }
    state[5] = 0;
    func_800B700C(*(volatile u32 *)((u32)flags - 0xCU));
    func_800B7020(*(volatile u32 *)((u32)flags - 8U));
    if (*flags & 1) {
        register u32 arg1 __asm__("$5");
        register u32 arg2 __asm__("$6");
        register u32 arg3 __asm__("$7");

        /* The wrapper forwards the a2 and a3 words left by the previous
         * command. Capture all three live argument registers as outputs. */
        __asm__("" : "=r"(arg1), "=r"(arg2), "=r"(arg3));
        func_800B7450(state[11], arg1, arg2, arg3);
    }
    func_800B7170(9, 0);
}
