#include "common.h"

extern volatile u32 *volatile D_800D5A20;
extern const char D_80015618[];
extern void func_800C5484(const char *);

s32 func_800C53D8(void)
{
    volatile u32 *status = D_800D5A20;
    volatile u32 remaining = 0x100000;

    /* Reload the status pointer after each decrement and timeout check. */
    if (*status & 0x1000000) {
        do {
            remaining = remaining - 1;
            if (remaining == (u32)-1) {
                func_800C5484(D_80015618);
                return -1;
            }
        } while (*D_800D5A20 & 0x1000000);
    }
    return 0;
}
