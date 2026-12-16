#include "common.h"

extern volatile u32 D_800D55B4;
extern volatile u32 D_800D55EC, D_800D55F0;
extern const u32 *volatile D_800D55F4;

s32 func_800C1EA8(s32 count, volatile u32 *table)
{
    register u32 shift __asm__("$4");
    u32 end;
    register u32 header __asm__("$3");
    register s32 resultCount __asm__("$2") = count;
    if (resultCount > 0)
        goto install;
    resultCount = 0;
    goto done;

install:
    header = 0x40000000U;
    shift = D_800D55B4;
    /* Complete the header after the shift count has been sampled. */
    __asm__("" : "=r"(header) : "0"(header), "r"(shift));
    table[0] = header | 0x1010U;
    D_800D55F4 = (const u32 *)table;
    D_800D55F0 = 0;
    D_800D55EC = resultCount;
    end = 0x10000U;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
    /* R3000 masks the count to five bits and updates v1. */
    __asm__ volatile("sllv %0,%0,%1" : "=r"(end) : "r"(shift), "0"(end));
#else
    end <<= shift & 31U;
#endif
    table[1] = end - 0x1010U;
done:
    return resultCount;
}
