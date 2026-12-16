#include "common.h"

extern u32 D_800E81D8;
extern u8 D_800B95CC[];
extern void func_800B96D8(void);
extern u32 func_800B7034(u32, void *, u8 *);
extern u32 func_800B7020(u32);
extern u32 func_800B7450(u32, u32, u32, u32);

void func_800B9548(u32 flags)
{
    u8 parameter = (u8)flags;

    func_800B7034(0x0E, &parameter, 0);
    /* Callback registration uses the original flags word. */
    if (flags & 0x100) {
        register u32 arg1 __asm__("$5");
        register u32 arg2 __asm__("$6");
        register u32 arg3 __asm__("$7");

        if (flags & 0x20)
            D_800E81D8 = 0;
        else
            D_800E81D8 = 1;
        /* Keep the argument registers left by the mode command.
         * The wrapper forwards a2 and a3 to the command dispatcher. */
        __asm__("" : "=r"(arg1), "=r"(arg2), "=r"(arg3));
        func_800B7450((u32)func_800B96D8, arg1, arg2, arg3);
        func_800B7020((u32)D_800B95CC);
    }
    func_800B7034(0x1B, 0, 0);
}
