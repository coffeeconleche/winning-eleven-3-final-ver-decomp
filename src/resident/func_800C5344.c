#include "common.h"

extern volatile u32 *volatile D_800D5A40;
extern const char D_80015608[];
extern void func_800C5484(const char *);

s32 func_800C5344(void)
{
    volatile u32 *status = D_800D5A40;
    volatile u32 remaining = 0x100000;

    /* Reload the status pointer after each decrement and timeout check. */
    if (*status & 0x20000000) {
        do {
            remaining = remaining - 1;
            if (remaining == (u32)-1) {
                func_800C5484(D_80015608);
                return -1;
            }
        } while (*D_800D5A40 & 0x20000000);
    }
    return 0;
}
