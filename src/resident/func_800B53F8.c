#include "common.h"

/* Write GTE control register 26 from the supplied GPR. */
#define GTE_SET_PROJECTION_DISTANCE(value) \
    __asm__ volatile("ctc2 %0,$26" : : "r"(value))

void func_800B53F8(u32 distance)
{
    GTE_SET_PROJECTION_DISTANCE(distance);
}
