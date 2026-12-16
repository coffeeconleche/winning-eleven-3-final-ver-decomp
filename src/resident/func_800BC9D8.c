#include "common.h"

typedef void (*Callback)(void);

extern Callback D_800D4F58[];

void func_800BC9D8(void)
{
    Callback const volatile *slots = D_800D4F58;
    Callback first;

    /* Retain the slot base across the optional callback. */
    __asm__("" : "=r"(slots) : "0"(slots));
    first = slots[0];
    if (first != 0)
        first();
    /* The required slot at D_800D4F54 can change during the first call. */
    (*(Callback const volatile *)((u32)slots - 4U))();
}
