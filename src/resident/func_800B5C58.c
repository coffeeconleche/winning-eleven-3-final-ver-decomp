#include "common.h"

/* Transfer the scaled inputs from their GPRs to GTE control registers 21-23.
 * The transfers do not access CPU memory. */
#define GTE_SET_FAR_COLOR(r, g, b) __asm__ volatile( \
    "ctc2 %0,$21; ctc2 %1,$22; ctc2 %2,$23" \
    : : "r"(r), "r"(g), "r"(b))

void func_800B5C58(u32 red, u32 green, u32 blue)
{
    GTE_SET_FAR_COLOR(red << 4, green << 4, blue << 4);
}
