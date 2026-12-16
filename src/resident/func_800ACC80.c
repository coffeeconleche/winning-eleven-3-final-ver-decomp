#include "common.h"

extern u32 func_800B6FCC(u32, void *);
extern volatile u8 D_800E6B00;
extern u16 D_800E6B4C;
extern volatile u8 D_800E6ABB;

void func_800ACC80(void)
{
    u8 elapsed;

    if (func_800B6FCC(1, 0) != 2) {
        elapsed = D_800E6B00;
        D_800E6B00 = elapsed + 1;
        /* Test the stored byte, including wrap at 0xFF. */
        elapsed = D_800E6B00;
        if (elapsed >= 0x2EU) {
            if ((u32)D_800E6B4C - 3U < 2U) {
                u32 next = 0x5A;
                u8 count;

                /* Keep the new mode value ready before reading the event count. */
                __asm__("" : : "r"(next));
                count = D_800E6ABB;
                D_800E6B4C = next;
                D_800E6ABB = count + 1;
            }
        }
    } else {
        D_800E6B00 = 0;
    }
}
