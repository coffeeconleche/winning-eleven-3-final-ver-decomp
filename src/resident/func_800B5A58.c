#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define MATCH_ORDERING_SHIFTS 1
#define ORDERING_REGISTER(cpu) __asm__(cpu)
#else
#define ORDERING_REGISTER(cpu)
#endif

#if defined(__mips__)
typedef u32 OrderingAddress;
#else
#include <stdint.h>
typedef uintptr_t OrderingAddress;
#endif

extern void func_800AEA20(void *, u32);

typedef struct {
    u32 sizeExponent;
    u32 *base;
    u32 first;
    u32 second;
    u32 end;
} OrderingTable;

void func_800B5A58(u32 first, u32 second, volatile OrderingTable *table)
{
    u32 countForEnd;
    u32 baseForEnd;
    u32 countForClear;
    register u32 endSpan ORDERING_REGISTER("$3");
    u32 unit;

    first = (u16)first;
    second = (u16)second;
    table->first = first;
    countForEnd = table->sizeExponent;
    baseForEnd = (u32)(OrderingAddress)table->base;
    endSpan = 4;
    table->second = second;
    countForClear = table->sizeExponent;
#ifdef MATCH_ORDERING_SHIFTS
    /* The R3000 reads only the low five bits of a variable shift count.
     * Volatile keeps this shift after the second count load. */
    __asm__ volatile("sllv %0,%0,%2" : "=r"(endSpan) : "0"(endSpan), "r"(countForEnd));
#else
    endSpan <<= countForEnd & 31U;
#endif
    table->end = baseForEnd + endSpan - 4U;
    unit = 1;
#ifdef MATCH_ORDERING_SHIFTS
    /* GAS places this argument calculation in the call delay slot. */
    __asm__("sllv %0,%2,%0" : "=r"(countForClear) : "0"(countForClear), "r"(unit));
#else
    countForClear = unit << (countForClear & 31U);
#endif
    func_800AEA20(table->base, countForClear);
}

#undef ORDERING_REGISTER
#undef MATCH_ORDERING_SHIFTS
