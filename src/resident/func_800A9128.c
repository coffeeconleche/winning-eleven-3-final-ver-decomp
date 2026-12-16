#include "common.h"

extern u8 *func_800B7494(s32, u8 *);
extern s32 func_800B72A4(u32, u8 *, u8 *);
extern u32 func_800B6FCC(u32, void *);
extern s32 func_800B9348(u32, u8 *, u32);
extern s32 func_800B9448(s32, u8 *);

s32 func_800A9128(s32 sector, u32 count, u8 *destination)
{
    u8 position[4];

    for (;;) {
        func_800B7494(sector, position);
        func_800B72A4(2, position, 0);
        if (func_800B6FCC(0, 0) != 5) {
            func_800B9348(count, destination, 0x80);
            if (func_800B9448(0, 0) != -1)
                return 0;
        }
        /* Both reset commands precede a fresh seek. */
        func_800B72A4(1, 0, 0);
        func_800B72A4(1, 0, 0);
    }
}
