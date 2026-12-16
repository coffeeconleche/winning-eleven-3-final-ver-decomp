#include "common.h"

typedef void (*TickCallback)(void);
extern TickCallback D_800D4E94[];

TickCallback func_800BAF1C(u32 index, TickCallback callback)
{
    TickCallback *base = D_800D4E94;
    /* The PS1 computes the table offset with 32-bit wrapping. */
    u32 offset = index << 2;
    TickCallback *entry;
    TickCallback previous;

#ifdef __mips__
    entry = (TickCallback *)(offset + (u32)base);
#else
    entry = base + (offset >> 2);
#endif
    previous = *entry;
    if (callback != previous)
        *entry = callback;
    return previous;
}
