#include "common.h"

extern volatile u16 *volatile D_800CEA68;

s32 func_800AD2EC(void)
{
    struct {
        volatile s32 remaining;
        u32 padding;
        u32 reserved[2];
    } frame;

    D_800CEA68[5] = 0;
    /* Retain the sampled frame's unused final eight bytes. The purpose
     * of that space is unknown. The empty operand emits no access. */
    __asm__("" : "=m"(frame.reserved));
    frame.remaining = 10;
    frame.remaining = frame.remaining - 1;
    if (frame.remaining != -1) {
        do {
            frame.remaining = frame.remaining - 1;
        } while (frame.remaining != -1);
    }
    return 0;
}
