#include "common.h"

#ifdef __mips__
#define REG(r) __asm__(r)
#else
#define REG(r)
#endif
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__("" : : "r"(x))
#define FENCE() __asm__ volatile("" : : : "memory")

extern u16 D_8010A3E2, D_8010CE6C, D_8010CE6E, D_800E75F8, D_800E75FA;
extern u8 D_800E78F5[], D_800E78DC[], D_800E78D8[];

void func_800BFD18(void)
{
    u32 raw = D_8010A3E2;
    u32 index;
    register u32 lo, hi REG("a1");
    u32 offset;
    u32 activeLow, activeHigh;
    u32 pending;
    u32 one;

    index = raw & 0xFFFF;
    if (index < 16) {
        one = 1;
        lo = one << index;
        hi = 0;
    } else {
        one = 1;
        lo = 0;
        index -= 16;
#if defined(_PSYQ) && defined(__mips__)
        /* The original variable shift masks the count to five bits. */
        __asm__("sllv %0,%1,%2" : "=r"(hi) : "r"(one), "r"(index));
#else
        hi = one << (index & 31U);
#endif
        index = raw & 0xFFFF;
    }

    /* The per-entry flag and halfword fields repeat every 54 bytes. */
    offset = index * 54;
    D_800E78F5[offset] = 0;
    activeLow = D_8010CE6C;
    activeHigh = D_8010CE6E;
    *(u16 *)(D_800E78DC + offset) = 0;
    *(u16 *)(D_800E78D8 + offset) = 0;

    pending = D_800E75F8;
    activeLow |= lo;
    D_8010CE6C = activeLow;
    __asm__ volatile("" : "=r"(activeLow) : "0"(activeLow) : "memory");
    pending &= ~activeLow;
    D_800E75F8 = pending;
    pending = D_800E75FA;
    activeHigh |= hi;
    D_8010CE6E = activeHigh;
    pending &= ~activeHigh;
    D_800E75FA = pending;
}
