#include "common.h"

extern volatile u32 *volatile D_800D559C;

/* The matching compiler must be able to put these writes in delay slots.
 * The other compiler path uses a volatile store for MMIO. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define WRITE_CONTROL(reg, value) (*(u32 *)(reg) = (value))
#else
#define WRITE_CONTROL(reg, value) (*(reg) = (value))
#endif

void func_800C1D68(u32 mode)
{
    volatile u32 *reg = D_800D559C;
    register u32 bits __asm__("$3");
    u32 set;
    volatile u32 *target;
    WRITE_CONTROL(reg, *reg & ~0x70000U);
    /* Reread the pointer and the word in each mode path. */
    if (mode != 0) {
        target = D_800D559C;
        __asm__("" : "=r"(target) : "0"(target));
        bits = *target;
        __asm__("" : "=r"(bits) : "0"(bits), "r"(target));
        set = 0x30000U;
    } else {
        target = D_800D559C;
        __asm__("" : "=r"(target) : "0"(target));
        bits = *target;
        __asm__("" : "=r"(bits) : "0"(bits), "r"(target));
        set = 0x50000U;
    }
    WRITE_CONTROL(target, bits | set);
}
