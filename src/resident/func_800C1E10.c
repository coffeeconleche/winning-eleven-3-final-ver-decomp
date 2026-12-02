#include "common.h"

void func_800C1E10(void)
{
    struct {
        s32 counter;
        volatile u32 value;
    } stack;

    /* Use both stack words on every pass. The unsigned product wraps. */
    stack.value = 13;
    stack.counter = 0;
    for (; *(volatile s32 *)&stack.counter < 60; (*(volatile s32 *)&stack.counter)++)
        stack.value *= 13U;
}
