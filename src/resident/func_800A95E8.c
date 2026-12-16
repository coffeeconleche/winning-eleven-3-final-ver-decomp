#include "common.h"

extern volatile u16 D_800E6B6A, D_800E6B28;
extern s32 func_800B7170(u32 command, const u8 *parameter);

s32 func_800A95E8(void)
{
    u8 reserved[8];

    D_800E6B6A = 0;
    func_800B7170(9, 0);
    /* Keep the unused eight bytes in the measured frame. Their purpose
     * is unknown. The empty operand adds no memory access. */
    __asm__("" : "=m"(reserved));
    D_800E6B28 = 0;
    return 0;
}
