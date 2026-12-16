#include "common.h"

extern u8 D_80105508[];
extern volatile u32 scratchFlags __asm__("0x1F800290");

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

s32 func_8006F528(u32 selector, u8 *choices, u32 count, u32 period)
{
    register u8 *entry __asm__("$8");
    register const u8 *list __asm__("$5") = choices;
    register u32 rate __asm__("$7") = period;
    register u32 rawCount __asm__("$6") = count;
    register u32 offset __asm__("$2") = (selector & 255U) * 40;
    register u8 *entries __asm__("$3");
    register u32 shift __asm__("$7");
    register u32 active __asm__("$2");
    register u32 limit __asm__("$4");
    register u32 index __asm__("$3");
    register u32 mask __asm__("$2");
    register u32 divisor __asm__("$6");
    register u32 found __asm__("$3");
    register u32 flagsValue __asm__("$3");
    entries = D_80105508;
    entry = (u8 *)(offset + (u32)entries);
    /* A larger low byte uses the full eight-bit mask. */
    if ((u8)rate >= 8U)
        rate = 7;
    shift = 7U - rate;
    mask = 255;
    flagsValue = scratchFlags;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    /* SRAV uses the low five bits of its count on the PS1. */
    __asm__("srav %0, %0, %2" : "=r"(mask) : "0"(mask), "r"(shift));
#else
    mask = (s32)mask >> (shift & 31U);
#endif
    active = flagsValue & mask;
    /* A nonzero masked flag word keeps the current selection. */
    if (active != 0)
        goto blocked;
    limit = rawCount & 255U;
    __asm__("" : : "r"(limit), "r"(rawCount));

    KEEP(active);
    index = 0;
    if (active < limit) {
        register u32 previous __asm__("$7") = entry[0x15];
        register u32 at __asm__("$2");
        KEEP(index);
        at = index & 255U;
    scan:
        if (previous != list[at]) {
            index++;
            {
                register u32 low __asm__("$2") = index & 255U;
                register u32 more __asm__("$2");
                more = low < limit;
                __asm__("" : "=r"(more), "=r"(index) : "0"(more), "1"(index));
                if (more) {
                    at = index & 255U;
                    goto scan;
                }
            }
        }
        found = index & 255U;
        divisor = rawCount & 255U;
        if (found < divisor)
            goto advance;
    }
    /* A zero count or an unmatched value still selects choices[0]. */
    index = 0;
    goto store;
advance:
    index = (s32)(found + 1U) % (s32)divisor;
store:
    {
        register u32 choiceOffset __asm__("$2") = index & 255U;
        register const u8 *choice __asm__("$2");
        register u32 chosen __asm__("$3");
        choice = list + choiceOffset;
        chosen = *choice;
        entry[0x15] = chosen;
    }
    return 1;
blocked:
    return 0;
}
