#include "common.h"

extern volatile u16 D_800D55A4;
extern volatile u32 D_800D55B4;
extern u32 func_800C1C88(s32 mode, u32 address);

u32 func_800C3DB8(u32 address)
{
    register u32 previous __asm__("$3");
    register u32 shift __asm__("$2");
    register u32 result __asm__("$2");
    register u32 limit __asm__("$2") = 0x7EFE8U;
    u32 offset = address - 0x1010U;
    register u32 outsideRange __asm__("$2") = offset > limit;
    /* The unsigned subtraction rejects addresses below 0x1010 as well. */
    if (outsideRange == 0) {
        D_800D55A4 = (u16)func_800C1C88(-1, address);
        previous = D_800D55A4;
        shift = D_800D55B4;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
        /* The native shift uses the low five count bits and writes v0. */
        __asm__ volatile(
            ".set\tnoreorder\n"
            "j %3\n"
            "sllv %0,%1,%2\n"
            ".set\treorder"
            : "=r"(result) : "r"(previous), "r"(shift), "i"(&&done));
#else
        result = previous << (shift & 31U);
        goto done;
#endif
    }
    result = 0;
done:
    return result;
}
