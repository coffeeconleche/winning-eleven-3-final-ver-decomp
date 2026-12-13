#include "common.h"

typedef void (*Callback)(void);

void func_800BAF48(Callback *slots, u32 count)
{
    u32 remaining = count - 1;

    if (count != 0) {
        do {
            *slots++ = 0;
        } while (--remaining != (u32)-1);
    }
}
