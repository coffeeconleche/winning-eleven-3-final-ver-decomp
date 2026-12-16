#include "common.h"

/* Write the fixed-point screen offsets to GTE control registers 24 and 25.
 * The inputs come from GPRs and there are no CPU memory accesses. */
#define GTE_SET_SCREEN_OFFSET(x, y) __asm__ volatile( \
    "ctc2 %0,$24; ctc2 %1,$25" : : "r"(x), "r"(y))

void func_800B47A8(u32 x, u32 y)
{
    GTE_SET_SCREEN_OFFSET(x << 16, y << 16);
}
