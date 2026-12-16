#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern volatile u32 D_800F1014;
extern u16 D_8010A3E2;
/* This call keeps the original O32 arguments. BFD18 gets its index from RAM. */
extern void resetEntry(u32, u32) __asm__("func_800BFD18");

s32 func_800BDC78(u32 entry)
{
    register u32 argument REG("a1") = entry;
    register u32 status REG("v0");
    register u32 busy REG("v1");
    register s32 result REG("v0");

    KEEP(argument);
    status = D_800F1014;
#ifdef __mips__
    /* Keep the compare constant in the guard load's delay slot. */
    __asm__("" : : "r"(status) : "v1");
#endif
    busy = 1;
    if (status == busy)
        return -1;

    D_800F1014 = busy;
    if ((u16)argument < 0x18) {
        D_8010A3E2 = (u16)entry;
        resetEntry(0, argument);
        result = 0;
            D_800F1014 = 0;
        return result;
    }
    result = -1;
    D_800F1014 = 0;
    /* Keep the invalid-entry release in its own return path. */
    __asm__ volatile("" : : "m"(D_800F1014));
    return result;
}
