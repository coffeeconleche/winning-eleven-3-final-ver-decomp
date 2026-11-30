#include "common.h"

/* No-storage view of the observed scratch halfword. API remains provisional. */
extern u16 scratchE0 __asm__("0x1F8000E0");

/* All three retail callers supply a freshly loaded compatibility pointer.
 * Its original purpose is unknown; this helper does not consume it. */
void func_800989B4(u8 *compatibilityPointer)
{
    scratchE0 = 10;
}
