#include "common.h"

extern u32 func_800B6FCC(u32, void *);
extern s32 func_800B72A4(u32, u8 *, u8 *);
extern u32 func_800B7034(u32, void *, u8 *);

void func_800A9640(void)
{
    u32 status;

    for (;;) {
        status = func_800B6FCC(1, 0);
        if (status == 2) {
            func_800B72A4(9, 0, 0);
            /* Confirm the first status after issuing command 9. */
            if (func_800B6FCC(1, 0) == status)
                break;
        } else {
            func_800B7034(1, 0, 0);
        }
    }
}
