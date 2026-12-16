#include "common.h"

typedef void (*TickCallback)(void);
extern TickCallback D_800D4E94[];
extern volatile s32 D_800D4EB4;

void func_800BAEB0(void)
{
    s32 i = 0;
    TickCallback *cursor = D_800D4E94;
    u32 ticks = (u32)D_800D4EB4;

    D_800D4EB4 = (s32)(ticks + 1U);
    /* A callback may change a later entry during this pass. */
    do {
        TickCallback callback = *cursor;
        if (callback)
            callback();
        ++i;
        ++cursor;
    } while (i < 8);
}
