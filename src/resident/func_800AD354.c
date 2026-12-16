#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define REG(reg) __asm__(reg)
#else
#define REG(reg)
#endif

extern volatile u32 *D_800CEA6C;

s32 func_800AD354(void)
{
    volatile u32 *registers = D_800CEA6C;
    /* Both tests use the same scratch register across the conditional read. */
    register u32 tested REG("$2") = registers[1];

    if (tested & 1U) {
        tested = registers[0];
        if (tested & 1U)
            return 1;
    }
    return 0;
}
