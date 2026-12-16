#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define REG(reg) __asm__(reg)
#else
#define REG(reg)
#endif

extern s32 D_800D511C, D_800D55A8;

void func_800C3E18(s32 mode)
{
    /* The comparison constant and status reuse v0 at different points. */
    register s32 enabled REG("$2");
    register s32 one REG("$2") = 1;

    if (mode == 0) {
        enabled = 0;
    } else if (mode == one) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    D_800D511C = mode;
    D_800D55A8 = enabled;
}
