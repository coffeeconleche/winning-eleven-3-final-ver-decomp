#include "common.h"

/* Read GTE control register 26 into a GPR, without accessing CPU memory. */
#define GTE_GET_PROJECTION_DISTANCE(value) \
    __asm__ volatile("cfc2 %0,$26" : "=r"(value))

s32 func_800B3F28(void)
{
    s32 distance;
    GTE_GET_PROJECTION_DISTANCE(distance);
    return distance;
}
